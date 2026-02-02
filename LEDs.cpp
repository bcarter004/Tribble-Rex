#include "LEDs.h"
#include "Config.h"


/*  Moved to Config.cpp 
// ------------------------------------------------------------
// Hardware pin mapping for LEDs
// First 4 LEDs map to solenoids
// Next 4 LEDs are user-controlled via switches
// ------------------------------------------------------------
static const uint8_t LED_PINS[g_LED_COUNT] = {
    46, 47, 48, 49,   // LEDs 0–3 (solenoid-driven)
    50, 51, 52, 53    // LEDs 4–7 (switch-driven)
};
*/ 

// ------------------------------------------------------------
// Initialize LED subsystem
// ------------------------------------------------------------
void leds_init() {
    for (uint8_t i = 0; i < g_LED_COUNT; i++) {
        pinMode(g_LED_PINS[i], OUTPUT);
        digitalWrite(g_LED_PINS[i], LOW);
    }
    if (g_solenoidEnabled)
        led_on(LED_0);
    else
        led_off(LED_0);
}

// ------------------------------------------------------------
// LED control functions
// ------------------------------------------------------------
void led_on(LedId id) {
    digitalWrite(g_LED_PINS[id], HIGH);
}

void led_off(LedId id) {
    digitalWrite(g_LED_PINS[id], LOW);
}

void led_toggle(LedId id) {
    digitalWrite(g_LED_PINS[id], !digitalRead(g_LED_PINS[id]));
}

void leds_allOn() {
    for (uint8_t i = 0; i < g_LED_COUNT; i++)
        digitalWrite(g_LED_PINS[i], HIGH);
}

void leds_allOff() {
    for (uint8_t i = 0; i < g_LED_COUNT; i++)
        digitalWrite(g_LED_PINS[i], LOW);
}