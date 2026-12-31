#include <WiFi.h>

const char* ssid = "Portable-IoT";
const char* password = "wifi4IoT#";

WiFiClient espClient;           // WiFi-Client Objekt

void wifiConnect() 
{
  WiFi.begin(ssid, password);
  
  Serial.println("\r\nWait for connection");
  while( WiFi.status() != WL_CONNECTED )
  {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\r\nConnected to %s",ssid);
  Serial.printf("\r\nIP address: %s", WiFi.localIP().toString().c_str());
}

void setup()
{
  Serial.begin(9600);
  wifiConnect();
}

void loop() 
{
  if ( WiFi.status() != WL_CONNECTED )  wifiConnect();
  
  delay(2000);
}