// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"

struct Sample {
  int angle;   // servo angle, degrees
  int dist;    // cm, -1 = no echo
};

struct SweepObject {
  float angle;   // center of the arc of readings, map angle (0 to 359)
  int dist;      // median distance of the arc, cm
  int samples;   // number of readings in the arc
  int sensor;    // 1 or 2: which sensor saw it (set by the caller of findObjects)
};

// Groups consecutive readings at similar distances into objects.
// Angles come out in the same frame as the samples (servo angle). The caller converts them.
// Returns the number of objects written to out (at most maxOut).
int findObjects(const Sample* s, int n, SweepObject* out, int maxOut);
