#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include <Arduino.h>

extern bool diagnosticsEnabled;

// Enable/disable diagnostics
void diagnostics_enable(bool enabled);

// Safe print wrappers
void diagnostics_print(const char* msg);
void diagnostics_println(const char* msg);

// Queue metrics
void diagnostics_queuePushed();
void diagnostics_queueDropped();
void diagnostics_queuePopped();

uint8_t diagnostics_getQueueDepth();
uint8_t diagnostics_getQueueMaxDepth();
uint16_t diagnostics_getQueueDropCount();

#endif
