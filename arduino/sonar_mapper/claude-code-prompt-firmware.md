I'm working on an ECE341E junior design project: a sonar mapper. An ESP32-DevKitC sweeps an HC-SR04 ultrasonic sensor on a servo, measures the distance to everything around it, and shows a live polar map on a web page the ESP32 hosts itself. We use the **Arduino IDE** (ESP32 Arduino core), not PlatformIO.

There are two sketches in this folder:

- `sonar_mapper.ino` is mostly the **web interface**: Wi-Fi with a password, HTTP server, and a polar grid page that currently draws **dummy data**. It works on an iPhone and a laptop. Treat its web UI, Wi-Fi setup and page design as the base to keep.
- `ARDUINO_IDE_CODE.ino` has the **sonar processing** (HC-SR04 trigger/echo, distance math) and some of the **Wi-Fi protocol**.

Your job is to merge them into a final build, and then make a separate standalone sketch for each verification test below.

## Step 0: Read first, then plan

1. Read both `.ino` files fully. Before editing anything, give me a short summary of: pins used, libraries used, Wi-Fi mode (AP or station, SSID/password), how the page gets data (polling, WebSocket, etc.), and anything in the two files that conflicts.
2. Do not delete or overwrite the two original files. Copy them into `originals/` (or work on a new git branch if this is a repo) so I can compare.
3. Then go ahead with the plan below. Where something is ambiguous, pick the most reasonable option, mark it with a `// ASSUMPTION:` comment, and list it in your final summary instead of stopping to ask.

## Hardware and constraints

- Board: ESP32-DevKitC (ESP32-WROOM-32), board `esp32:esp32:esp32` in Arduino IDE.
- Sonar: HC-SR04 on the 5 V rail. ECHO goes through a 1 kΩ / 2 kΩ divider to the ESP32. Use about a 30 ms echo timeout and 58 µs per cm (make the speed of sound a constant).
- Servo: MG90S-class hobby servo on the 5 V rail, driven with the `ESP32Servo` library, 500 to 2400 µs pulse.
- Power: 2S2P 18650 pack (about 5000 mAh, 6.0 to 8.4 V) through a buck converter to 5 V.
- Default pins, unless the existing code already uses different ones (keep the existing ones if so and tell me): servo GPIO18, sonar 1 TRIG GPIO26, sonar 1 ECHO GPIO27. A second sonar is needed for one test (see below): pick two free, safe GPIOs for it (not strapping or flash pins, ECHO must be input-capable) and tell me which.
- Keep the web stack the existing `sonar_mapper.ino` already uses. Don't switch libraries unless something can't work without it, and if you do, explain why.
- Every sketch must compile and run on its own: in the Arduino IDE each sketch has to be in a folder with the same name as its `.ino`.
- Course rule: any file containing generated code needs a comment at the top saying so, and each use of AI gets logged. Add that header comment to every file you create or change, and add an entry to `docs/ai-use-log.md` if that file exists (create it if not).

## Shared core (same code in every sketch)

All requirements must be shown "on exactly the same system, including any software", so the sonar, servo, sweep and web code must be identical across the main build and every test sketch.

- Put the shared logic in a few tabs (for example `config.h`, `sonar.h/.cpp`, `sweep.h/.cpp`, `web.h/.cpp`, `web_page.h` for the HTML).
- The master copy lives in the main sketch folder. Each test sketch gets an identical copy of those tabs plus its own `.ino`. Add a small `sync_common` script (both `sync_common.sh` and `sync_common.ps1`) that copies the shared tabs from the main sketch into every test sketch, so we never edit them in more than one place.
- One `config.h` holds all pins, sweep limits, step size, servo settle time, ping gap, max range, Wi-Fi name/password, and the test tolerances. No magic numbers elsewhere.
- Define `FW_VERSION` (for example `"2026.11.25-a"`) and `BUILD_NAME` (for example `"MAIN"`, `"TEST_R1"`). Print both on serial at boot and show both in the web page footer. Every test video starts by showing this footer.

### Core behaviour

- **Ranging:** median of 3 pings per angle, with a short gap between pings. Out-of-range or timeout readings count as "no echo", not as 0 cm.
- **Sweep:** step the servo across the configured range, wait for it to settle, take the reading, and send the point `{sweep, angle_deg, dist_cm, t_ms}` to the page.
- **Homing:** on startup, move the servo to 90° and hold it there. Treat this as the reference heading for all angles. Show "Homed at 90°" on the page.
- **Object detection:** the HC-SR04 beam is about 15° wide, so one narrow object shows up across several adjacent angles. Group consecutive readings at a similar distance (configurable tolerance, default 10 cm) into one object, and report the **center angle of that arc** and the median distance. This center-of-arc angle is what we compare against the floor protractor for the 5° requirement.
- **Web page:** replace the dummy data with real data, keeping the existing look. Add: Start Sweep / Stop / Clear Map buttons; detected objects drawn on the polar grid; a readout of polar coordinates (angle °, distance cm) for each object when tapped or hovered and in a list beside the map; the **nearest object highlighted** with its distance in large text. Keep the polar grid sized properly for at least 2 m.
- Keep the dummy-data mode behind a `#define USE_DUMMY_DATA 0` switch so the UI can still be demoed without hardware.

