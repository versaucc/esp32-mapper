# sonar-mapper

An ESP32 sweeps an HC-SR04 ultrasonic sensor across 0° to 180° on an MG90S servo.
It serves a live polar map from its own Wi-Fi network, so a phone or laptop only needs
a browser. The map shows the distance and angle of everything in front of the sensor,
with the nearest object highlighted.

ECE341E junior design project.

## How it works

```
HC-SR04 --(trig/echo)--> ESP32 --(Wi-Fi, WebSocket /ws)--> browser polar map
                           |
                  servo PWM (0 -> 180 -> 0, homes to 90)
```

The firmware sends each reading and each finished pass as JSON. For example:

```json
{"type": "reading", "sweep": 3, "angle": 90, "dist_cm": 142, "t": 123456}
```

`dist_cm` is `-1` when there is no echo or the object is beyond the sensor's range.

## Hardware

| Part | Connection |
| --- | --- |
| ESP32-DevKitC (ESP32-WROOM-32) | Board: ESP32 Dev Module in the Arduino IDE |
| HC-SR04 | VCC to 5 V, GND to GND, TRIG to GPIO 26 |
| HC-SR04 ECHO | ECHO to a 1 kΩ resistor, then to GPIO 27. From GPIO 27, a 2 kΩ resistor to GND |
| MG90S servo | Signal to GPIO 18. Power from the 5 V rail. Grounds shared with the ESP32 |
| Power | 2S2P 18650 pack (about 5000 mAh, 6.0 to 8.4 V) through a buck converter to 5 V |

The ECHO divider is required. The HC-SR04 outputs 5 V on ECHO, which the ESP32 pins
cannot take. The divider brings it to about 3.3 V. Share ground between the ESP32,
sensor, servo, and buck converter.

## Arduino IDE setup

Everything is built, uploaded, and tested with the **Arduino IDE** (2.x). No other build
tool is needed.

1. **Add the ESP32 board package.** In *File → Preferences → Additional boards manager
   URLs*, add:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
   Then in *Tools → Board → Boards Manager*, install **esp32** by Espressif Systems.
2. **Install the libraries.**
   - In *Tools → Manage Libraries*, install **ESP32Servo**.
   - Install the two ESP32Async forks from GitHub with *Sketch → Include Library → Add .ZIP
     Library*. Download each as a ZIP from:
     - https://github.com/ESP32Async/AsyncTCP
     - https://github.com/ESP32Async/ESPAsyncWebServer
3. **Select the board.** *Tools → Board → esp32 → ESP32 Dev Module*. Set the port to the
   ESP32 when it is connected by USB.
4. **Open a sketch.** Open the `.ino` file of the sketch you want (see below). The IDE
   opens the whole folder, so all the `.h` and `.cpp` tabs load with it.

## Operation: the main build

Open `arduino/sonar_mapper/sonar_mapper/sonar_mapper.ino`, then *Upload*.

1. Open the Serial Monitor at 115200 baud. It should print the firmware version, the
   build name `MAIN`, and "Homed at 90 deg".
2. Join the Wi-Fi network **sonar-mapper** (password **sonarmap123**).
3. Open **http://192.168.4.1** in a browser.
4. Press **Start Sweep**. Use **Stop** to return to 90°, and **Clear Map** to start again.

The step-by-step guide for a new user is in
[OPERATING_PROCEDURE.md](arduino/sonar_mapper/sonar_mapper/OPERATING_PROCEDURE.md).
The full main build is described in
[sonar_mapper/README.md](arduino/sonar_mapper/sonar_mapper/README.md).

## Testing: the R1 accuracy test

Open `arduino/sonar_mapper/test_R1_accuracy_1sonar/test_R1_accuracy_1sonar.ino` and upload
it the same way. This build shows the R1 test table on the page, with a clearance check
and a CSV download. Serial prints each trial's result as a CSV row.

The procedure and pass criteria are in
[test_R1_accuracy_1sonar/README.md](arduino/sonar_mapper/test_R1_accuracy_1sonar/README.md).
The full test list and status are in [TESTING.md](arduino/sonar_mapper/TESTING.md).

## Shared code

The core (`config.h`, `sonar.*`, `objects.*`, `sweep.*`, `tests.*`, `web.*`, `web_page.h`)
is the same in every sketch. **Edit it only in `arduino/sonar_mapper/sonar_mapper/`.**
Then copy it to the test sketches by running `sync_common.sh` (bash) or `sync_common.ps1`
(PowerShell), both in `arduino/sonar_mapper/`. Run the sync script before you upload a
test sketch.

## Repository layout

```
arduino/sonar_mapper/
  sonar_mapper/                 main build (the one used for the final videos)
  test_R1_accuracy_1sonar/      R1 accuracy test, one sonar
  originals/                    the two original sketches, kept for comparison (do not edit)
  sync_common.sh / .ps1         copy the shared core into the test sketches
  TESTING.md                    which sketch tests which requirement
  claude-code-prompt-*.md       prompts used to generate the firmware
mechanical/                     sensor and servo mounts (placeholder)
tests/                          bench test plan and logs
ai-use-log.md                   record of AI tool use (course requirement)
.github/                        PR template, task issue template, CI build
CONTRIBUTING.md                 branch and review workflow
```

## Status

The firmware is written but has **not yet been compiled or run on hardware**. Check these
first on the bench: servo direction, the ECHO divider, the sensor's angle offset from the
servo centre, and whether the MG90S is happy with the 3.3 V signal from GPIO 18.

## Team

Work is split by subsystem: `sonar`, `servo`, `net`, `web`, `mechanical`, `tests`.
Unfinished code is marked `TODO(<subsystem>)`. See [CONTRIBUTING.md](CONTRIBUTING.md) for
the branch and review workflow.

## License

MIT. See [LICENSE](LICENSE).
