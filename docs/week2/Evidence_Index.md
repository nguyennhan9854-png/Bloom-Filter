# Week 2 Evidence Index

Prepared by Claude (AI) on 2026-12-15. Checksums of all files below: results/week2/SHA256SUMS.txt (check with: cd results/week2 && sha256sum -c SHA256SUMS.txt).

Where the evidence comes from: every file in results/week2/ (not the windows/ folder) was produced on 2026-12-15 by real runs in Claude's Linux cloud workspace (Ubuntu 24.04, g++ 13.3.0, CMake Release, 2 CPU cores). Nothing was typed in by hand. Student evidence so far: Nhan's handwritten Part D, his own test T-NHAN-01 and his Windows run; Luan's own test T-LUAN-01 and handwritten Part E (section 3).

## 1. Program evidence (Linux, AI-run)

| ID | File | What it shows |
|---|---|---|
| W2-01 | results/week2/week2_test_results.txt | 69 tests (T01-T55 unchanged, T56-T69 new): 69 PASS, exit code 0 (before T-NHAN-01) |
| W2-02 | results/week2/week2_compiler_version.txt | g++ 13.3.0, CMake 3.28.3, Ubuntu 24.04.5 |
| W2-03 | results/week2/week2_exit_code.txt | bloom_tests exit 0, bloom_week2 exit 0 |
| W2-04 | results/week2/week2_dataset_validation.txt | 5 seeds: 50,000 + 50,000 words, distinct, disjoint, reproducible, digests |
| W2-05 | results/week2/week2_experiment_results.csv | 80 runs (E01-E08 x Standard/Mixed x 5 seeds), 35 columns |
| W2-06 | results/week2/week2_experiment_results.txt | readable summary: pooled FPR, 95% CI, theory, parity model, fill, early exit, all checks passed |
| W2-07 | results/week2/week2_hash_comparison.csv | k = 7: even m 500,000 vs prime m 500,009, Standard vs Mixed, 5 seeds, even-bit share |
| W2-08 | results/week2/week2_benchmark_results.csv | timing (median of 9 runs), ns per insert and query, bytes |
| W2-09 | results/week2/week2_independent_check.txt | Python re-implementation: dataset digest and 16 FP counts equal to C++ |
| W2-10 | results/week2/week2_quality_checks.txt | 0 warnings, ASan/UBSan clean, mutation check (early exit removed: 12 tests fail, exit 1) |
| W2-11 | results/week2/week2_console_session.txt | real console session: hand traces D and E, Week 2 lab options 1-4, invalid input rejected |
| W2-12 | results/week2/week2_test_results_70_linux.txt | after adding T-NHAN-01: 70 tests, 70 PASS, exit code 0 (Linux, 0 warnings with -Wall -Wextra -Wpedantic -Wshadow, CTest passes) |
| W2-13 | results/week2/week2_sanitizer_70_linux.txt | the 70 tests under AddressSanitizer + UBSan: 70 PASS, no errors, exit code 0 |
| W2-14 | results/week2/week2_windows_vs_linux_check.txt | Claude's comparison of Nhan's Windows files with the Linux files |
| W2-15 | results/week2/week2_test_results_71_linux.txt | after adding T-LUAN-01 (current): 71 tests, 71 PASS, exit code 0 (Linux, 0 warnings, CTest passes) |
| W2-16 | results/week2/week2_sanitizer_71_linux.txt | the 71 tests under AddressSanitizer + UBSan: 71 PASS, no errors, exit code 0 |

## 2. Charts (drawn from W2-05, W2-07, W2-08 by tools/make_week2_charts.py)

| ID | File | Shows |
|---|---|---|
| C01 | docs/week2/charts/01_fpr_measured_vs_theory.png | measured FPR (both hashes, 95% CI) vs theory, E01-E08 |
| C02 | docs/week2/charts/02_effect_of_m.png | FPR vs m at k = 3 |
| C03 | docs/week2/charts/03_effect_of_k.png | FPR vs k at m = 500,000, with k_opt |
| C04 | docs/week2/charts/04_fill_ratio.png | measured vs expected fill ratio |
| C05 | docs/week2/charts/05_timing.png | insert and query time vs k |
| C06 | docs/week2/charts/06_early_exit.png | probes per non-member query vs k |
| C07 | docs/week2/charts/07_memory_vs_fpr.png | memory (bits per item) vs FPR |
| C08 | docs/week2/charts/08_hash_comparison.png | even vs prime m, Standard vs Mixed, even-bit share |

