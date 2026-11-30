// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <math.h>
#include "sonar.h"

void sonarBegin() {
  pinMode(SONAR1_TRIG_PIN, OUTPUT);
  digitalWrite(SONAR1_TRIG_PIN, LOW);
  pinMode(SONAR1_ECHO_PIN, INPUT);
}

#if USE_DUMMY_DATA
// Fake room: a curved wall at about 150 cm, one object at 60-75 degrees, occasional no-echo.
static int dummyDistanceCm(int angleDeg) {
  int d = 150 + (int)(40.0f * sinf(angleDeg * PI / 45.0f));
  if (angleDeg >= 60 && angleDeg <= 75) d = 70;
  d += random(-2, 3);
  if (random(100) < 3) return -1;
  return d;
}
#endif

// One ping. Returns cm, or -1 for timeout or out of range.
static int pingOnce() {
  digitalWrite(SONAR1_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(SONAR1_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(SONAR1_TRIG_PIN, LOW);

  unsigned long us = pulseIn(SONAR1_ECHO_PIN, HIGH, ECHO_TIMEOUT_US);  // 0 on timeout
  if (us == 0) return -1;

  int cm = (int)((us * SPEED_OF_SOUND_CM_PER_US) / 2.0f + 0.5f);  // round trip, so halve
  if (cm > MAX_RANGE_CM) return -1;
  return cm;
}

int sonarMedianCm(int angleDeg) {
#if USE_DUMMY_DATA
  return dummyDistanceCm(angleDeg);
#else
  (void)angleDeg;
  int v[PINGS_PER_READING];
  int n = 0;
  for (int k = 0; k < PINGS_PER_READING; k++) {
    int c = pingOnce();
    if (c >= 0) v[n++] = c;
    if (k < PINGS_PER_READING - 1) delay(PING_GAP_MS);
  }
  if (n < MIN_VALID_PINGS) return -1;

  // insertion sort, then take the median of the valid pings
  for (int i = 1; i < n; i++) {
    int x = v[i];
    int j = i - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  if (n % 2 == 1) return v[n / 2];
  return (v[n / 2 - 1] + v[n / 2]) / 2;   // two valid pings: average them
#endif
}
