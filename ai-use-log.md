<!-- Generated with Claude Code (AI-assisted). Review before use. -->

# AI use log

One row per AI session that changed project files. Course requirement.

| Date | Tool and model | Prompt or task | Branch | Files changed | What was checked | Review notes |
|---|---|---|---|---|---|---|
| 2026-12-07 | Claude Code, Claude Haiku 5.5 | `arduino/sonar_mapper/claude-code-prompt-dual-sensor-sweep.md`: second sonar (360°) and forward-and-back sweep | `dual-sensor-sweep` | Main build firmware (`sonar_mapper/`), shared tabs copied to `test_R1_accuracy_1sonar/`, R1 sketch `NUM_SONARS = 1`, docs (READMEs, OPERATING_PROCEDURE, TESTING) | Shared-tab checksums after sync. No compiler, `arduino-cli` or Node on the machine, so no compile and no JavaScript syntax check | Not compiled and not run on hardware. Check the `// ASSUMPTION:` markers on the bench. Not committed. |
