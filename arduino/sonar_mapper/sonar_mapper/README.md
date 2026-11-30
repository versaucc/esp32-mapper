<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# Sonar Mapper: main build

The final build used for every video. It sweeps one HC-SR04 ultrasonic sensor across 0° to 180° on an MG90S servo, serves a live polar map from its own Wi-Fi network, and lists the objects it finds with the nearest one highlighted.

Status: the code is written but **not yet compiled or tested on hardware**. See [Known limits](#known-limits).

## Hardware

| Part | Connection |
|---|---|
| ESP32-DevKitC (ESP32-WROOM-32) | Board `esp32:esp32:esp32` |
| MG90S servo | Signal to **GPIO 18**. Power and ground from the 5 V rail, grounds shared with the ESP32 |
| HC-SR04 sonar | VCC to 5 V, GND to GND, **TRIG to GPIO 26** |
| HC-SR04 ECHO | ECHO to a **1 kΩ** resistor, then to **GPIO 27**. From GPIO 27, a **2 kΩ** resistor to GND. This divides the 5 V echo to about 3.3 V |
| Power | 2S2P 18650 pack (about 5000 mAh, 6.0 to 8.4 V) through a buck converter to 5 V |

The ECHO divider is required. Without it, the 5 V echo can damage GPIO 27.

## Software

Arduino IDE with the ESP32 Arduino core. Install these from the Library Manager or by hand:

- **ESP32Servo**
- **AsyncTCP**, ESP32Async fork: https://github.com/ESP32Async/AsyncTCP
- **ESPAsyncWebServer**, ESP32Async fork: https://github.com/ESP32Async/ESPAsyncWebServer

Open `sonar_mapper.ino` from this folder. Every other `.h` and `.cpp` file here is part of the same sketch and is picked up automatically.

## Using it

1. Flash the sketch and open the Serial Monitor at 115200 baud. Expected output:

   ```
   Sonar Mapper  FW 2026.11.24-a  BUILD MAIN
   Homed at 90 deg
   Wi-Fi AP 'sonar-mapper' up, open http://192.168.4.1
   ```

2. On a phone or laptop, join the Wi-Fi network **sonar-mapper**. Password: **sonarmap123**.
3. Open **http://192.168.4.1** in a browser.
4. Check that the status pill says **live** and the footer shows the firmware version and `BUILD MAIN`.
5. Press **Start Sweep**. The sensor sweeps back and forth and the map fills in.
6. Read the **Nearest object** box for the distance and angle. Tap any point on the map to see its polar position.
7. Press **Stop** to return the sensor to 90°, or **Clear Map** to start again.

The step-by-step user procedure is in [OPERATING_PROCEDURE.md](OPERATING_PROCEDURE.md).

## The page

- **Controls:** Start Sweep, Stop, Clear Map, and Export readings CSV. Start is disabled while a sweep is running, and Stop is only enabled during a sweep.
- **Map:** polar grid with a 2 m radius, rings every 50 cm, and spokes every 30°. The sweep line follows the sensor. Recent readings fade after 4 s. Objects are drawn as circles with their distance. The nearest object is amber and larger.
- **Empty map:** shows "Press Start Sweep to map the room", or "Sweeping… no objects yet" during a sweep.
- **Nearest object:** the distance in large text, and the angle measured from the left edge of the map.
- **Objects table:** every object from the latest pass.
- **Latest readings table:** the last 15 readings, with "no echo" where the sensor got nothing back.
- **Status:** the header shows the sensor state (idle, sweeping, returning to 90°) and whether it is homed. The connection pill shows live or offline. The page reconnects automatically every 2 s.

The page is served by the ESP32 itself, so it needs no internet connection.

## How it works

1. **Homing:** at boot the servo moves to 90° and holds there. Everything is measured from this reference heading.
2. **Ranging:** at each 2° step, the sensor fires up to 3 pings, 20 ms apart. The reading is the median of the valid pings. Fewer than 2 valid pings counts as no echo. A timeout or a reading over 400 cm also counts as no echo, never as 0 cm.
3. **Objects:** after each 0° to 180° pass, consecutive readings within 10 cm of each other are grouped into one object. Its angle is the centre of the group and its distance is the group's median. Groups with fewer than 2 readings are dropped.
4. **Messages:** the ESP32 pushes JSON over a WebSocket at `/ws`. Each reading, each finished pass, and each status change is one message. The page sends commands back: `start`, `stop`, `home`, plus `test` and `clearance` in the test build.

## Configuration

All settings live in `config.h`. Change them there, not in the other tabs.

| Setting | Default | Meaning |
|---|---|---|
| `SONAR1_TRIG_PIN` / `SONAR1_ECHO_PIN` | 26 / 27 | Sonar pins |
| `SERVO_PIN` | 18 | Servo signal pin |
| `SWEEP_MIN_DEG` / `SWEEP_MAX_DEG` | 0 / 180 | Sweep range |
| `SWEEP_STEP_DEG` | 2 | Degrees per reading |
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

Two values are set per sketch in `sonar_mapper.ino`, not in `config.h`:

- `BUILD_NAME` is `"MAIN"`. It appears on serial and in the page footer.
- `TEST_PANEL_ENABLED` is `false`. The main build has no test tools. The R1 test sketch sets it to `true`.

To join an existing network instead of making its own, set `WIFI_USE_AP` to `false` and fill in `WIFI_STA_SSID` and `WIFI_STA_PASS`. The page is then at the address printed on serial.

`USE_DUMMY_DATA` is defined in `config.h`. Set it to `1` to show fake readings with no sonar or servo attached, which is useful for checking the page.

## Files

| File | Contents |
|---|---|
| `sonar_mapper.ino` | Setup and loop, plus the per-sketch identity values |
| `config.h` | All pins, limits, and tolerances |
| `sonar.h/.cpp` | Ultrasonic ranging, median of pings, dummy-data mode |
| `sweep.h/.cpp` | Servo control, homing, sweep and test state machine |
| `objects.h/.cpp` | Groups readings into objects |
| `tests.h/.cpp` | R1 test grading and serial CSV output |
| `web.h/.cpp` | Wi-Fi, WebSocket messages, and commands |
| `web_page.h` | The embedded web page (HTML, CSS, JavaScript) |
| `OPERATING_PROCEDURE.md` | One-page guide for a new user |

`config.h`, `sonar.*`, `objects.*`, `sweep.*`, `tests.*`, `web.*`, and `web_page.h` are **shared tabs**. They are copied unchanged into every test sketch by `sync_common.sh` or `sync_common.ps1` in the parent folder. Edit them only here, then run the sync script.

## Known limits

- **Speed:** each 2° step takes roughly 60 to 150 ms, depending on how far away the nearest surface is. One 0° to 180° pass takes several seconds.
- **Range:** the map shows 2 m. The sensor reads out to 4 m, and anything beyond 2 m is listed but not drawn.
- **Single sensor:** one HC-SR04 covers 0° to 180°. The 360° build with a second sensor is planned for a later stage.
- **Object grouping:** readings are compared with the previous reading, so a smoothly curving wall can form one long object. Check this on the bench.
- **Not yet verified:** the code has not been compiled, and the page has not been opened in a browser on hardware. Check these first:
  - servo direction
  - ECHO divider wiring
  - sensor angle offset from the servo centre
  - whether the MG90S is happy with the 3.3 V signal from GPIO 18

## Assumptions

These are marked `// ASSUMPTION:` in the code:

- A reading needs at least 2 valid pings out of 3 (`MIN_VALID_PINGS`).
- An object needs at least 2 consecutive readings (`OBJECT_MIN_SAMPLES`).
