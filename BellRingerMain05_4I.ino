#include "Diagnostics.h"
#include <Arduino.h>

#include "DirectDigitalInputs.h"
#include "Solenoids.h"
#include "EventQueue.h"
#include "LEDs.h"
#include "SolenoidPatterns.h"

// ------------------------------------------------------------
// Global setup
// ------------------------------------------------------------
unsigned long globalStopTime = 0;

// ------------------------------------------------------------
// Setup
// ------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    delay(200);

    eventQueue_init();
    switches_init();
    solenoids_init();
    leds_init();

    solenoid_setPattern(0, g_patternA);
    solenoid_setPattern(1, g_patternB);
    solenoid_setPattern(2, g_patternC);
//    solenoid_setPattern(3, g_patternD);

    Serial.println();
    Serial.println("====================================");
    Serial.println(" BellRinger Firmware  Version 5.4I ");
    Serial.println("====================================");

    Serial.print("Solenoids: ");
    Serial.println(g_SOLENOID_COUNT);

    Serial.print("Default Volume Multiplier: ");
    Serial.println(DEFAULT_VOLUME_MULTIPLIER, 2);

    Serial.print("Volume Step: ");
    Serial.println(VOLUME_STEP, 2);

    Serial.print("Selection State: ");
    Serial.println(solenoidSelectionState);

    Serial.print("Solenoid Enabled: ");
    Serial.println(g_solenoidEnabled ? "YES" : "NO");

    Serial.println("System Ready");
    Serial.println("====================================");
    Serial.println();
    delay(2000);
}


// ------------------------------------------------------------
// Helper function to see if a solenoid has been selected using switch 12 and displayed by the LEDs
// ------------------------------------------------------------
bool isSolenoidSelected(uint8_t solenoidIndex) {
    if (solenoidSelectionState == 0)
        return false;

    if (solenoidSelectionState == 4)
        return true;

    return (solenoidSelectionState - 1) == solenoidIndex;
}

