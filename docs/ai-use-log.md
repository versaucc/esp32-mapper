# AI use log

Record each use of an AI tool on this project: what it was used for, what was
accepted, and what was changed by hand. Add a line in the same PR as the change.

| Date | Person | Tool | Task / file(s) | What it did | What we changed or checked |
| --- | --- | --- | --- | --- | --- |
| YYYY-MM-DD | name | tool and version | e.g. `firmware/src/sonar.cpp` | e.g. drafted timeout handling | e.g. checked against datasheet, rewrote the echo conversion |
| 2026-11-18 | (fill in) | Claude Code, claude-haiku-5-5 | `web-prototype/draft/` (index.html, app.js, style.css), `web-prototype/README.md` | drafted a standalone web UI: readings table, rate/no-echo stats, CSV export | not yet opened in a browser or tested on hardware; JS not syntax-checked (no Node on the machine) |
| 2026-11-24 | (fill in) | Claude Code, claude-haiku-5-5 | `arduino/sonar_mapper/sonar_mapper/` (config.h, sonar.*, objects.*, sweep.*, tests.*, web.*, web_page.h, sonar_mapper.ino), `arduino/sonar_mapper/test_R1_accuracy_1sonar/` (.ino, README.md), `sync_common.sh/.ps1`, `TESTING.md`, `OPERATING_PROCEDURE.md`, `originals/` | merged the two original sketches into a shared core (servo sweep, HC-SR04 median ranging, object grouping, WebSocket Start/Stop, R1 test tools, CSV); wrote the R1 test sketch and sync scripts | not compiled (no arduino-cli or C++ compiler on the machine); sync output checked with sha256; needs an IDE compile and bench check of servo direction, ECHO divider, and sensor angle |
