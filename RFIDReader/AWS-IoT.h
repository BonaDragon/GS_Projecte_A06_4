#ifndef AWSIOT_H
#define AWSIOT_H

#include <WiFi.h>               
#include <WiFiClientSecure.h>   
#include <MQTTClient.h>         
#include "secrets.h"            

WiFiClientSecure net;           
MQTTClient client(256);         

bool wifiConnected = false;
bool mqttConnected = false;

// ---------- Conectar a AWS IoT Core ----------
void connectAWS() {
  Serial.println(">>> Conectando a AWS IoT...");

  net.setCACert(root_ca);       
  net.setCertificate(client_cert); 
  net.setPrivateKey(private_key);  

  client.begin(AWS_IOT_ENDPOINT, 8883, net);

  int mqttRetries = 0;
  while (!client.connect("ESP32_RFID")) {
    mqttRetries++;
    delay(1000);
    if (mqttRetries > 20) { 
      Serial.println("❌ No se pudo conectar a MQTT después de 20 intentos");
      mqttConnected = false;
      return;
    }
  }

  Serial.println("✅ Conectado a AWS IoT Core!");
  mqttConnected = true;
  client.subscribe(PUBLISH_TOPIC); 

// ---------- Setup inicial ---------- OOOOO
void SetupAWS() {
  Serial.println(">>> Conectando a WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int wifiRetries = 0;
  while (WiFi.status() != WL_CONNECTED) { 
    wifiRetries++;
    delay(500);
    if (wifiRetries > 60) { 
      Serial.println("❌ No se pudo conectar a WiFi en 30 segundos");
      wifiConnected = false;
      return;
    }
  }

  Serial.println("✅ WiFi conectada!");
  wifiConnected = true;
  connectAWS();                
  Serial.println(">>> SetupAWS() completado");
}

// ---------- Mantener conexión ----------
void CheckAWS() {
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiConnected) { 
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

  client.loop(); 
}

// ---------- Publicar UID ----------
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
