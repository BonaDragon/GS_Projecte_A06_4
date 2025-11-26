import json
import datetime
import mysql.connector
import concurrent.futures
from awscrt import mqtt, auth, io, exceptions
from awsiot import mqtt_connection_builder

# Configuració per al Thing RFID
AWS_ENDPOINT_1 = "adrriaqvr2iib-ats.iot.us-east-1.amazonaws.com"
AWS_CLIENT_ID_1 = "asistencia-server"
AWS_ROOT_CA_1 = "./certs/RFID/AmazonRootCA1.pem"
AWS_CERTIFICATE_1 = "./certs/RFID/certificate.pem.crt"
AWS_PRIVATE_KEY_1 = "./certs/RFID/private.pem.key"
AWS_TOPIC_RFID = "esp32/rfid"

# Configuració per al Thing LED
AWS_ENDPOINT_2 = "a24gue7yv8yyqw-ats.iot.us-east-1.amazonaws.com" 
AWS_CLIENT_ID_2 = "asistencia-server"
AWS_ROOT_CA_2 = "./certs/LED/AmazonRootCA1.pem"
AWS_CERTIFICATE_2 = "./certs/LED/certificate.pem.crt"
AWS_PRIVATE_KEY_2 = "./certs/LED/private.pem.key"
AWS_TOPIC_LED = "esp32/sub"

# Connexions MQTT
mqtt_connection_rfid = None
mqtt_connection_led = None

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

def connectar_mqtt_led():
    try:
        event_loop_group = io.EventLoopGroup(1)
        host_resolver = io.DefaultHostResolver(event_loop_group)
        client_bootstrap = io.ClientBootstrap(event_loop_group, host_resolver)

        connection = mqtt_connection_builder.mtls_from_path(
            endpoint=AWS_ENDPOINT_2,
            port=8883,
            cert_filepath=AWS_CERTIFICATE_2,
            pri_key_filepath=AWS_PRIVATE_KEY_2,
            client_bootstrap=client_bootstrap,
            ca_filepath=AWS_ROOT_CA_2,
            client_id=AWS_CLIENT_ID_2,
            clean_session=True,
            keep_alive_secs=30
        )

        connect_future = connection.connect()
        connect_future.result()
        print(f" ✓ Connectat al thing LED: {AWS_ENDPOINT_2}")
        return connection

    except Exception as e:
        print(f" ✗ Error connectant al thing LED: {e}")
        return None

def on_message_received(topic, payload, **kwargs):
    try:
        print(f"\n" + "="*50)
        print(f" Missatge rebut del thing RFID: {topic}")

        payload_str = payload.decode('utf-8')
        data = json.loads(payload_str)

        uid_original = data.get('UID', '')
        if not uid_original:
            print(" Camp 'UID' no trobat al missatge")
            enviar_confirmacio_led("0")
            return

        uid_normalizado = normalizar_uid(uid_original)
        tipo_registro = determinar_tipo_registro(uid_normalizado)
        print(f" Processant {tipo_registro.upper()} - UID: {uid_normalizado}")

        # Guardar a la BD
        if guardar_registre(uid_normalizado, tipo_registro):
            enviar_confirmacio_led("1")
            print(f" ✓ '{{\"led\":\"1\"}}' enviat al compte LED")
        else:
            enviar_confirmacio_led("0")
            print(f" ✗ '{{\"led\":\"0\"}}' enviat al compte LED")

        print("="*50)

    except Exception as e:
        print(f" Error processant missatge: {e}")
        enviar_confirmacio_led("0")


def enviar_confirmacio_led(valor):
    global mqtt_connection_led
    if not mqtt_connection_led:
        print(" ✗ No hi ha connexió al thing LED")
        return
    try:
        missatge_led = json.dumps({"led": valor})
        mqtt_connection_led.publish(
            topic=AWS_TOPIC_LED,
            payload=missatge_led,
            qos=mqtt.QoS.AT_LEAST_ONCE
        )
        print(f" ✓ Confirmació enviada al thing LED: {missatge_led}")

    except Exception as e:
        print(f" ✗ Error enviant al compte LED: {e}")
        try:
            mqtt_connection_led = connectar_mqtt_led()
        except:
            print(" ✗ No es va poder reconnectar al compte LED")

