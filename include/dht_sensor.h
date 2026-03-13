#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

/* ============================================================
 *  dht_sensor.h  –  Driver senzor digital DHT11
 *  Nivel ECAL (Electronic Component Abstraction Layer)
 * ============================================================ */

#include <Arduino.h>
#include "config.h"

/* ---------- Initializare ---------- */
void dht_sensor_init(void);

/* ---------- Citire date brute (raw) ---------- */
/* Returneaza true daca citirea e valida */
bool dht_sensor_read(float *out_temp, float *out_humid);

#endif /* DHT_SENSOR_H */
