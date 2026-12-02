#!/usr/bin/env bash
# Build and run the deterministic newgame host smoke.
#
# Reuses run_host_tests.sh's build environment (Rust archives, INCLUDES,
# DEFINES) so the two host jobs cannot drift apart, but links a small curated
# source set around tools/host_tests/newgame_smoke.cpp instead of the full test
# binary. The smoke replays the chargen commit against the fixed fixture ESM
# (docs/evidence/fixtures/minimal.esm) and prints JSON on stdout.
#
# Usage: tools/host_tests/run_smoke.sh [fixture.esm]
# Exit codes: the smoke tool's own (see newgame_smoke.cpp), plus 1 on build
# failure.
#
# stdout contract (do not break):
#   - stdout carries ONLY the smoke JSON. CI redirects it to out1.json, diffs two
#     runs byte-for-byte, then compares it to the golden.
#   - Log notices, progress and diagnostics go to stderr.
#   - Build/child output is mirrored into $SMOKE_LOG via fd3 (see below).
#   - Never print a path or status to stdout.
set -euo pipefail

cd "$(dirname "$0")/../.."   # repo root

# Fail fast on a dirty tree. The smoke JSON is the golden source, so a run whose
# tree cannot be attributed to a SHA must not produce one. --porcelain excludes
# ignored files, and the build output lives under artifacts/ (gitignored, inside
# the repo), so this cannot trip on build artifacts. core.autocrlf=true is forced
# because this script runs under WSL (linux-gnu) against a CRLF worktree whose
# index is LF: with autocrlf unset, git reports every file as modified.
_smoke_sha="$(git rev-parse --short HEAD)"
_smoke_dirty="$(git -c core.autocrlf=true status --porcelain)"
echo "smoke HEAD=${_smoke_sha}" >&2
if [ -n "${_smoke_dirty}" ]; then
  echo "smoke: working tree is dirty, refusing to run" >&2
  printf '%s\n' "${_smoke_dirty}" >&2
  echo "smoke: hint: redirect stdout to \$RUNNER_TEMP, not the repo root" >&2
  exit 2
fi
echo "smoke: tree clean" >&2

# Pull in RUST_LIB_DIR, INCLUDES, DEFINES, EXTRA_LIBS, RUST_LIBS without
# building or running the unit-test binary. This also defines TMPDIR (defaults
# under artifacts/), HOST_LOG_DIR and host_prune_logs.
HOST_TESTS_SOURCE_ONLY=1 source tools/host_tests/run_host_tests.sh

# Keep a copy of this run under artifacts/host_logs. stdout stays the pure smoke
# JSON (CI redirects it and compares byte-for-byte), so only stderr is mirrored.
SMOKE_LOG="$HOST_LOG_DIR/newgame_smoke-$(date +%Y%m%d-%H%M%S)-$$.log"
exec 3>&2
exec 2> >(tee -a "$SMOKE_LOG" >&3)
echo "newgame smoke log: $SMOKE_LOG" >&2
host_prune_logs

BIN="${TMPDIR:-/tmp}/host_tests/newgame_smoke"
mkdir -p "$(dirname "$BIN")"

# Reuse the unit-test binary's full source set (every dependency already links
# there), swapping the test runner main for the smoke main. This avoids a
# hand-curated list drifting out of sync with the ESM/quest/formid TUs that
# esm_reader.cpp pulls in.
SMOKE_SOURCES=()
for _src in "${SOURCES[@]}"; do
  case "$_src" in
    tools/host_tests/host_runner_main.cpp) continue ;;
  esac
  SMOKE_SOURCES+=("$_src")
done
SMOKE_SOURCES+=(tools/host_tests/newgame_smoke.cpp)

# Progress/build messages go to stderr so stdout is exactly the smoke JSON
# (the CI job redirects stdout to out.json and compares it).
echo "::group::Build newgame smoke" >&2
g++ -std=c++17 -O0 -ffunction-sections -fdata-sections \
    "${DEFINES[@]}" "${INCLUDES[@]}" "${SMOKE_SOURCES[@]}" \
    "${RUST_LIBS[@]}" ${EXTRA_LIBS[@]+"${EXTRA_LIBS[@]}"} \
    -Wl,--gc-sections -o "$BIN" -lz
echo "::endgroup::" >&2

echo "::group::Run newgame smoke" >&2
"$BIN" "$@"
echo "::endgroup::" >&2
