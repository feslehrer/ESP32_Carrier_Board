#include <esp32CarrierBoard.h>
#include <Wire.h>                      // Wire Bibliothek für I2C-Display
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);    // I2C-Display: adresse 0x27, 2 Zeilen á 16 Zeichen
                        
const int S4_CLEAR        = 18;
const int S3_COUNT_UP     = 19;
const int S2_COUNT_DOWN   = 23;
bool      toggleStateUp   = RELEASE;
bool      toggleStateDown = RELEASE;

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
  char buf[6];
  sprintf(buf, "%5u", count);                                         // Für Rechtsbündige Darstellung im Display
  lcd.setCursor(8,1);
  lcd.print(buf);

  if(pinToggle(S3_COUNT_UP, &toggleStateUp) == PRESS)
    count++;
    
  if(pinToggle(S2_COUNT_DOWN, &toggleStateDown) == PRESS)
  { 
    if(count > 0) count--;
  }
    
  if(digitalRead(S4_CLEAR) == PRESS)
    count=0;
}
