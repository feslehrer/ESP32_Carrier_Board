const int LED = 32;
const int S3  = 19;

bool ledStatus = false;

void IRAM_ATTR toggleLED(void)
{
  ledStatus = !ledStatus;
  digitalWrite(LED,ledStatus);
}

void setup() 
{
  pinMode(LED,OUTPUT);
  pinMode(S3,INPUT_PULLUP);
  attachInterrupt(S3,toggleLED,FALLING);
}

void loop() {}
