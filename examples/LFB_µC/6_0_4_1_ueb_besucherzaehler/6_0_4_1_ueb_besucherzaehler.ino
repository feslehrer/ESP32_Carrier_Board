#include <Wire.h>                      // Wire Bibliothek für I2C-Display
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);    // I2C-Display: adresse 0x27, 2 Zeilen á 16 Zeichen

const int S4_CLEAR = 18;
const int S3_COUNT_UP = 19;
const int S2_COUNT_DOWN = 23;

#define PRESS LOW
#define RELEASE HIGH

uint32_t  oldTimeUp = 0;                 // Debounce-Zeitmerker
uint32_t  oldTimeDown = 0;               // Debounce-Zeitmerker
bool oldStatusUp = RELEASE;
bool oldStatusDown = RELEASE;

void setup()
{
  Wire.begin(21,22);                   // I2C-Bus initialisieren SDA = 21, SCL = 22
  lcd.init();                          // LDC initialisieren
  lcd.clear();                         // LCD Anzeige löschen

  lcd.setCursor(0,0);
  lcd.print("Besucherz\xe1hler");      // \0xe1 = ä im Displaycode
  lcd.setCursor(0,1);
  lcd.print("Anzahl:");
  
  pinMode(S4_CLEAR,INPUT_PULLUP);
  pinMode(S3_COUNT_UP,INPUT_PULLUP);
  pinMode(S2_COUNT_DOWN,INPUT_PULLUP);
}

uint16_t count = 0;

void loop() 
{
  lcd.setCursor(8,1);
  lcd.printf("%5u", count);
  
  bool newStatusUp = digitalRead(S3_COUNT_UP);

  if (newStatusUp != oldStatusUp)          // jede Flanke beachten
  {
    if (newStatusUp == PRESS && millis() - oldTimeUp >= 50)
    {
      count++;
    }
    oldTimeUp = millis();                // auch beim Loslassen merken
    oldStatusUp = newStatusUp;
  }

  bool newStatusDown = digitalRead(S2_COUNT_DOWN);

  if (newStatusDown != oldStatusDown)          // jede Flanke beachten
  {
    if (newStatusDown == PRESS && millis() - oldTimeDown >= 50)
    {
      if(count>0) count--;
    }
    oldTimeDown = millis();                // auch beim Loslassen merken
    oldStatusDown = newStatusDown;
  }

  if(digitalRead(S4_CLEAR) == PRESS)
    count=0;
}
