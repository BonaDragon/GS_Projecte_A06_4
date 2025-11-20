import json
import datetime
import mysql.connector
from awscrt import mqtt, auth, io, exceptions
from awsiot import mqtt_connection_builder
import concurrent.futures
import sys
import os

AWS_ENDPOINT = "adrriaqvr2iib-ats.iot.us-east-1.amazonaws.com" 
AWS_PORT = 8883
AWS_CLIENT_ID = "asistencia-server-python"

AWS_TOPIC_RFID = "esp32/rfid"
AWS_TOPIC_CONFIRMACION = "esp32/confirmacion"

AWS_ROOT_CA = "./certs/AmazonRootCA1.pem"
AWS_CERTIFICATE = "./certs/certificate.pem.crt"
AWS_PRIVATE_KEY = "./certs/private.pem.key"

mqtt_connection = None

#Connexio mysql
def connectar_bd():
    try:
        return mysql.connector.connect(
            host='localhost',
            user='asistencia_admin',
            password='123',
            database='asistencia'
        )
    except mysql.connector.Error as e:
        print(f"Error conectant a la base de dades: {e}")
        return None

def normalizar_uid(uid_str):
    uid_normalizado = uid_str.replace(':', '').upper()
    print(f"UID normalizat: {uid_str} -> {uid_normalizado}")
    return uid_normalizado

#Determina el tipus de registre segons l'ultim registre
def determinar_tipo_registro(uid):
    try:
        connexio = connectar_bd()
        if not connexio:
            return "entrada"

        cursor = connexio.cursor()

        # Buscar l'ultim d'aquesta tarjeta
        cursor.execute("""
            SELECT r.tipus_registre 
            FROM registres r
            JOIN targetes t ON r.id_targeta = t.id_targeta
            WHERE t.uid_targeta = %s 
            ORDER BY r.data_hora DESC 
            LIMIT 1
        """, (uid,))

        ultimo_registro = cursor.fetchone()
        cursor.close()
        connexio.close()

        if ultimo_registro:
            return "sortida" if ultimo_registro[0] == "entrada" else "entrada"
        else:
            return "entrada"

    except Exception as e:
        print(f"Error determinant tipus de registre: {e}")
        return "entrada"

def obtener_info_usuario(usuario_id):
    try:
        connexio = connectar_bd()
        if not connexio:
            return None

        cursor = connexio.cursor()
        cursor.execute("""
            SELECT nom, cognoms, tipus_usuari 
            FROM usuaris 
            WHERE id_usuari = %s
        """, (usuario_id,))
        usuario = cursor.fetchone()
        cursor.close()
        connexio.close()

        return usuario
    except Exception as e:
        print(f"Error obtenint info usuari: {e}")
        return None

def guardar_registre(uid, tipus_registre):
    try:
        connexio = connectar_bd()
        if not connexio:
            return False

        cursor = connexio.cursor()

        #Buscar targeta activa
        cursor.execute("""
            SELECT t.id_targeta, t.id_usuari
            FROM targetes t
            WHERE t.uid_targeta = %s AND t.activa = TRUE
        """, (uid,))
        targeta = cursor.fetchone()

        if not targeta:
            print(f"Targeta no trobada o inactiva: {uid}")
            cursor.close()
            connexio.close()
            return False

        targeta_id, usuari_id = targeta

        #Utilitzar el primer dispositiu
        cursor.execute("SELECT id_dispositiu FROM dispositius WHERE actiu = TRUE LIMIT 1")
        dispositiu = cursor.fetchone()

        if not dispositiu:
            print(f" No hi ha dispositius actius a la base de dades")
            cursor.close()
            connexio.close()
            return False

        dispositiu_id = dispositiu[0]

        #Insertar registre
        data_hora_actual = datetime.datetime.now()
        cursor.execute("""
            INSERT INTO registres 
            (id_targeta, id_dispositiu, data_hora, tipus_registre, confirmat) 
            VALUES (%s, %s, %s, %s, %s)
        """, (targeta_id, dispositiu_id, data_hora_actual, tipus_registre, True))

        connexio.commit()

        # Obtenir informació de l'usuari per al log
        usuario_info = obtener_info_usuario(usuari_id)
        if usuario_info:
            nom, cognoms, tipus_usuari = usuario_info
            print(f" Registre {tipus_registre} guardat: {nom} {cognoms} ({tipus_usuari})")
        else:
            print(f" Registre {tipus_registre} guardat: UID:{uid}")

        cursor.close()
        connexio.close()
        return True

    except Exception as e:
        print(f" Error en guardar_registre: {e}")
        return False

