BellRinger Version History
--------------------------
Version 5.1A — Historical Baseline
A faithful reconstruction of the original Version 5.1 system, preserved exactly as it operated before modernization efforts.
Key Characteristics
• Direct LED writes (no LED state array, no LED update loop)
• Original LED pin array (46–53)
• Original switch pin array (31–43)
• Original solenoid engine, debounce engine, and event queue
• No centralized configuration
• No feature flags or debug toggles
• No solenoid‑LED mapping (LEDs 0–3 followed solenoids 0–3 directly)
• Fully stable, predictable, and used as the foundation for all later versions
-------------------------------
Version 5.2A — Configuration Centralization & Mapping
A structural cleanup release focused on eliminating drift, consolidating constants, and introducing flexible mapping.
Major Additions
• Introduced Config.h / Config.cpp as the central configuration layer
• Centralized:
	◦ g_SOLENOID_COUNT
	◦ g_LED_COUNT
	◦ g_SWITCH_COUNT
	◦ LED_BASE_PIN
	◦ SWITCH_BASE_PIN
• Added SOLENOID_LED_MAP[] for solenoid→LED follow mapping
• Removed duplicate constant definitions across modules
• Updated all subsystems to reference Config.h instead of local constants
• Converted counts to constexpr for compile‑time array sizing
• Reduced solenoid count from 4 → 3
• Updated solenoid→LED follow mapping to {5, 6, 7}
Behavioral Notes
• System behavior remained identical except for the new solenoid count and LED mapping
• No architectural drift; all changes were structural and centralized
------------------------------------
Version 5.3A — Selection Subsystem & Dual LED Maps
A feature‑focused release adding a clean solenoid‑selection UI layer, independent of solenoid‑LED following.
Major Additions
• Added g_solenoidEnabled global flag with LED 0 indicator
• Switch 10 toggles g_solenoidEnabled on/off
• Solenoid engine now respects g_solenoidEnabled in both init and update
• Introduced SOLENOID_SELECTION_MAP[] (separate from LED‑follow map)
• Added solenoidSelectionState (0–4)
	◦ 0 = none selected
	◦ 1 = solenoid 0
	◦ 2 = solenoid 1
	◦ 3 = solenoid 2
	◦ 4 = all selected
• Added updateSolenoidSelectionLEDs() to drive selection LEDs
• Selection LEDs use SOLENOID_SELECTION_MAP[] (e.g., {2, 3, 4})
• LED‑follow and selection LEDs are now fully independent
Behavioral Notes
• Solenoid LED‑follow remains unchanged
• Selection LEDs do not interfere with solenoid activity LEDs
• Architecture remains modular and drift‑free
---
If you want, I can also generate:
• A template section for Version 5.4A
• A header comment block for the top of the file
• A machine‑readable version file (JSON, if you ever want tooling support)
• A startup printout that reports the current version and key settings
Just tell me what you’d like to add next.
----------------------------------------
Version 5.4A — Volume Scaling & Selection‑Aware Control
A focused enhancement release introducing expressive, per‑solenoid volume control with clean architectural separation and full integration with the solenoid‑selection subsystem added in 5.3A.
Major Additions
• Introduced floating‑point volume multipliers (g_solenoidVolumeMultiplier[]) for each solenoid
	◦ Default multiplier: 1.0f
	◦ Allows both increases and decreases in output power
	◦ Provides smooth, continuous scaling beyond integer limits
• Added VOLUME_STEP (float, e.g., 0.05f) in Config for consistent, tunable volume increments
• Implemented volume up / reset / down using a new mapping array (VOLUME_SWITCH_MAP[])
	◦ Volume Up
	◦ Volume Reset
	◦ Volume Down
• Added selection‑aware volume control
	◦ Volume changes apply only to solenoids selected via Switch 12
	◦ Selection states:
		▪︎ 0 = none
		▪︎ 1 = solenoid 0
		▪︎ 2 = solenoid 1
		▪︎ 3 = solenoid 2
		▪︎ 4 = all solenoids
	◦ No selection → no volume changes
• Added debug output showing current volume multipliers after each adjustment
• Updated solenoid engine to apply volume scaling only during non‑zero power intervals
	◦ Uses floating‑point math
	◦ Clamped to 0–255
	◦ Converted to uint8_t for motor shield compatibility
