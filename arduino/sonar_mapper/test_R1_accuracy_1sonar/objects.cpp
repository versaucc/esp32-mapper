// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <stdlib.h>
#include "objects.h"

int findObjects(const Sample* s, int n, SweepObject* out, int maxOut) {
  static int dists[NUM_STEPS];
  int found = 0;
  int i = 0;
  while (i < n) {
    if (s[i].dist < 0) { i++; continue; }

    // extend the group while neighbouring readings stay within the tolerance
    int j = i + 1;
    int prev = s[i].dist;
    while (j < n && s[j].dist >= 0 && abs(s[j].dist - prev) <= OBJECT_GROUP_TOL_CM) {
      prev = s[j].dist;
      j++;
    }

    int count = j - i;
    if (count >= OBJECT_MIN_SAMPLES && found < maxOut) {
      for (int k = 0; k < count; k++) dists[k] = s[i + k].dist;
      for (int a = 1; a < count; a++) {   // insertion sort for the median
        int x = dists[a];
        int b = a - 1;
        while (b >= 0 && dists[b] > x) { dists[b + 1] = dists[b]; b--; }
        dists[b + 1] = x;
      }
      out[found].angle = (s[i].angle + s[j - 1].angle) / 2.0f;
      out[found].dist = dists[count / 2];
      out[found].samples = count;
      found++;
    }
    i = j;
  }
  return found;
}
