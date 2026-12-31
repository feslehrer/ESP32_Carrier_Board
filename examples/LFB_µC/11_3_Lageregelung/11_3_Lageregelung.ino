#include <esp32CarrierBoard.h>
#include <LiquidCrystal_I2C.h>
#include <encoder.h>
#include <motor.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define KP 400.0
#define LINKS  0
#define RECHTS 1

const int RESET_PIN = S1;
const int DIR_PIN = S3;
const int REF_PIN = S4;

float Regler( float w, float x, float kp);

void setup()
{
  Wire.begin(21,22);
  Serial.begin(9600);

  lcd.init();
  lcd.clear();
  lcd.print("Ist: ");
  lcd.setCursor(0,1);
  lcd.print("Soll:");

  pinMode(RESET_PIN,INPUT_PULLUP);
  pinMode(REF_PIN,INPUT_PULLUP);
  pinMode(DIR_PIN,OUTPUT);

  motor_init();
  encoder_init();
}

void loop() 
{
  float soll, ist, yr;

  soll = analogRead(POTI) & 0x0ff0;     // 12-Bit: 0...4096, POTI = GPIO 34
                                        // 3*LSB ausmaskiert (wegen Jitter)
  soll = soll * 120.0 / 4095.0;         // xmax = 120mm
  //Runden auf Vielfache von 0,125mm = 4Q-Encoderauflösung
  int ftemp = soll / 0.125;
  soll = 0.125 * ftemp;

  ist = (float) encoder_counts;
  ist = ist / m;                        //m: counts pro mm

  if (digitalRead(RESET_PIN) == LOW)
  { Serial.println("Reset");
    encoder_counts = 0; ist = 0.0;
  }

  if(digitalRead(REF_PIN) == LOW)
  { digitalWrite(DIR_PIN,LINKS);
    ledcWrite(PWM_PIN,MAX_DUTY_CYCLE);   // Full Speed Links
  }
  else
  { yr = Regler(soll,ist,KP);
    setMotor(yr);
  }
  lcd.setCursor(6,0);   
  lcd.printf("%5.3f mm  ",ist);
  lcd.setCursor(6,1);
  lcd.printf("%5.3f mm  ",soll);
}

// Die Funktion Regler berechnet die Stellgröße aus KP*(SOLL-IST).
// Gibt die Stellgröße als float zurück: 0.0 = aus, 1200.0...4095.0 = speed 
float Regler( float w, float x, float kp)
{
  float e = w-x;            // Berechnung der Regeldifferenz
  float yp = e*kp;          // Berechnung des Regelergebnis yp
  
  Serial.println(yp);       // debug-Meldung

  if (yp < 0.0)             // Richtung des Schlittens festlegen
  { digitalWrite(DIR_PIN,LINKS);
    yp = -yp;               // Betragsbildung für yp
  }
  else
    digitalWrite(DIR_PIN,RECHTS);

  // Begrenzungen
  if(yp<15.0)        return 0.0;              // Damit Schlitten stehen kann.
  else if(yp<1200.0) return 1200.0;           // Losbrechmoment überwinden!
  else if(yp>MAX_DUTY_CYCLE) return MAX_DUTY_CYCLE;  // Begrenzung  100% (= 4095)
  else               return yp;
}

