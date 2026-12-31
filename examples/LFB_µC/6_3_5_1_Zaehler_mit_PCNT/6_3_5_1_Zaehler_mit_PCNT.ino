#include <esp32CarrierBoard.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#include "driver/pulse_cnt.h"

pcnt_unit_handle_t unit;
pcnt_channel_handle_t channel;     

void setup()
{
  lcd.init();
  lcd.clear();

  pcnt_unit_config_t unitConfig = {};
  unitConfig.low_limit  = -32768;
  unitConfig.high_limit = 32767;
  pcnt_new_unit(&unitConfig, &unit);

  pcnt_chan_config_t chanConfig = {};
  chanConfig.edge_gpio_num  = 14;       // Impulseingang
  chanConfig.level_gpio_num = -1;       // nicht benutzt
  pcnt_new_channel(unit, &chanConfig, &channel);

  // bei fallender Flanke hochzählen
  pcnt_channel_set_edge_action(channel,
      PCNT_CHANNEL_EDGE_ACTION_HOLD,
      PCNT_CHANNEL_EDGE_ACTION_INCREASE);

  // GLitch-Filterung aktivieren
  pcnt_glitch_filter_config_t filterConfig = {};
  filterConfig.max_glitch_ns = 1000;
  pcnt_unit_set_glitch_filter(unit, &filterConfig);

  // Counter starten
  pcnt_unit_enable(unit);
  pcnt_unit_start(unit);
}

void loop()
{
  int counts;
  pcnt_unit_get_count(unit, &counts);

  lcd.setCursor(0,0);
  lcd.printf("Counts: %6d", counts);

  delay(100);
}