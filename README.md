# Bloom Filter for Approximate Membership

DSA final project. Class DASA240179E_01FIE. Instructor: Huynh Xuan Phung.
Team: Nguyen Trong Nhan, Phan Van Hai Luan.

Status: Week 4 on branch week4 (2026-12-26): sanitizer evidence done; Windows log of Nhan verified (results/week4/windows/nhan/run_20261226_221753/); hours confirmed (Nhan 15 h, Luan 15 h) but only partly time-stamped; per-member contribution in docs/week4/Individual_Contribution_*.md. Week 3 submitted (branch week3, 8cde18d); Weeks 1 and 2 approved by the lecturer (tags week1, week2).
Final report: docs/Final_Report.md (also .docx and .pdf). Week 4 report: docs/Week4_Report.md. Week 4 documents and evidence: docs/week4/, results/week4/.
Week 3 report: docs/Week3_Report.md (also .docx and .pdf). Week 3 results: results/week3/. Week 3 documents: docs/week3/. Real data: data/real/ (see data/README.md).
Week 2 report: docs/Week2_Report.md (also .docx and .pdf). Week 2 results: results/week2/. Week 2 documents: docs/week2/.
Week 1 report: docs/Week1_Report.md (also as docs/Week1_Report.docx and docs/Week1_Report.pdf, same content). Week 1.1 review fixes: docs/Week1_Review.md.
Project status: docs/PROJECT_PROGRESS.md. Rules for AI assistants: CLAUDE.md. Hash quality finding: docs/Hash_Quality_Review.md.
Coding style and the full old-to-new name list: docs/Coding_Style.md. The required API names add(item) and might_contain(item) are kept as wrappers of Add() and Mightcontain().

## What is in this project

