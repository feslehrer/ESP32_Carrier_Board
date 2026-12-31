const int LED = 32;
const int S3  = 19;

bool ledStatus = HIGH;        //LED Statusvariable

void setup() 
{
  pinMode(LED,OUTPUT);
  pinMode(S3,INPUT_PULLUP);
}

void loop()
{
  ledStatus = digitalRead(S3);
  digitalWrite(LED,ledStatus);
}
