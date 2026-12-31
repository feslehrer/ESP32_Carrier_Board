#include <esp32CarrierBoard.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Portable-IoT";
const char* password = "wifi4IoT#";
const char* mqtt_client = "lgkugkgmnbjhkvhgjdf";      // hier eindeutigen Namen vergeben!!
const char* broker = "10.83.20.1";                    // Adresse des MQTT-Brokers im IoT-Netz

WiFiClient espClient;                                 // WiFi-Client Objekt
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
  pinMode(S1,INPUT_PULLUP);
  Serial.begin(9600);
  wifiConnect();
}

bool toggleState;

void loop()
{
  if (!client.connected())  mqttConnect();
  
  if (pinToggle(S1,&toggleState)==PRESS)
  {
    if (toggleState == 1)  client.publish("fes/r139/taster/1", "ON");
    else                   client.publish("fes/r139/taster/1", "OFF");
  }  
  delay(20);
}


