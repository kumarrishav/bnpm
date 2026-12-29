#!/bin/sh
# Runs `blood lint` and fails on any warning not in .github/lint-baseline.txt. Warnings are
# keyed by rule and function (not line numbers), so moving code does not trip the check.
# `tests/lint-check.sh --update` rewrites the baseline after warnings are fixed.
set -eu
export LC_ALL=C  # one sort order on every platform
root=$(cd "$(dirname "$0")/.." && pwd)
base="$root/.github/lint-baseline.txt"
cd "$root"
now=$(blood lint 2>&1 | sed -n 's/.*: warning lint\[\([a-z_]*\)\] (\([^)]*\)).*/\1 \2/p' | sort)
if [ "${1:-}" = "--update" ]; then printf '%s\n' "$now" | sed '/^$/d' > "$base"; echo "baseline: $(wc -l < "$base") warnings"; exit 0; fi
new=$(printf '%s\n' "$now" | sed '/^$/d' | sort | comm -23 - "$base")
if [ -n "$new" ]; then
  echo "New lint warnings (fix them, or explain in the pull request why they are fine):" >&2
  printf '%s\n' "$new" >&2
  blood lint 2>&1 | grep 'warning lint' >&2 || true
  exit 1
fi
echo "lint: $(printf '%s\n' "$now" | sed '/^$/d' | wc -l | tr -d ' ') known warnings, no new ones"
