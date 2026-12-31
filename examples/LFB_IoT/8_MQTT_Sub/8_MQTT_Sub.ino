#include <esp32CarrierBoard.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Portable-IoT";
const char* password = "wifi4IoT#";
const char* mqtt_client = "lgkugkgmnbjhkvhgjdf";      // hier eindeutigen Namen vergeben!!
const char* broker = "10.83.20.1";                    // Adresse des MQTT-Brokers im IoT-Netz

#define LEDpin  32

WiFiClient espClient;                                   // WiFi-Client Objekt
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
    {
      Serial.println(mqtt_client);
      client.subscribe("fes/r139/taster/+"); // Wildcard für Taster-Nr.
    }
    else delay(2000);
  }
}


void callback(char topic[], byte payload[], unsigned int length) 
{
  String t = topic;

  char buf[length + 1];
  memcpy(buf, payload, length);   // byte-array in char-array kopieren
  buf[length] = '\0';             // 0 anhängen

  if      (t == "fes/r139/taster/1") 
  {
    if (String(buf) == "ON")    digitalWrite(LEDpin,ON);  
    else                        digitalWrite(LEDpin,OFF);
  }
}

void setup() 
{
  pinMode(LEDpin,OUTPUT);
  Serial.begin(9600);
  wifiConnect();
  client.setCallback(callback);       // callback-Methode für eingehende MQTT-Nachrichten
}

uint32_t oldTime = 0;

void loop()
{
  if (!client.connected())  mqttConnect();
  client.loop();
 
  if (millis() - oldTime >= 500)
  {
    //hier Sensorwerte publizieren
    oldTime = millis();
  }
}