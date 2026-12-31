#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SensorAdresse 0x48  // I2C-Adresse fuer LM75

void setup() 
{
  lcd.init();  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temperatur:");    
}

void loop() 
{
  float temp = lm75_read(SensorAdresse);
  lcd.setCursor(0,1);
  lcd.printf("%5.1f\337C",temp);  
  delay(500);
}

float lm75_read(int i2c_address) 
{
  Wire.beginTransmission(i2c_address);  
  Wire.write(0);       
  Wire.endTransmission();

  Wire.requestFrom(i2c_address, 2);
  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();

  // 9-Bit-Zweierkomplement, linksbündig in 16 Bit
  int16_t raw = ((uint16_t)msb << 8) | lsb;
  return (raw >> 7) * 0.5f;                // 1 LSB = 0,5 °C
}
