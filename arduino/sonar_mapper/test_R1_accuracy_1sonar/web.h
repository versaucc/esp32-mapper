// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"
#include "objects.h"
#include "tests.h"

void webBegin();    // Wi-Fi, WebSocket and HTTP server
void webLoop();

// mapAngle is the map angle (0 to 359); servoAngle is the raw servo angle.
void webSendReading(int sweep, int sensor, int mapAngle, int servoAngle, int dist, unsigned long t);
void webSendScan(const char* kind, int sweep, const SweepObject* objs, int n);
void webSendStatus(const char* state, int angle, bool homed, int sweep);
void webSendTestResult(const TestResult& r);
void webSendError(const char* msg);
