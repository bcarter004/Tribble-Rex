#ifndef SOLENOIDS_H
#define SOLENOIDS_H

#include <Arduino.h>
#include <Adafruit_MotorShield.h>
#include "Config.h"

extern Adafruit_DCMotor* g_solenoidMotor[g_SOLENOID_COUNT];

extern float g_solenoidLoopIntervalMultiplier[g_SOLENOID_COUNT];
extern float g_solenoidStepIntervalMultiplier[g_SOLENOID_COUNT];


// ------------------------------------------------------------
// SolenoidStep
// Represents one timed action in a solenoid pattern.
// durationMs: how long this step lasts
// power:      PWM power (0 = off, 1–255 = on)
// ------------------------------------------------------------
struct SolenoidStep {
    uint16_t durationMs;
    uint8_t  power;
};

// ------------------------------------------------------------
// SolenoidPattern
// A sequence of steps plus a loop interval.
// steps:          pointer to array of SolenoidStep
// stepCount:      number of steps in the pattern
// loopIntervalMs: delay after finishing all steps
// ------------------------------------------------------------
struct SolenoidPattern {
    SolenoidStep* steps;
    uint8_t stepCount;
    uint16_t loopIntervalMs;
};

// ------------------------------------------------------------
// Solenoid → LED mapping
// Each solenoid maps to one LED index (0–g_LED_COUNT-1)
// ------------------------------------------------------------
extern uint8_t SOLENOID_LED_MAP[];

// ------------------------------------------------------------
// Public API
// ------------------------------------------------------------
void solenoids_init();
void solenoid_setPattern(uint8_t id, SolenoidPattern pattern);
void solenoids_update();

#endif

