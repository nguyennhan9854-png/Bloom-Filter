# Week 4: Sanitizer verification (lecturer request W4-R01)

Prepared by Claude (AI) on 2026-12-26. All runs below were made by Claude in its Linux cloud workspace. They are AI work, not student work.

## 1. The lecturer's comment

"File week3_sanitizer_tests.txt hiện trùng nội dung với log test thường (cùng SHA 4dbd8f9d) nhưng Evidence_Index W3-03 ghi là log ASan+UBSan; em chạy lại sanitizer, thay file cho đúng, hoặc sửa Evidence_Index nếu không chạy."

## 2. What was found

- results/week3/week3_sanitizer_tests.txt and results/week3/week3_test_results.txt are byte-identical (cmp: no difference).
- Both have the full SHA-256 4dbd8f9db5d326337801fffafa302bb8717f7d167a870b756d99521c504378f1. This is the value the lecturer shortened to 4dbd8f9d.
- The file contains only the standard output of bloom_tests. It has no build command, no compiler flags, no stderr, no exit code and no line that shows a sanitizer was active.
- Cause: in Week 3 the sanitizer build was run, but only its standard output was saved. When no sanitizer finds an error, a sanitizer build prints exactly the same standard output as a normal build, so the two files became identical. The Week 3 quality-check notes and AI log describe the runs, but the saved file itself cannot prove them.
- Conclusion: the evidence for W3-03 was insufficient. We do not claim that the sanitizers were never run, and we do not claim that the old file proves they were.
- The same weakness exists in Week 2 (results/week2/week2_sanitizer_70_linux.txt and week2_sanitizer_71_linux.txt are identical to the normal test logs). Week 2 is approved and its files are not changed; the Week 4 run below covers all 81 tests, including the Week 2 tests.

## 3. What was done in Week 4

New script: tools/run_week4_sanitizers.sh. It:

- builds the project in a separate temporary folder (never mixed with a Release build) with CMake, Debug type, and these flags for both compiling and linking: -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer -g -O1;
- uses ASAN_OPTIONS=detect_leaks=1:abort_on_error=0:halt_on_error=1 and UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 (LeakSanitizer is on; it works in this environment);
- records the date and time with time zone, OS, compiler, CMake, full git commit, branch and working-tree status;
- keeps the full verbose build output and checks that every compile command (11 of 11) and the link commands of bloom_tests, bloom_week3 and bloom_demo contain -fsanitize=address,undefined;
- checks with ldd that the three programs load libasan and libubsan;
- compiles three small canary programs with the same flags, each with a deliberate bug (heap buffer overflow, signed integer overflow, memory leak), and requires that the sanitizer reports each one. This shows that the toolchain really detects errors here;
- runs bloom_tests, CTest, the full bloom_week3 real-data suite, four bad-input cases and a console smoke test, with stdout and stderr kept apart, the exit code of each program recorded (no pipes that hide exit codes), and a count of sanitizer reports;
- reads the number of tests from the program output (nothing is hard-coded) and returns exit code 1 if any check fails.

Self-check of the script (results/week4/sanitizer/script_self_check.txt): on a copy with one planted bug the script failed (exit code 1, 78 of 81 tests, CTest failed). So it does not report success when the program fails.

## 4. Results (baseline: the submitted Week 3 commit)

Run on commit 8cde18dc543ddb62dffac46212ea1a186bff0684 (branch week3 on GitHub), clean working tree, 2026-12-26 17:53 (UTC+7; first run 17:41, rerun after the smoke-test input was corrected to include the reset step), Ubuntu 24.04.5 LTS, g++ 13.3.0, CMake 3.28.3.

- Build: configure and build exit code 0; sanitizer flags on all 11 compile commands and on the links; libasan.so.8 and libubsan.so.1 loaded.
- Canaries: ASan heap-buffer-overflow reported, UBSan signed integer overflow reported, LeakSanitizer leak reported.
- bloom_tests: 81 tests, 81 passed, 0 failed, exit code 0, 0 sanitizer reports.
- CTest: exit code 0, 0 sanitizer reports.
- bloom_week3 with data/real/words_alpha.txt: exit code 0, 80 result rows, FN = 0 in every row, 0 sanitizer reports.
- Bad input (2-word file, missing file, empty file, output path that is a file): exit code 2 each, 0 sanitizer reports.
- bloom_demo smoke test (insert, two queries, hand traces A-E, reset, exit): exit code 0, 0 sanitizer reports.
- Script result: SANITIZER RUN PASSED, 0 failed checks.

Files (SHA-256 in results/week4/sanitizer/SHA256SUMS.txt):

- results/week4/sanitizer/week3_baseline_sanitizer_build.txt
- results/week4/sanitizer/week3_baseline_sanitizer_tests.txt
- results/week4/sanitizer/week3_baseline_sanitizer_experiments.txt
- results/week4/sanitizer/script_self_check.txt
- results/week4/sanitizer/week4_final_sanitizer_*.txt: the same script on the final Week 4 commit (see docs/week4/Final_Test_Report.md).

## 5. Replacement of W3-03

- The old file stays in the repository and in the Week 3 history unchanged.
- docs/week3/Evidence_Index.md now says that W3-03 holds only standard output, identical to W3-02, and points to the Week 4 files above.
- The new run was made on 2026-12-26 as Week 4 work to answer the Week 3 comment. It is not presented as a Week 3 run.

## 6. Limits

- Linux only (GCC sanitizers). GCC for MinGW-w64 (the MSYS2 UCRT64 compiler used on Windows) generally does not support AddressSanitizer; this was not tested here, and no Windows sanitizer run is claimed.
- Sanitizers find errors only on the paths that the tests and runs execute.
- Debug -O1 build; timing numbers from this build are not meaningful and are not used.
