#ifndef POT_SENSOR_H
#define POT_SENSOR_H

/* ============================================================
 *  pot_sensor.h  –  Driver senzor analogic (Potentiometru 10K)
 *  Nivel ECAL (Electronic Component Abstraction Layer)
 * ============================================================ */

#include <Arduino.h>
#include "config.h"

/* ---------- Initializare ---------- */
void pot_sensor_init(void);

/* ---------- Citire valoare bruta ADC (0-1023) ---------- */
int pot_sensor_read_raw(void);

/* ---------- Saturare valoare ADC intre limite ---------- */
int pot_sensor_saturate(int raw, int min_val, int max_val);

/* ---------- Conversie liniara ADC -> temperatura (°C) ---------- */
/* Formula: V = V1 + (V2-V1)*(RAW-RAW1)/(RAW2-RAW1) */
float pot_sensor_convert(int saturated_adc);

#endif /* POT_SENSOR_H */
