#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#include <DHT.h>                // Temperatur/Luftfeuchte-Sensor
#define DHTPIN 5
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Taupunkt in °C nach der Magnus-Formel
float taupunkt(float temp, float feuchte)
{
  const float a = 17.62;
  const float b = 243.12;   // in °C

  float gamma = log(feuchte / 100.0) + (a * temp) / (b + temp);
  return (b * gamma) / (a - gamma);
}

void setup() 
{
  lcd.init();
  lcd.clear();
  dht.begin();
  Serial.begin(9600);
}

void loop()
{
  float hum   = dht.readHumidity();
  float cTemp = dht.readTemperature();
  float tauPt = taupunkt(cTemp, hum);

  lcd.setCursor(0,0);
  lcd.printf("T:%5.1f\337C F:%3.0f%%",cTemp,hum);
  lcd.setCursor(0,1);
  lcd.printf("TauP: %5.1f%%",tauPt);

  Serial.printf("T:%5.1f\337C F:%3.0f%%",cTemp,hum);
  Serial.printf("TauP: %5.1f%%",tauPt);
  delay(500);
}
