// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/. sync_common.sh / .ps1 copy it into the test sketches.
#pragma once
#include <Arduino.h>

// ---- Per-sketch values, defined in each sketch's .ino file ----
extern const char* BUILD_NAME;    // "MAIN", "TEST_R1", ...
extern bool TEST_PANEL_ENABLED;   // true only in sketches that show the R1 test tools
extern const int NUM_SONARS;      // 1 or 2 HC-SR04 sensors (MAX_SONARS is the most any sketch can use)

// ---- Firmware ----
#define FW_VERSION "2026.12.07-b"  // ASSUMPTION: "a new letter" read as -b (the date changed, so -a is also possible)
#define USE_DUMMY_DATA 0          // 1 = fake sonar readings, to demo the page without hardware

// ---- Serial ----
const int SERIAL_BAUD = 115200;

// ---- Sonar: HC-SR04 ----
// ECHO is a 5 V output. Divider: ECHO -> 1 kOhm -> GPIO, GPIO -> 2 kOhm -> GND (about 3.3 V max).
const int MAX_SONARS = 2;           // array size for per-sensor data
const int SONAR1_TRIG_PIN = 26;
const int SONAR1_ECHO_PIN = 27;
const int SONAR2_TRIG_PIN = 32;     // sonar 2, used when NUM_SONARS is 2
const int SONAR2_ECHO_PIN = 33;     // sonar 2, used when NUM_SONARS is 2
const unsigned long ECHO_TIMEOUT_US = 30000UL;     // about 5 m round trip
const float SPEED_OF_SOUND_CM_PER_US = 0.0343f;    // 343 m/s, i.e. 58.3 us per cm round trip
const int MAX_RANGE_CM = 400;                      // readings beyond this count as no echo
const int PINGS_PER_READING = 3;                   // median of up to 3 pings per angle
const unsigned long PING_GAP_MS = 20;              // gap between pings
const int MIN_VALID_PINGS = 2;                     // ASSUMPTION: fewer valid pings than this = no echo
const unsigned long SONAR_SWITCH_GAP_MS = 30;      // wait between sensor 1 and sensor 2 at each step, so they don't hear each other
// Sonar 2 is mounted back to back with sonar 1, so it faces the servo angle plus this offset.
// ASSUMPTION: 180 degrees. Calibrate on the bench (see sonar_mapper/README.md).
const int SONAR2_ANGLE_OFFSET_DEG = 180;

// ---- Servo: MG90S ----
const int SERVO_PIN = 18;
const int SERVO_HZ = 50;
const int SERVO_MIN_US = 500;
const int SERVO_MAX_US = 2400;

// ---- Sweep ----
const int SWEEP_MIN_DEG = 0;
const int SWEEP_MAX_DEG = 180;
const int SWEEP_STEP_DEG = 2;
const int SWEEP_PASSES = 2;                         // Start Sweep: passes 0->180, 180->0, then home
const int HOME_DEG = 90;                            // reference heading, held when idle
const unsigned long SWEEP_DWELL_MS = 30;            // settle time before each reading
const unsigned long HOME_SETTLE_MS = 400;           // settle time for moves to home and for the first step
const int NUM_STEPS = (SWEEP_MAX_DEG - SWEEP_MIN_DEG) / SWEEP_STEP_DEG + 1;

// ---- Object detection ----
const int OBJECT_GROUP_TOL_CM = 10;                 // neighbouring readings within this distance form one object
const int OBJECT_MIN_SAMPLES = 2;                   // ASSUMPTION: an object needs at least 2 consecutive readings
const int MAX_OBJECTS = 16;                         // per sensor, per pass

// ---- Map and clearance ----
const int MAP_RANGE_CM = 200;                       // polar grid radius (2 m)
const int CLEARANCE_RANGE_CM = 150;                 // clearance check lists echoes inside this range

// ---- R1 test tolerances ----
const int R1_ANGLE_TOL_DEG = 5;                     // R1 requirement
const int R1_DIST_TOL_CM = 5;                       // TEAM DECISION: confirm this value
const int R1_DIST_IN_PASS = 0;                      // 0 = Pass uses angle only (worksheet); 1 = also needs distance
const int R1_MATCH_GATE_DEG = 30;                   // ASSUMPTION: an object only matches a trial within this angle

// ---- Wi-Fi (defaults from the original sonar_mapper.ino) ----
const bool WIFI_USE_AP = true;                      // true = ESP32 makes its own network
const char* const WIFI_AP_SSID = "sonar-mapper";
const char* const WIFI_AP_PASS = "sonarmap123";     // 8+ characters, or "" for open
const char* const WIFI_STA_SSID = "your-network";   // used only when WIFI_USE_AP is false
const char* const WIFI_STA_PASS = "your-password";
const unsigned long WIFI_STA_TIMEOUT_MS = 15000;
