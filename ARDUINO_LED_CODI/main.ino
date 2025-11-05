#include "secrets.h"
#include <WiFiClientSecure.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <SPI.h>
#include <MFRC522.h>

void SetupWifi();

// ============================
// CONFIGURACIÓN AWS
// ============================
#define AWS_IOT_SUBSCRIBE_TOPIC "esp32/sub"
#define AWS_IOT_PUBLISH_TOPIC   "esp32/card"
#define ledPin 32

// ============================
// CONFIGURACIÓN MFRC522
// ============================
// Pines del lector (ajusta si usas otros)
#define RST_PIN 22
#define SS_PIN 21

MFRC522 mfrc522(SS_PIN, RST_PIN);

// ============================
// OBJETOS GLOBALES
// ============================
WiFiClientSecure net;
MQTTClient client(256);

// ============================
// MANEJADOR DE MENSAJES MQTT
// ============================
void messageHandler(String &topic, String &payload) {
  Serial.println("Incoming: " + topic + " - " + payload);
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, payload);
  if (error) {
    Serial.print("JSON parse failed: ");
    Serial.println(error.c_str());
    return;
  }

  if (doc.containsKey("led")) {
    int message = doc["led"];
    if (message == 1) {
      digitalWrite(ledPin, HIGH);
      Serial.println("Turn on LED");
    } else if (message == 0) {
      digitalWrite(ledPin, LOW);
      Serial.println("Turn off LED");
    } else {
      Serial.println("LED value not 0 or 1");
    }
  } else {
    Serial.println("No 'led' key in JSON");
  }
}

// ============================
// CONEXIÓN A AWS IoT
// ============================
void connectAWS() {
  if (WiFi.status() != WL_CONNECTED) {
    SetupWifi();
  }

  // Cargar certificados
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);

  // Conexión MQTT
  client.begin(AWS_IOT_ENDPOINT, 8883, net);
  client.onMessage(messageHandler);

  Serial.print("Connecting to AWS IoT");
  while (!client.connect(THINGNAME)) {
    Serial.print(".");
    delay(500);
  }

  if (!client.connected()) {
    Serial.println("AWS IoT Timeout!");
    return;
  }

  client.subscribe(AWS_IOT_SUBSCRIBE_TOPIC);
  Serial.println("\nAWS IoT Connected!");
}

// ============================
// SETUP PRINCIPAL
// ============================
void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  SetupWifi();
  connectAWS();

  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("Lector MFRC522 listo. Pasa una tarjeta...");
}

// ============================
// LOOP PRINCIPAL
// ============================
void loop() {
  client.loop();

  // Detecta y lee tarjeta
  if (mfrc522.PICC_ReadCardSerial()) {
    String cardID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      cardID += String(mfrc522.uid.uidByte[i], HEX);
    }

    // Construir JSON
    StaticJsonDocument<200> doc;
    doc["card_id"] = cardID;
    doc["timestamp"] = millis();
    char jsonBuffer[256];
    serializeJson(doc, jsonBuffer);

    // Publicar a AWS
    client.publish(AWS_IOT_PUBLISH_TOPIC, jsonBuffer);
    Serial.println("Card detected and published: " + cardID);

    delay(500); // Evita spam

    // Detener comunicación con la tarjeta actual
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
  }
}
