<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# Sonar Mapper: main build

The final build used for every video. It has two HC-SR04 ultrasonic sensors mounted back to back on an MG90S servo. Start Sweep swings the servo from 0° to 180° and back once, so the two sensors cover the full 360°. The build serves a live polar map from its own Wi-Fi network, and lists the objects it finds with the nearest one highlighted.

Status: the code is written but **not yet compiled or tested on hardware**. See [Known limits](#known-limits).

## Hardware

| Part | Connection |
|---|---|
| ESP32-DevKitC (ESP32-WROOM-32) | Board `esp32:esp32:esp32` |
| MG90S servo | Signal to **GPIO 18**. Power and ground from the 5 V rail, grounds shared with the ESP32 |
| HC-SR04 sonar 1 (faces the servo angle) | VCC to 5 V, GND to GND, **TRIG to GPIO 26**. ECHO to a **1 kΩ** resistor, then to **GPIO 27**. From GPIO 27, a **2 kΩ** resistor to GND |
| HC-SR04 sonar 2 (faces the servo angle + 180°) | VCC to 5 V, GND to GND, **TRIG to GPIO 32**. ECHO to a **1 kΩ** resistor, then to **GPIO 33**. From GPIO 33, a **2 kΩ** resistor to GND. Same divider as sonar 1 |
| Power | 2S2P 18650 pack (about 5000 mAh, 6.0 to 8.4 V) through a buck converter to 5 V |

Mount the two sensors **back to back** on the servo horn. When the servo is at angle `a`, sonar 1 faces `a` and sonar 2 faces `a + 180°`. A 0° to 180° sweep therefore covers all 360°.

Both ECHO dividers are required. Without them, the 5 V echo can damage GPIO 27 or GPIO 33.

## Software

Arduino IDE with the ESP32 Arduino core. Install these from the Library Manager or by hand:

- **ESP32Servo**
- **AsyncTCP**, ESP32Async fork: https://github.com/ESP32Async/AsyncTCP
- **ESPAsyncWebServer**, ESP32Async fork: https://github.com/ESP32Async/ESPAsyncWebServer

Open `sonar_mapper.ino` from this folder. Every other `.h` and `.cpp` file here is part of the same sketch and is picked up automatically.

## Using it

1. Flash the sketch and open the Serial Monitor at 115200 baud. Expected output:

   ```
   Sonar Mapper  FW 2026.12.07-b  BUILD MAIN
   Homed at 90 deg
   Wi-Fi AP 'sonar-mapper' up, open http://192.168.4.1
   ```

2. On a phone or laptop, join the Wi-Fi network **sonar-mapper**. Password: **sonarmap123**.
3. Open **http://192.168.4.1** in a browser.
4. Check that the status pill says **live** and the footer shows the firmware version and `BUILD MAIN`.
5. Press **Start Sweep**. The servo sweeps forward (0° to 180°) and then back once (180° to 0°). It then returns to 90° and stops by itself. The map fills in with dots from both sensors.
6. Read the **Nearest object** box for the distance and angle. Tap an object to see its angle and distance, or tap any other point on the map to see its polar position.
7. Stop is optional. Press **Stop** to end a sweep early and return to 90°. Press **Clear Map** to start again.

The step-by-step user procedure is in [OPERATING_PROCEDURE.md](OPERATING_PROCEDURE.md).

## The page

- **Controls:** Start Sweep, Stop, Clear Map, and Export readings CSV. Start is disabled until the sweep has finished and the servo is back at 90°. Stop is only enabled during a sweep.
- **Map:** with two sensors, a full circle. Angles run counter-clockwise: 0° is on the right, 90° at the top, 180° on the left, and 270° at the bottom, so the map turns the same way as the servo. Rings every 50 cm out to 2 m, and spokes every 30°. Sensor 1 dots are green and sensor 2 dots are blue. A legend under the map says which is which. There is one sweep line per sensor, opposite each other. Recent readings fade after 4 s. Objects are drawn as circles with their distance, and the nearest object is amber and larger.
- **Empty map:** shows "Press Start Sweep to map the room", or "Sweeping… no objects yet" during a sweep.
- **Nearest object:** the distance in large text, and the angle measured counter-clockwise from the right edge of the map (0°). It considers objects from both sensors.
- **Objects table:** every object from the latest pass, from both sensors.
- **Latest readings table:** the last 15 readings, with the sensor number, the map angle, and the distance. "no echo" where the sensor got nothing back.
- **Sensor status:** one line per sensor with the readings received and the no-echo count. A dead or miswired sensor shows up here as a count that does not grow, or as no-echo on every reading.
- **Status:** the header shows the sensor state (idle, sweeping, returning to 90°) and whether it is homed. The connection pill shows live or offline. The page reconnects automatically every 2 s.

The page is served by the ESP32 itself, so it needs no internet connection.

## How it works

1. **Homing:** at boot the servo moves to 90° and holds there. Everything is measured from this reference heading.
2. **Sweep:** Start Sweep runs **two passes**. Pass 1 goes 0° to 180°, and pass 2 goes 180° to 0°. Each pass sends its own scan. After pass 2 the servo returns to 90° and goes idle. Stop during either pass discards the partial pass and returns to 90°.
3. **Ranging:** at each 2° step, sonar 1 is read first. The reading is the median of up to 3 pings, 20 ms apart. Fewer than 2 valid pings counts as no echo. Then the build waits 30 ms so one sensor does not hear the other's ping, and sonar 2 is read the same way. A timeout or a reading over 400 cm counts as no echo, never as 0 cm.
4. **Map angles:** sonar 1's reading is drawn at the servo angle. Sonar 2's reading is drawn at `(servo angle + 180) % 360`. The offset is `SONAR2_ANGLE_OFFSET_DEG` in `config.h`.
5. **Objects:** after each pass, the readings from each sensor are grouped separately. Consecutive readings within 10 cm of each other form one object. Its angle is the centre of the group and its distance is the group's median. Groups with fewer than 2 readings are dropped. Sonar 2's objects are converted to map angles, and both sensors' objects go out together in one `scan` message.
6. **Messages:** the ESP32 pushes JSON over a WebSocket at `/ws`. See [Messages](#messages).

## Messages

Each message is one JSON object in one WebSocket text frame.

```json
{"type":"hello","build":"MAIN","fw":"2026.12.07-b","test":false,"map_cm":200,"clearance_cm":150,"sonars":2,"offset2":180}
{"type":"status","state":"sweeping","angle":90,"homed":true,"sweep":3}
{"type":"reading","sweep":3,"sensor":2,"angle":270,"servo":90,"dist_cm":142,"t":123456}
{"type":"scan","kind":"sweep","sweep":3,"objects":[{"angle":75.0,"dist":70,"n":8,"sensor":1},{"angle":265.0,"dist":120,"n":6,"sensor":2}]}
```

- **`hello`** is sent when the page connects. `sonars` is the number of sensors (`NUM_SONARS`). `offset2` is the sonar 2 angle offset.
- **`reading`** is sent for each step and each sensor. `sensor` is 1 or 2. `angle` is the map angle (0 to 359), which is where the dot is drawn. `servo` is the raw servo angle, which the sweep line uses. `dist_cm` is `-1` for no echo.
- **`scan`** is sent after each pass. `kind` is `sweep`, `test`, or `clearance`. Each object has `sensor`.
- **`status`** is sent when the state changes.

The page sends `start`, `stop`, and `home` commands. The test build also accepts `test` and `clearance`.

## Configuration

All settings live in `config.h`. Change them there, not in the other tabs.

| Setting | Default | Meaning |
|---|---|---|
| `SONAR1_TRIG_PIN` / `SONAR1_ECHO_PIN` | 26 / 27 | Sonar 1 pins |
| `SONAR2_TRIG_PIN` / `SONAR2_ECHO_PIN` | 32 / 33 | Sonar 2 pins (used when `NUM_SONARS` is 2) |
| `MAX_SONARS` | 2 | Array size for per-sensor data. Sketches use 1 or 2 |
| `SONAR2_ANGLE_OFFSET_DEG` | 180 | Sonar 2 faces the servo angle plus this. Calibrate on the bench |
| `SONAR_SWITCH_GAP_MS` | 30 | Wait between reading sonar 1 and sonar 2 at each step |
| `SERVO_PIN` | 18 | Servo signal pin |
| `SWEEP_MIN_DEG` / `SWEEP_MAX_DEG` | 0 / 180 | Sweep range |
| `SWEEP_STEP_DEG` | 2 | Degrees per reading |
| `SWEEP_PASSES` | 2 | Passes in one Start Sweep (forward, then back) |
| `HOME_DEG` | 90 | Reference heading |
| `SWEEP_DWELL_MS` | 30 | Settle time before each reading |
| `HOME_SETTLE_MS` | 400 | Settle time for moves to home and for the first step |
| `PINGS_PER_READING` / `PING_GAP_MS` | 3 / 20 | Median ranging |
| `MAX_RANGE_CM` | 400 | Readings beyond this are no echo |
| `OBJECT_GROUP_TOL_CM` | 10 | Distance tolerance for grouping readings |
| `OBJECT_MIN_SAMPLES` | 2 | Fewest readings that make an object |
| `MAP_RANGE_CM` | 200 | Radius of the polar grid |
| `WIFI_USE_AP` | true | `true`: the ESP32 makes its own network. `false`: it joins `WIFI_STA_SSID` |
| `WIFI_AP_SSID` / `WIFI_AP_PASS` | sonar-mapper / sonarmap123 | Access point name and password (8+ characters, or `""` for open) |

Three values are set per sketch in `sonar_mapper.ino`, not in `config.h`:

- `BUILD_NAME` is `"MAIN"`. It appears on serial and in the page footer.
- `TEST_PANEL_ENABLED` is `false`. The main build has no test tools. The R1 test sketch sets it to `true`.
- `NUM_SONARS` is `2`. The R1 test sketch sets it to `1`.

To join an existing network instead of making its own, set `WIFI_USE_AP` to `false` and fill in `WIFI_STA_SSID` and `WIFI_STA_PASS`. The page is then at the address printed on serial.

`USE_DUMMY_DATA` is defined in `config.h`. Set it to `1` to show fake readings with no sonar or servo attached, which is useful for checking the page. The fake room has a curved wall at about 150 cm in front, and a flat wall at about 120 cm behind, with one object in each half.

### Calibrating sonar 2

Sonar 2 is assumed to face exactly opposite sonar 1 (180°). On the bench, put one object in front of the mapper and one behind it, and check where each one appears on the map. If sonar 2's objects are off by a fixed angle, change `SONAR2_ANGLE_OFFSET_DEG` and re-test. If they are mirrored, check the servo direction first.

## Files

| File | Contents |
|---|---|
| `sonar_mapper.ino` | Setup and loop, plus the per-sketch identity values |
| `config.h` | All pins, limits, and tolerances |
| `sonar.h/.cpp` | Ultrasonic ranging for each sensor, median of pings, map angles, dummy-data mode |
| `sweep.h/.cpp` | Servo control, homing, two-pass sweep, and test state machine |
| `objects.h/.cpp` | Groups readings into objects |
| `tests.h/.cpp` | R1 test grading and serial CSV output |
| `web.h/.cpp` | Wi-Fi, WebSocket messages, and commands |
| `web_page.h` | The embedded web page (HTML, CSS, JavaScript) |
| `OPERATING_PROCEDURE.md` | One-page guide for a new user |

`config.h`, `sonar.*`, `objects.*`, `sweep.*`, `tests.*`, `web.*`, and `web_page.h` are **shared tabs**. They are copied unchanged into every test sketch by `sync_common.sh` or `sync_common.ps1` in the parent folder. Edit them only here, then run the sync script.

## Known limits

- **Speed:** the 30 ms switch gap and the second sensor's ping make each 2° step slower than with one sensor. Estimate: about 0.15 to 0.3 s per step, so one full Start Sweep (two passes) takes roughly 30 to 60 s. This has not been measured on hardware.
- **Seams:** each sensor groups its own readings, so an object that crosses the 0°/360° seam or the 180° seam is shown as two objects, one on each side of the seam. Merging them is not done.
- **Both sensors share one servo:** the sensors read at the same servo angle, so the servo does not move between their two readings. Each pass covers the full 360° once. The second pass re-measures the same directions in reverse order, so every direction is looked at twice per Start Sweep. This doubles the sweep time.
- **Crosstalk:** the 30 ms gap is a guess. If sonar 2 still picks up sonar 1's ping (for example, extra echoes at the same angle), increase `SONAR_SWITCH_GAP_MS`.
- **Range:** the map shows 2 m. The sensor reads out to 4 m, and anything beyond 2 m is listed but not drawn.
- **Object grouping:** readings are compared with the previous reading, so a smoothly curving wall can form one long object. Check this on the bench.
- **Not yet verified:** the code has not been compiled, and the page has not been opened in a browser on hardware. Check these first, in this order:
  - sonar 2 ECHO divider wiring
  - which way sonar 2 faces relative to the map (is the 180° offset right, or does the servo direction flip it)
  - crosstalk between the two sensors at the 30 ms gap
  - that the sweep stops at 90° after the second pass
  - servo direction, and whether the MG90S is happy with the 3.3 V signal from GPIO 18

## Assumptions

These are marked `// ASSUMPTION:` in the code:

- A reading needs at least 2 valid pings out of 3 (`MIN_VALID_PINGS`).
- An object needs at least 2 consecutive readings (`OBJECT_MIN_SAMPLES`).
- Sonar 2 faces 180° from sonar 1 (`SONAR2_ANGLE_OFFSET_DEG`). Calibrate on the bench.
- The firmware version letter (`FW_VERSION`) is `-b`.
- The full-circle map is drawn on a 600 px tall canvas (`fullHeightPx` in `web_page.h`).
- A tap on empty map space shows its polar position (`showTip` in `web_page.h`).
- A rising servo angle is a counter-clockwise turn seen from above, so the map draws angles counter-clockwise (`polarToXY` in `web_page.h`). If the bench shows the map mirrored, flip the sign there.
