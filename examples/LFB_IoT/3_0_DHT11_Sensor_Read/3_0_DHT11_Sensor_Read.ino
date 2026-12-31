#include "DHT.h"

#define DHTPIN 5
#define DHTTYPE DHT11

DHT dht(DHTPIN,DHTTYPE);

void setup()
{
  Serial.begin(9600);
  dht.begin();
}

void loop() 
{
  float hum   = dht.readHumidity();
  float cTemp = dht.readTemperature();
  
  Serial.println("");
  Serial.print("Temperatur:  ");
  Serial.print(cTemp,1);
  Serial.println("°C");

  Serial.print("Temperatur:  ");
  Serial.print(cTemp * 1.8 + 32,1);
  Serial.println("°F");

  
  Serial.print("Luftfeuchte: ");
  Serial.print(hum,1);
  Serial.println("%");

  delay(2000);
}