def on_connection_interrupted(connection, error, **kwargs):
    print(f" Connexió interrompuda: {error}")

def on_connection_resumed(connection, return_code, session_present, **kwargs):
    print(f" ✓ Connexió represa. Codi de retorn: {return_code} Sessió present: {session_present}")

def main():
    global mqtt_connection_rfid, mqtt_connection_led
    print(" Inicialitzant connexions a múltiples comptes AWS")
    print("=" * 60)
    print(f" Thing RFID: {AWS_ENDPOINT_1}")
    print(f" Thing LED:  {AWS_ENDPOINT_2}")
    print("=" * 60)

    try:
        event_loop_group = io.EventLoopGroup(1)
        host_resolver = io.DefaultHostResolver(event_loop_group)
        client_bootstrap = io.ClientBootstrap(event_loop_group, host_resolver)

        mqtt_connection_rfid = mqtt_connection_builder.mtls_from_path(
            endpoint=AWS_ENDPOINT_1,
            port=8883,
            cert_filepath=AWS_CERTIFICATE_1,
            pri_key_filepath=AWS_PRIVATE_KEY_1,
            client_bootstrap=client_bootstrap,
            ca_filepath=AWS_ROOT_CA_1,
            on_connection_interrupted=on_connection_interrupted,
            on_connection_resumed=on_connection_resumed,
            client_id=AWS_CLIENT_ID_1,
            clean_session=False,
            keep_alive_secs=30
        )

        print(" Connectant al thing RFID...")
        connect_future = mqtt_connection_rfid.connect()
        connect_future.result()
        print(" ✓ Connectat al thing RFID!")

        print(" Connectant al thing LED...")
        mqtt_connection_led = connectar_mqtt_led()

        # Subscriure's al topic RFID
        subscribe_future, packet_id = mqtt_connection_rfid.subscribe(
            topic=AWS_TOPIC_RFID,
            qos=mqtt.QoS.AT_LEAST_ONCE,
            callback=on_message_received
        )
        subscribe_future.result()

        print(f" ✓ Subscrit al thing RFID: {AWS_TOPIC_RFID}")
        if mqtt_connection_led:
            print(f" ✓ Publicant al thing LED: {AWS_TOPIC_LED}")

        print("\n" + "-" * 50)
        print(" SISTEMA LLEST - Dues connexions AWS IoT")
        print(f" Rebent de: {AWS_ENDPOINT_1}")
        print(f" Enviant a:    {AWS_ENDPOINT_2}")
        print("-" * 50 + "\n")

        # Mantenir connexions actives
        comptador_heartbeat = 0
        while True:
            try:
                comptador_heartbeat += 1

                # Heartbeat per mantenir connexions actives
                if comptador_heartbeat % 20 == 0 and mqtt_connection_led:
                    try:
                        mqtt_connection_led.publish(
                            topic="asistencia/heartbeat",
                            payload=json.dumps({"estat": "actiu"}),
                            qos=mqtt.QoS.AT_LEAST_ONCE
                        )
                    except:
                        print(" Reconnectant al compte LED...")
                        mqtt_connection_led = connectar_mqtt_led()

                concurrent.futures.wait(
                    [concurrent.futures.Future()],
                    timeout=30
                )

            except KeyboardInterrupt:
                print("\n Interrupció per l'usuari...")
                break

    except Exception as e:
        print(f" Error: {e}")
    finally:
        # Desconnecta connexions
        if mqtt_connection_rfid:
            print(" Desconnectant del compte RFID...")
            disconnect_future = mqtt_connection_rfid.disconnect()
            disconnect_future.result()
            print(" ✓ Desconnectat del compte RFID")
        if mqtt_connection_led:
            print(" Desconnectant del compte LED...")
            disconnect_future = mqtt_connection_led.disconnect()
            disconnect_future.result()
            print(" ✓ Desconnectat del compte LED")

if __name__ == "__main__":
    main()
