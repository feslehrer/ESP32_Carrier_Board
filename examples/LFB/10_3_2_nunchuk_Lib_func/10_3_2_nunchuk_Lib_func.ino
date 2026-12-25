#include <esp32CarrierBoard.h>
#include "nunchuk.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

uint16_t nunchuk_data[6];

void setup()
{
  nunchuk_init();
  Serial.begin(115200);
  lcd.init();  lcd.clear();
}

void loop() 
{
  nunchuk_read(nunchuk_data);
  lcd.setCursor(0,0);
  lcd.printf("%4u %4u %4u",nunchuk_data[2],nunchuk_data[3],nunchuk_data[4]);    
  lcd.setCursor(0,1);
  lcd.printf("X:%3u Y:%3u C%1uZ%1u",nunchuk_data[0],nunchuk_data[1],(nunchuk_data[5]>>1) & 0x01, nunchuk_data[5] & 0x01);
  delay(100);
}

