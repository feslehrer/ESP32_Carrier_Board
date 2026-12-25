/* 
Schalten mit Interrupt 
Entprellung beim Drücken und Loslassen des Tasters.
Interrupt triggered auf steigende und fallende Flanke.
*/

#include <esp32CarrierBoard.h>

const int LED = D7;                 // GPIO 32
const uint32_t ENTPRELLZEIT = 30;   // ms

volatile uint32_t oldTime = 0;
volatile bool oldStatus = HIGH;
volatile bool ledStatus = true;

void IRAM_ATTR toggleLED(void)
{
  uint32_t newTime = millis();

  // vorher lange genug ruhig UND losgelassen?
  if (newTime - oldTime >= ENTPRELLZEIT && oldStatus == HIGH)
  {
    ledStatus = !ledStatus;
    digitalWrite(LED, ledStatus);
  }

  oldTime = newTime;
  oldStatus = digitalRead(S3);
}

void setup()
{
  pinMode(LED, OUTPUT);
  digitalWrite(LED, ledStatus);
  pinMode(S3, INPUT_PULLUP);               // wegen zurücklesen des Pins in der ISR
  attachInterrupt(S3, toggleLED, CHANGE);
}

void loop() {}