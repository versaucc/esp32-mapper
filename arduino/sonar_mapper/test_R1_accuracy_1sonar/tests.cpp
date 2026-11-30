// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "tests.h"

TestResult evaluateTest(const TestRequest& req, const SweepObject* objs, int n) {
  TestResult r;
  strncpy(r.trial, req.trial, sizeof(r.trial) - 1);
  r.trial[sizeof(r.trial) - 1] = 0;
  r.trueAngle = req.trueAngle;
  r.trueDist = req.trueDist;
  r.detected = false;
  r.dispAngle = -1;
  r.dispDist = -1;
  r.angleErr = -1;
  r.distErr = -1;
  r.pass = false;

  // expected position in x/y so "closest" means straight-line distance
  float tx = req.trueDist * cosf(req.trueAngle * DEG_TO_RAD);
  float ty = req.trueDist * sinf(req.trueAngle * DEG_TO_RAD);

  int best = -1;
  float bestGap = 1e9f;
  for (int i = 0; i < n; i++) {
    if (fabsf(objs[i].angle - req.trueAngle) > R1_MATCH_GATE_DEG) continue;
    float ox = objs[i].dist * cosf(objs[i].angle * DEG_TO_RAD);
    float oy = objs[i].dist * sinf(objs[i].angle * DEG_TO_RAD);
    float gap = hypotf(ox - tx, oy - ty);
    if (gap < bestGap) { bestGap = gap; best = i; }
  }
  if (best < 0) return r;   // miss

  r.detected = true;
  r.dispAngle = objs[best].angle;
  r.dispDist = objs[best].dist;
  r.angleErr = fabsf(r.dispAngle - req.trueAngle);
  r.distErr = abs(r.dispDist - req.trueDist);
  r.pass = (r.angleErr <= R1_ANGLE_TOL_DEG) &&
           (!R1_DIST_IN_PASS || r.distErr <= R1_DIST_TOL_CM);
  return r;
}

void printTestHeader() {
  Serial.println("Trial,True Angle,True Distance (cm),Displayed Angle,Displayed Distance,Angle Error,Pass/Fail");
}

void printTestRow(const TestResult& r) {
  if (r.detected) {
    Serial.printf("%s,%d,%d,%.1f,%d,%.1f,%s\n", r.trial, r.trueAngle, r.trueDist,
                  r.dispAngle, r.dispDist, r.angleErr, r.pass ? "PASS" : "FAIL");
  } else {
    Serial.printf("%s,%d,%d,,,,FAIL\n", r.trial, r.trueAngle, r.trueDist);
  }
}

void printClearance(const SweepObject* objs, int n) {
  int count = 0;
  for (int i = 0; i < n; i++) {
    if (objs[i].dist <= CLEARANCE_RANGE_CM) {
      Serial.printf("CLEARANCE,%.1f,%d\n", objs[i].angle, objs[i].dist);
      count++;
    }
  }
  if (count == 0) Serial.printf("CLEARANCE,none within %d cm\n", CLEARANCE_RANGE_CM);
}
