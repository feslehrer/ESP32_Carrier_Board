#include <Wire.h>
#include <esp32CarrierBoard.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int Input1 = 14;  // L298-Motortreiber: Input1
const int Input2 = 5;   //                    Input2
const int EnablePin = 23; //                  EnableA  (pwm-Pin)

const int Start = S3;
const int Dir = S4;

#define SPEED_OFFSET 2048     // Wegen Losbrechmoment (speedi = SPEED_OFFSET ... 4095)

void setup()
{
  Wire.begin(21,22);
  lcd.init();
  lcd.clear();

  // Motorsignale
  pinMode(Input1, OUTPUT);            // L298-Pins initialisieren
  pinMode(Input2, OUTPUT);

  pinMode(Start, INPUT_PULLUP);
  pinMode(Dir, INPUT_PULLUP);

  digitalWrite(Input1, 0); // Motor aus
  digitalWrite(Input2, 0); // Motor aus

  // PWM-Initialisieren für Motor Links
  ledcAttach(EnablePin, 500, 12);     // PWM initialisieren: Kanal 0, 500Hz, 12 Bit
  ledcWrite(EnablePin, 0);                // PWM-Tastgrad: Kanal 0, g = 0

  lcd.setCursor(0,1);
  lcd.print("S3:Start  S4:Dir");
}

int speedi;
bool status_start = !PRESS;
bool status_dir = !PRESS;

void loop()
{
    pinToggle(Start,&status_start);
    pinToggle(Dir,&status_dir);

    speedi = analogRead(34)&0xffc;   // Poti 12-Bit-Auflösung (Bit0 und Bit1 = 0)
    speedi = map(speedi,0,4095,SPEED_OFFSET,4095);

    lcd.setCursor(0,0);
    lcd.printf("Speed: %4u    ",speedi);

    if (status_start == PRESS)
    {
      if (status_dir == PRESS)
      {
        digitalWrite(Input1, LOW);
        digitalWrite(Input2, HIGH);
      }
      else
      {
        digitalWrite(Input1, HIGH);
        digitalWrite(Input2, LOW);
      }
      ledcWrite(EnablePin, speedi);
    }
    else
    {
      digitalWrite(Input1, LOW);
      digitalWrite(Input2, LOW);
          
      ledcWrite(EnablePin, 0);
    }
}