## 3. Student evidence

Folder docs/week2/evidence/ (checksums in SHA256SUMS.txt). Photos sent by Nguyen Trong Nhan on 2026-12-15, kept byte-for-byte unchanged (PNG; the requested .jpg names were not used because converting would change the originals).

| ID | File | What it shows |
|---|---|---|
| S2-D1 | docs/week2/evidence/Nhan_Hand_Trace_Part_D_01.png | page 1: name, 25110047, lecturer, date 15/12/2026, setup, ASCII table, formulas, empty array, insert hat |
| S2-D2 | docs/week2/evidence/Nhan_Hand_Trace_Part_D_02.png | page 2: indices of hat [5, 12, 6, 0], array 1000011000001, insert ram [8, 11, 1, 4] |
| S2-D3 | docs/week2/evidence/Nhan_Hand_Trace_Part_D_03.png | page 3: final array 1100111010011, fill 8/13 = 61.54%, six queries, result summary |
| S2-D4 | docs/week2/evidence/Nhan_Hand_Trace_Part_D_04.png | page 4: TP 1, TN 4, FP 1, FN 0, FPR 20%, FNR 0%, probes 24 / 18 / 6 (25%), explanations |
| S2-D5 | docs/week2/evidence/Nhan_Hand_Trace_Part_D_05.png | page 5: conclusion, program verification (match), date, signature |

Status: written by hand with help of AI reference material (layout follows an AI-made sheet), own corrections visible, all values match the program; full independence not verified. Report: docs/Week2_Report.md, Section 24 (Figures W2-D1 to W2-D5).

### Windows run and own test (Nguyen Trong Nhan, 2026-12-15)

Folder results/week2/windows/, 12 files produced on Nhan's Windows PC and kept unchanged (checksums in results/week2/SHA256SUMS.txt).

| ID | File | What it shows |
|---|---|---|
| S2-W01 | results/week2/windows/week2_compiler_version.txt | g++.exe (Rev7, Built by MSYS2 project) 16.2.0, Windows 11 Home 10.0.26300, 2026-12-15 13:12 |
| S2-W02 | results/week2/windows/week2_build_log.txt | bloom_tests, bloom_week2, bloom_demo built (exit 0), no warning lines |
| S2-W03 | results/week2/windows/week2_test_results.txt | 69 tests, 69 PASS (before T-NHAN-01) |
| S2-W04 | results/week2/windows/week2_exit_code.txt | bloom_tests exit 0, bloom_week2 exit 0 |
| S2-W05 | results/week2/windows/week2_dataset_validation.txt | 5 seeds, same digests as Linux |
| S2-W06 | results/week2/windows/week2_experiment_results.csv and .txt | 80 runs, consistency checks all passed |
| S2-W07 | results/week2/windows/week2_hash_comparison.csv | 20 rows, equal to Linux |
| S2-W08 | results/week2/windows/week2_benchmark_results.csv | Windows timings (not comparable with Linux timings) |
| S2-W09 | results/week2/windows/week2_run_output.txt | full output of bloom_week2 |
| S2-W10 | results/week2/windows/week2_windows_checks.txt | 80/80 rows same FP, TN and set bits as Linux; digests equal: True |
| S2-W11 | results/week2/windows/Nhan_Personal_Test.txt | after adding T-NHAN-01: 70 tests, 70 PASS (UTF-16 text, saved by PowerShell) |

T-NHAN-01 "Query before and after insertion" is in tests/test_bloom.cpp. Nhan wrote it with help of ChatGPT. Its code was copied into the repository unchanged (token-by-token check; only the brace position follows the project style).

### Own test (Phan Van Hai Luan, 2026-12-15)

T-LUAN-01 "FPR after additional true negatives" is in tests/test_bloom.cpp. Luan wrote it with help of ChatGPT GPT-6.2. Its code was copied into the repository unchanged (token-by-token check; only indentation and one empty line follow the project style). Files kept byte-for-byte unchanged; checksums in docs/week2/evidence/SHA256SUMS.txt and results/week2/SHA256SUMS.txt.

