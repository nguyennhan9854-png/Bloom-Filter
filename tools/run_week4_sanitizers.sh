#!/usr/bin/env bash
# Week 4: build and run the project with AddressSanitizer, LeakSanitizer and UndefinedBehaviorSanitizer.
# Answers the lecturer's Week 3 comment: the old week3_sanitizer_tests.txt held only stdout, so it was
# byte-identical to the normal test log and did not prove that sanitizers were on.
# Every log below records the environment, the exact commands and flags, stdout, stderr and exit codes.
# Usage: tools/run_week4_sanitizers.sh [source folder] [output folder] [label]
#   source folder: project tree to build (default: this repository)
#   output folder: where the logs go (default: results/week4/sanitizer)
#   label: file name prefix, for example week3_baseline or week4_final
# Exit code 0 only if every step passed and no sanitizer report was found.
set -u
Here="$(cd "$(dirname "$0")/.." && pwd)"
Src="$(cd "${1:-$Here}" && pwd)"
Out="${2:-$Here/results/week4/sanitizer}"
Label="${3:-week4_final}"
mkdir -p "$Out"
Out="$(cd "$Out" && pwd)"
Build="$(mktemp -d /tmp/bloom_sanitizer_build.XXXXXX)"
Work="$(mktemp -d /tmp/bloom_sanitizer_work.XXXXXX)"
Flags="-fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer -g -O1"
export ASAN_OPTIONS="detect_leaks=1:abort_on_error=0:halt_on_error=1"
export UBSAN_OPTIONS="print_stacktrace=1:halt_on_error=1"
BuildLog="$Out/${Label}_sanitizer_build.txt"
TestLog="$Out/${Label}_sanitizer_tests.txt"
ExpLog="$Out/${Label}_sanitizer_experiments.txt"
Failures=0
Report() {
    if [ "$1" -eq 0 ]; then
        echo "CHECK PASS: $2"
    else
        echo "CHECK FAIL: $2"
        Failures=$((Failures + 1))
    fi
}
Header() {
    echo "$1"
    echo "Started      : $(date '+%Y-%m-%d %H:%M:%S %Z (UTC%z)')"
    echo "Host OS      : $(. /etc/os-release 2>/dev/null && echo "$PRETTY_NAME"), kernel $(uname -sr), $(uname -m)"
    echo "Compiler     : $(g++ --version | head -1)"
    echo "CMake        : $(cmake --version | head -1)"
    echo "Source       : $Src"
    echo "Git commit   : $(git -C "$Src" rev-parse HEAD 2>/dev/null || echo 'not a git checkout')"
    echo "Git branch   : $(git -C "$Src" rev-parse --abbrev-ref HEAD 2>/dev/null || echo '-')"
    if [ -z "$(git -C "$Src" status --porcelain 2>/dev/null)" ]; then
        echo "Working tree : clean"
    else
        echo "Working tree : NOT clean (git status --porcelain below)"
        git -C "$Src" status --porcelain
    fi
    echo "Sanitizer flags (compile and link): $Flags"
    echo "ASAN_OPTIONS : $ASAN_OPTIONS"
    echo "UBSAN_OPTIONS: $UBSAN_OPTIONS"
    echo
}
# Runs a command, keeps stdout and stderr apart, records the exit code and counts sanitizer reports.
Runlogged() {
    local Name="$1"
    shift
    echo "---- $Name ----"
    echo "Command      : $*"
    echo "Started      : $(date '+%H:%M:%S')"
    "$@" > "$Work/stdout.txt" 2> "$Work/stderr.txt"
    local Code=$?
    echo "Finished     : $(date '+%H:%M:%S')"
    echo "Exit code    : $Code"
    echo "Stdout lines : $(wc -l < "$Work/stdout.txt"), stderr lines: $(wc -l < "$Work/stderr.txt")"
    Reports=$(cat "$Work/stdout.txt" "$Work/stderr.txt" | grep -c -E "ERROR: (AddressSanitizer|LeakSanitizer)|runtime error:|SUMMARY: (AddressSanitizer|UndefinedBehaviorSanitizer)")
    echo "Sanitizer reports found: $Reports"
    echo "[stdout]"
    cat "$Work/stdout.txt"
    echo "[stderr]"
    cat "$Work/stderr.txt"
    echo "[end of $Name]"
    echo
    Lastcode=$Code
}
{
    Header "WEEK 4 SANITIZER BUILD LOG ($Label)"
    Cmake1="cmake -S $Src -B $Build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS=\"$Flags\" -DCMAKE_EXE_LINKER_FLAGS=\"$Flags\""
    echo "Configure command: $Cmake1"
    cmake -S "$Src" -B "$Build" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="$Flags" -DCMAKE_EXE_LINKER_FLAGS="$Flags" > "$Work/configure.txt" 2>&1
    Code=$?
    cat "$Work/configure.txt"
    Report $Code "configure exit code $Code"
    echo
    echo "Build command: cmake --build $Build -j2 -- VERBOSE=1"
    cmake --build "$Build" -j2 -- VERBOSE=1 > "$Work/build.txt" 2>&1
    Code=$?
    cat "$Work/build.txt"
    Report $Code "build exit code $Code"
    Compilelines=$(grep -c -E "c\+\+ .* -c " "$Work/build.txt")
    Sanlines=$(grep -E "c\+\+ .* -c " "$Work/build.txt" | grep -c -- "-fsanitize=address,undefined")
    Report $([ "$Compilelines" -gt 0 ] && [ "$Compilelines" -eq "$Sanlines" ] && echo 0 || echo 1) "compile commands with -fsanitize=address,undefined: $Sanlines of $Compilelines"
    Linklines=$(grep -E "c\+\+ .* -o (bloom_tests|bloom_week3|bloom_demo)( |$)" "$Work/build.txt" | grep -c -- "-fsanitize=address,undefined")
    Report $([ "$Linklines" -ge 3 ] && echo 0 || echo 1) "link commands of bloom_tests, bloom_week3, bloom_demo with sanitizer flags: $Linklines"
    echo
    echo "Executables and the sanitizer runtime they load (ldd):"
    for Exe in bloom_tests bloom_week3 bloom_demo; do
        echo "$Exe: $(sha256sum "$Build/$Exe" | cut -d' ' -f1)"
        ldd "$Build/$Exe" | grep -E "libasan|libubsan" | sed 's/ (0x[0-9a-f]*)//'
        Has=$(ldd "$Build/$Exe" | grep -c -E "libasan|libubsan")
        Report $([ "$Has" -ge 2 ] && echo 0 || echo 1) "$Exe links libasan and libubsan"
    done
    echo
    echo "Canary programs (same flags): each one contains a deliberate bug and the sanitizer must report it."
    echo "This shows that the toolchain in this environment really detects errors; a silent run is not taken on trust."
    echo "(volatile accesses keep the -O1 optimizer from removing the bugs.)"
    printf 'int main(int argc, char**) {\n    volatile int* p = new int[4];\n    int v = p[argc + 3];\n    delete[] p;\n    return v == 12345;\n}\n' > "$Work/asan_canary.cpp"
    printf '#include <climits>\n#include <cstdlib>\nint main(int argc, char**) {\n    int v = INT_MAX;\n    v += argc;\n    return v == 0 ? 0 : 1;\n}\n' > "$Work/ubsan_canary.cpp"
    printf '#include <cstdlib>\nvoid* volatile Keep = nullptr;\nint main() {\n    Keep = std::malloc(64);\n    Keep = nullptr;\n    return 0;\n}\n' > "$Work/lsan_canary.cpp"
    for Kind in asan ubsan lsan; do
        Extra=""
        if [ "$Kind" = asan ]; then
            Extra="-fno-sanitize=undefined" # else the UBSan object-size check stops first and ASan never reports
        fi
        echo "$Kind canary build: g++ $Flags $Extra ${Kind}_canary.cpp"
        g++ $Flags $Extra "$Work/${Kind}_canary.cpp" -o "$Work/${Kind}_canary" 2>&1
        "$Work/${Kind}_canary" > "$Work/canary_out.txt" 2>&1
        Code=$?
        case $Kind in
            asan) Pattern="ERROR: AddressSanitizer: heap-buffer-overflow" ;;
            ubsan) Pattern="runtime error: signed integer overflow" ;;
            lsan) Pattern="ERROR: LeakSanitizer: detected memory leaks" ;;
        esac
        Seen=$(grep -c "$Pattern" "$Work/canary_out.txt")
        echo "$Kind canary: exit code $Code, first report line: $(grep -m1 -E "ERROR|runtime error" "$Work/canary_out.txt" | sed 's/==[0-9]*==//')"
        Report $([ "$Code" -ne 0 ] && [ "$Seen" -ge 1 ] && echo 0 || echo 1) "$Kind canary detected ($Pattern)"
    done
    echo
    echo "Build log failures: $Failures"
    echo "Finished     : $(date '+%Y-%m-%d %H:%M:%S %Z')"
} > "$BuildLog" 2>&1
Buildfailures=$Failures
{
    Header "WEEK 4 SANITIZER TEST LOG ($Label)"
    if [ "$Buildfailures" -ne 0 ]; then
        echo "Build log reported $Buildfailures failure(s); tests are still run so the result is visible."
    fi
    Data="$Src/data/real/words_alpha.txt"
    if [ ! -f "$Data" ]; then
        echo "data/real/words_alpha.txt missing: downloading with tools/get_real_dataset.py"
        (cd "$Src" && python3 tools/get_real_dataset.py)
    fi
    echo "Word list sha256: $(sha256sum "$Data" 2>/dev/null | cut -d' ' -f1)"
    echo
    Runlogged "bloom_tests (sanitizer build)" "$Build/bloom_tests"
    Testcode=$Lastcode
    Total=$(grep -m1 -E "Total tests *:" "$Work/stdout.txt" | grep -o -E "[0-9]+")
    Passed=$(grep -E "Passed *:" "$Work/stdout.txt" | tail -1 | grep -o -E "[0-9]+")
    Failed=$(grep -E "Failed *:" "$Work/stdout.txt" | tail -1 | grep -o -E "[0-9]+")
    echo "Parsed from the output above: total ${Total:-?}, passed ${Passed:-?}, failed ${Failed:-?}"
    Report $Testcode "bloom_tests exit code $Testcode"
    Report $([ -n "${Total:-}" ] && [ "${Total:-0}" = "${Passed:-x}" ] && [ "${Failed:-1}" = "0" ] && echo 0 || echo 1) "all tests passed (${Passed:-?} of ${Total:-?})"
    Report $([ "$Reports" -eq 0 ] && echo 0 || echo 1) "no sanitizer report in bloom_tests"
    Runlogged "ctest (sanitizer build)" ctest --test-dir "$Build" --output-on-failure
    Report $Lastcode "ctest exit code $Lastcode"
    Report $([ "$Reports" -eq 0 ] && echo 0 || echo 1) "no sanitizer report in ctest"
    echo "Test log failures: $((Failures - Buildfailures))"
    echo "Finished     : $(date '+%Y-%m-%d %H:%M:%S %Z')"
} > "$TestLog" 2>&1
Testfailures=$Failures
{
    Header "WEEK 4 SANITIZER EXPERIMENT LOG ($Label)"
    Runlogged "bloom_week3 full real-data suite (sanitizer build)" "$Build/bloom_week3" "$Src/data/real/words_alpha.txt" "$Work/week3_out"
    Report $Lastcode "bloom_week3 exit code $Lastcode"
    Report $([ "$Reports" -eq 0 ] && echo 0 || echo 1) "no sanitizer report in bloom_week3"
    Rows=$(($(wc -l < "$Work/week3_out/week3_experiment_results.csv" 2>/dev/null || echo 1) - 1))
    Report $([ "$Rows" -eq 80 ] && echo 0 || echo 1) "week3_experiment_results.csv rows: $Rows (expected 80)"
    Fnbad=$(awk -F, 'NR==1{for(i=1;i<=NF;i++) if($i=="fn") c=i} NR>1 && $c!="0"{n++} END{print n+0}' "$Work/week3_out/week3_experiment_results.csv" 2>/dev/null)
    Report $([ "${Fnbad:-1}" -eq 0 ] && echo 0 || echo 1) "rows with FN > 0: ${Fnbad:-?}"
    printf 'apple\r\nbanana\r\n' > "$Work/two_words.txt"
    : > "$Work/empty.txt"
    touch "$Work/output_is_a_file"
    Runlogged "bloom_week3 with a 2-word file" "$Build/bloom_week3" "$Work/two_words.txt" "$Work/o1"
    Report $([ "$Lastcode" -eq 2 ] && [ "$Reports" -eq 0 ] && echo 0 || echo 1) "2-word file: exit code $Lastcode (expected 2), sanitizer reports $Reports"
    Runlogged "bloom_week3 with a missing file" "$Build/bloom_week3" "$Work/missing.txt" "$Work/o2"
    Report $([ "$Lastcode" -eq 2 ] && [ "$Reports" -eq 0 ] && echo 0 || echo 1) "missing file: exit code $Lastcode (expected 2), sanitizer reports $Reports"
    Runlogged "bloom_week3 with an empty file" "$Build/bloom_week3" "$Work/empty.txt" "$Work/o3"
    Report $([ "$Lastcode" -eq 2 ] && [ "$Reports" -eq 0 ] && echo 0 || echo 1) "empty file: exit code $Lastcode (expected 2), sanitizer reports $Reports"
    Runlogged "bloom_week3 with an output path that is a file" "$Build/bloom_week3" "$Src/data/real/words_alpha.txt" "$Work/output_is_a_file"
    Report $([ "$Lastcode" -eq 2 ] && [ "$Reports" -eq 0 ] && echo 0 || echo 1) "output path is a file: exit code $Lastcode (expected 2), sanitizer reports $Reports"
    Runlogged "bloom_demo smoke test (insert, query, hand traces, reset, exit)" bash -c "printf '2\nbloom\n3\nbloom\n3\nfilter\n6\n7\ny\n0\n' | '$Build/bloom_demo'"
    Report $([ "$Lastcode" -eq 0 ] && [ "$Reports" -eq 0 ] && echo 0 || echo 1) "bloom_demo smoke test: exit code $Lastcode, sanitizer reports $Reports"
    echo "Experiment log failures: $((Failures - Testfailures))"
    echo "Finished     : $(date '+%Y-%m-%d %H:%M:%S %Z')"
} > "$ExpLog" 2>&1
rm -rf "$Build" "$Work"
echo "Logs: $BuildLog"
echo "      $TestLog"
echo "      $ExpLog"
if [ "$Failures" -eq 0 ]; then
    echo "SANITIZER RUN PASSED ($Label): 0 failed checks"
    exit 0
fi
echo "SANITIZER RUN FAILED ($Label): $Failures failed check(s)"
exit 1
