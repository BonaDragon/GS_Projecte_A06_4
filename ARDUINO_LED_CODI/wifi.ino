#include <WiFi.h>
const char *ssid = "Galaxy S20 FE 5G9E41";
const char *password = "sdsr2027";

void SetupWifi(){

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

}