Behavioral Notes
• No changes to pattern timing, step durations, or loop intervals
• No changes to LED‑follow or selection LED behavior
• No changes to g_solenoidEnabled logic
• Volume scaling is applied only at step boundaries, preserving timing integrity
• Architecture remains modular and drift‑free, with all new logic contained in Config, the main event loop, and the solenoid update path
----__------------------------------------------------------------------
version 5.5A became unstable and is saves as 5_5A_Attempt.

Instead, we continue with version 5.4B (starting with version 5.4A and going from there) The notes for it follow:
--------------------------------------------------------------------------
Version 5.4B — Summary of Changes
Overview
Version 5.4B establishes a clean, stable, and internally consistent baseline after resolving architectural drift introduced in 5.5A_Attempt1.
This version restores correct behavior, removes legacy timing logic, and aligns all subsystems under a unified, predictable event‑driven architecture.
---
Core Architectural Improvements
• Removed expectedTime from the solenoid subsystem
Eliminated unused virtual‑timeline logic that caused drift and instability in 5.5A_Attempt1.
• Simplified solenoid timing engine
All solenoid step transitions now use real‑time (millis()) exclusively.
• Cleaned and modernized processEvents()
Removed legacy logic, aligned event handling with the new Event struct, and restored correct switch/LED behavior.
• Rebuilt Event struct
Removed unused fields, leaving a minimal, clear structure:
	◦ type
	◦ switchId
	◦ solenoidId
	◦ power
	◦ stepStartTime
• Rewrote EventQueue implementation
Adopted a mathematically correct circular buffer using the one‑slot‑empty model.
Removed fragile full flag and improved robustness.
---
Subsystem Fixes & Restorations
• Corrected solenoid initialization logic
Ensured all solenoid state variables initialize regardless of solenoidEnabled state.
• Restored correct switch mappings
	◦ SW10 → Toggle solenoid enable (LED_0 reflects state)
	◦ SW11 → Cycle mode LEDs (LED_2, LED_3, LED_4)
	◦ SW12 → Cycle selected solenoid (LED_2+index lights)
	◦ SW0 / SW3 / SW6 → Volume up / reset / down
• Restored solenoid selection LED behavior
Selected solenoid now lights the correct LED consistently.
• Restored volume control functionality
Volume multiplier updates correctly per selected solenoid.
---
Stability & Behavior
• Eliminated timing drift from 5.5A_Attempt1.
• Solenoid patterns loop cleanly and predictably.
• LED follow behavior for solenoid steps is correct and stable.
• Initialization events are filtered cleanly.
• All subsystems compile and run without warnings or inconsistencies.
-----------------------------------------------------------------------------------
Version 5.4C — Summary of Changes
Overview
Version 5.4C introduces the new Diagnostics subsystem, providing optional, low‑overhead visibility into internal system behavior.
This version does not change functional behavior of the bell‑ringer system; instead, it adds tools that support debugging, performance tuning, and future development.
---
Diagnostics Subsystem Added
A new modular diagnostics layer was introduced, consisting of:
Diagnostic Controls
• Global enable/disable flag
• Serial commands:
	◦ diag on — enable diagnostics
	◦ diag off — disable diagnostics
	◦ diag stats — print queue metrics