## Sketches to create

Create this layout (adjust names only if you have a good reason):

```
sonar_mapper/                 main final build (the one used for every video)
test_R1_accuracy_1sonar/      R1 bench test, one sonar
test_R1_accuracy_2sonar/      same test with two sonars (360° coverage)
test_R2_sweep_merge/          R2: full sweep, combine grids, repeat sweeps
test_R4_battery/              R4: current draw for battery life
TESTING.md                    table mapping each sketch to its requirement and pass criteria
sync_common.sh / .ps1
```

Each test sketch folder also gets a short `README.md` with: the requirement text, the step-by-step procedure, the pass criteria, and what the sketch shows on serial and on the page.

### 1. `sonar_mapper/` (main final build)

Everything above plus the R2 merge feature and the logging hooks the tests need, so the final videos can be shot on this one build. The test sketches are for development and dry runs; if the final build already does what a test sketch does, say so in `TESTING.md`.

Must support the R3 usability test without help: a new user turns the mapper on, joins the Wi-Fi, opens the page, presses Start Sweep, and can tell where the nearest object is and how far. Make the page self-explanatory (clear button labels, a one-line hint on the empty map such as "Press Start Sweep to map the room", connection status shown).

### 2. `test_R1_accuracy_1sonar/` (R1)

**Requirement R1:** The system will display on a web interface the distance to things around it with at least 5° accuracy and a range of at least 1.5 m.

**Procedure from our worksheet:**
1. Test bench with a drawn polar grid, 180° and at least 1.5 m of free space.
2. Sonar set at a range of heights above the ground (clearance test).
3. Cardboard panels from 0.1 m to 1 m placed at marked positions.
4. The page prints each object's polar position; verify it is within 5° of the measured value.
5. For each trial, record true angle, true distance, displayed angle, displayed distance, angle error = |displayed − true|, pass/fail.

**Trials (preload these on the page):**

| Trial | True angle | True distance |
|---|---|---|
| R1 | 0° | 50 cm |
| R2 | 0° | 150 cm |
| R3 | 90° | 50 cm |
| R4 | 90° | 150 cm |
| R5 | 180° | 50 cm |
| R6 | 180° | 150 cm |
| A1 | 30° | 100 cm |
| A2 | 60° | 100 cm |
| A3 | 90° | 100 cm |
| A4 | 120° | 100 cm |
| A5 | 150° | 100 cm |
| A6 | 180° | 100 cm |

**What the sketch should do:**
- One sonar, 0 to 180° sweep using the shared core.
- A "Test" panel on the page: pick the trial row, press Sweep, and the page fills in displayed angle and distance from the detected object closest to the expected position, computes angle error, and marks Pass when angle error ≤ 5° (`R1_ANGLE_TOL_DEG` in `config.h`). Also show distance error, with `R1_DIST_TOL_CM` defaulting to 5 cm and marked as a team decision to confirm.
- Allow editing the true angle/distance and adding extra rows.
- A "Clearance check" mode: sweep with nothing in front of the sensor and list any echoes inside 1.5 m, so we can tell if the sensor height picks up the floor. Show the sensor height we typed in alongside the result.
- Download the results table as CSV with the exact columns: `Trial, True Angle, True Distance (cm), Displayed Angle, Displayed Distance, Angle Error, Pass/Fail` (so we can paste into Google Sheets). Print the same CSV rows on serial.
- Overall result at the bottom: PASS only if every row passes and every target was detected (no misses).

### 3. `test_R1_accuracy_2sonar/` (two sonar modules)

Same as the one-sonar test, but with two HC-SR04s mounted back to back on the servo, so a 0 to 180° servo sweep covers the full 360°: sonar 1 covers 0 to 180°, sonar 2 reports at angle + 180°.
- Fire the two sensors alternately with a gap between them (configurable, default 30 ms) so one doesn't hear the other's ping.
- Make the second sensor's angle offset a constant (default 180°) so we can calibrate it.
- Show a per-sensor status on the page (readings OK / timeouts) and colour each sensor's points differently.
- Same trial table and CSV as test 2, plus the rear-facing trials at 210°, 270°, 330° at 100 cm.
- Pass criteria are the same as R1 for every row.

### 4. `test_R2_sweep_merge/` (R2: full sweep / combine grids)

**Requirement R2:** The system will combine 2 or more sweeps into a single map as long as the system is accurately informed where the new sweep is in relation to previous sweep(s).

