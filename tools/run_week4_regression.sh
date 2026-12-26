#!/usr/bin/env bash
# Week 4 final regression on Linux. Writes results/week4/regression/*.txt with commands, outputs and exit codes.
# Usage: tools/run_week4_regression.sh   (from anywhere; needs data/real/words_alpha.txt or internet)
# Exit code 0 only if every check passes. Written by Claude (AI).
set -u
Root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$Root"
Out="$Root/results/week4/regression"
mkdir -p "$Out"
Tmp="$(mktemp -d /tmp/bloom_regression.XXXXXX)"
Log="$Out/regression_summary.txt"
Failures=0
Check() {
    if [ "$1" -eq 0 ]; then
        echo "CHECK PASS: $2" | tee -a "$Log"
    else
        echo "CHECK FAIL: $2" | tee -a "$Log"
        Failures=$((Failures + 1))
    fi
}
: > "$Log"
{
    echo "WEEK 4 FINAL REGRESSION"
    echo "Started      : $(date '+%Y-%m-%d %H:%M:%S %Z (UTC%z)')"
    echo "Host OS      : $(. /etc/os-release && echo "$PRETTY_NAME"), $(uname -sr)"
    echo "Compiler     : $(g++ --version | head -1)"
    echo "CMake        : $(cmake --version | head -1)"
    echo "Python       : $(python3 --version)"
    echo "Git commit   : $(git rev-parse HEAD)"
    echo "Working tree : $([ -z "$(git status --porcelain -- src include tests tools CMakeLists.txt)" ] && echo 'clean in src, include, tests, tools, CMakeLists.txt' || echo 'NOT clean in code folders')"
    echo
} >> "$Log"
if [ ! -f data/real/words_alpha.txt ]; then
    python3 tools/get_real_dataset.py >> "$Log" 2>&1
fi
Flags="-Wall -Wextra -Wpedantic -Wshadow"
for Type in Release Debug; do
    B="$Tmp/build_$Type"
    echo "Build $Type: cmake -S . -B <tmp> -DCMAKE_BUILD_TYPE=$Type -DCMAKE_CXX_FLAGS=\"$Flags\" && cmake --build <tmp> -j2" >> "$Log"
    cmake -S . -B "$B" -DCMAKE_BUILD_TYPE=$Type -DCMAKE_CXX_FLAGS="$Flags" > "$Tmp/cfg_$Type.txt" 2>&1
    cmake --build "$B" -j2 > "$Out/build_${Type,,}.txt" 2>&1
    Code=$?
    Warn=$(grep -c "warning:" "$Out/build_${Type,,}.txt")
    Check $([ $Code -eq 0 ] && [ "$Warn" -eq 0 ] && echo 0 || echo 1) "$Type build exit $Code, warning lines $Warn"
    "$B/bloom_tests" > "$Out/tests_${Type,,}.txt" 2> "$Tmp/tests_err.txt"
    Code=$?
    Total=$(grep -m1 -E "Total tests *:" "$Out/tests_${Type,,}.txt" | grep -o -E "[0-9]+")
    Passed=$(grep -E "Passed *:" "$Out/tests_${Type,,}.txt" | tail -1 | grep -o -E "[0-9]+")
    Check $([ $Code -eq 0 ] && [ -n "$Total" ] && [ "$Total" = "$Passed" ] && echo 0 || echo 1) "$Type bloom_tests exit $Code, $Passed of $Total passed"
    ctest --test-dir "$B" > "$Tmp/ctest_$Type.txt" 2>&1
    Code=$?
    Check $Code "$Type ctest exit $Code ($(grep -m1 'tests passed' "$Tmp/ctest_$Type.txt"))"
done
R="$Tmp/build_Release"
Ids=$(grep -o -E "^\[T[-A-Z0-9]+\]" "$Out/tests_release.txt" | sort)
Dup=$(echo "$Ids" | uniq -d | wc -l)
Check $([ "$Dup" -eq 0 ] && echo 0 || echo 1) "test IDs unique ($(echo "$Ids" | wc -l) IDs, duplicates $Dup)"
Skip=$(grep -c -i -E "Status *: *(SKIP|SKIPPED)" "$Out/tests_release.txt")
Check $([ "$Skip" -eq 0 ] && echo 0 || echo 1) "no skipped test ($Skip)"
python3 - "$Root/results/week2/week2_test_results_71_linux.txt" "$Out/tests_release.txt" >> "$Log" 2>&1 <<'EOF'
import re, sys
def parse(path):
    tests, cur = {}, None
    for line in open(path, encoding="utf-8"):
        m = re.match(r"^\[(T[-A-Z0-9]+)\]", line)
        if m:
            cur = m.group(1)
            tests[cur] = {}
        elif cur and ":" in line:
            key, val = line.strip().split(":", 1)
            tests[cur][key.strip()] = val.strip()
    return tests
