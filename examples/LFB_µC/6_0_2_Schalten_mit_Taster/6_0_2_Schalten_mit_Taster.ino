const int LED = 32;
const int S3  = 19;

#define PRESS   LOW       // Symbol für gedrückten Taster
                          // Null-Aktiv
bool oldStatus;           // alter Tasterstatus
bool ledStatus = HIGH;      
      
void setup()
{
  pinMode(S3,INPUT_PULLUP);
  pinMode(LED,OUTPUT);
  digitalWrite(LED,ledStatus); // LED aus     
}

void loop()
 {
  bool newStatus = digitalRead(S3);   //neuer Tasterstatus
 
  if ( newStatus != oldStatus)
  {
    if( newStatus == PRESS)           // Tasterflanke 1 -> 0
    {
      ledStatus = !ledStatus;         // LED-Status togglen
      digitalWrite(LED,ledStatus);
    }
    oldStatus =  newStatus;           // update oldStatus 
  }
}
