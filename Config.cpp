#include "Config.h"


// ------------------------------------------------------------
// Global Timer Variables
// ------------------------------------------------------------
const unsigned long defaultGlobalRunMinutes = 20;
unsigned long globalRunMinutes = defaultGlobalRunMinutes;
bool globalTimerEnabled = false;       // timer starts OFF

// ------------------------------------------------------------
// Solenoid → LED mapping defaults
// ------------------------------------------------------------
uint8_t SOLENOID_LED_MAP[g_SOLENOID_COUNT] = { 
    5, 6, 7 
};

// ------------------------------------------------------------
// Solenoid Selection State
// ------------------------------------------------------------
uint8_t solenoidSelectionState = 0;   // default: none selected
uint8_t SOLENOID_SELECTION_MAP[g_SOLENOID_COUNT] = { 2, 3, 4 };
int16_t g_selectedSolenoid = -1;  // was = 0;

// ------------------------------------------------------------
// Solenoid Enable: If true the solenoids work. If false, the solenoids are silent
// ------------------------------------------------------------
bool g_solenoidEnabled = false;          // starts disabled on start-up


// ------------------------------------------------------------
// Feature flags
// ------------------------------------------------------------
bool FEATURE_ENABLE_DEBUG_LOGS = true;
bool FEATURE_ENABLE_SOLENOID_LED_FOLLOW = true;
bool FEATURE_ENABLE_SWITCH_LED_TOGGLE = true;


// ------------------------------------------------------------
// Debug toggles
// ------------------------------------------------------------
bool DEBUG_PRINT_SWITCH_EVENTS = true;
bool DEBUG_PRINT_SOLENOID_EVENTS = true;
bool DEBUG_PRINT_TIMING_INFO = false;

// ------------------------------------------------------------
// Volume Control
// ------------------------------------------------------------
// Default volume (0–255)
const uint8_t DEFAULT_VOLUME = 180;

// Per-solenoid volume levels
uint8_t solenoidVolume[g_SOLENOID_COUNT] = {
    DEFAULT_VOLUME,
    DEFAULT_VOLUME,
    DEFAULT_VOLUME
};

// Switch mapping for volume control
// Index meanings:
// 0 = volume up
// 1 = volume reset
// 2 = volume down
uint8_t VOLUME_SWITCH_MAP[3] = {
    0,   // switch 0 = volume up
    3,   // switch 3 = reset to default
    6    // switch 6 = volume down
};


// ------------------------------------------------------------
// Hardware base pins
// ------------------------------------------------------------
const uint8_t LED_BASE_PIN = 46;      // LED_0 is on pin 46
const uint8_t SWITCH_BASE_PIN = 31;   // SWITCH_0 is on pin 31

// ------------------------------------------------------------
// LED hardware pins
// ------------------------------------------------------------
const uint8_t g_LED_PINS[g_LED_COUNT] = {
    LED_BASE_PIN + 0,
    LED_BASE_PIN + 1,
    LED_BASE_PIN + 2,
    LED_BASE_PIN + 3,
    LED_BASE_PIN + 4,
    LED_BASE_PIN + 5,
    LED_BASE_PIN + 6,
    LED_BASE_PIN + 7
};

// ------------------------------------------------------------
// Switch hardware pins
// ------------------------------------------------------------
const uint8_t g_SWITCH_PINS[g_SWITCH_COUNT] = {
    SWITCH_BASE_PIN + 0,
    SWITCH_BASE_PIN + 1,
    SWITCH_BASE_PIN + 2,
    SWITCH_BASE_PIN + 3,
    SWITCH_BASE_PIN + 4,
    SWITCH_BASE_PIN + 5,
    SWITCH_BASE_PIN + 6,
    SWITCH_BASE_PIN + 7,
    SWITCH_BASE_PIN + 8,
    SWITCH_BASE_PIN + 9,
    SWITCH_BASE_PIN + 10,
    SWITCH_BASE_PIN + 11,
    SWITCH_BASE_PIN + 12
};

// Default multiplier (1.0 = no change)
const float DEFAULT_VOLUME_MULTIPLIER = 1.0f;

// Volume step (e.g., 0.05 = 5%)
const float VOLUME_STEP = 0.05f;

// Per-solenoid volume multipliers
float g_solenoidVolumeMultiplier[g_SOLENOID_COUNT] = {
    DEFAULT_VOLUME_MULTIPLIER,
    DEFAULT_VOLUME_MULTIPLIER,
    DEFAULT_VOLUME_MULTIPLIER
};

