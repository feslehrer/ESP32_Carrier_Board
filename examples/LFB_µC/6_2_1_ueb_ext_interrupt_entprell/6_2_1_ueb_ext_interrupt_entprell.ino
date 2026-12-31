/* 
Schalten mit Interrupt 
Entprellung beim Drücken des Tasters.
Interrupt triggered auf fallende Flanke (0-aktiv).
*/
#include <esp32CarrierBoard.h>

const int LED = D7;                 // GPIO 32
const uint32_t ENTPRELLZEIT = 30;   // ms

volatile uint32_t oldTime = 0;
volatile bool ledStatus = true;

void IRAM_ATTR toggleLED(void)
{
  uint32_t newTime = millis();
  if(newTime - oldTime >= ENTPRELLZEIT)
  {
    ledStatus = !ledStatus;
    digitalWrite(LED,ledStatus);
  }
  oldTime = newTime;
}

void setup()
{
  pinMode(LED,OUTPUT);
  digitalWrite(LED,HIGH);
  ledStatus = true;
  attachInterrupt(S3,toggleLED,FALLING);
}

void loop() {}
