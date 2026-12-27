
#include "esp32CarrierBoard.h"
#include "Arduino.h"
#include <Wire.h>

int _pins_[] = TASTERPINS;            // ESP32-Carrier-Board Tasterpins
uint64_t _OldTime_[PINANZAHL];        // PINANZAHL muss mit der Anzahl der Tasterpins
                                    // übereinstimmen (in esp32CarrierBoard.h).
bool _oldState_[PINANZAHL];

// pinToggle:  Schalten und Entprellen von Tastern
//         pin: Pinnummer des Input-Pins
//         toggleState:   Schaltzustand des Toggle-Glieds (entprellt)
//         debounceTimer: Zeit der letzten Flankenerkennung
//    Rückgabewert: Tastersignal entprellt
bool pinToggle(int pin, bool *toggleState)
{
  int i;
  bool pinState=RELEASE;

  for (i=0; i<PINANZAHL; i++)
  { if(_pins_[i]== pin) break;}
    
  uint64_t newTime = millis();
  bool newState = digitalRead(pin);
	
  if ((newState == PRESS) && (newState != _oldState_[i]))
  {
    if(newTime - _OldTime_[i] > DEBOUNCETIME)
    {
      *toggleState = !*toggleState;
	  pinState = PRESS;
    }
	_OldTime_[i]  = newTime;
  }
  _oldState_[i] = newState;
  return pinState;
}


void lm75_init(byte _i2_adress_)
{
  Wire.beginTransmission(_i2_adress_);  
  Wire.write(0);       
  Wire.endTransmission();  
}

// lm75_read:  Liest den Temperaturwert vom LM75 auf dem Carrier_Board
//      Rückgabewert: Temperaturwert als float -55.0 ... +125.0 (°C)
//      Die Auflösung beträgt 0,5°C
float lm75_read(uint8_t _i2_adress_) 
{
  if (Wire.requestFrom(_i2_adress_, 2) != 2)
    return NAN;                            // unvollständige Antwort

  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();

  // 9-Bit-Zweierkomplement, linksbündig in 16 Bit
  int16_t raw = (int16_t)(((uint16_t)msb << 8) | lsb);
  return (raw >> 7) * 0.5f;                // 1 LSB = 0,5 °C
}

// fMap: Zur Bereichsanpassung von float-Werten.
// Bsp.: Mappen der Analog-Spannung vom Carrier-Board (5V) zum
//       3,3V-ADC-Eingang des ESP32
//       const float Ulsb = 3.3/pow(2,12); 
//       float spannung = fMap(Ulsb * analogRead(A3), 0.0, 3.3, 0.0, 5.0);
float fMap(float x, float x_min, float x_max, float y_min, float y_max)
{
  float y;
  y = (y_max-y_min)/(x_max-x_min);
  y = y *(x-x_min) + y_min;  

  return y;
}

// CO2-Sensor EEE895
//uint8_t i2cResponse[8];
void eee895_init(void)
{
  Wire.begin();
}

uint16_t eee895_readCO2()
{
  uint8_t i2cResponse[8];
  eee895_read(i2cResponse);
  return (uint16_t)(i2cResponse[0] * 256 + i2cResponse[1]);
}

uint16_t eee895_readPressure()
{
  uint8_t i2cResponse[8];
  eee895_read(i2cResponse);
  return (float)(i2cResponse[6] * 256 + i2cResponse[7])/ 10;
}

float eee895_readTemp()
{
  uint8_t i2cResponse[8];
  eee895_read(i2cResponse);
  return (float)(i2cResponse[2] * 256 + i2cResponse[3])/100;
}

void eee895_read(uint8_t * i2cResponse)
{
  Wire.beginTransmission(eee895Adresse);
  Wire.write(0);                          // Register 0: CO2 high byte
  Wire.endTransmission(true);             // Stop-Bedingung

  Wire.requestFrom(eee895Adresse,8,true);
  uint8_t i=0;
  
  while (Wire.available())
  {
    i2cResponse[i++] = Wire.read();
  }
}
