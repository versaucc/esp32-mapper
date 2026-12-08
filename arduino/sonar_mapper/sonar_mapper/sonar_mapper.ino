// Generated with Claude Code (AI-assisted). Review before use.
//
// Sonar Mapper: MAIN build (the one used for the final videos).
//
// Board:     ESP32 Dev Module (ESP32-DevKitC / ESP32-WROOM-32), ESP32 Arduino core
// Libraries: ESP32Servo, AsyncTCP (ESP32Async fork), ESPAsyncWebServer (ESP32Async fork)
// Wiring:    sonar 1: HC-SR04 VCC -> 5 V, GND -> GND, TRIG -> GPIO 26,
//            ECHO -> 1 kOhm -> GPIO 27, GPIO 27 -> 2 kOhm -> GND
//            sonar 2: same, TRIG -> GPIO 32, ECHO -> 1 kOhm -> GPIO 33, GPIO 33 -> 2 kOhm -> GND
//            Sonars are mounted back to back on the servo horn (sonar 2 faces angle + 180)
//            MG90S signal -> GPIO 18, servo power from the 5 V rail, grounds shared
// Use:       join Wi-Fi "sonar-mapper" (password sonarmap123), open http://192.168.4.1
//
// Shared tabs (config.h, sonar.*, objects.*, sweep.*, tests.*, web.*, web_page.h) live in
// this folder and are copied unchanged into every test sketch by sync_common.

#include "config.h"
#include "sonar.h"
#include "sweep.h"
#include "tests.h"
#include "web.h"

// Per-sketch identity (see config.h). The main build has no test tools and two sonars.
const char* BUILD_NAME = "MAIN";
bool TEST_PANEL_ENABLED = false;
const int NUM_SONARS = 2;

void setup() {
  Serial.begin(SERIAL_BAUD);
  Serial.printf("Sonar Mapper  FW %s  BUILD %s\n", FW_VERSION, BUILD_NAME);

  sonarBegin();
  sweepBegin();
  Serial.printf("Homed at %d deg\n", HOME_DEG);

  if (TEST_PANEL_ENABLED) printTestHeader();
  webBegin();
}

void loop() {
  sweepLoop();
  webLoop();
}
