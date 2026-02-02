For now the things // ============================================================
// SwitchConfig.h
//
// Public configuration for the DirectDigitalInputs subsystem.
// Exposes:
//   - Number of switches
//   - Pin mapping
//   - Poll interval
// ============================================================

#pragma once
#include <Arduino.h>

// Number of switches in the system
const uint8_t SW_COUNT = 13;

// Hardware pin mapping for each switch (UPDATED: 31–43)
extern const uint8_t g_SWITCH_PINS[SW_COUNT];

// Poll interval used by switches_poll() in milliseconds
const uint8_t POLL_INTERVAL_MS = 5;
