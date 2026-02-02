#include "Diagnostics.h"
#include "EventQueue.h"

bool g_diagnosticsEnabled = false;

static uint8_t g_queueDepth = 0;
static uint8_t g_queueMaxDepth = 0;
static uint16_t g_queueDropCount = 0;

void diagnostics_enable(bool enabled) {
    g_diagnosticsEnabled = enabled;
}

void diagnostics_print(const char* msg) {
    if (g_diagnosticsEnabled)
        Serial.print(msg);
}

void diagnostics_println(const char* msg) {
    if (g_diagnosticsEnabled)
        Serial.println(msg);
}

// ------------------------------------------------------------
// Queue metrics
// ------------------------------------------------------------
void diagnostics_queuePushed() {
    g_queueDepth++;
    if (g_queueDepth > g_queueMaxDepth)
        g_queueMaxDepth = g_queueDepth;
}

void diagnostics_queueDropped() {
    g_queueDropCount++;
}

void diagnostics_queuePopped() {
    if (g_queueDepth > 0)
        g_queueDepth--;
}

uint8_t diagnostics_getQueueDepth() {
    return g_queueDepth;
}

uint8_t diagnostics_getQueueMaxDepth() {
    return g_queueMaxDepth;
}

uint16_t diagnostics_getQueueDropCount() {
    return g_queueDropCount;
}
