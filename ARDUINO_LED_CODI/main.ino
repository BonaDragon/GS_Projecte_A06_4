#include "secrets.h"
#include <WiFiClientSecure.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

// ---------- Defines ----------
#define AWS_IOT_SUBSCRIBE_TOPIC "esp32/sub"
#define ledPin 32

// ---------- Objetos ----------
WiFiClientSecure net;
MQTTClient client(256);

// ---------- Prototipos ----------
void SetupWifi();

// ---------- Handler de mensajes ----------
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
    Serial.print("LED value: ");
    Serial.println(message);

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

// ---------- Conexión AWS IoT ----------
void connectAWS() {
  // Asegurar WiFi conectado
  if (WiFi.status() != WL_CONNECTED) {
    SetupWifi();
  }

  // Certificados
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


// ---------- Setup ----------
void setup() {
  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  SetupWifi();
  connectAWS();
}

// ---------- Loop ----------
void loop() {
  client.loop();
}
