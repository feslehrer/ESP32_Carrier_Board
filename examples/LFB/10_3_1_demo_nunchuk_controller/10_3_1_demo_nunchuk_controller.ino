#include <esp32CarrierBoard.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

static const uint8_t NUNCHUK_ADDR = 0x52;   // 7-Bit-Adresse

void setup()
{
  Serial.begin(115200);
  lcd.init();  lcd.clear();

  // Initialisierung Nunchuk
  Wire.begin();
  delay(100);
  Wire.beginTransmission(NUNCHUK_ADDR);
  Wire.write(0xF0);
  Wire.write(0x55);
  Wire.endTransmission();
  delay(1);
  Wire.write(0xFB);
  Wire.write(0x00);
  Wire.endTransmission();
  delay(1);
}

void loop() 
{
  // Puffer
  uint8_t raw[6];
  // Initialisierung RAM-Pointer 0x00
  Wire.beginTransmission(NUNCHUK_ADDR);
  Wire.write(0x00);
  Wire.endTransmission();
  delay(1);

  //Nunchuk-Daten lesen
  Wire.requestFrom(NUNCHUK_ADDR, 6);
  for (uint8_t i = 0; i < 6; i++)
        raw[i] = Wire.read();
  
  // Berechnen
  // Joystick: 8 Bit
  uint8_t X_joy = raw[0];
  uint8_t Y_joy = raw[1];

  // Beschleunigung: 10 Bit, die unteren 2 Bit stecken in raw[5]
  uint16_t X_accel = ((uint16_t)raw[2] << 2) | ((raw[5] >> 2) & 0x03);
  uint16_t Y_accel = ((uint16_t)raw[3] << 2) | ((raw[5] >> 4) & 0x03);
  uint16_t Z_accel = ((uint16_t)raw[4] << 2) | ((raw[5] >> 6) & 0x03);

  // Tasten sind low-aktiv, daher invertieren
  uint8_t C_button = ~(raw[5]>>1) & 0x01;
  uint8_t Z_button =  ~raw[5]     & 0x01;

  lcd.setCursor(0,0);
  lcd.printf("%4u %4u %4u",X_accel,Y_accel,Z_accel);    
  lcd.setCursor(0,1);
  lcd.printf("X:%3u Y:%3u C%1uZ%1u", X_joy, Y_joy, C_button, Z_button);
  delay(100);
}

