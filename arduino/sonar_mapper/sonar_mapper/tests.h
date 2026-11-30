// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"
#include "objects.h"

struct TestRequest {
  char trial[16];
  int trueAngle;
  int trueDist;
};

struct TestResult {
  char trial[16];
  int trueAngle;
  int trueDist;
  bool detected;
  float dispAngle;   // -1 when not detected
  int dispDist;      // -1 when not detected
  float angleErr;    // -1 when not detected
  int distErr;       // -1 when not detected
  bool pass;
};

// Picks the object closest to the expected position and grades it against the R1 tolerances.
TestResult evaluateTest(const TestRequest& req, const SweepObject* objs, int n);

void printTestHeader();                 // CSV header on serial
void printTestRow(const TestResult& r); // one CSV row on serial
void printClearance(const SweepObject* objs, int n);
