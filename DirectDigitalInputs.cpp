#include "Config.h"
#include "DirectDigitalInputs.h"
#include "EventQueue.h"

/*   Moved to config.cpp,
// ------------------------------------------------------------
// Hardware pin mapping for switches (active low)
// ------------------------------------------------------------
static const uint8_t g_SWITCH_PINS[g_SWITCH_COUNT] = {
    31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43
};
*/

// ------------------------------------------------------------
// Debounce state tracking
// g_switchState:      current raw state (debounced)
// g_lastStableState:  last confirmed stable state
// g_lastChangeTime:   timestamp of last raw change
// ------------------------------------------------------------
static bool g_switchState[g_SWITCH_COUNT];
static bool g_lastStableState[g_SWITCH_COUNT];
static uint32_t g_lastChangeTime[g_SWITCH_COUNT];

static const uint16_t g_DEBOUNCE_MS = 20;

// ------------------------------------------------------------
// Push switch event into queue
// ------------------------------------------------------------
static void pushSwitchEvent(EventType type, uint8_t id) {
    Event e;
    e.type = type;
    e.switchId = id;

    // Unused for switch events
    e.solenoidId = 0;
    e.power = 0;
    e.stepStartTime = 0;

    eventQueue_push(e);
}

// ------------------------------------------------------------
// Initialize switch subsystem
// ------------------------------------------------------------
void switches_init() {
    uint32_t now = millis();

    for (uint8_t i = 0; i < g_SWITCH_COUNT; i++) {
        pinMode(g_SWITCH_PINS[i], INPUT_PULLUP);

        bool initial = !digitalRead(g_SWITCH_PINS[i]);
        g_switchState[i] = initial;
        g_lastStableState[i] = initial;
        g_lastChangeTime[i] = now;
    }
}

// ------------------------------------------------------------
// Update switch states (debounce + event generation)
// ------------------------------------------------------------
void switches_update() {
    uint32_t now = millis();

    for (uint8_t i = 0; i < g_SWITCH_COUNT; i++) {
        bool raw = !digitalRead(g_SWITCH_PINS[i]);

        if (raw != g_switchState[i]) {
            g_switchState[i] = raw;
            g_lastChangeTime[i] = now;
        }

        if ((now - g_lastChangeTime[i]) >= g_DEBOUNCE_MS) {
            if (g_switchState[i] != g_lastStableState[i]) {
                g_lastStableState[i] = g_switchState[i];

                if (g_switchState[i]) {
                    pushSwitchEvent(EVENT_SWITCH_PRESS, i);
                } else {
                    pushSwitchEvent(EVENT_SWITCH_RELEASE, i);
                }
            }
        }
    }
}


