#ifndef SIGNAL_CONDITIONING_H
#define SIGNAL_CONDITIONING_H

#include <Arduino.h>
#include "config.h"

int   signal_saturate(int raw, int min_val, int max_val);
float signal_convert_pot(int saturated);
bool  signal_hysteresis(bool current_state, float value,
                         float thresh_high, float thresh_low);

#endif
