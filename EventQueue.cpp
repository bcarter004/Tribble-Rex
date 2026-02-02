#include "Diagnostics.h"
#include "EventQueue.h"

// ------------------------------------------------------------
// Internal circular queue storage
// ------------------------------------------------------------
static const uint8_t g_QUEUE_SIZE = 32;
static Event g_queue[g_QUEUE_SIZE];
static uint8_t g_head = 0;
static uint8_t g_tail = 0;

// ------------------------------------------------------------
// Diagnostics helper function
// ------------------------------------------------------------
const char* eventTypeName(EventType t) {
    switch (t) {
        case EVENT_SWITCH_PRESS: return "SW_PRESS";
        case EVENT_SWITCH_RELEASE: return "SW_RELEASE";
        case EVENT_SOLENOID_STEP: return "SOL_STEP";
        default: return "UNKNOWN";
    }
}


// ------------------------------------------------------------
// Initialize queue
// ------------------------------------------------------------
void eventQueue_init() {
    g_head = 0;
    g_tail = 0;
}

// ------------------------------------------------------------
// Push event into queue
// Returns false if queue is full
// ------------------------------------------------------------
bool eventQueue_push(const Event& e) {
    uint8_t nextTail = (g_tail + 1) % g_QUEUE_SIZE;

    if (nextTail == g_head) {
        diagnostics_queueDropped();
        diagnostics_println("Queue full: event dropped");
        return false;
    }

    g_queue[g_tail] = e;
    g_tail = nextTail;

    diagnostics_queuePushed();
    return true;
}

// ------------------------------------------------------------
// Pop event from queue
// Returns false if queue is empty
// ------------------------------------------------------------
bool eventQueue_pop(Event& e) {
    if (g_head == g_tail)
        return false;

    e = g_queue[g_head];
    g_head = (g_head + 1) % g_QUEUE_SIZE;

    diagnostics_queuePopped();
    return true;
}

// ------------------------------------------------------------
// Check if queue is empty
// ------------------------------------------------------------
bool eventQueue_isEmpty() {
    return (g_head == g_tail);
}
