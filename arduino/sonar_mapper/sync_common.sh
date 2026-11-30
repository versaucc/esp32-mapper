#!/usr/bin/env bash
# Generated with Claude Code (AI-assisted). Review before use.
# Copies the shared tabs from sonar_mapper/ into every test_* sketch folder, so the
# shared core is only ever edited in one place. Run from any directory.
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
src="$here/sonar_mapper"
shared=(config.h sonar.h sonar.cpp objects.h objects.cpp sweep.h sweep.cpp
        tests.h tests.cpp web.h web.cpp web_page.h)

for dir in "$here"/test_*/; do
  name="$(basename "$dir")"
  for f in "${shared[@]}"; do
    cp "$src/$f" "$dir/$f"
  done
  echo "synced shared tabs -> $name"
done
