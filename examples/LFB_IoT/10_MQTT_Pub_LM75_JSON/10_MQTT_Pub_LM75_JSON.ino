#include <esp32CarrierBoard.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>        // Zum senden von JSON-Containern

const char* ssid = "Portable-IoT";
const char* password = "wifi4IoT#";
const char* mqtt_client = "htrhce0rewr983r7";    // hier eindeutigen Namen vergeben!!
const char* broker = "10.83.20.1";               // Adresse des MQTT-Brokers im IoT-Übungs-Netz

WiFiClient espClient;           // WiFi-Client Objekt
PubSubClient client(broker, 1883, espClient);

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

void mqttConnect()
{
  while (!client.connected()) 
  {
    Serial.print("Connect to Broker..\r\n");
    if (client.connect(mqtt_client))        //Starte MQTT-Verbindung...
      Serial.println(mqtt_client);
    else delay(2000);
  }
}

void setup() 
{
  Serial.begin(9600);
  lm75_init(lm75Adresse);
  wifiConnect();
}

uint32_t oldTime = 0;

void loop() 
{
  if (!client.connected())  mqttConnect();
  client.loop();

  if (millis() - oldTime >= 10000 )               // Alle 10s senden
  {
    JsonDocument jsonDoc;                         // Neues statisches JSON-Document anlegen
    jsonDoc["cTemp"] = lm75_read(lm75Adresse);    // Sensorwerte in das JSON-Document eintragen
    jsonDoc["lum"]   = analogRead(34) * 100.0/4095;

    String serialized = "";
    serializeJson(jsonDoc,serialized);             // Serialisieren des JSON-Documents
    client.publish("fes/r139/sensor/1", serialized.c_str());      // Publizieren
    
    oldTime = millis();
  }
}
