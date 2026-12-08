# Prompt: second sonar and a forward-and-back sweep

I'm working on an ECE341E junior design project: a sonar mapper. An ESP32-DevKitC sweeps an MG90S servo carrying HC-SR04 ultrasonic sensors, measures the distance to everything around it, and serves a live polar map from its own Wi-Fi. We use the **Arduino IDE** (ESP32 Arduino core), not PlatformIO.

The repo is `esp32-mapper`. The firmware lives in `arduino/sonar_mapper/`. The main build is `arduino/sonar_mapper/sonar_mapper/sonar_mapper.ino` plus its shared tabs (`config.h`, `sonar.*`, `objects.*`, `sweep.*`, `tests.*`, `web.*`, `web_page.h`). `test_R1_accuracy_1sonar/` holds identical copies of those tabs, kept in step by `sync_common.sh` / `sync_common.ps1`.

Your job is two changes to the main build:

1. **Support the second HC-SR04** so the mapper covers 360°.
2. **Change the sweep** so Start Sweep goes forward once, back once, then stops.

## Step 0: Read first, then plan

1. Read `TESTING.md`, `claude-code-prompt-firmware-phase2.md`, `sonar_mapper/README.md` and every file in `sonar_mapper/` fully. Before editing anything, give me a short summary of: how `sonar.cpp` pings today (it is hard-wired to `SONAR1_*`), how the sweep state machine in `sweep.cpp` runs a pass and what `endPass()` does in each mode, which WebSocket messages the page receives, and how `web_page.h` maps an angle onto the canvas.
2. Work on a new git branch named `dual-sensor-sweep`. Don't commit or push. Leave the changes in the working tree for me to review.
3. Where something is ambiguous, pick the most reasonable option, mark it with a `// ASSUMPTION:` comment, and list it in your final summary instead of stopping to ask.

## Rules that still apply

- The shared core is identical in every sketch. Edit it only in `sonar_mapper/`, then run `sync_common` and confirm with checksums that every copy matches. Never edit a copy by hand.
- Each sketch lives in a folder with the same name as its `.ino`.
- Per-sketch values go in that sketch's `.ino` (like `BUILD_NAME` and `TEST_PANEL_ENABLED`). Everything else goes in `config.h`. No magic numbers in the shared tabs.
- Put the header comment `// Generated with Claude Code (AI-assisted). Review before use.` at the top of every file you create or change (`<!-- ... -->` in Markdown).
- Add one row for this session to `ai-use-log.md` in the repo root. Create it if it doesn't exist.
- Keep the web stack (ESPAsyncWebServer + WebSocket). Don't add libraries.
- Don't change anything in `originals/`.
- `test_R1_accuracy_1sonar/` must keep working exactly as it does now: one sonar, one 0° to 180° pass per test, same page, same CSV.

## Hardware (decided)

- Board: ESP32-DevKitC (ESP32-WROOM-32), `esp32:esp32:esp32`.
- Servo: MG90S on GPIO 18, 50 Hz, 500 to 2400 µs.
- Sonar 1: HC-SR04, TRIG GPIO 26, ECHO GPIO 27, ECHO through a 1 kΩ / 2 kΩ divider, sensor on the 5 V rail.
- Sonar 2: HC-SR04, TRIG GPIO 32, ECHO GPIO 33 (already reserved in `config.h` as `SONAR2_TRIG_PIN` / `SONAR2_ECHO_PIN`), same 1 kΩ / 2 kΩ divider on ECHO, same 5 V rail.
- The two sensors are mounted **back to back** on the servo horn. When the servo is at angle `a`, sonar 1 faces `a` and sonar 2 faces `a + 180°`. A 0° to 180° servo sweep therefore covers the full 360°.

## Change 1: second sonar

### Firmware

- Add a per-sketch `NUM_SONARS` (1 or 2), declared `extern` in `config.h` and defined in each `.ino`, the same way `TEST_PANEL_ENABLED` is. The main build sets 2. `test_R1_accuracy_1sonar.ino` sets 1. Size any arrays with a `MAX_SONARS` constant (2) in `config.h` so nothing depends on the per-sketch value at compile time.
- Generalise `sonar.*` to take a sensor index: `sonarBegin()` sets up every sensor up to `NUM_SONARS`, and `sonarMedianCm(sensor, angleDeg)` pings the chosen sensor. Keep the median, `MIN_VALID_PINGS`, timeout and "no echo = -1" rules exactly as they are. With `NUM_SONARS = 1` the behaviour must be identical to today.
- At each servo step, read sonar 1, wait `SONAR_SWITCH_GAP_MS` (new constant in `config.h`, default 30 ms) so one sensor doesn't hear the other's ping, then read sonar 2.
- Add `SONAR2_ANGLE_OFFSET_DEG` to `config.h` (default 180) so we can calibrate the mount. The map angle for sonar 2 is `(servoAngle + SONAR2_ANGLE_OFFSET_DEG) % 360`. Sonar 1's map angle is the servo angle.
- Keep a sample buffer per sensor for each pass. Run `findObjects()` on each sensor's buffer separately, convert sonar 2's object angles to map angles, and send all objects together in one `scan` message. Objects that straddle the seams at 0°/360° and 180° will split into two. Note this as a known limit unless the merge is simple and safe.
- Dummy data (`USE_DUMMY_DATA 1`) should produce readings for sonar 2 as well (for example a wall at about 120 cm behind the mapper with one object), so the page can be checked with no hardware.

