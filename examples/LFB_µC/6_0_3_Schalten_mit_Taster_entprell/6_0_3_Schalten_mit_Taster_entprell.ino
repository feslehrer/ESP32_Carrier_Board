const int LED = 32;
const int S3  = 19;

#define PRESS   LOW        // NULL-Aktiver Taster
#define RELEASE HIGH

uint32_t oldTime = 0;      // Zeitmerker
bool ledStatus = HIGH;     // LED aus (Null-Aktiv)
bool oldStatus = RELEASE;

void setup()
{
  pinMode(S3,INPUT_PULLUP);
  pinMode(LED,OUTPUT);
  digitalWrite(LED,ledStatus);         // LED aus
}

void loop()
{
  bool newStatus = digitalRead(S3);

  if (newStatus != oldStatus)          // jede Flanke beachten
  {
    if (newStatus == PRESS && millis() - oldTime >= 50)
    {
      ledStatus = ! ledStatus;         // nur beim Drücken umschalten
      digitalWrite(LED,ledStatus);
    }
    oldTime = millis();                // auch beim Loslassen merken
    oldStatus = newStatus;
  }
}