Diagnostic Output Wrappers
• diagnostics_print()
• diagnostics_println()
These ensure all diagnostic output is gated behind the enable flag.
---
Event Queue Metrics
Diagnostics now track:
• Current queue depth
• Maximum depth reached
• Number of dropped events
These metrics help identify timing bottlenecks, switch bounce issues, or event floods.
---
Integration Points
• EventQueue now reports push/pop/drop events to diagnostics
• processEvents() includes optional event‑type logging
• loop() now includes a small serial command handler for diagnostics
All diagnostic hooks are non‑intrusive and have zero runtime cost when disabled.
---
Architecture Notes
• No changes were made to solenoid behavior, switch behavior, LED behavior, or timing logic
• No changes to subsystem boundaries
• No new dependencies introduced
• Diagnostics are fully optional and modular
------------------------------------------------------------------------------------
Version 5.4D — Loop Interval Restoration & Timing Engine Fix
Overview
Version 5.4D restores correct loop‑interval behavior to the solenoid timing engine.
This feature had been non‑functional since the 5.5 drift era due to an architectural oversight that caused loop intervals to be overwritten immediately. The fix reintroduces deterministic loop‑interval timing using a clean, explicit wait‑state mechanism.
This version is now locked as a stable baseline.
---
Restored Loop Interval Timing
The timing engine now correctly honors each pattern’s loopIntervalMs value.
Key behaviors restored:
• Solenoids now pause for the full loop interval before restarting step 0
• Loop intervals are independent per solenoid
• Long intervals (e.g., 10 seconds) are handled cleanly and without drift
• Timing is stable, deterministic, and consistent across cycles
This restores the intended expressive timing behavior of the pattern system.
---
Sentinel-Based Wait State
A new internal state was introduced to prevent the loop interval from being overwritten:
• currentStep = 255 now represents “waiting for loop interval to expire”
• Normal step logic is bypassed during this state
• The engine resumes at step 0 only when millis() >= stepStartTime
This eliminates the previous issue where step 0 would restart immediately, ignoring the interval.
---
Successful Test Case
A controlled test was performed:
• All solenoids used identical patterns
• Solenoids 1 and 2 used the normal loop interval (10 seconds)
• Solenoid 0 used a doubled interval (20 seconds)
Results:
• Solenoids 1 and 2 remained perfectly synchronized
• Solenoid 0 lagged by exactly 10 seconds
• Total cycle times matched expected values
• No drift, jitter, or premature restarts
This confirms the timing engine is functioning correctly.
---
Architecture Notes
• No changes to pattern structure or step definitions
• No changes to solenoid output logic
• No changes to event queue behavior
• The fix is isolated to the timing engine and does not affect other subsystems
• The solution is deterministic, readable, and future‑proof
--------------------------------------------------------------------------------
Version 5.4E — Multiplier Controls & Selection Fix
Summary
This version introduces reliable, per‑solenoid real‑time control for both volume and loop interval multipliers, along with a corrected selection system. These improvements build directly on the stable 5.4D timing engine.
Key Changes
• Loop interval multiplier added (switches 1, 4, 7)
	◦ Increase, reset, and decrease per selected solenoid
	◦ Fully integrated into the timing engine
• Volume multiplier corrected and unclamped
	◦ Now increases/decreases as expected
• Selection logic fixed
	◦ g_selectedSolenoid now starts at -1
	◦ First press of switch 12 correctly selects solenoid 0
• Debug output improved
	◦ Clear reporting of volume and loop multipliers
• Architecture cleanup
	◦ Switch mappings centralized in Config.h
	◦ Multiplier logic unified and consistent
--------------------------------------------------------------------------------
5.4F — Global Runtime Timer Integration
• Added a configurable global runtime limit (globalRunMinutes, default 10 minutes).
• Introduced globalTimerEnabled flag with clean enable/disable semantics.
• Implemented Switch 11 as the timer toggle and reset control.
• Added LED0 and LED1 indicators for solenoid‑enable and timer‑active states.
• Global timer now disables solenoids and updates LEDs when the countdown expires.
• Ensured no hidden interactions: Switch 10 remains the sole manual solenoid‑enable control.
--------------------------------------------------------------------------------
5.4G — Solenoid Enable Unification & Selection Logic Fixes
• Replaced uint8_t g_selectedSolenoid with int16_t to support -1 as a valid “none selected” state.
• Corrected Switch 12 selection wrap‑around to return to -1 instead of 0, restoring proper selection cycling.
• Fixed LED selection logic to prevent unintended activation of LED1 when no solenoid is selected.
• Removed the duplicate g_solenoidEnabled variable and standardized on a single global enable flag, eliminating erratic solenoid behavior.
• Verified correct solenoid response now that LED‑only testing is no longer masking subsystem issues.
• System behavior stabilized and validated; version locked as 5.4G.
--------------------------------------------------------------------------------
5.4H – Selection Model Extension
Summary
Added an “ALL solenoids selected” state to expand UI control and unify multiplier adjustments across patterns.
Changes
• Extended Switch 12 cycle: NONE → 0 → 1 → 2 → ALL → NONE
• Added selectedSolenoid == SOLENOID_COUNT to represent ALL
• Updated LED UI:
	◦ NONE → no LEDs
	◦ ONE → mapped LED
	◦ ALL → all three LEDs
• Updated multiplier application logic to operate on:
	◦ the selected solenoid, or
	◦ all solenoids when in ALL state
• No subsystem drift; all changes localized to .ino selection logic
Notes
• Architecture remains explicit and deterministic
• No changes required to Solenoids, EventQueue, or Config subsystems
• 5.4I builds directly on the stable 5.4G baseline
--------------------------------------------------------------------------------
5.4I
--------------------------------------------------------------------------------

--------------------------------------------------------------------------------

--------------------------------------------------------------------------------

--------------------------------------------------------------------------------

--------------------------------------------------------------------------------

--------------------------------------------------------------------------------

--------------------------------------------------------------------------------