- include/ and src/ hold the library code.
- BloomFilter: the filter (m bits, k hash positions). Add(), Mightcontain(), Inspectquery() with QueryResult (probe counting, early exit), and the required wrappers add() and might_contain().
- HashFunctions: three hash strategies: Mixed (fmix64 of both, the default since Week 3, DEFAULT_HASH_STRATEGY), Standard (FNV-1a + DJB2, the baseline, kept for comparison) and Toy (hand tracing only).
- DataGenerator: member and non-member word lists with zero overlap; the same seed gives the same data in our tested builds.
- ExperimentStats: TP, TN, FP, FN, FPR = FP / (FP + TN), FNR, Membership Evaluation, theoretical FPR.
- Experiment (Week 2): one (m, k, hash) run on a fixed dataset with timing, probe counts, memory, Wilson 95% interval, CSV output; the E01-E08 settings.
- RealDataset (Week 3): reads a word list file (file errors, empty file, blank lines, duplicates, CR line ends, upper case) and splits it into members and non-members with a seed. The result is a normal Dataset for Runexperiment().
- src/main.cpp: BLOOM LAB console (bloom_demo): dashboard, strategy selection, Query Trace, bit-array view, statistics, hand traces (Parts A to E), reset, Membership Evaluation, Experiment Lab with random or real data (menu 9).
- tests/test_bloom.cpp: 81 automated tests (bloom_tests). T01-T30 Week 1, T31-T41 Week 1.1, T42-T55 Week 1 Final, T56-T69 Week 2, T-NHAN-01 and T-LUAN-01 (the students' own Week 2 tests), T70-T79 Week 3.
- tools/week2_experiments.cpp: Week 2 experiment runner (bloom_week2): 50,000 + 50,000 words, E01-E08, two hashes, five seeds, hash comparison, timing. Writes results/week2/.
- tools/week2_independent_check.py, tools/make_week2_charts.py, tools/run_week2_windows.ps1: independent Python check, charts, Windows one-step run.
- tools/week3_experiments.cpp: Week 3 runner (bloom_week3): the same suite on the real word list. Writes results/week3/.
- tools/week3_independent_check.py, tools/make_week3_charts.py, tools/get_real_dataset.py, tools/run_week3_windows.ps1: independent Python check of the real-data results, Week 3 analysis and charts, download check of the word list, Windows one-step run.
- tools/hash_diagnostic.cpp: hash-quality diagnostic (bloom_diagnostic). Not the Week 2 benchmark.
- tools/independent_hashes.py: a separate Python script that recomputes and asserts the hash values. The tests compare against its output.
- results/: saved real outputs (tests, console session, EOF checks, hand traces, diagnostic). Files named week1_final_* are the current evidence; older files are kept as history.
- docs/: Week 1 report, theory, hand trace, worksheets, AI Usage Log.
- docs/evidence/: Windows screenshots (unchanged) with their index and checksums.

## Requirements

- A C++17 compiler: MinGW-w64 g++ 8 or newer, or Visual Studio 2019 or newer.
- CMake 3.10 or newer (optional, but recommended).
- Python 3 (only to rerun tools/independent_hashes.py).

## Build with CMake (Windows, MinGW)

Run these in the project folder:

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build\bloom_tests.exe
build\bloom_demo.exe
build\bloom_diagnostic.exe
build\bloom_week2.exe results\week2\windows
```

Or run everything (build, tests, experiments, checks) in one step:

```
powershell -ExecutionPolicy Bypass -File tools\run_week2_windows.ps1
```

## Build with CMake (Windows, Visual Studio)

```
cmake -S . -B build
cmake --build build --config Release
build\Release\bloom_tests.exe
build\Release\bloom_demo.exe
build\Release\bloom_diagnostic.exe
```

## Build directly with g++ (no CMake)

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp src/Experiment.cpp src/RealDataset.cpp src/main.cpp -o bloom_demo.exe
g++ -std=c++17 -Wall -Wextra -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp src/Experiment.cpp src/RealDataset.cpp tests/test_bloom.cpp -o bloom_tests.exe
g++ -std=c++17 -O2 -DNDEBUG -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp src/Experiment.cpp src/RealDataset.cpp tools/week2_experiments.cpp -o bloom_week2.exe
g++ -std=c++17 -O2 -DNDEBUG -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp src/Experiment.cpp src/RealDataset.cpp tools/week3_experiments.cpp -o bloom_week3.exe
g++ -std=c++17 -O2 -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp tools/hash_diagnostic.cpp -o bloom_diagnostic.exe
bloom_tests.exe
bloom_demo.exe
```

## Build directly with MSVC (Developer Command Prompt)

```
cl /std:c++17 /EHsc /W4 /Iinclude src\BloomFilter.cpp src\HashFunctions.cpp src\DataGenerator.cpp src\ExperimentStats.cpp src\Experiment.cpp src\RealDataset.cpp src\main.cpp /Fe:bloom_demo.exe
cl /std:c++17 /EHsc /W4 /Iinclude src\BloomFilter.cpp src\HashFunctions.cpp src\DataGenerator.cpp src\ExperimentStats.cpp src\Experiment.cpp src\RealDataset.cpp tests\test_bloom.cpp /Fe:bloom_tests.exe
```

## Running

- bloom_tests prints every test with ID, description, expected, actual and PASS or FAIL.
- It ends with a summary. The exit code is 0 if all tests pass, 1 otherwise.
- bloom_demo opens BLOOM LAB. Option 3 shows the Query Trace, option 6 the hand traces (Parts A to E), option 8 the Membership Evaluation, option 9 the Experiment Lab (random strings or the real word list). Press Enter at an evaluation prompt for the default value. Ctrl+Z then Enter (Windows) or Ctrl+D (Linux) exits at any prompt.
- bloom_diagnostic runs the hash-quality diagnostic (seed 42, 50,000 + 50,000 words, about 0.2 s).
- ctest (in the build folder) runs bloom_tests.
- python tools/independent_hashes.py checks the hash values independently (exit code 0 = ok).
- bloom_week2 [folder] runs the Week 2 experiments (about 3 s on Linux) and writes the CSV and TXT files; exit code 0 only if every consistency check passes.
- python tools/week2_independent_check.py recomputes the seed-42 dataset and false positives in pure Python and compares them with the C++ results.
- python tools/make_week2_charts.py redraws docs/week2/charts/ from the CSV files (needs matplotlib).
- bloom_week3 [word list] [folder] runs the Week 3 experiments on the real word list (defaults data/real/words_alpha.txt and results/week3, about 5 s on Linux); exit code 0 only if every check passes.
- python tools/week3_independent_check.py re-cleans and re-splits the word list in pure Python and compares digests and false positives with the C++ results.
- python tools/make_week3_charts.py writes results/week3/week3_analysis.txt, week3_vs_week2_comparison.csv and docs/week3/charts/.
- The word list is not stored in the repository. Download it first: python tools/get_real_dataset.py (pinned version, SHA-256 checked, written to data/real/words_alpha.txt). The tests T77-T79 read that file; without it they fail and bloom_tests prints a note. CMake gives the project folder to bloom_tests; without CMake, run bloom_tests from the project folder.

To save the test output on Windows:

```
build\bloom_tests.exe > results\week1_final_test_results_windows.txt
```

## Week 4 (2026-12-26)

Lecturer's requests after Week 3: (1) real sanitizer evidence (the Week 3 sanitizer log was identical to the normal test log), (2) a full Windows log with SHA-256, (3) Week 4 hours with time stamps or concrete evidence.

- Sanitizers (Linux): tools/run_week4_sanitizers.sh [source] [output] [label]. Builds with -fsanitize=address,undefined (compile and link), logs flags, build commands, ldd, three canaries, stdout, stderr and exit codes. Results: results/week4/sanitizer/.
- Windows evidence: powershell -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student nhan (or luan). Output: results\week4\windows\<student>\run_<date>_<time>\ with SHA256SUMS.txt. Check a returned folder on Linux: python tools/verify_week4_windows_evidence.py <folder>.
- Hours: add one row per real session to docs/week4/Hours_Log.csv, then python tools/summarize_hours.py.
- Final regression (Linux): tools/run_week4_regression.sh (results/week4/regression/). Experiment re-check: python tools/week4_experiment_audit.py.
- Student guides: docs/week4/Windows_Guide_Nhan.md, Windows_Guide_Luan.md, CHECKLIST_NHAN_WEEK4.md, CHECKLIST_LUAN_WEEK4.md.

## Week 3 (2026-12-22)

Lecturer's requests for Week 3: (1) hours per member in the report, (2) choose the default hash strategy from the results and run real data with a clear source instead of random strings, (3) both members practise explaining the algorithm, code and results without notes.

What was added: a real English word list (data/real/words_alpha.txt from github.com/dwyl/english-words, repository under the Unlicense, word list originally from Infochimps, pinned commit, SHA-256 checked; downloaded by tools/get_real_dataset.py, not redistributed; see data/README.md for the license status), the RealDataset loader and split, bloom_week3, a real-data option in console menu 9, tests T70-T79, Mixed as the default hash strategy (DEFAULT_HASH_STRATEGY). Hand traces keep the strategy named in their task (Toy; Part B stays Standard).

Results on real words (50,000 + 50,000 per seed, 5 seeds, same settings as Week 2; details in docs/Week3_Report.md):

- Mixed: theory inside the 95% interval in 8 of 8 settings (measured/theory 0.964 to 1.016). E07 (m = 500,000, k = 7): 0.790%, theory 0.819%.
- Standard with even m: theory inside the interval in 1 of 8 settings, 1.2 to 4.0 times the theory for k > 1 (E07: 2.164%), the same parity effect as on random strings. With the prime m = 500,009: 0.818%.
- FN = 0 in all 80 runs. A pure Python re-implementation gives the same split digests and false positives.
- Time per item is about the same for both hashes (Mixed/Standard 0.96 for inserts, 1.03 for queries, one run on one machine).
- Decision: Mixed is the default; Standard and Toy stay available. m and k defaults are not changed (docs/week3/Hash_Strategy_Decision.md).
- Tests: 81/81 PASS on Linux, 0 warnings, ASan/UBSan clean. T17, T25, T45 and T60 now name the Standard hash explicitly (their expected values are unchanged). Windows run of tools/run_week3_windows.ps1: not done yet.
- Hours per member (confirmed by the team, estimated actual hours): Nhan about 15 h, Luan about 16 h; details in docs/week3/Hours_Log.md and the report.
- Oral practice: Nhan and Luan confirmed that they practised the explanation together without notes (no official oral result yet).
- bloom_week3 exit codes: 0 all checks passed, 1 a check failed, 2 bad input (file, folder, too few words), 3 other error.

## Week 2 (2026-12-15)

What was added: the Experiment module, bloom_week2, console menu 9 (one experiment, the E01-E08 suite, hash comparison, CSV export), hand traces D and E, tests T56-T69, BloomFilter::Getstoragebytes(). Week 1 behaviour and the expected values of T01-T55 are unchanged.

Settings (n = 50,000 members, 50,000 non-members, seeds 42, 1001, 2026, 31337, 777777; Standard and Mixed hash):

- E01-E04: m = 250,000 / 500,000 / 750,000 / 1,000,000 with k = 3 (effect of m).
- E05-E08 with E02: k = 1 / 3 / 5 / 7 / 10 with m = 500,000 (effect of k). k_opt = 6.93.
- Hash comparison: k = 7, m = 500,000 (even) and 500,009 (prime).

Results (Linux cloud workspace, run by Claude, details in docs/Week2_Report.md):

- 69/69 tests PASS, exit code 0, 0 warnings, ASan/UBSan clean. FN = 0 in all 80 runs.
- After Nhan's T-NHAN-01: 70/70 PASS on Windows and Linux.
- After Luan's T-LUAN-01 (current): 71/71 PASS on Windows and Linux.
- Windows (Nhan, g++ 16.2.0 MSYS2): 0 warnings, 80/80 experiment rows equal to Linux (except timings and storage bytes), all checks passed. Files: results/week2/windows/.
- Mixed hash: measured FPR matches (1 - e^(-kn/m))^k in all 8 settings (largest gap 0.048 percentage points). Lowest FPR at k = 7: 0.840% (theory 0.819%).
- Standard hash with even m: 1.2 to 4.1 times the theory for k > 1 (E07: 2.132%), explained by the FNV-1a/DJB2 parity link (model within 0.05 percentage points). With the prime m = 500,009 it matches the theory (0.812%).
- Early exit: a non-member query reads about 1 to 3 bits on average.
- A pure Python re-implementation gives the same dataset and the same false positives as the C++ program.

Files: results/week2/*.csv and *.txt (raw and summary), docs/week2/ (design, analysis, hand-trace guides, study guides, oral-exam notes, evidence index, charts), WEEK2_SUBMISSION_CONTENT.md, AI_DECLARATION_WEEK2.md.

Done by Nhan: handwritten trace D, own test T-NHAN-01, the Windows run. Done by Luan: own test T-LUAN-01, handwritten trace E. All student items were made with declared AI help. Self-Explanation answers: done by both (with declared AI help). Open (student-owned): explaining without notes (oral). See docs/week2/Task_Assignment_Week2.md.

## Verified in Week 1 (Week 1 Final, 2026-12-07)

- Environment: Ubuntu 24.04.5 LTS (Linux 6.18), g++ 13.3.0 and clang++ 18.1.3, C++17, CMake Release.
- 0 warnings with -Wall -Wextra -Wpedantic, also with -Wshadow.
- 55 of 55 tests pass, exit code 0. CTest passes. A deliberate test mutation gave FAIL and exit code 1.
- Clean under AddressSanitizer and UndefinedBehaviorSanitizer (tests, diagnostic, full console session).
- Hand-trace Parts A and B identical to Week 1.1; hash diagnostic identical to Week 1.1.
- All of the above was run by AI (Claude) on Linux.

## Verified on Windows (2026-12-07)

- Nguyen Trong Nhan built and ran the Week 1 Final program and tests on Windows and took screenshots (as stated by him). ChatGPT selected 12 of them.
- Automated tests on Windows: 55 total, 55 passed, 0 failed (docs/evidence/windows/12_Automated_Tests_Summary.png, Figure 4 of the report).
- Console features on Windows: dashboard, insert, Query Trace (true positive, early exit at probe 1 and 2, false positive), input validation, bit view, statistics, hand traces A, B, C, reset, reconfiguration, Membership Evaluation (Figures 1 to 12 of docs/Week1_Report.md).
- In one cross-check, a Linux replay of the same console inputs showed the same 19 checked values as the Windows screenshots (results/week1_final_windows_crosscheck_linux_replay.txt). This is agreement for this one test session only; it is not a claim that every C++ environment produces identical generated data.
- Full Windows test log: results/week1_final_test_results_windows.txt (55/55 PASS; the test lines are identical to the Linux run).
- Windows compiler: g++.exe (Rev7, Built by MSYS2 project) 16.2.0, MSYS2 UCRT64 (results/windows_compiler_version.txt). Test exit code: 0 (results/windows_exit_code.txt).
- Handwritten hand-trace Part C by Phan Van Hai Luan (copied from an AI reference sheet, checked against the program): docs/evidence/handwritten/ (Figures H1 to H3 of the report).
- Submission files: WEEK1_SUBMISSION_CONTENT.md (text for the weekly report form), AI_DECLARATION_WEEK1.md, STUDENT_REMAINING_TASKS.md.

## Practical limits

- BloomFilter: m >= 1, k >= 1, m <= SIZE_MAX / 2. The demo limits m to 100 million and k to 64. Bit arrays up to 128 bits are printed; larger ones are shown as a density map.
- Membership Evaluation in the console: up to 20,000 members and 20,000 non-members.
- DataGenerator: word length 1 to 64, at most 10 million words per call. Requests that need more than half of all possible words use full enumeration, allowed up to 2 million possible words.
