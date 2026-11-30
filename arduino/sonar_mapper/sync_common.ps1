# Generated with Claude Code (AI-assisted). Review before use.
# Copies the shared tabs from sonar_mapper\ into every test_* sketch folder, so the
# shared core is only ever edited in one place. Run from PowerShell.
$ErrorActionPreference = 'Stop'

$here = $PSScriptRoot
$src = Join-Path $here 'sonar_mapper'
$shared = @(
  'config.h', 'sonar.h', 'sonar.cpp', 'objects.h', 'objects.cpp',
  'sweep.h', 'sweep.cpp', 'tests.h', 'tests.cpp', 'web.h', 'web.cpp', 'web_page.h'
)

Get-ChildItem -Path $here -Directory -Filter 'test_*' | ForEach-Object {
  foreach ($f in $shared) {
    Copy-Item -Path (Join-Path $src $f) -Destination (Join-Path $_.FullName $f) -Force
  }
  Write-Host "synced shared tabs -> $($_.Name)"
}
