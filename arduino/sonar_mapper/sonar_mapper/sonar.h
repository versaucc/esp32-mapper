// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"

void sonarBegin();

// Median of up to PINGS_PER_READING pings at the current servo angle.
// Returns the distance in cm, or -1 for no echo.
int sonarMedianCm(int angleDeg);
