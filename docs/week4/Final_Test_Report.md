# Week 4: Final test report

Prepared by Claude (AI) on 2026-12-26. All runs were made by Claude on Linux (Ubuntu 24.04.5 LTS, g++ 13.3.0, CMake 3.28.3, Python 3.13). No Windows result is included (see docs/week4/Windows_Verification.md).

Code under test: the files in src/, include/, tests/ and CMakeLists.txt are the same as in the submitted Week 3 commit 8cde18d (git diff is empty). Week 4 added scripts and documents only. No test was added, removed or changed in Week 4.

## 1. Summary

| Item | Result | Evidence |
|---|---|---|
| Total tests | 81 (55 from Week 1, 14 from Week 2 plus T-NHAN-01 and T-LUAN-01, 10 from Week 3) | results/week4/regression/tests_release.txt |
| Release build, -Wall -Wextra -Wpedantic -Wshadow | exit 0, 0 warnings | results/week4/regression/build_release.txt |
| Debug build | exit 0, 0 warnings | results/week4/regression/build_debug.txt |
| bloom_tests (Release) | 81 PASS, 0 FAIL, 0 SKIP, exit code 0 | tests_release.txt |
| bloom_tests (Debug) | 81 PASS, 0 FAIL, 0 SKIP, exit code 0 | tests_debug.txt |
| CTest (Release and Debug) | 100% passed | regression_summary.txt |
| Sanitizers (ASan, UBSan, LSan) on the Week 3 commit | 81 PASS, 0 reports; bloom_week3 and bad-input runs 0 reports; canaries detected | results/week4/sanitizer/week3_baseline_sanitizer_*.txt |
| Sanitizers on the final Week 4 commit | see section 5 | results/week4/sanitizer/week4_final_sanitizer_*.txt |
| Test IDs | 81 distinct, no duplicates | regression_summary.txt |
| Week 2 tests | all 71 present; the Expected text of every one is identical to the Week 2 log | regression_summary.txt |
| T-NHAN-01, T-LUAN-01 | present and passing | tests_release.txt |
| Week 2 experiments rerun | exit 0; 80 + 20 + 16 rows equal to results/week2 in every deterministic column | week2_run.txt, regression_summary.txt |
| Week 3 experiments rerun | exit 0; 80 + 20 + 16 rows equal to results/week3 in every deterministic column | week3_run.txt, regression_summary.txt |
| Independent Python checks | Week 2 all match; Week 3 all match | week2_independent_check.txt, week3_independent_check.txt |
| Data checksum | words_alpha.txt, license and README: 3 OK | regression_summary.txt |
| Input error checks | 2-word file, missing file, empty file, output path is a file: exit code 2 with a message | results/week4/sanitizer/week3_baseline_sanitizer_experiments.txt |
| Console | hand traces A-E byte-identical to the Week 3 commit; smoke test (configure, insert, query, visualize, statistics, reset) exit 0 | console_hand_traces.txt, console_smoke.txt |
| Experiment audit | 0 failed checks (section 4) | results/week4/experiment_audit.txt |
| Static analysis | no defect; reviewed warnings listed in Final_Code_Review.md | results/week4/static_analysis.txt |

The whole regression is repeatable with one command: tools/run_week4_regression.sh (exit code 0 only if every check passes). The sanitizer run: tools/run_week4_sanitizers.sh.

## 2. Test quality checks

- No test was skipped and no test prints SKIP.
- The test program returns exit code 1 when a test fails. This was shown again in Week 4: on a copy with a planted bug (upper case letters not lowered) T70, T72 and T74 failed, bloom_tests exited with 1 and CTest failed (results/week4/sanitizer/script_self_check.txt).
- Week 3 mutation checks (results/week3/week3_quality_checks.txt) showed that T70-T79 catch real mistakes in cleaning, duplicate removal, shuffling and the default strategy.
- Expected values of the Week 3 tests come from hand counts and independent Python scripts (docs/week3/Week3_Tests_Guide.md), not from the program's own output.
- The four Week 1 and Week 2 tests that test the Standard hash (T17, T25, T45, T60) name HashStrategy::STANDARD since Week 3; their Expected text is unchanged (checked against the Week 2 log).

## 3. Defects found and fixed in Week 4

- No code defect was found in Week 4, so no code was changed.
- Evidence defect: the Week 3 sanitizer log was a copy of the normal test output (W4-R01). Fixed by a new logged sanitizer run (docs/week4/Sanitizer_Verification.md).
- Script defects fixed: the Windows script now empties its output folder before a run and accepts separate output and build folders (docs/week4/Windows_Verification.md).
- Documentation erratum found: the Week 3 report says "The lowest FPR with Mixed is at k = 7". This holds only among the m = 500,000 settings; over all settings E04 (m = 1,000,000, k = 3) is lower. See docs/week4/Final_Experiment_Analysis.md, section 6.

## 4. Experiment audit

tools/week4_experiment_audit.py recomputes from the saved CSV files of Week 2 and Week 3: 80 distinct keys per week, 5 seeds, 8 settings, 2 strategies, 50,000 members and 50,000 non-members per run, TP + FN = members, TN + FP = non-members, FN = 0, FPR, FNR, theory FPR, expected fill, k_opt, set bits <= m, member probes = k x members, probe totals, the per-run Wilson intervals (z = 1.96) and the quoted key numbers. Result: all checks passed.

## 5. Final sanitizer run

The sanitizer script was run again on the final Week 4 commit. Because the code did not change, this run confirms the baseline. Result and commit: see results/week4/sanitizer/week4_final_sanitizer_tests.txt (the first lines record the commit and the time).

## 6. Limits

- Sanitizers on Linux only. Windows: Nhan's run of 2026-12-26 on commit d83efa6 (81/81, all deterministic results equal to Linux; docs/week4/Windows_Verification.md).
- Timings in the rerun logs are from a shared cloud machine and are not compared.
- Sanitizers and tests cover the paths that are executed; they do not prove the absence of all defects.
