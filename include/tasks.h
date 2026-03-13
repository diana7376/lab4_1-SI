#ifndef TASKS_H
#define TASKS_H

/* ============================================================
 *  tasks.h  –  Declaratii taskuri FreeRTOS
 *
 *  Task 1 – vTaskAcquire   : citire raw data de la ambii senzori
 *  Task 2 – vTaskCondition : conditionare semnal + histereza + debounce
 *  Task 3 – vTaskAlert     : control LED-uri alerta
 *  Task 4 – vTaskDisplay   : afisare LCD + raport Serial
 * ============================================================ */

#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <task.h>

/* ---------- Prototipuri taskuri ---------- */
void vTaskAcquire   (void *pvParameters);
void vTaskCondition (void *pvParameters);
void vTaskAlert     (void *pvParameters);
void vTaskDisplay   (void *pvParameters);

/* ---------- Creare si pornire toate taskurile ---------- */
void tasks_create_all(void);

#endif /* TASKS_H */
