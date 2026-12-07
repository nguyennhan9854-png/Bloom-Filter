# Bloom Filter for Approximate Membership

DSA final project. Class DASA240179E_01FIE. Instructor: Huynh Xuan Phung.
Team: Nguyen Trong Nhan, Phan Van Hai Luan.

Status: Week 1 Final. Week 2 to 4 features are not implemented yet (plan: docs/Week2_Plan.md).
Main report: docs/Week1_Report.md (also as docs/Week1_Report.docx and docs/Week1_Report.pdf, same content). Week 1.1 review fixes: docs/Week1_Review.md.
Project status: docs/PROJECT_PROGRESS.md. Rules for AI assistants: CLAUDE.md. Hash quality finding: docs/Hash_Quality_Review.md.
Coding style and the full old-to-new name list: docs/Coding_Style.md. The required API names add(item) and might_contain(item) are kept as wrappers of Add() and Mightcontain().

## What is in this project

- include/ and src/ hold the library code.
- BloomFilter: the filter (m bits, k hash positions). Add(), Mightcontain(), Inspectquery() with QueryResult (probe counting, early exit), and the required wrappers add() and might_contain().
- HashFunctions: three hash strategies: Standard (FNV-1a + DJB2, default), Mixed (fmix64 of both) and Toy (hand tracing only).
- DataGenerator: member and non-member word lists with zero overlap; the same seed gives the same data in our tested builds.
- ExperimentStats: TP, TN, FP, FN, FPR = FP / (FP + TN), FNR, Membership Evaluation, theoretical FPR.
- src/main.cpp: BLOOM LAB console (bloom_demo): dashboard, strategy selection, Query Trace, bit-array view, statistics, hand traces, reset, Membership Evaluation.
- tests/test_bloom.cpp: 55 automated tests (bloom_tests). T01-T30 Week 1, T31-T41 Week 1.1, T42-T55 Week 1 Final.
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
g++ -std=c++17 -Wall -Wextra -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp src/main.cpp -o bloom_demo.exe
g++ -std=c++17 -Wall -Wextra -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp tests/test_bloom.cpp -o bloom_tests.exe
g++ -std=c++17 -O2 -Iinclude src/BloomFilter.cpp src/HashFunctions.cpp src/DataGenerator.cpp src/ExperimentStats.cpp tools/hash_diagnostic.cpp -o bloom_diagnostic.exe
bloom_tests.exe
bloom_demo.exe
```

## Build directly with MSVC (Developer Command Prompt)

```
cl /std:c++17 /EHsc /W4 /Iinclude src\BloomFilter.cpp src\HashFunctions.cpp src\DataGenerator.cpp src\ExperimentStats.cpp src\main.cpp /Fe:bloom_demo.exe
cl /std:c++17 /EHsc /W4 /Iinclude src\BloomFilter.cpp src\HashFunctions.cpp src\DataGenerator.cpp src\ExperimentStats.cpp tests\test_bloom.cpp /Fe:bloom_tests.exe
```

## Running

- bloom_tests prints every test with ID, description, expected, actual and PASS or FAIL.
- It ends with a summary. The exit code is 0 if all tests pass, 1 otherwise.
- bloom_demo opens BLOOM LAB. Option 3 shows the Query Trace, option 6 the hand traces (Parts A, B, C), option 8 the Membership Evaluation. Press Enter at an evaluation prompt for the default value. Ctrl+Z then Enter (Windows) or Ctrl+D (Linux) exits at any prompt.
- bloom_diagnostic runs the hash-quality diagnostic (seed 42, 50,000 + 50,000 words, about 0.2 s).
- ctest (in the build folder) runs bloom_tests.
- python tools/independent_hashes.py checks the hash values independently (exit code 0 = ok).

To save the test output on Windows:

```
build\bloom_tests.exe > results\week1_final_test_results_windows.txt
```

## Verified so far (Week 1 Final, 2026-12-07)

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