### Messages

- `reading` gains a `"sensor"` field (1 or 2) and its `"angle"` becomes the map angle (0 to 359). Add `"servo"` with the raw servo angle, which the sweep line uses.
- `scan` objects gain `"sensor"`.
- `hello` gains `"sonars"` (the value of `NUM_SONARS`) and `"offset2"` (`SONAR2_ANGLE_OFFSET_DEG`).
- Update the JSON example in the root `README.md`.

### Page (`web_page.h`)

- When `hello.sonars` is 2, draw the polar grid as a **full circle**: 0° on the left, 90° at the top, 180° on the right, 270° at the bottom, rings every 50 cm out to 2 m, spokes every 30°. When it is 1, keep the current half circle exactly as it is.
- Colour each sensor's reading dots differently and say which is which in a small legend.
- Draw two opposite sweep lines (servo angle and servo angle + offset) when there are two sensors.
- Add a per-sensor status line: readings received and no-echo count for each sensor, so a dead or miswired sensor is obvious.
- Add a `sensor` column to the Latest readings table and to the readings CSV (`time_iso,esp_t_ms,sensor,angle_deg,dist_cm`).
- The Nearest object box and the objects table consider objects from both sensors. Keep the tap-for-polar-position tooltip working on the full circle (fix `xyToPolar` so it returns 0 to 360).
- Keep the R1 test panel and its CSV untouched. It only appears in the one-sonar test build.

## Change 2: forward once, back once, then stop

Today `Start Sweep` runs `Mode::CONTINUOUS`: `endPass()` starts another pass in the opposite direction forever until Stop.

- Make Start Sweep run exactly **two passes**: 0° → 180°, then 180° → 0°. After the second pass, send its `scan`, return to the 90° home (`HOMING` state, "returning to 90°" on the page) and go idle. Start Sweep becomes available again.
- Each pass still sends its own `scan` and counts as one completed pass. Sweep numbers on the page keep counting up.
- Stop still works during either pass: it discards the partial pass and goes home.
- Rename the mode to match what it does now (for example `Mode::SWEEP` with a pass counter), and update the state label, button logic and any comments that say "continuous".
- **Test and clearance modes are unchanged**: one 0° → 180° pass, then home.
- Put the number of passes in `config.h` as `SWEEP_PASSES` (default 2) so it stays a single setting.

## Docs

- `sonar_mapper/README.md`: hardware table with sonar 2 wiring and the divider, the new config values, the new messages, the 360° map, and "Start Sweep sweeps forward and back once, then returns to 90°". Update Known limits (seams, both sensors share one servo, the 30 ms switch gap makes each step slower).
- `sonar_mapper/OPERATING_PROCEDURE.md`: step 5 says the sensor "turns from one side to the other". Change it to say it sweeps across and back once and then stops on its own. Step 7 (Stop) becomes optional.
- Root `README.md`: the overview and diagram say 0° to 180° and `0 -> 180 -> 0`. Update them for two sensors and one forward-and-back sweep.
- `TESTING.md`: note that the main build now runs two sonars, and that `test_R1_accuracy_1sonar` still uses one.
- Bump `FW_VERSION` in `config.h` to today's date with a new letter.

## When you're done

1. If `arduino-cli` is installed, install the `esp32:esp32` core and the three libraries (ESP32Servo, AsyncTCP ESP32Async fork, ESPAsyncWebServer ESP32Async fork), then compile `sonar_mapper/` and `test_R1_accuracy_1sonar/` for `esp32:esp32:esp32` and fix every error and warning you reasonably can. If it isn't installed, say so and review the changed files by hand for compile errors: `extern` declarations that match their definitions, `const` linkage, array sizes, and the new function signatures at every call site.
2. Extract the JavaScript (the script element) from `web_page.h` and syntax-check it with Node if Node is installed.
3. Run `sync_common` and show checksums for every shared tab in both sketches.
4. Give me a summary with:
   - every file changed, one line each
   - pins for both sonars and the servo
   - the new `config.h` values and their defaults
   - the new message fields
   - every `// ASSUMPTION:` marker, with its file
   - what to check first on the bench, in this order: sonar 2 ECHO divider wiring, which way sonar 2 faces relative to the map (is 180° offset right, or does the servo direction flip it), crosstalk between the sensors at the 30 ms gap, and that the sweep really stops at 90° after the return pass