old, new = parse(sys.argv[1]), parse(sys.argv[2])
missing = [t for t in old if t not in new]
changed = [t for t in old if t in new and old[t].get("Expected") != new[t].get("Expected")]
print("Week 2 tests in the Week 2 log: %d; missing now: %d; Expected text changed: %d %s" % (len(old), len(missing), len(changed), changed))
print("Personal tests present: T-NHAN-01 %s, T-LUAN-01 %s" % ("T-NHAN-01" in new, "T-LUAN-01" in new))
sys.exit(1 if missing or changed or "T-NHAN-01" not in new or "T-LUAN-01" not in new else 0)
EOF
Check $? "all 71 Week 2 tests still present with the same Expected text; T-NHAN-01 and T-LUAN-01 present"
"$R/bloom_week2" "$Tmp/w2" > "$Out/week2_run.txt" 2>&1
Check $? "bloom_week2 exit code"
"$R/bloom_week3" data/real/words_alpha.txt "$Tmp/w3" > "$Out/week3_run.txt" 2>&1
Check $? "bloom_week3 exit code"
python3 - "$Root" "$Tmp" >> "$Log" 2>&1 <<'EOF'
import csv, os, sys
root, tmp = sys.argv[1], sys.argv[2]
skip = {"insert_ms", "query_ms", "total_ms", "ns_per_insert", "ns_per_query", "storage_bytes", "filter_object_bytes"}
bad = 0
for week, names in [("week2", ["week2_experiment_results.csv", "week2_hash_comparison.csv", "week2_benchmark_results.csv"]),
                    ("week3", ["week3_experiment_results.csv", "week3_hash_comparison.csv", "week3_benchmark_results.csv"])]:
    for name in names:
        a = list(csv.DictReader(open(os.path.join(root, "results", week, name))))
        b = list(csv.DictReader(open(os.path.join(tmp, "w2" if week == "week2" else "w3", name))))
        cols = [c for c in a[0] if c not in skip]
        diff = sum(1 for x, y in zip(a, b) for c in cols if x[c] != y[c]) + abs(len(a) - len(b))
        bad += diff
        print("%s/%s: saved %d rows, new %d rows, %d deterministic columns, different cells %d" % (week, name, len(a), len(b), len(cols), diff))
sys.exit(1 if bad else 0)
EOF
Check $? "Week 2 and Week 3 results reproduced (all deterministic CSV cells equal)"
python3 tools/week2_independent_check.py > "$Out/week2_independent_check.txt" 2>&1
Check $? "Week 2 independent Python check ($(tail -1 "$Out/week2_independent_check.txt"))"
python3 tools/week3_independent_check.py > "$Out/week3_independent_check.txt" 2>&1
Check $? "Week 3 independent Python check ($(tail -1 "$Out/week3_independent_check.txt"))"
(cd data/real && sha256sum -c SHA256SUMS.txt) > "$Tmp/sha.txt" 2>&1
Check $? "data/real SHA-256 ($(grep -c ': OK' "$Tmp/sha.txt") OK)"
printf '6\n0\n' | "$R/bloom_demo" > "$Out/console_hand_traces.txt" 2>&1
Code=$?
Parts=$(grep -c -E "^ *(PART|HAND-TRACE PART) [A-E]" "$Out/console_hand_traces.txt")
Check $([ $Code -eq 0 ] && echo 0 || echo 1) "console menu 6 (hand traces A-E) exit $Code"
cmp -s "$Out/console_hand_traces.txt" "$Root/results/week4/regression/expected_hand_traces_8cde18d.txt"
Check $? "console hand traces identical to the output of the submitted Week 3 commit"
printf '1\n64\n3\n2\n2\ncat\n2\ndog\n3\ncat\n3\nbird\n4\n5\ny\n0\n' | "$R/bloom_demo" > "$Out/console_smoke.txt" 2>&1
Code=$?
Check $([ $Code -eq 0 ] && grep -q "POSSIBLY PRESENT" "$Out/console_smoke.txt" && echo 0 || echo 1) "console smoke test (configure m=64 k=3 Mixed, insert, query, statistics, reset) exit $Code"
echo >> "$Log"
echo "Finished     : $(date '+%Y-%m-%d %H:%M:%S %Z')" >> "$Log"
echo "Failed checks: $Failures" >> "$Log"
rm -rf "$Tmp"
[ "$Failures" -eq 0 ] && echo "REGRESSION PASSED" || echo "REGRESSION FAILED ($Failures)"
exit $([ "$Failures" -eq 0 ] && echo 0 || echo 1)