// ------------------------------------------------------------
// Process all pending events
// ------------------------------------------------------------
void processEvents() {
    Event e;

    while (eventQueue_pop(e)) { 


        diagnostics_print("Event: ");
        diagnostics_println(eventTypeName(e.type));

        switch (e.type) {

        // ----------------------------------------------------
        // SWITCH PRESS
        // ----------------------------------------------------
        case EVENT_SWITCH_PRESS:

            Serial.print("SW ");
            Serial.print(e.switchId);
            Serial.println(" pressed");
            //g_g_selectedSolenoid == -1 means no solenoid is selected.
            // --------------------------------------------------------
            // Switch 10: Toggle solenoid enable
            // --------------------------------------------------------
            if (e.switchId == 10) {
                g_solenoidEnabled = !g_solenoidEnabled;

                if (!g_solenoidEnabled) {
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidMotor[i]->run(RELEASE);
                    }
                }

                if (g_solenoidEnabled)
                    led_on(LED_0);
                else
                    led_off(LED_0);
            }

            // --------------------------------------------------------
            // Switch 11: Cycle mode LEDs (2,3,4)
            // --------------------------------------------------------
            else if (e.switchId == 11) {
                globalTimerEnabled = !globalTimerEnabled;

                if (globalTimerEnabled) {
                    // Timer turned ON
                    globalStopTime = millis() + (globalRunMinutes * 60000UL);

                    g_solenoidEnabled = true;   // ensure solenoids are active
                    led_on(0);                 // LED0 = solenoids enabled
                    led_on(1);                 // LED1 = timer active

                } else {
                    // Timer turned OFF manually
                    // Do NOT change g_solenoidEnabled
                    // Do NOT change LED0
                    led_off(1);                // LED1 = timer inactive
                }
            }

            // --------------------------------------------------------
            // Switch 12: Cycle selected solenoid + LED indicator
            // --------------------------------------------------------
            else if (e.switchId == 12) {

                // Turn off all selection LEDs
                led_off(LED_2);
                led_off(LED_3);
                led_off(LED_4);
                //led_off(LED_5);  // ???

                g_selectedSolenoid++;
                if (g_selectedSolenoid > g_SOLENOID_COUNT)
                    g_selectedSolenoid = -1;
                // NONE selected
                if (g_selectedSolenoid == -1) {
                    // no LEDs lit
                }
                // ALL selected
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    led_on(LED_2);
                    led_on(LED_3);
                    led_on(LED_4);
                }
                // Single solenoid selected
                else {
                    uint8_t led = SOLENOID_SELECTION_MAP[g_selectedSolenoid];
                    led_on(led);
                }
/*
                if (g_selectedSolenoid > g_SOLENOID_COUNT)
                    g_selectedSolenoid = -1;

                // Light the LED for the selected solenoid
                // Only light a solenoid LED if the index is valid
                if (g_selectedSolenoid >= 0) {
                    led_on(static_cast<LedId>(LED_2 + g_selectedSolenoid));
                }
*/
                Serial.print("Selected solenoid = ");
                Serial.println(g_selectedSolenoid);

            }

            // --------------------------------------------------------
            // Volume control (switches 0, 3, 6)
            // --------------------------------------------------------
            else if (e.switchId == SWITCH_VOLUME_UP) {
                // Volume up
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                                        g_solenoidVolumeMultiplier[i] += VOLUME_DELTA;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidVolumeMultiplier[g_selectedSolenoid] += VOLUME_DELTA;
                }
//                g_solenoidVolumeMultiplier[g_selectedSolenoid] += VOLUME_DELTA;
                //if (g_solenoidVolumeMultiplier[g_selectedSolenoid] > 1.0f) {// ???
                //    g_solenoidVolumeMultiplier[g_selectedSolenoid] = 1.0f;
                // }

                //Serial.print("Volume up: ");
            }

            else if (e.switchId == SWITCH_VOLUME_RESET) {
                // Reset volume
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidVolumeMultiplier[i] = 1.0f;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidVolumeMultiplier[g_selectedSolenoid] = 1.0f;
                }                // Volume up
                //g_solenoidVolumeMultiplier[g_selectedSolenoid] = 1.0;

                //Serial.println("Volume reset");
            }

            else if (e.switchId == SWITCH_VOLUME_DOWN) {
                // Volume down
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidVolumeMultiplier[i] -= VOLUME_DELTA;
                        if (g_solenoidVolumeMultiplier[i] < 0.0f)
                            g_solenoidVolumeMultiplier[i] = 0.0f;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidVolumeMultiplier[g_selectedSolenoid] -= VOLUME_DELTA;
                    if (g_solenoidVolumeMultiplier[g_selectedSolenoid] < 0.0f)
                        g_solenoidVolumeMultiplier[g_selectedSolenoid] = 0.0f;
                }
            }

            Serial.print("Volume multipliers = ");
            for (uint8_t i = 0; i < g_SOLENOID_COUNT; i++) {
                Serial.print(g_solenoidVolumeMultiplier[i], 3);
                if (i < g_SOLENOID_COUNT - 1) Serial.print(", ");
            }
            Serial.println();

            // ------------------------------------------------------------
            // Loop Interval Multiplier Controls
            // ------------------------------------------------------------
            if (e.switchId == SWITCH_LOOP_UP) {
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidLoopIntervalMultiplier[i] += LOOP_DELTA;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] += LOOP_DELTA;
                }
                //g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] += LOOP_DELTA;
            }

            if (e.switchId == SWITCH_LOOP_RESET) {
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidLoopIntervalMultiplier[i] = 1.0f;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] = 1.0f;
                }
                //g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] = 1.0f;
            }

            if (e.switchId == SWITCH_LOOP_DOWN) {
                if (g_selectedSolenoid == -1) {
                    // no solenoid selected → ignore
                }
                else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                    // ALL solenoids
                    for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                        g_solenoidLoopIntervalMultiplier[i] -= LOOP_DELTA;
                        if (g_solenoidLoopIntervalMultiplier[i] < 0.0f)
                            g_solenoidLoopIntervalMultiplier[i] = 0.0f;
                    }
                }
                else {
                    // ONE solenoid
                    g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] -= LOOP_DELTA;
                    if (g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] < 0.0f)
                        g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] = 0.0f;
                }

                //g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] -= LOOP_DELTA;
                //if (g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] < 0.0f)
                //    g_solenoidLoopIntervalMultiplier[g_selectedSolenoid] = 0.0f;
            }

            Serial.print("Loop multipliers   = ");
            for (uint8_t i = 0; i < g_SOLENOID_COUNT; i++) {
                Serial.print(g_solenoidLoopIntervalMultiplier[i], 3);
                if (i < g_SOLENOID_COUNT - 1) Serial.print(", ");
            }
            Serial.println();

            // ------------------------------------------------------------
            // Step Interval Multiplier Controls (switches 2, 5, 8)
            // These also ajust the global Stop Timer if no solenoids are selected
            // ------------------------------------------------------------
            if (g_selectedSolenoid >= 0) {
                if (e.switchId == SWITCH_STEP_INTERVAL_UP) {
                    if (g_selectedSolenoid == -1) {
                        // no solenoid selected → ignore
                    }
                    else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                        // ALL solenoids
                        for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                            g_solenoidStepIntervalMultiplier[i] += STEP_DELTA;
                        }
                    }
                    else {
                        // ONE solenoid
                        g_solenoidStepIntervalMultiplier[g_selectedSolenoid] += STEP_DELTA;
                    }
                    //g_solenoidStepIntervalMultiplier[g_selectedSolenoid] += STEP_DELTA;
                }

                if (e.switchId == SWITCH_STEP_INTERVAL_RESET) {
                    if (g_selectedSolenoid == -1) {
                        // no solenoid selected → ignore
                    }
                    else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                        // ALL solenoids
                        for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                            g_solenoidStepIntervalMultiplier[i] = 1.0f;
                        }
                    }
                    else {
                        // ONE solenoid
                        g_solenoidStepIntervalMultiplier[g_selectedSolenoid] = 1.0f;
                    }
                    //g_solenoidStepIntervalMultiplier[g_selectedSolenoid] = 1.0f;
                }

                if (e.switchId == SWITCH_STEP_INTERVAL_DOWN) {
                    if (g_selectedSolenoid == -1) {
                        // no solenoid selected → ignore
                    }
                    else if (g_selectedSolenoid == g_SOLENOID_COUNT) {
                        // ALL solenoids
                        for (int i = 0; i < g_SOLENOID_COUNT; i++) {
                            g_solenoidStepIntervalMultiplier[i] -= STEP_DELTA;
                            if (g_solenoidStepIntervalMultiplier[i] < 0.0f)
                                g_solenoidStepIntervalMultiplier[i] = 0.0f;
                        }
                    }
                    else {
                        // ONE solenoid
                        g_solenoidStepIntervalMultiplier[g_selectedSolenoid] -= STEP_DELTA;
                        if (g_solenoidStepIntervalMultiplier[g_selectedSolenoid] < 0.0f)
                            g_solenoidStepIntervalMultiplier[g_selectedSolenoid] = 0.0f;
                    }
                    //g_solenoidStepIntervalMultiplier[g_selectedSolenoid] -= STEP_DELTA;
                    //if (g_solenoidStepIntervalMultiplier[g_selectedSolenoid] < 0.0f)
                    //    g_solenoidStepIntervalMultiplier[g_selectedSolenoid] = 0.0f;
                }
            }
            // ------------------------------------------------------------
            // Global Run Minutes Adjustment (only when NO solenoid selected)
            // g_selectedSolenoid is set to -1, but since it is uint8_t it is read as 255. 
            //   If g_selectedSolenoid is > g_SOLENOID_COUNT then it was set to -1
            // ------------------------------------------------------------

            Serial.print("Step interval mult = ");
            for (uint8_t i = 0; i < g_SOLENOID_COUNT; i++) {
                Serial.print(g_solenoidStepIntervalMultiplier[i], 3);
                if (i < g_SOLENOID_COUNT - 1) Serial.print(", ");
            }
            Serial.println();


            if (g_selectedSolenoid < 0) {

                if (e.switchId == SWITCH_STEP_INTERVAL_UP) {
                    globalRunMinutes += 1;
                    Serial.print("Global Run Minutes increased to: ");
                    Serial.println(globalRunMinutes);
                }

                if (e.switchId == SWITCH_STEP_INTERVAL_RESET) {
                    globalRunMinutes = defaultGlobalRunMinutes;
                    Serial.print("Global Run Minutes reset to default: ");
                    Serial.println(globalRunMinutes);
                }

                if (e.switchId == SWITCH_STEP_INTERVAL_DOWN) {
                    if (globalRunMinutes > 1) {
                        globalRunMinutes -= 1;
                    }
                    Serial.print("Global Run Minutes decreased to: ");
                    Serial.println(globalRunMinutes);
                }
            }

            break;

        // ----------------------------------------------------
        // SWITCH RELEASE
        // ----------------------------------------------------
        case EVENT_SWITCH_RELEASE:
            Serial.print("SW ");
            Serial.print(e.switchId);
            Serial.println(" released");
            break;

        // ----------------------------------------------------
        // SOLENOID STEP EVENT
        // ----------------------------------------------------
        case EVENT_SOLENOID_STEP:

            // Ignore initialization events:
            // These are always power == 0 AND occur immediately after pattern assignment.
            // We detect them by checking for stepStartTime == 0.
            if (e.power == 0 && e.stepStartTime == 0)
                break;

            Serial.print("SOL ");
            Serial.print(e.solenoidId);
            Serial.print(" power=");
            Serial.print(e.power);
            Serial.print(" stepStart=");
            Serial.println(e.stepStartTime);

            // LED follow behavior
            if (e.solenoidId < g_SOLENOID_COUNT) {
                uint8_t ledIndex = SOLENOID_LED_MAP[e.solenoidId];

                if (e.power > 0)
                    led_on(static_cast<LedId>(ledIndex));
                else
                    led_off(static_cast<LedId>(ledIndex));
            }

            break;

        // ----------------------------------------------------
        // UNKNOWN EVENT TYPE
        // ----------------------------------------------------
        default:
            Serial.println("Unknown event type");
            break;
        }
    }
}

