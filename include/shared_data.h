#ifndef SHARED_DATA_H
#define SHARED_DATA_H

/* ============================================================
 *  shared_data.h  -  Structuri date partajate intre taskuri
 * ============================================================ */

#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include "config.h"

typedef struct {
    float temp_raw;
    float humid_raw;
    bool  valid;
    uint8_t debounce;
    bool  alert;
} DhtData_t;

typedef struct {
    int   raw;
    int   saturated;
    float temp_conv;
    uint8_t debounce;
    bool  alert;
} PotData_t;

extern DhtData_t  g_dht_data;
extern PotData_t  g_pot_data;
extern SemaphoreHandle_t g_mutex_dht;
extern SemaphoreHandle_t g_mutex_pot;

void shared_data_init(void);

#endif /* SHARED_DATA_H */
