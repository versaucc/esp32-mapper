// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <math.h>
#include "sonar.h"

// Pins per sensor. Index 0 is sensor 1. Only the first NUM_SONARS entries are used.
static const int TRIG_PIN[MAX_SONARS] = {SONAR1_TRIG_PIN, SONAR2_TRIG_PIN};
static const int ECHO_PIN[MAX_SONARS] = {SONAR1_ECHO_PIN, SONAR2_ECHO_PIN};

void sonarBegin() {
  for (int i = 0; i < NUM_SONARS; i++) {
    pinMode(TRIG_PIN[i], OUTPUT);
    digitalWrite(TRIG_PIN[i], LOW);
    pinMode(ECHO_PIN[i], INPUT);
  }
}

float sonarMapAngle(int sensor, float servoDeg) {
  float a = servoDeg;
  if (sensor == 2) a += SONAR2_ANGLE_OFFSET_DEG;
  a = fmodf(a, 360.0f);
  if (a < 0.0f) a += 360.0f;
  return a;
}

#if USE_DUMMY_DATA
// Fake room, by map angle (the direction the sensor faces).
// Front (0 to 179): a curved wall at about 150 cm, one object at 60-75 degrees.
// Back (180 to 359): a flat wall at about 120 cm, one object at 240-255 degrees.
// Occasional no-echo.
static int dummyDistanceCm(int mapAngleDeg) {
  int d;
  if (mapAngleDeg < 180) {
    d = 150 + (int)(40.0f * sinf(mapAngleDeg * PI / 45.0f));
    if (mapAngleDeg >= 60 && mapAngleDeg <= 75) d = 70;
  } else {
    d = 120;
    if (mapAngleDeg >= 240 && mapAngleDeg <= 255) d = 60;
  }
  d += random(-2, 3);
  if (random(100) < 3) return -1;
  return d;
}
#endif

// One ping from sensor index i (0-based). Returns cm, or -1 for timeout or out of range.
static int pingOnce(int i) {
  digitalWrite(TRIG_PIN[i], LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN[i], LOW);

  unsigned long us = pulseIn(ECHO_PIN[i], HIGH, ECHO_TIMEOUT_US);  // 0 on timeout
  if (us == 0) return -1;

  int cm = (int)((us * SPEED_OF_SOUND_CM_PER_US) / 2.0f + 0.5f);  // round trip, so halve
  if (cm > MAX_RANGE_CM) return -1;
  return cm;
}

int sonarMedianCm(int sensor, int angleDeg) {
  if (sensor < 1 || sensor > NUM_SONARS) return -1;
#if USE_DUMMY_DATA
  int mapDeg = (int)(sonarMapAngle(sensor, (float)angleDeg) + 0.5f) % 360;
  return dummyDistanceCm(mapDeg);
#else
  (void)angleDeg;   // the servo is already at this angle
  int i = sensor - 1;
  int v[PINGS_PER_READING];
  int n = 0;
  for (int k = 0; k < PINGS_PER_READING; k++) {
    int c = pingOnce(i);
    if (c >= 0) v[n++] = c;
    if (k < PINGS_PER_READING - 1) delay(PING_GAP_MS);
  }
  if (n < MIN_VALID_PINGS) return -1;

  // insertion sort, then take the median of the valid pings
  for (int a = 1; a < n; a++) {
    int x = v[a];
    int j = a - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  if (n % 2 == 1) return v[n / 2];
  return (v[n / 2 - 1] + v[n / 2]) / 2;   // two valid pings: average them
#endif
}
