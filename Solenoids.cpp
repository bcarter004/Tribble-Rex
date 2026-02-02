#include "Config.h"
#include "Solenoids.h"
#include "EventQueue.h"

// ------------------------------------------------------------
// Hardware interface
// ------------------------------------------------------------
Adafruit_MotorShield AFMS = Adafruit_MotorShield();

// ------------------------------------------------------------
// Solenoid subsystem state
// ------------------------------------------------------------

Adafruit_DCMotor* g_solenoidMotor[g_SOLENOID_COUNT];
SolenoidPattern patterns[g_SOLENOID_COUNT];

uint8_t currentStep[g_SOLENOID_COUNT];
uint32_t stepStartTime[g_SOLENOID_COUNT];
//uint32_t expectedTime[g_SOLENOID_COUNT];
bool patternActive[g_SOLENOID_COUNT];
bool stepOutputApplied[g_SOLENOID_COUNT];

// duration control for Loop Interval and Step Interval
float g_solenoidLoopIntervalMultiplier[g_SOLENOID_COUNT] = {1.0f, 1.0f, 1.0f};
float g_solenoidStepIntervalMultiplier[g_SOLENOID_COUNT] = {1.0f, 1.0f, 1.0f};


// ------------------------------------------------------------
// Push solenoid event into the event queue
// ------------------------------------------------------------
static void pushSolenoidEvent(uint8_t id, uint8_t power, uint32_t stepStart) {
    Event e;
    e.type = EVENT_SOLENOID_STEP;
    e.solenoidId = id;
    e.power = power;
    e.stepStartTime = stepStart;

    // Unused for solenoid events
    e.switchId = 0;

    eventQueue_push(e);
}

// ------------------------------------------------------------
// Initialize solenoid subsystem
// ------------------------------------------------------------
void solenoids_init() {
    AFMS.begin();

    uint32_t now = millis();

    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
        g_solenoidMotor[i] = AFMS.getMotor(i + 1);
        g_solenoidMotor[i]->setSpeed(0);

        if (!g_solenoidEnabled) {
            g_solenoidMotor[i]->run(RELEASE);
        }

        currentStep[i] = 0;
        stepStartTime[i] = now;

        // expectedTime removed
        patternActive[i] = true;
        stepOutputApplied[i] = false;
    }
}

// ------------------------------------------------------------
// Assign a pattern to a solenoid
// ------------------------------------------------------------
void solenoid_setPattern(uint8_t id, SolenoidPattern pattern) {
    uint32_t now = millis();

    patterns[id] = pattern;
    currentStep[id] = 0;

    stepStartTime[id] = now;
    patternActive[id] = true;
    stepOutputApplied[id] = false;

    // Initialization event (ignored by LED subsystem)
    pushSolenoidEvent(id, 0, stepStartTime[id]);
    Serial.println("solenoid_setPattern() called. ");
}

// ------------------------------------------------------------
// Update solenoid timing and state
// ------------------------------------------------------------
void solenoids_update() {
    uint32_t now = millis();

    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
        if (!patternActive[i]) continue;

        // ------------------------------------------------------------
        // LOOP INTERVAL WAIT STATE
        // ------------------------------------------------------------
        // currentStep == 255 means: waiting for loop interval to finish
        if (currentStep[i] == 255) {
            if (now < stepStartTime[i]) {
                // Still waiting
                continue;
            }

            // Loop interval finished → start step 0
            currentStep[i] = 0;
            stepOutputApplied[i] = false;
            stepStartTime[i] = now;
        }


        SolenoidPattern& p = patterns[i];
        SolenoidStep& step = p.steps[currentStep[i]];

        // ----------------------------------------------------
        // Apply output once at the start of each step
        // ----------------------------------------------------
        if (!stepOutputApplied[i]) {
            if (g_solenoidEnabled && step.power > 0) {
                float scaled = step.power * g_solenoidVolumeMultiplier[i];

                if (scaled > 255.0f) scaled = 255.0f;
                if (scaled < 0.0f) scaled = 0.0f;

                uint8_t adjustedPower = (uint8_t)scaled;

                g_solenoidMotor[i]->setSpeed(adjustedPower);
                g_solenoidMotor[i]->run(FORWARD);
            } else {
                g_solenoidMotor[i]->run(RELEASE);
            }

            pushSolenoidEvent(i, step.power, stepStartTime[i]);
            stepOutputApplied[i] = true;
        }

        // ----------------------------------------------------
        // Advance step based on real time only
        // ----------------------------------------------------
        uint32_t effectiveDuration = step.durationMs;

        // Apply multiplier ONLY when power == 0
        if (step.power == 0) {
            effectiveDuration = (uint32_t)(effectiveDuration * g_solenoidStepIntervalMultiplier[i]);
        }

        if (now - stepStartTime[i] >= effectiveDuration)
        {

            currentStep[i]++;

            // ------------------------------------------------
            // END OF PATTERN → ENTER LOOP INTERVAL
            // ------------------------------------------------
            if (currentStep[i] >= p.stepCount) {

                g_solenoidMotor[i]->run(RELEASE);

                // OFF event for LEDs (loop interval begins)
                pushSolenoidEvent(i, 0, stepStartTime[i]);

                // Apply loop interval
                uint32_t interval = (uint32_t)(p.loopIntervalMs * g_solenoidLoopIntervalMultiplier[i]);

                Serial.print(" >>> p.loopIntervalMs = ");
                Serial.println(p.loopIntervalMs);
                // TEST: double interval for solenoid 0 only
//                if (i == 0) {
//                    interval *= 2;
//                }

                // Enter loop interval wait state
                stepStartTime[i] = now + interval;
                currentStep[i] = 255;   // sentinel meaning "waiting for loop interval"
                stepOutputApplied[i] = false;

            } else {
                // ------------------------------------------------
                // NORMAL STEP ADVANCE
                // ------------------------------------------------
                stepStartTime[i] = now;
                stepOutputApplied[i] = false;
            }
        }
    }
}

