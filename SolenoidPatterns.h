// ============================================================
// SolenoidPatterns.h
//
// Defines reusable solenoid patterns for the Solenoids subsystem.
// These patterns can be assigned to any solenoid from main.ino.
// ============================================================

#pragma once
#include <Arduino.h>
#include "Solenoids.h"

// Expose 4 separate patterns
extern SolenoidPattern g_patternA;
extern SolenoidPattern g_patternB;
extern SolenoidPattern g_patternC;
extern SolenoidPattern g_patternD;