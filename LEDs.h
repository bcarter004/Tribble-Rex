#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>
#include "Config.h"

// ------------------------------------------------------------
// Number of LEDs in the system
// ------------------------------------------------------------
extern const uint8_t g_LED_COUNT;

// ------------------------------------------------------------
// Logical LED identifiers
// ------------------------------------------------------------
enum LedId : uint8_t {
    LED_0 = 0,
    LED_1,
    LED_2,
    LED_3,
    LED_4,
    LED_5,
    LED_6,
    LED_7
};

// ------------------------------------------------------------
// Public API
// ------------------------------------------------------------
void leds_init();
void led_on(LedId id);
void led_off(LedId id);
void led_toggle(LedId id);
void leds_allOn();
void leds_allOff();

#endif