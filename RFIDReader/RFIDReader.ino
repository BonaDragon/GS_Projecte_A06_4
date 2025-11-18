#include <SPI.h>            // Biblioteca para comunicación SPI
#include <MFRC522.h>        // Biblioteca para lector RFID
#include "AWS-IoT.h"        // Funciones de conexión y publicación en AWS IoT

#define SS_PIN 5            // Pin de selección de esclavo del lector RFID
#define RST_PIN 22          // Pin de reset del lector RFID

MFRC522 rfid(SS_PIN, RST_PIN); // Objeto RFID

void setup() {
  Serial.begin(9600);     // Inicia comunicación serie
  SPI.begin();            // Inicia bus SPI
  rfid.PCD_Init();        // Inicializa lector RFID

  // Mensaje de bienvenida
  Serial.println(F("\n==================================="));
  Serial.println(F("   ¡Bienvenido! Sistema RFID listo"));
  Serial.println(F("   Acerque una tarjeta para leer"));
  Serial.println(F("===================================\n"));

  // Conexión WiFi + AWS IoT
  Serial.println(">>> Ejecutando SetupAWS()...");
  SetupAWS();             
  Serial.println(">>> SetupAWS() terminado");
}

void loop() {
  // Mantener conexión WiFi y MQTT
  CheckAWS();            

  // Detecta nueva tarjeta
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  Serial.println(">>> Nueva tarjeta detectada, leyendo UID...");

  // Convierte UID de tarjeta a cadena legible
  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uidStr += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uidStr += ":";
  }

  // Mostrar UID en monitor serie
  Serial.println(F("----------- Tarjeta detectada -----------"));
  Serial.print(F("UID: "));
  Serial.println(uidStr);
  Serial.println(F("---------------------------------------"));

  // Crear JSON para enviar a AWS IoT
  String payload = "{";
  payload += "\"thing\":\"ESP32_RFID\",";
  payload += "\"UID\":\"" + uidStr + "\",";
  payload += "\"timestamp\":" + String(millis());
  payload += "}";

  // Publicar UID en AWS IoT
  Serial.println(">>> Publicando TAG en AWS IoT...");
  PublicaTAG(payload);    
  Serial.println(">>> PublicaTAG() terminado");

  // Finaliza comunicación con tarjeta
  rfid.PICC_HaltA();

  delay(100); // Pequeña pausa
}
