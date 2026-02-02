#pragma once
#include <Arduino.h>

// ------------------------------------------------------------
// Volume control switches
// ------------------------------------------------------------
#define SWITCH_VOLUME_UP        0
#define SWITCH_VOLUME_RESET     3
#define SWITCH_VOLUME_DOWN      6

// ------------------------------------------------------------
// Loop interval control switches
// ------------------------------------------------------------
#define SWITCH_LOOP_UP          1
#define SWITCH_LOOP_RESET       4
#define SWITCH_LOOP_DOWN        7

// ------------------------------------------------------------
// Step interval control switches
// ------------------------------------------------------------
#define SWITCH_STEP_INTERVAL_UP       2
#define SWITCH_STEP_INTERVAL_RESET    5
#define SWITCH_STEP_INTERVAL_DOWN     8

// ------------------------------------------------------------
// Multiplier step sizes
// ------------------------------------------------------------
#define VOLUME_DELTA        0.05f
#define LOOP_DELTA          0.1f
#define STEP_DELTA          0.1f

// ------------------------------------------------------------
// System-wide constants
// ------------------------------------------------------------
// These MUST be compile-time constants
constexpr uint8_t g_SOLENOID_COUNT = 3;
constexpr uint8_t g_LED_COUNT = 8;
constexpr uint8_t g_SWITCH_COUNT = 13;

// ------------------------------------------------------------
// Hardware base pins
// These define the starting pin number for each subsystem.
// They do NOT change behavior until subsystems use them.
// ------------------------------------------------------------
extern const uint8_t LED_BASE_PIN;
extern const uint8_t SWITCH_BASE_PIN;

// Hardware pin arrays
extern const uint8_t g_LED_PINS[];
extern const uint8_t g_SWITCH_PINS[];


// ------------------------------------------------------------
// Stop Time Varialbles
// ------------------------------------------------------------
extern const unsigned long defaultGlobalRunMinutes;
extern unsigned long globalRunMinutes;   // how long solenoids are allowed to run
extern bool globalTimerEnabled;            // whether the global timer is active

// ------------------------------------------------------------
// Solenoid Enable: If true the solenoids work. If false, the solenoids are silent
// ------------------------------------------------------------
extern bool g_solenoidEnabled;            // global enable/disable flag

// ------------------------------------------------------------
// Solenoid → LED mapping defaults
// This array maps each solenoid to an LED index.
// ------------------------------------------------------------
extern uint8_t SOLENOID_LED_MAP[];
extern uint8_t SOLENOID_SELECTION_MAP[];

// ------------------------------------------------------------
// Solenoid Selection State
// ------------------------------------------------------------
extern uint8_t solenoidSelectionState;
extern int16_t g_selectedSolenoid;


// ------------------------------------------------------------
// Volume control
// ------------------------------------------------------------
extern uint8_t solenoidVolume[];
extern const uint8_t DEFAULT_VOLUME;
extern uint8_t VOLUME_SWITCH_MAP[];

// Volume control (float multiplier)
extern float g_solenoidVolumeMultiplier[];
extern const float DEFAULT_VOLUME_MULTIPLIER;
extern const float VOLUME_STEP;

// ------------------------------------------------------------
// Feature flags (enable/disable optional behaviors)
// ------------------------------------------------------------
extern bool FEATURE_ENABLE_DEBUG_LOGS;
extern bool FEATURE_ENABLE_SOLENOID_LED_FOLLOW;
extern bool FEATURE_ENABLE_SWITCH_LED_TOGGLE;

// ------------------------------------------------------------
// Debug toggles (fine-grained control)
// ------------------------------------------------------------
extern bool DEBUG_PRINT_SWITCH_EVENTS;
extern bool DEBUG_PRINT_SOLENOID_EVENTS;
extern bool DEBUG_PRINT_TIMING_INFO;
