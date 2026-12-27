#ifndef _ENCODER.H_
#define _ENCODER.H_
#include <esp32CarrierBoard.h>

//#include <esp32CarrierBoard.h>

const int B1_A = 14;
const int B1_B = 4;

const uint8_t m = 8;            // 8 Impulse (counts) pro mm
volatile int16_t encoder_counts = 0;

//Funktionsprototypen
void channelA_isr(void);
void channelB_isr(void);
void encoder_init(void);

//------------------------------
void encoder_init(void)
{
  pinMode(B1_A,INPUT_PULLUP);
  pinMode(B1_B,INPUT_PULLUP);
  attachInterrupt(B1_A,channelA_isr,CHANGE);  // 4-Quadranten Encoder
  attachInterrupt(B1_B,channelB_isr,CHANGE);  
}

void IRAM_ATTR channelA_isr(void)
{
  if (digitalRead(B1_A) == LOW)
  {  // Interrupt bei fallender Flanke an A
    if (digitalRead(B1_B) == HIGH)
      encoder_counts--;
    else  
      encoder_counts++;
  }
  else
  {  //Interrupt bei steigender Flanke an A
    if (digitalRead(B1_B) == LOW)
      encoder_counts--;
    else  
      encoder_counts++;
  }
}

void IRAM_ATTR channelB_isr(void)
{
  if (digitalRead(B1_B) == LOW)
  { // Interrupt bei fallender Flanke an B
    if (digitalRead(B1_A) == LOW)
      encoder_counts--;
    else
      encoder_counts++;
  }
  else   
  {  //Interrupt bei steigender Flanke an B
    if (digitalRead(B1_A) == HIGH)
      encoder_counts--;
    else
      encoder_counts++;
  }
}

#endif