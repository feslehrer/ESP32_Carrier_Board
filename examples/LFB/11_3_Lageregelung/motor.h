#ifndef _MOTOR.H_
#define _MOTOR.H_
#include <esp32CarrierBoard.h>

const int PWM_PIN = 23;
const int PWM_FREQ = 500;
const int PWM_RESOLUTION = 12;
const int MAX_DUTY_CYCLE = (int)(pow(2, PWM_RESOLUTION) - 1);

void motor_init(void)
{
  ledcAttach(PWM_PIN, PWM_FREQ, PWM_RESOLUTION);     //GPIO 12
}

void setMotor( float speed)
{
  if ( speed == 0.0 )   ledcWrite(PWM_PIN,0);     // Schlitten steht
  else                  ledcWrite(PWM_PIN,speed); // Schlitten fährt mit speed 
}

#endif