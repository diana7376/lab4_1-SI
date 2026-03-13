/* ============================================================
 *  main.cpp  -  Lab 4 SEI  Varianta C  (fara FreeRTOS)
 *  DHT11 (Pin 8) + Potentiometru (A0)
 *  LCD I2C (SDA=Pin20, SCL=Pin21)
 *  LED rosu (Pin 13) + LED verde (Pin 7)
 * ============================================================ */

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <stdio.h>

/* ---------- Hardware ---------- */
#define PIN_DHT11       8
#define PIN_POT         A0
#define PIN_LED_RED     13
#define PIN_LED_GREEN   7

#define DHT_THRESHOLD_HIGH  26.0f
#define DHT_THRESHOLD_LOW   24.0f
#define POT_THRESHOLD_HIGH  35.0f
#define POT_THRESHOLD_LOW   33.0f

/* ---------- LCD I2C ---------- */
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(PIN_DHT11, DHT11);

/* ---------- printf -> Serial (AVR) ---------- */
static FILE uart_stdout;
static int uart_putchar(char c, FILE *stream) {
    (void)stream;
    Serial.write((uint8_t)c);
    return 0;
}

/* ---------- Stare histereza persistenta ---------- */
static bool dht_alert = false;
static bool pot_alert = false;

/* ============================================================ */
void setup()
{
    Serial.begin(115200);
    delay(2000);
    fdev_setup_stream(&uart_stdout, uart_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &uart_stdout;

    /* LCD I2C */
    Wire.begin();
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  Lab 4 - SEI   ");
    lcd.setCursor(0, 1);
    lcd.print(" Initializare...");

    /* Senzori + LED */
    dht.begin();
    delay(500);
    pinMode(PIN_LED_RED,   OUTPUT);
    pinMode(PIN_LED_GREEN, OUTPUT);
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED,   LOW);

    printf("\r\n========================================\r\n");
    printf("  Lab 4 - Senzori Achizitie Semnal\r\n");
    printf("  Varianta C: DHT11 + Potentiometru\r\n");
    printf("  Prag DHT : >%.1f C / <%.1f C\r\n",
           (double)DHT_THRESHOLD_HIGH, (double)DHT_THRESHOLD_LOW);
    printf("  Prag POT : >%.1f C / <%.1f C\r\n",
           (double)POT_THRESHOLD_HIGH, (double)POT_THRESHOLD_LOW);
    printf("========================================\r\n\r\n");
}

/* ============================================================ */
void loop()
{
    /* --- 1. Citire DHT11 --- */
    float dht_temp  = dht.readTemperature();
    float dht_humid = dht.readHumidity();
    bool  dht_valid = !isnan(dht_temp) && !isnan(dht_humid);
    if (!dht_valid) { dht_temp = 0.0f; dht_humid = 0.0f; }

    /* --- 2. Citire POT + saturare + conversie liniara --- */
    int   pot_raw  = analogRead(PIN_POT);
    int   pot_sat  = constrain(pot_raw, 10, 1013);
    float pot_temp = (50.0f - 0.0f) * ((float)(pot_sat - 10))
                                     / (float)(1013 - 10);

    /* --- 3. Histereza DHT11 --- */
    if (dht_valid) {
        if (dht_temp > DHT_THRESHOLD_HIGH) dht_alert = true;
        if (dht_temp < DHT_THRESHOLD_LOW)  dht_alert = false;
    }

    /* --- 4. Histereza POT --- */
    if (pot_temp > POT_THRESHOLD_HIGH) pot_alert = true;
    if (pot_temp < POT_THRESHOLD_LOW)  pot_alert = false;

    /* --- 5. LED alerta --- */
    bool any_alert = dht_alert || pot_alert;
    digitalWrite(PIN_LED_RED,   any_alert ? HIGH : LOW);
    digitalWrite(PIN_LED_GREEN, any_alert ? LOW  : HIGH);

    /* --- 6. Construieste liniile LCD --- */
    char line0[17], line1[17];
    if (dht_valid) {
        snprintf(line0, sizeof(line0), "D:%5.1fC %3.0f%%%s",
                 dht_temp, dht_humid, dht_alert ? "!" : " ");
    } else {
        snprintf(line0, sizeof(line0), "D: ERR      ");
    }
    snprintf(line1, sizeof(line1), "P:%5.1fC%s",
             pot_temp, pot_alert ? " [ALERT] " : " [NORMAL]");

    /* --- 7. Afisare LCD --- */
    lcd.setCursor(0, 0);
    lcd.print(line0);
    lcd.setCursor(0, 1);
    lcd.print(line1);

    /* --- 8. Afisare terminal (identic LCD + detalii) --- */
    printf("----------------------------------------\r\n");
    printf("[LCD]\r\n");
    printf("  Linia 0: %s\r\n", line0);
    printf("  Linia 1: %s\r\n", line1);
    printf("\r\n");
    printf("  [DHT11]  Temp: %.2f C  Humid: %.2f %%  -> %s\r\n",
           dht_temp, dht_humid,
           !dht_valid ? "EROARE" : (dht_alert ? "*** ALERTA ***" : "NORMAL"));
    printf("  [POT]    Raw: %d  Sat: %d  Temp: %.1f C  -> %s\r\n",
           pot_raw, pot_sat, pot_temp,
           pot_alert ? "*** ALERTA ***" : "NORMAL");
    printf("  [LED]    %s\r\n", any_alert ? "ROSU ON" : "VERDE ON");
    printf("----------------------------------------\r\n\r\n");

    delay(500);
}
