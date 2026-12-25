#include <esp32CarrierBoard.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const unsigned long Alarm = 1'000'000;
const unsigned long frequency = 1'000'000;
volatile unsigned int sekunden = 0;
volatile unsigned int minuten = 0;

LiquidCrystal_I2C lcd(0x27,16,2);
hw_timer_t *timer1 = NULL;

const int StartButton = S1;  //5
const int ResetButton = S2;  //23

IRAM_ATTR void timer_isr(void)
{
  sekunden++;
  if(sekunden>59)
  {
    minuten++;
    sekunden = 0;
    if(minuten>59)
      minuten = 0;
  }
}

void setup()
{
  Wire.begin(21,22,100000);
  lcd.init();
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print("S1:Start S2:Clr");

  pinMode(StartButton, INPUT_PULLUP);
  pinMode(ResetButton, INPUT_PULLUP);
    
  timer1 = timerBegin(frequency);
  timerAttachInterrupt(timer1,&timer_isr);
  timerAlarm(timer1,Alarm,true,0);
}

bool startStopStatus;

void loop() 
{
  pinToggle(StartButton, &startStopStatus);
  if(startStopStatus == true)
  {
    timerStart(timer1);
    lcd.setCursor(0,1);
    lcd.print("S1:Stopp ");
  }
  else
  {
    timerStop(timer1);
    lcd.setCursor(0,1);
    lcd.print("S1:Start ");
  }
  if(digitalRead(ResetButton) == 0)  //S2 gedrückt
  { 
    minuten = 0; sekunden = 0;
    timerRestart(timer1);   // Counter = 0
  }
  
  lcd.setCursor(0,0);
  lcd.printf("%02u:%02u",minuten,sekunden);
}
