#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <Arduino.h>
#include "config.h"

void led_driver_init(void);
void led_driver_set(bool alert);

#endif