**Procedure from our worksheet:**
1. Same bench as R1, expanded to the full 360°. Two objects of constant size.
2. Record the actual polar position of each object for each trial.
3. On startup the module runs a homing sequence so an initial angle (90°) is noted.
4. Run a single sweep; verify calculated positions are within the 5° tolerance.
5. Run a second, third and fourth sweep, verifying each.
6. Verify the angle error is not increasing with each sweep. Extra sweeps may be needed to show it stays in spec after hundreds or thousands of consecutive sweeps.

**What the sketch should do:**
- Use the 360° (two-sonar) configuration if `NUM_SONARS == 2`, else 0 to 180°. Make it a single config switch.
- Homing to 90° on startup, shown on the page and on serial.
- An "I moved the mapper" form: Δx (cm), Δy (cm), heading change (°). Each new sweep is transformed into the frame of sweep 1 and drawn on the same map in its own colour. Store the pose per sweep and show it.
- Let me enter the true position of the two reference objects once. After each sweep, show the detected position of each object (in the sweep-1 frame, both polar and x/y), its angle error and distance error, and pass/fail against the 5° tolerance.
- **Auto-repeat mode:** run N consecutive sweeps from the same spot without moving (N set on the page, allow up to at least 1000, with a Stop button). Log per sweep: sweep number, time, detected angle and distance of each object, errors. On the page show a small plot or table of angle error vs. sweep number, the max error so far, and the slope of a linear fit of angle error vs. sweep number. Pass when every sweep is within 5° and the slope is not meaningfully positive (show the value, and explain your threshold in the README).
- Watch for servo drift: after every sweep, return to the 90° home and allow re-homing from the page.
- Keep memory bounded on long runs (rolling buffer or summary stats on the ESP32, with the full log streamed to serial as CSV and downloadable from the page).
- CSV columns: `Sweep, Time (s), Pose dx (cm), Pose dy (cm), Pose heading (deg), Object, True Angle, True Distance (cm), Displayed Angle, Displayed Distance, Angle Error, Distance Error, Pass/Fail`.

### 5. `test_R4_battery/` (R4: battery life)

**Requirement R4:** Battery life of at least 8 hours of usage, used frequently over 8 hours without recharging or replacing the batteries.

**Procedure from our worksheet:** instead of running the pack flat, put a DMM between the buck converter and the downstream devices, measure the average current in each use mode, and extrapolate the runtime from the full-charge capacity. Our spreadsheet takes three trials per mode at pack voltages 8.4 V, 7.4 V and 6.4 V for: Idle (Wi-Fi on, phone connected), Sweeping (continuous, phone connected), and Servo start-up peak.

**What the sketch should do:**
- Same Wi-Fi, web page and core as the main build, so the current measured is the real system's current.
- Mode buttons on the page and single-key serial commands: `I` = Idle (Wi-Fi on, servo holding at 90°, no pings), `S` = Sweeping continuously, `P` = Servo peak (repeated full-range fast moves for a few seconds so the DMM MAX mode can catch the peak), `D` = Demo cycle (sweep 25% of the time, idle 75%, configurable).
- Show on the page and on serial: current mode, time in mode (mm:ss), total uptime, number of sweeps completed, and whether a client is connected. Print a one-line status every 10 s so the serial log doubles as a time record.
- A "60-second window" timer so we can take 30 DMM readings over 60 s per trial and know when to stop.
- Optional, off by default: battery voltage on an ADC pin through a divider (`BATT_ADC_PIN`, divider ratio in `config.h`). If enabled, log voltage too.
- README: the measurement steps, and the pass rule from our spreadsheet: usable capacity = 5000 mAh × 0.8; max allowed average current = usable capacity ÷ 8 h = 500 mA; PASS when predicted runtime = usable capacity ÷ average current ≥ 8 h.

### R3 (usability)

R3 is tested on the main build, so there is no separate sketch. In `TESTING.md`, list what the main build provides for each column of our R3 table: Connected, Started sweep, Recognize nearest object, Survey. Also draft a one-page user operating procedure (`sonar_mapper/OPERATING_PROCEDURE.md`): turn it on, join the Wi-Fi (name and password), open the address, press Start Sweep, read the map and nearest object. This is the only information a test user gets.

## When you're done

1. Compile every sketch for `esp32:esp32:esp32` with `arduino-cli` if it is installed, and fix all errors and warnings you reasonably can. If `arduino-cli` isn't available, say so and tell me which libraries to install in the Arduino IDE Library Manager.
2. Run `sync_common` once and confirm the shared tabs are identical in every sketch (show a checksum or diff).
3. Give me a summary with: the final folder tree; what came from each original file; pins for both sonars; Wi-Fi name and password; every `// ASSUMPTION:`; and anything you couldn't verify without hardware (servo direction, sensor angle offset, ECHO divider) that I should check first on the bench.
