<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# Prompt: finish the sonar mapper firmware (phase 2)

I'm working on an ECE341E junior design project: a sonar mapper. An ESP32-DevKitC sweeps an MG90S servo carrying HC-SR04 ultrasonic sensors, measures the distance to everything around it, and serves a live polar map from its own Wi-Fi. We use the **Arduino IDE** (ESP32 Arduino core), not PlatformIO.

Phase 1 is done and lives in `arduino/sonar_mapper/`. Read `TESTING.md` and `sonar_mapper/config.h` first. Phase 1 built:

- `sonar_mapper/`: the main build (`BUILD_NAME "MAIN"`, `TEST_PANEL_ENABLED false`). Shared core tabs: `config.h`, `sonar.*`, `objects.*`, `sweep.*`, `tests.*`, `web.*`, `web_page.h`.
- `test_R1_accuracy_1sonar/`: the R1 test sketch (`BUILD_NAME "TEST_R1"`, `TEST_PANEL_ENABLED true`). Its shared tabs are copies, kept identical by `sync_common.sh` / `sync_common.ps1`.
- `TESTING.md`, `sonar_mapper/OPERATING_PROCEDURE.md`, `test_R1_accuracy_1sonar/README.md`.
- `originals/`: untouched copies of the two original sketches. Do not change them.

Phase 1 has **not been compiled**. No `arduino-cli` or C++ compiler was on the build machine. Phase 2 must start by checking that phase 1 compiles.

## Rules that still apply

- The shared core is identical in every sketch. Edit it only in `sonar_mapper/`, then run `sync_common` and confirm with checksums that every copy matches. Never edit a copy by hand.
- Each sketch lives in a folder with the same name as its `.ino`.
- Per-sketch values go in that sketch's `.ino` (`BUILD_NAME`, `TEST_PANEL_ENABLED`, plus any new per-sketch switch). Everything else goes in `config.h`. No magic numbers in the shared tabs.
- Put the header comment `// Generated with Claude Code (AI-assisted). Review before use.` at the top of every file you create or change.
- Add one row per AI session to `docs/ai-use-log.md` in the project root.
- Where something is ambiguous, pick the most reasonable option, mark it `// ASSUMPTION:`, and list it in your final summary. Don't stop to ask.
- Keep the web stack (ESPAsyncWebServer + WebSocket). Don't add libraries unless something can't work without one.
- Don't commit. Don't delete the originals.

## Hardware (decided)

- Board: ESP32-DevKitC (ESP32-WROOM-32), `esp32:esp32:esp32`.
- Servo: MG90S on GPIO 18, 50 Hz, 500 to 2400 µs.
- Sonar 1: HC-SR04, TRIG GPIO 26, ECHO GPIO 27, ECHO through a 1 kΩ / 2 kΩ divider, sensor on the 5 V rail.
- Sonar 2 (for the 360° test only): TRIG GPIO 32, ECHO GPIO 33 (reserved in `config.h`). These are my proposal, not from the original sketch. The original had no second sonar. Confirm before wiring.
- The original `sonar_mapper.ino` used an RCWL-1601 on GPIO 26/27 and an open-ended ARDUINO_IDE_CODE stepper on GPIO 19/18/5/17. The stepper is dropped. The sensor is HC-SR04.
- Power: 2S2P 18650 pack (about 5000 mAh, 6.0 to 8.4 V) through a buck converter to 5 V.

## Work to do

### A. Make phase 1 compile

1. If `arduino-cli` is installed, install the `esp32:esp32` core and the three libraries (ESP32Servo, AsyncTCP ESP32Async fork, ESPAsyncWebServer ESP32Async fork). Compile `sonar_mapper/` and `test_R1_accuracy_1sonar/` for `esp32:esp32:esp32`. Fix every error and warning you reasonably can.
2. If it isn't installed, say so. List the library names for the Arduino IDE Library Manager. Then review each file by hand for compile errors: missing includes, mismatched `extern` declarations, `const` linkage, and anything the ESP32 core doesn't provide.
3. Check the JavaScript in `web_page.h` by extracting the `<script>` block and running a syntax check if Node is installed.

### B. Second sonar: `test_R1_accuracy_2sonar/` (R1, 360°)

Same as the one-sonar test, with two HC-SR04s mounted back to back on the servo, so the 0 to 180° sweep covers 360°. Sonar 1 covers 0 to 180°. Sonar 2 reports at angle + 180°.

- Generalise `sonar.*` to take a sensor index. Keep the single-sonar behaviour identical when only sonar 1 is used.
- Fire the two sensors alternately with a configurable gap (default 30 ms) so one doesn't hear the other's ping.
- The sonar 2 angle offset is a constant (default 180°), so it can be calibrated.
- Show per-sensor status on the page (readings OK / timeouts). Colour each sensor's points differently.
- Same trial table and CSV as R1, plus the rear-facing trials at 210°, 270° and 330° at 100 cm.
- Pass criteria are the same as R1 for every row.

