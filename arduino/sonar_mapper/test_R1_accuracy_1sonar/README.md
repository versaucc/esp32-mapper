<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# R1 accuracy test, one sonar (`test_R1_accuracy_1sonar`)

## Requirement R1

The system will display on a web interface the distance to things around it with at least 5° accuracy and a range of at least 1.5 m.

## Setup

- Hardware: ESP32-DevKitC, MG90S servo on GPIO 18, HC-SR04 on TRIG GPIO 26 / ECHO GPIO 27 through the 1 kΩ / 2 kΩ divider. Sensor on the 5 V rail.
- Bench: drawn polar grid, 180° and at least 1.5 m of free space in front of the sensor.
- Sensor mounted at the height you will type into the clearance check.
- Libraries: ESP32Servo, AsyncTCP (ESP32Async), ESPAsyncWebServer (ESP32Async). Board `esp32:esp32:esp32`.
- Open `test_R1_accuracy_1sonar.ino` in the Arduino IDE. The shared tabs are already in this folder.

## Procedure (from the worksheet)

1. Power the mapper. Serial prints `FW ... BUILD TEST_R1` and `Homed at 90 deg`.
2. Join Wi-Fi `sonar-mapper` (password `sonarmap123`) and open `http://192.168.4.1`. Check that the footer shows the firmware version and `TEST_R1`.
3. **Clearance check:** remove everything in front of the sensor. Type the sensor height in cm. Press **Run clearance check**. Any echo inside 150 cm is listed with its height. If the floor is picked up, raise the sensor and repeat.
4. Place a cardboard panel (0.1 m to 1 m) at the first trial position, measured from the sensor centre.
5. In the **Test tools** table, check the true angle and true distance for the row. Press **Run**. The row fills in with the displayed angle, distance, angle error and Pass/Fail.
6. Repeat for every row. Use **Add row** for extra positions, and edit the true angle or distance if the panel is placed somewhere else. Editing a row clears its result, so run it again.
7. Press **Download CSV** and open the file in Google Sheets.

### Preloaded trials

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

## Pass criteria

- **Per row:** the object closest to the expected position is found, and its angle error `|displayed − true|` is 5° or less (`R1_ANGLE_TOL_DEG` in `config.h`). A miss (no object near the expected angle) is a FAIL.
- **Distance:** the distance error is shown on the page and in the CSV, but it does not affect Pass by default. `R1_DIST_IN_PASS` in `config.h` is 0. `R1_DIST_TOL_CM` is 5 cm, which is a team decision to confirm.
- **Overall:** PASS only if every row has been run, every row passes, and every target was detected. The page shows INCOMPLETE until all rows have been run.

## Output

- **Page:** the trial table, overall result, clearance result with the typed height, and the CSV download.
- **CSV columns:** `Trial,True Angle,True Distance (cm),Displayed Angle,Displayed Distance,Angle Error,Pass/Fail`. Rows that were never run download as `NOT RUN`.
- **Serial:** the header at boot, then one CSV row per finished trial in the same format, and `CLEARANCE,<angle>,<cm>` lines for the clearance check.

## Assumptions

- `// ASSUMPTION:` markers are in `config.h` and `tests.cpp`. The main ones: a match needs an object within 30° of the expected angle, a pass needs 2 or more valid pings, and an object needs 2 or more consecutive readings.
- The CSV header uses the exact column names with no spaces after the commas.
- The team still needs to confirm the distance tolerance (5 cm).

## Known limits

- Each trial takes one 0°–180° pass. With 3 pings per 2° step, a full pass usually takes several seconds and can take longer if there are many timeouts.
- The code is not compiled yet. `arduino-cli` is not installed on the build machine. Check it with the IDE before the bench test.
