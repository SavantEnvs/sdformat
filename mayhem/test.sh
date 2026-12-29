#!/usr/bin/env bash
#
# mayhem/test.sh — RUNS upstream's whole gtest suite (every UNIT_* and INTEGRATION_* binary)
# that mayhem/build.sh built into build_tests/bin. Counts come from each binary's gtest summary; a
# binary that prints no summary (crashed, missing, or neutered into a no-op) counts as a failure.
set -uo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
cd "$SRC"

emit_ctrf() {
  local tool="$1" passed="$2" failed="$3" skipped="${4:-0}" pending="${5:-0}" other="${6:-0}"
  local tests=$(( passed + failed + skipped + pending + other ))
  cat > "${CTRF_REPORT:-$SRC/ctrf-report.json}" <<JSON
{
  "results": {
    "tool": { "name": "$tool" },
    "summary": {
      "tests": $tests,
      "passed": $passed,
      "failed": $failed,
      "pending": $pending,
      "skipped": $skipped,
      "other": $other
    }
  }
}
JSON
  printf 'CTRF {"results":{"tool":{"name":"%s"},"summary":{"tests":%d,"passed":%d,"failed":%d,"pending":%d,"skipped":%d,"other":%d}}}\n' \
    "$tool" "$tests" "$passed" "$failed" "$skipped" "$pending" "$other"
  [ "$failed" -eq 0 ]
}

passed=0; failed=0; skipped=0
shopt -s nullglob
bins=(build_tests/bin/UNIT_* build_tests/bin/INTEGRATION_*)
if [ "${#bins[@]}" -lt 100 ]; then echo "only ${#bins[@]} test binaries in build_tests/bin (build.sh bug)" >&2; failed=$((failed+1)); fi
for bin in "${bins[@]}"; do
  t=$(basename "$bin")
  if [ ! -x "$bin" ]; then echo "missing test binary $bin (build.sh bug)" >&2; failed=$((failed+1)); continue; fi
  out=$("$bin" 2>&1); rc=$?
  echo "$out" | tail -n 5
  p=$(echo "$out" | sed -n 's/^\[  PASSED  \] \([0-9]*\) test.*/\1/p' | tail -1)
  f=$(echo "$out" | sed -n 's/^\[  FAILED  \] \([0-9]*\) test.*/\1/p' | tail -1)
  s=$(echo "$out" | sed -n 's/^\[  SKIPPED \] \([0-9]*\) test.*/\1/p' | tail -1)
  if [ -z "$p" ]; then failed=$((failed+1)); echo "$t: no gtest summary" >&2; continue; fi
  passed=$((passed + p)); failed=$((failed + ${f:-0})); skipped=$((skipped + ${s:-0}))
  [ "$rc" -eq 0 ] || [ -n "$f" ] || failed=$((failed+1))
done
emit_ctrf "gtest" "$passed" "$failed" "$skipped"