The 2-sonar test needs a sketch-level choice of `NUM_SONARS`. Put it in the `.ino` if you can, or add a `config.h` switch that the R1 sketch leaves at 1.

### C. R2 sweep merge: `test_R2_sweep_merge/`

**Requirement R2:** the system combines 2 or more sweeps into a single map, as long as it is accurately told where the new sweep is relative to previous sweeps.

- Full 360° configuration (two sonars).
- Homing to 90° on startup, shown on the page and on serial.
- An "I moved the mapper" form: Δx (cm), Δy (cm), heading change (°). Each new sweep is transformed into the frame of sweep 1 and drawn in its own colour. Store the pose for each sweep and show it.
- The user enters the true position of two reference objects once. After each sweep, show the detected position of each object in the sweep-1 frame (polar and x/y), its angle and distance errors, and pass/fail against 5°.
- **Auto-repeat:** run N consecutive sweeps from the same spot without moving (N set on the page, up to at least 1000, with a Stop button). Log per sweep: sweep number, time, angle and distance of each object, errors. Show a small plot or table of angle error against sweep number, the max error so far, and the slope of a linear fit of angle error against sweep number. Pass when every sweep is within 5° and the slope is not meaningfully positive. Show the slope value and explain the threshold in the README.
- Servo drift: after every sweep, return to the 90° home and allow re-homing from the page.
- Bounded memory on long runs: a rolling buffer or summary statistics on the ESP32. The full log streams to serial as CSV and downloads from the page.
- CSV columns: `Sweep,Time (s),Pose dx (cm),Pose dy (cm),Pose heading (deg),Object,True Angle,True Distance (cm),Displayed Angle,Displayed Distance,Angle Error,Distance Error,Pass/Fail`.

This needs new shared logic for pose transforms and multi-sweep storage. Put it in new shared tabs (for example `pose.h/.cpp`) so the main build can use it too. Add the new tabs to `sync_common.sh` and `sync_common.ps1`.

### D. R4 battery: `test_R4_battery/`

**Requirement R4:** at least 8 hours of usage, used frequently, without recharging or replacing batteries.

Procedure: a DMM sits between the buck converter and the downstream devices. Measure average current in each mode, then extrapolate runtime from full-charge capacity. Three trials per mode at pack voltages 8.4 V, 7.4 V and 6.4 V, for: Idle (Wi-Fi on, phone connected), Sweeping (continuous, phone connected), and Servo start-up peak.

- Same Wi-Fi, page and core as the main build, so the measured current is the real system's current.
- Mode buttons on the page and single-key serial commands: `I` = Idle (Wi-Fi on, servo holding at 90°, no pings), `S` = Sweeping continuously, `P` = Servo peak (repeated full-range fast moves for a few seconds, so the DMM MAX mode can catch the peak), `D` = Demo cycle (sweep 25% of the time, idle 75%, configurable).
- Show on the page and on serial: current mode, time in mode (mm:ss), total uptime, number of sweeps completed, and whether a client is connected. Print a one-line status every 10 s, so the serial log doubles as a time record.
- A 60-second window timer, so 30 DMM readings over 60 s can be taken per trial and the user knows when to stop.
- Optional, off by default: battery voltage on an ADC pin through a divider (`BATT_ADC_PIN` and the divider ratio in `config.h`). If enabled, log the voltage too.
- README: the measurement steps and the pass rule from the spreadsheet. Usable capacity = 5000 mAh × 0.8. Max allowed average current = usable capacity ÷ 8 h = 500 mA. PASS when predicted runtime = usable capacity ÷ average current ≥ 8 h.

### E. Finish the docs

- `TESTING.md`: update the status column and add the pass criteria for every sketch.
- Each new test folder gets a `README.md` with: the requirement text, the step-by-step procedure, the pass criteria, and what the sketch shows on serial and on the page.
- `sonar_mapper/OPERATING_PROCEDURE.md`: check it matches the final page (button names, text, the Wi-Fi name and password).

### F. Final checks and summary

1. Run `sync_common` and show checksums for every shared tab in every sketch.
2. Compile every sketch if `arduino-cli` is available. Otherwise say so.
3. Final summary:
   - the final folder tree
   - pins for both sonars, and the servo
   - Wi-Fi name and password
   - every `// ASSUMPTION:` marker, with its file
   - what could not be verified without hardware, in priority order: servo direction, sensor angle offset, ECHO divider, second-sonar wiring, MG90S 3.3 V logic compatibility
   - what still needs a team decision (for example the 5 cm distance tolerance and the R2 slope threshold)

## Known gaps from phase 1 to check first

- Nothing has been compiled or run on hardware.
- The page has not been opened in a browser, and the JavaScript has not been syntax-checked.
- CSV header is written without spaces after the commas: `Trial,True Angle,True Distance (cm),...`. Confirm this is what the team wants.
- Distance tolerance `R1_DIST_TOL_CM` is 5 cm and `R1_DIST_IN_PASS` is 0 (pass uses angle only). Both need team confirmation.
- The object grouping compares each reading with the previous one, so a smoothly curved wall can form one long object. Check this on the bench.
