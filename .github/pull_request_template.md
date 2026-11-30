## Task / subsystem

<!-- Which subsystem (sonar, servo, net, web, objects, mechanical, tests)? Link the task issue. -->

Closes #

## What changed

<!-- A few bullets. What does this PR do, and why? -->

-

## How it was tested

- [ ] Sketch compiles in the Arduino IDE (*Sketch → Verify*) for each sketch changed
- [ ] Shared core edited only in `arduino/sonar_mapper/sonar_mapper/`, and `sync_common` run
- [ ] Bench test (describe setup and results, or link a log in `tests/logs/`)
- [ ] Web page checked in a browser if `web_page.h` changed
- [ ] Not applicable (docs / mechanical only)

## Review checklist (reviewer)

- [ ] Pins, timing and credentials are in `config.h`, not hard-coded
- [ ] No real Wi-Fi passwords committed
- [ ] New unfinished code is marked `TODO(<subsystem>)`
- [ ] `ai-use-log.md` updated if an AI tool was used
