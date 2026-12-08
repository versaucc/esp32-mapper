// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"

// Sets up sensors 1 to NUM_SONARS.
void sonarBegin();

// Median of up to PINGS_PER_READING pings from one sensor (1 or 2) at the current servo angle.
// Returns the distance in cm, or -1 for no echo.
int sonarMedianCm(int sensor, int angleDeg);

// Map angle (0 to 359) that a sensor's reading is drawn at, for a servo angle.
// Sensor 1 faces the servo angle. Sensor 2 faces the servo angle plus SONAR2_ANGLE_OFFSET_DEG.
float sonarMapAngle(int sensor, float servoDeg);
