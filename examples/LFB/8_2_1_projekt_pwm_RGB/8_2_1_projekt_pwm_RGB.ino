#include <esp32CarrierBoard.h>
//#define SERIAL_BLUETOOTH 
#ifdef SERIAL_BLUETOOTH
 #include "BluetoothSerial.h"
 BluetoothSerial SerialBT;
#endif

// Pins für die LEDs:
const int redPin = 32;
const int greenPin = 13;
const int bluePin = 15;

void setup() 
{
  #ifdef SERIAL_BLUETOOTH
   SerialBT.begin("MeinESP#01");
   SerialBT.setTimeout(100);
  #else
   Serial.begin(9600);
  #endif

  // PWM-Initialisieren für RGB-LED
  ledcAttach(redPin, 1000, 8);          // Pin mit Kanal verbinden
  ledcAttach(greenPin, 1000, 8);
  ledcAttach(bluePin, 1000, 8);
}

int red, green, blue;

void loop()
{
  #ifdef SERIAL_BLUETOOTH
   while (SerialBT.available() > 0)     //Für BT-Steuerung im folgenden "Serial" durch "SerialBT" ersetzen.
  #else
   while (Serial.available() > 0)
  #endif
  {
    #ifdef SERIAL_BLUETOOTH
     int c = SerialBT.read();
    #else
     int c = Serial.read();
    #endif

    switch (c)
    {
      case 'r':
      case 'R':
          #ifdef SERIAL_BLUETOOTH
           red = SerialBT.parseInt(); 
          #else
           red = Serial.parseInt(); 
          #endif
          red = constrain(red, 0, 255);     // Begrenzung
          ledcWrite(redPin, red);
          break;
          
      case 'g':
      case 'G':
          #ifdef SERIAL_BLUETOOTH
           green = SerialBT.parseInt();
          #else
           green = Serial.parseInt();
          #endif
          green = constrain(green, 0, 255);
          ledcWrite(greenPin, green);
          break; 

      case 'b':
      case 'B':
          #ifdef SERIAL_BLUETOOTH
           blue = SerialBT.parseInt();
          #else
           blue = Serial.parseInt();
          #endif
          blue = constrain(blue, 0, 255);
          ledcWrite(bluePin, blue);   
          break;

      case 'e':
      case 'E':
          ledcWrite(redPin, red);              // RGB einschalten
          ledcWrite(greenPin, green);
          ledcWrite(bluePin, blue);
          break;
          
      case 'a':
      case 'A':
          ledcWrite(redPin, 0);              // RGB ausschalten
          ledcWrite(greenPin, 0);
          ledcWrite(bluePin, 0);
          break;
          
      default: break;
    }
  }
}
