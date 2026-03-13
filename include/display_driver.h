#ifndef DISPLAY_DRIVER_H
#define DISPLAY_DRIVER_H

/* ============================================================
 *  display_driver.h  -  LCD I2C 16x2 + Serial printf
 *  LCD I2C: VCC=5V, GND, SDA=Pin20, SCL=Pin21
 * ============================================================ */

#include <Arduino.h>
#include "config.h"

void display_driver_init(void);

void display_driver_update(float dht_temp,  float dht_humid,
                            bool  dht_valid, bool  dht_alert,
                            int   pot_raw,   int   pot_sat,
                            float pot_temp,  bool  pot_alert);

#endif /* DISPLAY_DRIVER_H */
