#ifndef DIRECTDIGITALINPUTS_H
#define DIRECTDIGITALINPUTS_H

#include <Arduino.h>
#include "Config.h"

// ------------------------------------------------------------
// Number of switches in the system
// ------------------------------------------------------------
extern const uint8_t g_SWITCH_COUNT;

// ------------------------------------------------------------
// SwitchId
// Logical identifiers for each switch
// ------------------------------------------------------------
enum SwitchId : uint8_t {
    SWITCH_0 = 0,
    SWITCH_1,
    SWITCH_2,
    SWITCH_3,
    SWITCH_4,
    SWITCH_5,
    SWITCH_6,
    SWITCH_7,
    SWITCH_8,
    SWITCH_9,
    SWITCH_10,
    SWITCH_11,
    SWITCH_12
};

// ------------------------------------------------------------
// Public API
// ------------------------------------------------------------
void switches_init();
void switches_update();

#endif

