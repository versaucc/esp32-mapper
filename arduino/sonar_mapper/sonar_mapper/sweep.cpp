// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <ESP32Servo.h>
#include "sweep.h"
#include "sonar.h"
#include "web.h"

// SWEEP is Start Sweep: SWEEP_PASSES passes that alternate direction, then home.
enum class Mode { IDLE, SWEEP, TEST, CLEARANCE, HOMING };

static Servo servo;
static Mode mode = Mode::IDLE;
static bool homed = false;
static int angleNow = HOME_DEG;
static unsigned long lastMoveMs = 0;
static unsigned long settleMs = HOME_SETTLE_MS;
static bool passActive = false;
static int passDir = +1;
static int stepIdx = 0;
static int passNumber = 0;        // every pass since boot; sweep numbers on the page
static int completedPasses = 0;
static int passInRun = 0;         // which pass of the current Start Sweep this is (1 to SWEEP_PASSES)
static Sample passBuf[MAX_SONARS][NUM_STEPS];   // one buffer per sensor; .angle is the servo angle
static TestRequest activeTest;

static const char* modeName(Mode m) {
  switch (m) {
    case Mode::IDLE:      return "idle";
    case Mode::SWEEP:     return "sweeping";
    case Mode::TEST:      return "testing";
    case Mode::CLEARANCE: return "clearance";
    case Mode::HOMING:    return "homing";
  }
  return "idle";
}

static void sendStatus() {
  webSendStatus(modeName(mode), angleNow, homed, completedPasses);
}

// dir +1 goes 0 -> 180, dir -1 goes 180 -> 0
static int angleAt(int idx, int dir) {
  return dir > 0 ? SWEEP_MIN_DEG + idx * SWEEP_STEP_DEG
                 : SWEEP_MAX_DEG - idx * SWEEP_STEP_DEG;
}

static void moveTo(int deg, unsigned long settle) {
  angleNow = deg;
  servo.write(deg);
  lastMoveMs = millis();
  settleMs = settle;
}

static bool settled() {
  return millis() - lastMoveMs >= settleMs;
}

static void beginPass(int dir, Mode m, unsigned long firstSettle) {
  bool changed = (mode != m);
  mode = m;
  passDir = dir;
  passNumber++;
  stepIdx = 0;
  passActive = true;
  moveTo(angleAt(0, dir), firstSettle);
  if (changed) sendStatus();
}

static void goHome() {
  passActive = false;
  mode = Mode::HOMING;
  moveTo(HOME_DEG, HOME_SETTLE_MS);
  sendStatus();
}

// Groups each sensor's samples into objects and merges them into one list.
// Sensor 2's servo angles are converted to map angles, so the list is in map coordinates.
// Objects that cross the 0/360 or 180 seams are split in two (known limit).
static int collectObjects(SweepObject* objs, int maxOut) {
  static SweepObject one[MAX_OBJECTS];
  int total = 0;
  for (int s = 0; s < NUM_SONARS; s++) {
    int n = findObjects(passBuf[s], NUM_STEPS, one, MAX_OBJECTS);
    for (int k = 0; k < n && total < maxOut; k++) {
      SweepObject o = one[k];
      o.sensor = s + 1;
      o.angle = sonarMapAngle(s + 1, o.angle);
      objs[total++] = o;
    }
  }
  return total;
}

static void endPass() {
  passActive = false;
  static SweepObject objs[MAX_SONARS * MAX_OBJECTS];
  int n = collectObjects(objs, MAX_SONARS * MAX_OBJECTS);
  completedPasses++;

  switch (mode) {
    case Mode::SWEEP:
      webSendScan("sweep", passNumber, objs, n);
      if (passInRun < SWEEP_PASSES) {
        passInRun++;
        beginPass(-passDir, Mode::SWEEP, SWEEP_DWELL_MS);   // next pass goes the other way
      } else {
        goHome();   // last pass done: back to 90 and stop
      }
      break;

    case Mode::TEST: {
      webSendScan("test", passNumber, objs, n);
      TestResult r = evaluateTest(activeTest, objs, n);
      webSendTestResult(r);
      printTestRow(r);
      goHome();
      break;
    }

    case Mode::CLEARANCE:
      webSendScan("clearance", passNumber, objs, n);
      printClearance(objs, n);
      goHome();
      break;

    default:
      goHome();
      break;
  }
}

void sweepBegin() {
  servo.setPeriodHertz(SERVO_HZ);
  servo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US);
  servo.write(HOME_DEG);
  delay(HOME_SETTLE_MS);
  angleNow = HOME_DEG;
  lastMoveMs = millis();
  homed = true;
  mode = Mode::IDLE;
}

void sweepLoop() {
  if (mode == Mode::HOMING) {
    if (settled()) {
      mode = Mode::IDLE;
      sendStatus();
    }
    return;
  }
  if (!passActive || !settled()) return;

  int servoDeg = angleAt(stepIdx, passDir);
  for (int s = 0; s < NUM_SONARS; s++) {
    if (s > 0) delay(SONAR_SWITCH_GAP_MS);   // sensor 1 has finished; let its echo die away
    int d = sonarMedianCm(s + 1, servoDeg);
    passBuf[s][stepIdx].angle = servoDeg;
    passBuf[s][stepIdx].dist = d;
    int mapDeg = (int)(sonarMapAngle(s + 1, (float)servoDeg) + 0.5f) % 360;
    webSendReading(passNumber, s + 1, mapDeg, servoDeg, d, millis());
  }

  if (stepIdx < NUM_STEPS - 1) {
    stepIdx++;
    moveTo(angleAt(stepIdx, passDir), SWEEP_DWELL_MS);
  } else {
    endPass();
  }
}

bool sweepStartSweep() {
  if (mode != Mode::IDLE) return false;
  passInRun = 1;
  beginPass(+1, Mode::SWEEP, HOME_SETTLE_MS);
  return true;
}

void sweepStop() {
  if (mode != Mode::SWEEP) return;   // works during either pass; the partial pass is dropped
  goHome();
}

bool sweepStartTest(const TestRequest& req) {
  if (mode != Mode::IDLE) return false;
  activeTest = req;
  beginPass(+1, Mode::TEST, HOME_SETTLE_MS);
  return true;
}

bool sweepStartClearance() {
  if (mode != Mode::IDLE) return false;
  beginPass(+1, Mode::CLEARANCE, HOME_SETTLE_MS);
  return true;
}

bool sweepGoHome() {
  if (mode != Mode::IDLE) return false;
  goHome();
  return true;
}

bool sweepIsIdle() { return mode == Mode::IDLE; }
int sweepAngle() { return angleNow; }
bool sweepHomed() { return homed; }
int sweepCompletedPasses() { return completedPasses; }
void sweepSendStatus() { sendStatus(); }
