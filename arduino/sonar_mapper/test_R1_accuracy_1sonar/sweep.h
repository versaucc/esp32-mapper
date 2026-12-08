// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#pragma once
#include "config.h"
#include "tests.h"

void sweepBegin();                              // attach servo, home to 90 degrees (once, at boot)
void sweepLoop();                               // call every loop()

bool sweepStartSweep();                         // Start Sweep: SWEEP_PASSES passes, then home; false if busy
void sweepStop();                               // Stop; discards the partial pass and goes home
bool sweepStartTest(const TestRequest& req);    // one 0-180 pass graded against a trial
bool sweepStartClearance();                     // one 0-180 pass, lists echoes inside CLEARANCE_RANGE_CM
bool sweepGoHome();                             // re-home to 90 degrees; false if busy

bool sweepIsIdle();
int sweepAngle();
bool sweepHomed();
int sweepCompletedPasses();
void sweepSendStatus();                         // push the current state to the page
