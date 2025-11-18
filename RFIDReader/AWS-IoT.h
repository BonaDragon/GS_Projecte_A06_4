#ifndef AWSIOT_H
#define AWSIOT_H

#include <WiFi.h>               // Librería WiFi para ESP32
#include <WiFiClientSecure.h>   // Cliente seguro para TLS/SSL
#include <MQTTClient.h>         // Cliente MQTT
#include "secrets.h"            // Contiene credenciales y certificados

WiFiClientSecure net;           // Objeto para conexión segura
MQTTClient client(256);         // Cliente MQTT con buffer de 256 bytes

// Flags para evitar prints repetitivos
bool wifiConnected = false;
bool mqttConnected = false;

// Conectar a AWS IoT Core vía MQTT
void connectAWS() {
  Serial.println(">>> Conectando a AWS IoT...");

  net.setCACert(root_ca);       // Certificado raíz
  net.setCertificate(client_cert); // Certificado del cliente
  net.setPrivateKey(private_key);  // Llave privada del cliente

  client.begin(AWS_IOT_ENDPOINT, 8883, net); // Inicializa cliente MQTT

  int mqttRetries = 0;
  while (!client.connect("ESP32_RFID")) { // Intentar conexión MQTT
    mqttRetries++;
    delay(1000);
    if (mqttRetries > 20) { // Limitar reintentos
      Serial.println("❌ No se pudo conectar a MQTT después de 20 intentos");
      mqttConnected = false;
      return;
    }
  }

  Serial.println("✅ Conectado a AWS IoT Core!");
  mqttConnected = true;
  client.subscribe(PUBLISH_TOPIC); // Suscribirse al topic
}

// Configuración inicial: WiFi + AWS IoT
void SetupAWS() {
  Serial.println(">>> Conectando a WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int wifiRetries = 0;
  while (WiFi.status() != WL_CONNECTED) { // Espera conexión WiFi
    wifiRetries++;
    delay(500);
    if (wifiRetries > 60) { // Limitar tiempo de espera
      Serial.println("❌ No se pudo conectar a WiFi en 30 segundos");
      wifiConnected = false;
      return;
    }
  }

  Serial.println("✅ WiFi conectada!");
  wifiConnected = true;
  connectAWS();                // Conectar a AWS IoT después de WiFi
  Serial.println(">>> SetupAWS() completado");
}

// Verificar y mantener conexión WiFi y MQTT
void CheckAWS() {
  // Verificar WiFi
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiConnected) { // Solo print si cambió de estado
      Serial.println("⚠️ WiFi desconectada, reconectando...");
      wifiConnected = false;
    }
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  } else {
    if (!wifiConnected) {
      Serial.println("✅ WiFi reconectada!");
      wifiConnected = true;
    }
  }

  // Verificar MQTT
  if (!client.connected()) {
    if (mqttConnected) {
      Serial.println("⚠️ MQTT desconectado, reconectando...");
      mqttConnected = false;
    }
    connectAWS();
  } else {
    if (!mqttConnected) {
      Serial.println("✅ MQTT reconectado!");
      mqttConnected = true;
    }
  }

  client.loop(); // Mantener loop MQTT activo
}

// Publicar UID de tarjeta en AWS IoT Core
void PublicaTAG(String tagID) {
  if (client.connected()) {
    client.publish(PUBLISH_TOPIC, tagID.c_str());
    Serial.println("✅ Enviado a AWS IoT Core:");
    Serial.println(tagID);
  } else {
    Serial.println("❌ MQTT no conectado, mensaje no enviado.");
  }
}

#endif
