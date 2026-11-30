# Contributing

## Workflow

1. **One branch per task.** Branch from an up-to-date `main`:
   ```bash
   git switch main && git pull
   git switch -c task/<subsystem>-<short-description>   # e.g. task/sonar-timeout-handling
   ```
2. **Small commits** with a clear message in the imperative mood
   (`Add sonar timeout handling`, not `fixed stuff`).
3. **Check the build** before you push. Open each sketch you changed in the Arduino IDE
   and compile it (*Sketch → Verify*). CI compiles the same sketches on every push.
4. **Open a pull request** into `main` using the PR template.
5. **A teammate reviews.** Nobody merges their own PR. The reviewer checks the
   code, the bench test notes, and that `config.h` holds no real credentials.
6. **Squash or merge** once approved and CI is green. Delete the branch afterwards.

Do not push directly to `main`.

## Subsystems and TODOs

Each task belongs to one subsystem. Name it in the branch, PR title, and task issue:

| Subsystem | Covers |
| --- | --- |
| `sonar` | `arduino/sonar_mapper/sonar_mapper/sonar.*`, HC-SR04 ranging |
| `servo` | `arduino/sonar_mapper/sonar_mapper/sweep.*`, MG90S sweep and homing |
| `net` | `arduino/sonar_mapper/sonar_mapper/web.*`, Wi-Fi and WebSocket |
| `web` | `arduino/sonar_mapper/sonar_mapper/web_page.h` |
| `objects` | `arduino/sonar_mapper/sonar_mapper/objects.*`, `tests.*` |
| `mechanical` | `mechanical/` |
| `tests` | `arduino/sonar_mapper/test_*/`, `tests/` bench tests and logs |

Mark unfinished code with a comment naming the owner subsystem, for example
`// TODO(servo): ...`. Search with `grep -rn "TODO(" arduino/`.

## Style

- Pins, timing, and credentials go in `config.h`, not in `.cpp` files or the `.ino`.
  The one exception is the per-sketch identity (`BUILD_NAME`, `TEST_PANEL_ENABLED`) in
  each `.ino`.
- Edit the shared core only in `arduino/sonar_mapper/sonar_mapper/`, then run
  `sync_common.sh` or `sync_common.ps1`. Never edit a test sketch's copy by hand.
- Keep `loop()` non-blocking where practical.
- Use 2-space indent, as in the existing code.

## Logging AI use

If you use an AI tool for a task, add a line to [ai-use-log.md](ai-use-log.md)
in the same PR. Generated files also need the comment
`// Generated with Claude Code (AI-assisted). Review before use.` (or the equivalent for
the tool you used) at the top.
