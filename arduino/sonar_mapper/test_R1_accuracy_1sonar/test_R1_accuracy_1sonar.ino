// Generated with Claude Code (AI-assisted). Review before use.
//
// R1 accuracy test, ONE sonar. Requirement R1: the system displays the distance to
// things around it with at least 5 degrees accuracy and a range of at least 1.5 m.
//
// Same core as sonar_mapper/ (copied by sync_common), plus the R1 test tools on the page.
// Procedure and pass criteria: see README.md in this folder.
//
// Serial: CSV rows are printed here for each trial, and CLEARANCE lines for the clearance check.

#include "config.h"
#include "sonar.h"
#include "sweep.h"
#include "tests.h"
#include "web.h"

// Per-sketch identity (see config.h). This sketch shows the R1 test tools.
const char* BUILD_NAME = "TEST_R1";
bool TEST_PANEL_ENABLED = true;
const int NUM_SONARS = 1;   // R1 is a one-sonar test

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
