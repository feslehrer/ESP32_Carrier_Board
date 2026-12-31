#include <esp32CarrierBoard.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#include "driver/pulse_cnt.h"

const int B1_A  = D2; //GPIO 14
const int B1_B  = D3; //GPIO 4
const int RESET_PIN = S4;

const float STEPS_PER_MM = 8.0;          // 2 Impulse x 4 Flanken

pcnt_unit_handle_t unit;
pcnt_channel_handle_t chanA, chanB;     

void setup()
{
  pinMode(RESET_PIN, INPUT_PULLUP);
  Wire.begin(21,22);
  lcd.init();
  lcd.clear();

  pcnt_unit_config_t unitConfig = {};
  unitConfig.low_limit  = -32768;
  unitConfig.high_limit = 32767;
  pcnt_new_unit(&unitConfig, &unit);          // Legt das neue pCNT-Handle an

  // Kanal 1: zählt Flanken von B1_B, B1_A gibt die Richtung vor
  pcnt_chan_config_t configA = {};
  configA.edge_gpio_num  = B1_B;
  configA.level_gpio_num = B1_A;
  pcnt_new_channel(unit, &configA, &chanA);
  pcnt_channel_set_edge_action(chanA,PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE);
  pcnt_channel_set_level_action(chanA,PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

  // Kanal 2: zählt Flanken von B1_A, B1_B gibt die Richtung vor
  pcnt_chan_config_t configB = {};
  configB.edge_gpio_num  = B1_A;
  configB.level_gpio_num = B1_B;
  pcnt_new_channel(unit, &configB, &chanB);
  pcnt_channel_set_edge_action(chanB,PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE);
  pcnt_channel_set_level_action(chanB,PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

  // Hardware Glitch-Filterung aktiviert
  pcnt_glitch_filter_config_t filterConfig = {};
  filterConfig.max_glitch_ns = 1000;
  pcnt_unit_set_glitch_filter(unit, &filterConfig);

  pcnt_unit_enable(unit);
  pcnt_unit_start(unit);
}

void loop()
{
  int counts;

  if (digitalRead(RESET_PIN) == LOW)
  {
    pcnt_unit_clear_count(unit);
  }
  pcnt_unit_get_count(unit, &counts);   // counts von PCNT lesen
  
  lcd.setCursor(0,0);
  lcd.printf("Cts.: %5d",counts);
  float pos = counts/STEPS_PER_MM;      //8 Impulse pro Umdrehung = 1mm
  lcd.setCursor(0,1);
  lcd.printf("Pos.: %7.3fmm",pos);
  delay(50);
}