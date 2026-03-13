#ifndef CONFIG_H
#define CONFIG_H

/* ============================================================
 *  config.h  -  Configuratie globala Lab 4 Varianta C
 *  Senzori: DHT11 (digital) + Potentiometru 10K (analogic)
 *  LCD: I2C 16x2 (SDA=Pin20, SCL=Pin21)
 * ============================================================ */

/* ---------- Pini hardware ---------- */
#define PIN_DHT11          8
#define PIN_POT            A0
#define PIN_LED_RED        13
#define PIN_LED_GREEN      7

/* ---------- LCD I2C ---------- */
#define LCD_I2C_ADDR       0x27   /* Schimba in 0x3F daca nu merge */
#define LCD_COLS           16
#define LCD_ROWS           2

/* ---------- Recurente taskuri (ms) ---------- */
#define TASK_ACQUIRE_MS    50
#define TASK_CONDITION_MS  50
#define TASK_DISPLAY_MS    500

/* ---------- Praguri DHT11 ---------- */
#define DHT_THRESHOLD_HIGH  26.0f
#define DHT_THRESHOLD_LOW   24.0f
#define DHT_DEBOUNCE_COUNT  3

/* ---------- Praguri Potentiometru ---------- */
#define POT_TEMP_MIN        0.0f
#define POT_TEMP_MAX        50.0f
#define POT_THRESHOLD_HIGH  35.0f
#define POT_THRESHOLD_LOW   33.0f
#define POT_DEBOUNCE_COUNT  3

/* ---------- Saturare ADC ---------- */
#define POT_RAW_MIN         10
#define POT_RAW_MAX         1013

#endif /* CONFIG_H */
