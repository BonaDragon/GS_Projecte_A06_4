#include <SPI.h>
#include <MFRC522.h>
#include "AWS-IoT.h"
#include "secrets.h"
#include <ArduinoJson.h>

#define SS_PIN 5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN); // Objeto RFID

// ---------- Pines para LEDs ----------
#define LED_VERDE 25
#define LED_ROJO 33

// ---------- Topic del segundo objeto ----------
const char* SUBSCRIBE_TOPIC_SECOND = "esp32/led"; // Topic para recibir respuesta DB

// ---------- Variables para evitar parpadeo ----------
String ultimaUID = "";
unsigned long tiempoUltimaLectura = 0;
const unsigned long DEBOUNCE_UID = 2000; // 2 segundos entre la misma tarjeta

// ---------- Variables para LEDs temporizados ----------
bool ledEncendido = false;
unsigned long tiempoEncendidoLED = 0;
const unsigned long DURACION_LED = 5000; // 5 segundos

// ---------- Estado actual de los LEDs ----------
int estadoLED = -1; // -1 = apagado, 1 = verde, 0 = rojo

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
    String valor = doc["led"];
    Serial.print("Estado recibido: ");
    Serial.println(valor);

    // Encender LEDs según estado
    if (valor == "1") {
      digitalWrite(LED_VERDE, HIGH);
      digitalWrite(LED_ROJO, LOW);
      estadoLED = 1;
      Serial.println("✅ LED verde encendido (tarjeta válida)");
    } else if (valor == "0") {
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, HIGH);
      estadoLED = 0;
      Serial.println("❌ LED rojo encendido (tarjeta no válida)");
    } else {
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, LOW);
      estadoLED = -1;
      Serial.println("⚠️ Estado desconocido, LEDs apagados");
    }

    // Guardar el tiempo de encendido
    ledEncendido = true;
    tiempoEncendidoLED = millis();
  }
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  digitalWrite(LED_VERDE, HIGH); // Mantener encendido para prueba constante
  digitalWrite(LED_ROJO, LOW);

  Serial.println(F("\n==================================="));
  Serial.println(F("   ¡Bienvenido! Sistema RFID listo"));
  Serial.println(F("   Acerque una tarjeta para leer"));
  Serial.println(F("===================================\n"));

  Serial.println("=== PRUEBA DE LED ===");
  Serial.println("LED verde (pin 25) ENCENDIDO constantemente para test");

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
  client.loop();

  // Revisar tiempo de LEDs y apagarlos si excede DURACION_LED
  if (ledEncendido && millis() - tiempoEncendidoLED >= DURACION_LED) {
    digitalWrite(LED_VERDE, HIGH); // Mantener encendido constante
    digitalWrite(LED_ROJO, LOW);
    ledEncendido = false;
    estadoLED = -1;
    Serial.println("💡 LEDs temporal apagados gestionados, LED verde constante sigue encendido");
  }

  // Detecta nueva tarjeta
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uidStr += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uidStr += ":";
  }

  // Evitar parpadeo por detecciones repetidas
  if (uidStr == ultimaUID && millis() - tiempoUltimaLectura < DEBOUNCE_UID) {
    rfid.PICC_HaltA();
    return;
  }

  ultimaUID = uidStr;
  tiempoUltimaLectura = millis();

  Serial.println(">>> Nueva tarjeta detectada, leyendo UID...");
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