| ID | File | What it shows |
|---|---|---|
| S2-L1 | results/week2/windows/Luan_Personal_Test.txt | Windows test log after adding T-LUAN-01: 71 tests, 71 PASS (UTF-16 text, saved by PowerShell) |
| S2-L2 | docs/week2/evidence/Luan_Test_Code.png | screenshot of the T-LUAN-01 source code |
| S2-L3 | docs/week2/evidence/Luan_Test_PASS.png | screenshot: T-LUAN-01 Expected = Actual = "0.75, 0.25, 3, 9, 12", PASS |
| S2-L4 | docs/week2/evidence/Luan_71_Tests_PASS.png | screenshot: summary 71 tests, 71 passed, 0 failed |

### Handwritten Part E (Phan Van Hai Luan, 2026-12-15)

Photos and screenshots sent by the team on 2026-12-15, kept byte-for-byte unchanged (PNG; checksums in docs/week2/evidence/SHA256SUMS.txt). Written with help of reference material and a solution made with ChatGPT GPT-6.2; not claimed as fully independent. All values match the program. Report: docs/Week2_Report.md, Section 24 (Figures W2-E1 to W2-E6).

| ID | File | What it shows |
|---|---|---|
| S2-E1 | docs/week2/evidence/Luan_Hand_Trace_Part_E_01.png | page 1: name, 25110040, lecturer, date 15/12/2026, formulas, empty array, insert cow [6, 8, 10] and hen [9, 16, 6], start of owl |
| S2-E2 | docs/week2/evidence/Luan_Hand_Trace_Part_E_02.png | page 2: owl [15, 5, 12], yak [2, 5, 8], final array 00100110111010011 (9 bits), member queries, elk (TN, 2 probes), start of emu |
| S2-E3 | docs/week2/evidence/Luan_Hand_Trace_Part_E_03.png | page 3: emu and ape (TN, 1 probe), ewe (FP, 3 probes), TP 4, TN 3, FP 1, FN 0, FPR 25%, FNR 0%, fill 52.94%, theory 12.98%, gap +12.02 pp, early exit 7 of 12 (5 saved, 41.67%) |
| S2-E4 | docs/week2/evidence/Luan_Hand_Trace_Part_E_04.png | page 4: checked against bloom_demo option 6 Part E on 15/12/2026, all match, signature |
| S2-E1b to S2-E4b | docs/week2/evidence/Luan_Hand_Trace_Part_E_v2_01.png to _v2_04.png | the same 4 pages after Luan's hand corrections (StudentID, twelfth 0 of the empty bit string, verification, Measured, FPR theory); photographed about 21:39; used in the report. S2-E1 to S2-E4 are the first photos, kept as history |
| S2-E5 | docs/week2/evidence/Luan_Program_Check_Part_E_01.png | bloom_demo session on the team PC: the Luan_Personal_Test.txt command, the menu, option 6, Part A |
| S2-E6 | docs/week2/evidence/Luan_Program_Check_Part_E_02.png | same session: Parts A, B and start of C |
| S2-E7 | docs/week2/evidence/Luan_Program_Check_Part_E_03.png | same session: Part C and Part D |
| S2-E8 | docs/week2/evidence/Luan_Program_Check_Part_E_04.png | same session: end of Part D, Part E inserts cow, hen, owl, yak |
| S2-E9 | docs/week2/evidence/Luan_Program_Check_Part_E_05.png | same session: Part E queries, TP 4, TN 3, FP 1, FN 0, FPR 25.00%, FNR 0.00%, fill 52.94%, theory 12.98% |

### Self-Explanation answers (2026-12-15)

| ID | File | What it shows |
|---|---|---|
| S2-SE1 | docs/Self_Explanation_Nhan.md | 37 of 37 answers, signature and date; AI assistance declared in the file |
| S2-SE2 | docs/Self_Explanation_Luan.md | 32 of 32 answers, signature and date; AI assistance declared in the file |

## 4. Not available yet (student-owned)

- Explaining the hash functions and early exit without notes (oral exam).

Program output and AI documents are not student work. The hand-trace answer key (docs/week2/Hand_Trace_Answer_Key.md) is AI-made and is only for checking.
