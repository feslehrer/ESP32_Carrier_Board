/* 
Schalten mit Interrupt 
Entprellung beim Drücken und Loslassen des Tasters.
Achtung: Interrupt triggered auf steigende und fallende Flanke.
*/

#include <esp32CarrierBoard.h>

const int LED = D7;                 // GPIO 32
const uint32_t ENTPRELLZEIT = 30;   // ms

volatile uint32_t oldTime = 0;
volatile bool oldStatus = RELEASE;
volatile bool ledStatus = OFF;

void IRAM_ATTR toggleLED(void)
{
  // vorher lange genug ruhig UND losgelassen?
  if (millis() - oldTime >= ENTPRELLZEIT && oldStatus == RELEASE)
  {
    ledStatus = ! ledStatus;
    digitalWrite(LED, ledStatus);
  }

  oldTime = millis();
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