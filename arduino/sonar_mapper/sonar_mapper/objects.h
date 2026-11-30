// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"

struct Sample {
  int angle;   // degrees
  int dist;    // cm, -1 = no echo
};

struct SweepObject {
  float angle;   // center of the arc of readings
  int dist;      // median distance of the arc, cm
  int samples;   // number of readings in the arc
};

// Groups consecutive readings at similar distances into objects.
// Returns the number of objects written to out (at most maxOut).
int findObjects(const Sample* s, int n, SweepObject* out, int maxOut);
