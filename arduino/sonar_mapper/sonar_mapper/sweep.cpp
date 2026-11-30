// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <ESP32Servo.h>
#include "sweep.h"
#include "sonar.h"
#include "web.h"

enum class Mode { IDLE, CONTINUOUS, TEST, CLEARANCE, HOMING };

static Servo servo;
static Mode mode = Mode::IDLE;
static bool homed = false;
static int angleNow = HOME_DEG;
static unsigned long lastMoveMs = 0;
static unsigned long settleMs = HOME_SETTLE_MS;
static bool passActive = false;
static int passDir = +1;
static int stepIdx = 0;
static int passNumber = 0;
static int completedPasses = 0;
static Sample passBuf[NUM_STEPS];
static TestRequest activeTest;

static const char* modeName(Mode m) {
  switch (m) {
    case Mode::IDLE:       return "idle";
    case Mode::CONTINUOUS: return "sweeping";
    case Mode::TEST:       return "testing";
    case Mode::CLEARANCE:  return "clearance";
    case Mode::HOMING:     return "homing";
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

static void endPass() {
  passActive = false;
  static SweepObject objs[MAX_OBJECTS];
  int n = findObjects(passBuf, NUM_STEPS, objs, MAX_OBJECTS);
  completedPasses++;

  switch (mode) {
    case Mode::CONTINUOUS:
      webSendScan("sweep", passNumber, objs, n);
      beginPass(-passDir, Mode::CONTINUOUS, SWEEP_DWELL_MS);   // sweep back the other way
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

  int a = angleAt(stepIdx, passDir);
  int d = sonarMedianCm(a);
  passBuf[stepIdx].angle = a;
  passBuf[stepIdx].dist = d;
  webSendReading(passNumber, a, d, millis());

  if (stepIdx < NUM_STEPS - 1) {
    stepIdx++;
    moveTo(angleAt(stepIdx, passDir), SWEEP_DWELL_MS);
  } else {
    endPass();
  }
}

bool sweepStartContinuous() {
  if (mode != Mode::IDLE) return false;
  beginPass(+1, Mode::CONTINUOUS, HOME_SETTLE_MS);
  return true;
}

void sweepStop() {
  if (mode != Mode::CONTINUOUS) return;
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