// ------------------------------------------------------------
// Main loop
// ------------------------------------------------------------
void loop() {

    // --- Global Timer Cutoff ---
    if (globalTimerEnabled && millis() >= globalStopTime) {

        g_solenoidEnabled = false;     // stop solenoids
        globalTimerEnabled = false;   // disable timer
        led_off(1);                   // LED1 reflects timer disabled
        led_off(0);                   // LED0 = solenoids disabled

        // DO NOT touch LED0
        // DO NOT re-enable solenoids
    }

    // --------------------------------------------------------
    // Step 5D: Serial diagnostics commands
    // --------------------------------------------------------
    if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');

        if (cmd == "diag on") {
            diagnostics_enable(true);
            Serial.println("Diagnostics enabled");
        }
        else if (cmd == "diag off") {
            diagnostics_enable(false);
            Serial.println("Diagnostics disabled");
        }
        else if (cmd == "diag stats") {
            Serial.print("Queue depth: ");
            Serial.println(diagnostics_getQueueDepth());

            Serial.print("Max depth: ");
            Serial.println(diagnostics_getQueueMaxDepth());

            Serial.print("Drops: ");
            Serial.println(diagnostics_getQueueDropCount());
        }
    }

    // --------------------------------------------------------
    // Normal system operation
    // --------------------------------------------------------
    switches_update();
    solenoids_update();
    processEvents();
}

void updateSolenoidSelectionLEDs() {
    // Turn all selection LEDs off
    for (uint8_t i = 0; i < g_SOLENOID_COUNT; i++) {
        uint8_t ledIndex = SOLENOID_SELECTION_MAP[i];
        led_off(static_cast<LedId>(ledIndex));
    }

    // State 0: none selected
    if (solenoidSelectionState == 0)
        return;

    // State 4: all selected
    if (solenoidSelectionState == 4) {
        for (uint8_t i = 0; i < g_SOLENOID_COUNT; i++) {
            uint8_t ledIndex = SOLENOID_SELECTION_MAP[i];
            led_on(static_cast<LedId>(ledIndex));
        }
        return;
    }

    // State 1–3: single solenoid selected
    uint8_t index = solenoidSelectionState - 1;
    if (index < g_SOLENOID_COUNT) {
        uint8_t ledIndex = SOLENOID_SELECTION_MAP[index];
        led_on(static_cast<LedId>(ledIndex));
    }
}
