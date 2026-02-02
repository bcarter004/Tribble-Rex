#ifndef EVENTQUEUE_H
#define EVENTQUEUE_H

#include <Arduino.h>

// ------------------------------------------------------------
// EventType
// ------------------------------------------------------------
enum EventType {
    EVENT_NONE = 0,
    EVENT_SWITCH_PRESS,
    EVENT_SWITCH_RELEASE,
    EVENT_SOLENOID_STEP
};

// ------------------------------------------------------------
// Event
// ------------------------------------------------------------
struct Event {
    EventType type;

    uint8_t switchId;

    uint8_t solenoidId;
    uint8_t power;
    uint32_t stepStartTime;
};

// ------------------------------------------------------------
// Diagnostics helper function
// ------------------------------------------------------------
const char* eventTypeName(EventType t);


// ------------------------------------------------------------
// Queue API
// ------------------------------------------------------------
void eventQueue_init();
bool eventQueue_push(const Event& e);
bool eventQueue_pop(Event& e);
bool eventQueue_isEmpty();

#endif
