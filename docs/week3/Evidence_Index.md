# Week 3 Evidence Index

Prepared by Claude (AI) on 2026-12-22. Checksums: results/week3/SHA256SUMS.txt (check with: cd results/week3 && sha256sum -c SHA256SUMS.txt) and data/real/SHA256SUMS.txt (after the download; before it, use sha256sum -c --ignore-missing).

Where the evidence comes from: every file in results/week3/ was produced on 2026-12-22 by real runs in Claude's Linux cloud workspace (Ubuntu 24.04, g++ 13.3.0, CMake Release, 2 CPU cores). Nothing was typed in by hand. There is no verified Windows evidence for Week 3: the team said the Windows script was run, but its log was not available to Claude. Student work for Week 3 (hours, study, checks, oral practice) is recorded as confirmed by the team on 2026-12-22; it has no separate files.

## 1. Real dataset

| ID | File | What it shows |
|---|---|---|
| W3-D1 | data/real/words_alpha.txt (downloaded, not in the repository) | the raw word list, unchanged (dwyl/english-words, commit 20f5cc9b); its SHA-256 is in data/real/SHA256SUMS.txt |
| W3-D2 | data/real/UPSTREAM_LICENSE.md, UPSTREAM_README.md | the publisher's license and README, unchanged |
| W3-D3 | data/real/SHA256SUMS.txt | SHA-256 of the three files |
| W3-D4 | data/README.md, docs/week3/Real_Dataset.md | source, version, license, format, cleaning, split, reproduction |
| W3-D5 | tools/get_real_dataset.py | downloads the pinned word list into data/real/ and checks SHA-256 (run on 2026-12-22: identical) |

## 2. Program evidence (Linux, AI-run)

| ID | File | What it shows |
|---|---|---|
| W3-01 | results/week3/week3_baseline_tests.txt | before any Week 3 change: 71 tests, 71 PASS (same as Week 2) |
| W3-02 | results/week3/week3_test_results.txt | after Week 3: 81 tests (71 old + T70-T79), 81 PASS, exit code 0 |
| W3-03 | results/week3/week3_sanitizer_tests.txt | CORRECTED 2026-12-26 (Week 4): this file holds only the standard output of bloom_tests and is byte-identical to W3-02 (SHA-256 4dbd8f9d...). It does not prove that sanitizers were on. Replaced by the Week 4 sanitizer logs in results/week4/sanitizer/ (see docs/week4/Sanitizer_Verification.md) |
| W3-04 | results/week3/week3_dataset_validation.txt | cleaning counts, 5 seeds: 50,000 + 50,000 real words, distinct, disjoint, reproducible, digests |
| W3-05 | results/week3/week3_experiment_results.csv | 80 runs (E01-E08 x Standard/Mixed x 5 seeds) on real words |
| W3-06 | results/week3/week3_experiment_results.txt | readable summary: pooled FPR, 95% CI, theory, parity model, fill, early exit, consistency checks passed |
| W3-07 | results/week3/week3_hash_comparison.csv | k = 7: even m 500,000 vs prime m 500,009, Standard vs Mixed, 5 seeds |
| W3-08 | results/week3/week3_benchmark_results.csv | timing (median of 9 runs), ns per insert and query, bytes |
| W3-09 | results/week3/week3_run_output.txt | console output of the full bloom_week3 run, exit code 0 |
| W3-10 | results/week3/week3_independent_check.txt | Python re-implementation: SHA-256, cleaning, 5 split digests, 16 FP counts equal to C++ |
| W3-11 | results/week3/week3_vs_week2_comparison.csv | per setting and strategy: Week 2 vs Week 3 FPR, CI, ratio, seed SD |
| W3-12 | results/week3/week3_analysis.txt | summary generated from the CSV files (closeness to theory, hash comparison, timing, early exit) |
| W3-13 | results/week3/week3_quality_checks.txt | 0 warnings, CTest, sanitizer runs as described in notes (not proven by a saved sanitizer log, see W3-03), mutation checks, regression checks; recheck after the fixes of 2026-12-22 |
| W3-14 | results/week3/week3_console_session.txt | real console session: menu 9 with real data (E07 Mixed and Standard), missing file error, Reset |
| W3-15 | results/week3/week3_input_error_checks.txt | after the fix: too few words, missing file, empty file, bad output folder end with a message and exit code 2 |

## 3. Charts (drawn from the CSV files by tools/make_week3_charts.py)

| ID | File | Shows |
|---|---|---|
| C3-01 | docs/week3/charts/01_week3_fpr_vs_theory.png | measured FPR on real words (both strategies, 95% CI) vs theory, E01-E08 |
| C3-02 | docs/week3/charts/02_week2_vs_week3_ratio.png | measured / theory, random strings vs real words |
| C3-03 | docs/week3/charts/03_week3_hash_comparison.png | k = 7, even vs prime m, Standard vs Mixed, even-bit share |
| C3-04 | docs/week3/charts/04_week3_timing.png | insert and query time per item, Standard vs Mixed |

## 4. Code changes (git branch week3)

| ID | Where | What |
|---|---|---|
| W3-C1 | include/RealDataset.h, src/RealDataset.cpp | Normalizeword, Isvalidword, Parsewordlist, Loadwordlist, Splitwords |
| W3-C2 | tools/week3_experiments.cpp | bloom_week3 runner (real data, both strategies, CSV, self checks) |
| W3-C3 | include/HashFunctions.h, BloomFilter.h, Experiment.h | DEFAULT_HASH_STRATEGY = MIXED and where it is used |
| W3-C4 | src/main.cpp | console: default Mixed, menu texts, real-data option in menu 9 |
| W3-C5 | tests/test_bloom.cpp | T70-T79; T17, T25, T45, T60 name Standard explicitly |
| W3-C6 | tools/run_week3_windows.ps1 | Windows check script; every required check counts; not executed by Claude (no PowerShell), no verified Windows log |

## 5. Documents

- docs/Week3_Report.md (and .docx, .pdf): the Week 3 report.
- docs/week3/Hash_Strategy_Decision.md: why Mixed is the default.
- docs/week3/Hours_Log.md: hours per member and per task (confirmed by the team, estimated actual hours).
- docs/week3/Week3_Tests_Guide.md: the Week 3 tests explained (Vietnamese).
- docs/week3/Oral_Defense_Nhan_Week3.md, docs/week3/Oral_Defense_Luan_Week3.md: oral practice guides (Vietnamese, prepared by AI; practice without notes confirmed by the team; no official oral result yet).

## 6. Still missing

- A Windows log for Week 3 (results/week3/windows/) that Claude can check against Linux. Optional; not a lecturer requirement.
