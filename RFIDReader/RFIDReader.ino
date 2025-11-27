#include <SPI.h>            
#include <MFRC522.h>        
#include "AWS-IoT.h"        
#include "secrets.h"
#include <ArduinoJson.h>

#define SS_PIN 5            
#define RST_PIN 22          

MFRC522 rfid(SS_PIN, RST_PIN); // Objeto RFID

// ---------- Pines para LEDs ----------
#define LED_VERDE 32
#define LED_ROJO 33

// ---------- Topic del segundo objeto ----------
const char* SUBSCRIBE_TOPIC_SECOND = "esp32/led"; // Topic para recibir respuesta DB

// ---------- Variables para evitar parpadeo ----------
String ultimoUID = "";
unsigned long tiempoUltimaLectura = 0;
const unsigned long RETARDO_LECTURA = 5000; // 5 segundos

// ---------- Handler de mensajes del segundo objeto ----------
void messageHandlerSecond(String &topic, String &payload) {
  Serial.println(">>> Mensaje recibido del segundo objeto: " + topic);
  Serial.println("Payload: " + payload);

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    Serial.println("❌ Error parseando JSON de segundo objeto");
    return;
  }

  // Revisar si contiene la clave "led"
  if (doc.containsKey("led")) {
    String estado = doc["led"];
    Serial.print("Estado recibido: ");
    Serial.println(estado);

    delay(2000); // Pausa antes de encender el LED

    // Encender LEDs según estado
    if (estado == "1") {
      digitalWrite(LED_VERDE, HIGH);
      digitalWrite(LED_ROJO, LOW);
      Serial.println("✅ LED verde encendido (tarjeta válida)");
    } else if (estado == "0") {
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, HIGH);
      Serial.println("❌ LED rojo encendido (tarjeta no válida)");
    } else {
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, LOW);
      Serial.println("⚠️ Estado desconocido, LEDs apagados");
    }

    // Mantener LEDs encendidos 3 segundos sin bloquear el loop
    unsigned long tiempoEncendido = millis();
    const unsigned long DURACION_LED = 3000; // 3 segundos
    while (millis() - tiempoEncendido < DURACION_LED) {
      client.loop();  // Mantener MQTT activo
    }

    // Apagar LEDs
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_ROJO, LOW);
    Serial.println("💡 LEDs apagados automáticamente (3s)");
  }
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_ROJO, LOW);

  Serial.println(F("\n==================================="));
  Serial.println(F("   ¡Bienvenido! Sistema RFID listo"));
  Serial.println(F("   Acerque una tarjeta para leer"));
  Serial.println(F("===================================\n"));

  // Conexión WiFi + AWS IoT
  Serial.println(">>> Ejecutando SetupAWS()...");
  SetupAWS();             
  Serial.println(">>> SetupAWS() terminado");

  // Suscribirse al segundo objeto (respuesta DB)
  if (client.connected()) {
    client.subscribe(SUBSCRIBE_TOPIC_SECOND);
    client.onMessage(messageHandlerSecond);
    Serial.println("✅ Suscrito al segundo objeto (topic de LED)");
  } else {
    Serial.println("❌ No conectado a MQTT, no se puede suscribir al segundo objeto");
  }
}

void loop() {
  // Mantener conexión WiFi y MQTT
  CheckAWS();            

  // Mantener loop de cliente MQTT
  client.loop();

  // Detecta nueva tarjeta
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  Serial.println(">>> Nueva tarjeta detectada, leyendo UID...");

  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uidStr += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uidStr += ":";
  }

  // Evitar procesar la misma tarjeta repetidamente
  if (uidStr == ultimoUID && millis() - tiempoUltimaLectura < RETARDO_LECTURA) {
    rfid.PICC_HaltA();
    delay(50);
    return;
  }

  // Guardar UID y tiempo
  ultimoUID = uidStr;
  tiempoUltimaLectura = millis();

  Serial.println(F("----------- Tarjeta detectada -----------"));
  Serial.print(F("UID: "));
  Serial.println(uidStr);
  Serial.println(F("---------------------------------------"));

  String payload = "{";
  payload += "\"thing\":\"ESP32_RFID\",";
  payload += "\"UID\":\"" + uidStr + "\",";
  payload += "\"timestamp\":" + String(millis());
  payload += "}";

  Serial.println(">>> Publicando TAG en AWS IoT...");
  PublicaTAG(payload);    
  Serial.println(">>> PublicaTAG() terminado");

  rfid.PICC_HaltA();

  delay(100); // Pequeña pausa
}