def on_message_received(topic, payload, **kwargs):
    try:
        print(f"\n" + "="*50)
        print(f" Missatge rebut en topic: {topic}")

        payload_str = payload.decode('utf-8')
        data = json.loads(payload_str)

        uid_original = data.get('UID', '')
        if not uid_original:
            print(" Camp 'UID' no trobat al missatge")
            return
        uid_normalizado = normalizar_uid(uid_original)
        tipo_registro = determinar_tipo_registro(uid_normalizado)
        print(f" Processant {tipo_registro.upper()} - UID: {uid_normalizado}")

        # Guardar en la BD
        if guardar_registre(uid_normalizado, tipo_registro):
            # Publicar confirmación de éxito
            confirmacion = {
                "status": "OK",
                "uid_original": uid_original,
                "uid_normalizado": uid_normalizado,
                "tipo_registro": tipo_registro,
                "timestamp": datetime.datetime.now().isoformat(),
                "mensaje": f"Registro de {tipo_registro} guardado correctamente"
            }
            mqtt_connection.publish(
                topic=AWS_TOPIC_CONFIRMACION,
                payload=json.dumps(confirmacion),
                qos=mqtt.QoS.AT_LEAST_ONCE
            )
            print(f" Confirmació OK enviada per {tipo_registro}")
        else:
            # Publicar error
            error_msg = {
                "status": "ERROR",
                "uid_original": uid_original,
                "uid_normalizado": uid_normalizado,
                "timestamp": datetime.datetime.now().isoformat(),
                "mensaje": "Error: Tarjeta no registrada o inactiva en el sistema"
            }
            mqtt_connection.publish(
                topic=AWS_TOPIC_CONFIRMACION,
                payload=json.dumps(error_msg),
                qos=mqtt.QoS.AT_LEAST_ONCE
            )
            print(f" ERROR enviat - Tarjeta no registrada: {uid_normalizado}")

        print("="*50)

    except json.JSONDecodeError as e:
        print(f" Error decodificant JSON: {e}")
        error_msg = {
            "status": "ERROR",
            "timestamp": datetime.datetime.now().isoformat(),
            "mensaje": "Format JSON invalid al missatge RFID"
        }
        mqtt_connection.publish(
            topic=AWS_TOPIC_CONFIRMACION,
            payload=json.dumps(error_msg),
            qos=mqtt.QoS.AT_LEAST_ONCE
        )
    except Exception as e:
        print(f" Error a on_message_received: {e}")

def on_connection_interrupted(connection, error, **kwargs):
    print(f" Connexió interrumpida: {error}")

def on_connection_resumed(connection, return_code, session_present, **kwargs):
    print(f"✓ Connexió reanudada. Return code: {return_code} Session present: {session_present}")

def main():
    global mqtt_connection
    print(f"\n")
    print(" Inicialitzant Servidor AWS IoT d'Asistencia")
    print("=" * 60)
    print(f" Endpoint: {AWS_ENDPOINT}")
    print(f" Topic RFID: {AWS_TOPIC_RFID}")
    print(f" Topic Confirmación: {AWS_TOPIC_CONFIRMACION}")
    print(f" Client ID: {AWS_CLIENT_ID}")
    print("=" * 60)

    for cert_file in [AWS_ROOT_CA, AWS_CERTIFICATE, AWS_PRIVATE_KEY]:
        if not os.path.exists(cert_file):
            print(f" Arxiu de certificat no trobat: {cert_file}")
            sys.exit(1)
        else:
            print(f" Certificat trobat: {cert_file}")

    try:
        event_loop_group = io.EventLoopGroup(1)
        host_resolver = io.DefaultHostResolver(event_loop_group)
        client_bootstrap = io.ClientBootstrap(event_loop_group, host_resolver)

        mqtt_connection = mqtt_connection_builder.mtls_from_path(
            endpoint=AWS_ENDPOINT,
            port=AWS_PORT,
            cert_filepath=AWS_CERTIFICATE,
            pri_key_filepath=AWS_PRIVATE_KEY,
            client_bootstrap=client_bootstrap,
            ca_filepath=AWS_ROOT_CA,
            on_connection_interrupted=on_connection_interrupted,
            on_connection_resumed=on_connection_resumed,
            client_id=AWS_CLIENT_ID,
            clean_session=False,
            keep_alive_secs=30
        )

        print(" Conectant a AWS IoT Core...")

        # Conectar
        connect_future = mqtt_connection.connect()
        connect_future.result()  # Esperar a que se conecte

        print(" Conectant a AWS IoT Core correctamente!")

        topics = [
            AWS_TOPIC_RFID,
            "esp32/rfid",
            "asistencia/rfid"
        ]

        for topic in topics:
            try:
                subscribe_future, packet_id = mqtt_connection.subscribe(
                    topic=topic,
                    qos=mqtt.QoS.AT_LEAST_ONCE,
                    callback=on_message_received
                )
                subscribe_result = subscribe_future.result()
            except Exception as e:
                print(f" ERROR al subscriure a {topic}: {e}")

        print("\n" + "-" * 50)
        print(" SISTEMA LLEST - Escoltant missatges RFID...")
        print(f" TOPIC Arduino : {AWS_TOPIC_RFID}")
        print(" Format esperat: {'UID':'xx:xx:xx:xx'}")
        print(" Presiona Ctrl+C per sortir")
        print("-" * 50 + "\n")

        # Mantener el script ejecutándose
        heartbeat_count = 0
        while True:
            try:
                heartbeat_count += 1
                if heartbeat_count % 10 == 0:
                    heartbeat = {
                        "status": "online",
                        "timestamp": datetime.datetime.now().isoformat(),
                        "service": "asistencia-server",
                        "heartbeat_count": heartbeat_count,
                        "client_id": AWS_CLIENT_ID
                    }
                    mqtt_connection.publish(
                        topic="asistencia/status",
                        payload=json.dumps(heartbeat),
                        qos=mqtt.QoS.AT_LEAST_ONCE
                    )
                    print(f".") #{heartbeat_count} enviat - Sistema actiu")

                # Esperar 30 segundos
                concurrent.futures.wait(
                    [concurrent.futures.Future()],
                    timeout=30
                )

            except KeyboardInterrupt:
                print("\n Interrupció per l'usuari...")
                break
            except Exception as e:
                print(f" Error al loop principal: {e}")
                continue

    except exceptions.AwsCrtError as e:
        print(f" Error de AWS CRT: {e}")
    except Exception as e:
        print(f" Error general: {e}")
    finally:
        if mqtt_connection:
            print("\n Desconectant de AWS IoT...")
            disconnect_future = mqtt_connection.disconnect()
            disconnect_future.result()
            print(" Desconectat correctament")
            print(" Servidor finalizat")

if __name__ == "__main__":
    main()
