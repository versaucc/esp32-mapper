<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# Testing map

Each sketch and the requirement it covers. Status is what exists in the folder today.

| Sketch | Requirement | What it does | Pass criteria | Status |
|---|---|---|---|---|
| `sonar_mapper/` (main) | R3 usability (no help), and the final-video build | Full mapper with two sonars (360°): Wi-Fi, live polar map, Start Sweep / Stop / Clear Map, nearest object, objects list. Start Sweep goes forward and back once, then returns to 90°. No test tools (`TEST_PANEL_ENABLED = false`). | R3 rows below | Built (not compiled) |
| `test_R1_accuracy_1sonar/` | R1 accuracy (5°) and range (1.5 m) | Same core with one sonar (`NUM_SONARS = 1`), plus the R1 test table, clearance check, CSV. | See `test_R1_accuracy_1sonar/README.md` | Built (not compiled) |
| `test_R1_accuracy_2sonar/` | R1, 360° with two sonars | Not built yet. The main build already runs two sonars, so this sketch would mainly add the R1 test table. Pins are in `config.h`: sonar 2 on TRIG 32 / ECHO 33. | Same as R1 | Phase 2 |
| `test_R2_sweep_merge/` | R2 combining sweeps | Not built yet. | 5° per sweep, no growing error | Phase 2 |
| `test_R4_battery/` | R4 battery life | Not built yet. | Predicted runtime ≥ 8 h | Phase 2 |

The main build runs **two sonars**. `test_R1_accuracy_1sonar/` still uses **one** sonar, so the
R1 test is unchanged: one sonar, one 0° to 180° pass per test.

## R3 usability: what the main build provides

R3 is tested on the main build with no test tools. The user operating procedure is in `sonar_mapper/OPERATING_PROCEDURE.md`.

| R3 column | What the main build provides |
|---|---|
| Connected | Wi-Fi network `sonar-mapper`. The page shows "live · 192.168.4.1" when the WebSocket is connected, and "offline, retrying…" otherwise. |
| Started sweep | Start Sweep button. The state pill changes to "sweeping" and Stop becomes available. The sweep goes forward and back once, then returns to 90° and stops by itself. |
| Recognize nearest object | The "Nearest object" panel shows the distance in large text and the angle. The nearest object is drawn in amber on the map. Tapping an object shows its angle and distance. |
| Survey | The polar map (2 m radius) with objects, the objects list, the sweep lines, and the readings table. With two sonars the map is a full circle, and each sensor's dots have their own colour. Empty map shows "Press Start Sweep to map the room". |

## Requirement R1 pass criteria (summary)

- Angle error ≤ 5° per row, and every target detected.
- The full rules and procedure are in `test_R1_accuracy_1sonar/README.md`.
