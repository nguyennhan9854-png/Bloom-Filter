# CLAUDE.md

Guidance for AI assistants (Claude or others) working on this project in Weeks 2 to 4.
These rules were agreed by the team during Week 1 (2026-12-07). The lecturer's official README, rubric and submission instructions always take priority over this file.

## Project

- Bloom Filter for Approximate Membership. DSA final project, class DASA240179E_01FIE, lecturer Huynh Xuan Phung.
- Team: Nguyen Trong Nhan (Core Algorithm and Console), Phan Van Hai Luan (Testing and Membership Analysis).
- C++17, CMake, Windows (target), VS Code, GitHub.
- Current status and next steps: docs/PROJECT_PROGRESS.md. Read it first.

## Build and test

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
build/bloom_tests          (exit code 0 = all tests pass)
cd build && ctest
build/bloom_demo           (BLOOM LAB console)
build/bloom_diagnostic     (hash-quality diagnostic, not a benchmark)
python tools/independent_hashes.py
```

Before claiming any result: clean build with warnings on (-Wall -Wextra -Wpedantic, also -Wshadow), run all tests and CTest, run AddressSanitizer and UndefinedBehaviorSanitizer where supported, and save the real output in results/.

## Coding style (mandatory)

- Functions, methods, variables and data members: first letter upper case, rest lower case, no underscores. Examples: Add, Mightcontain, Inspectquery, Gethashindices, Bitcount, Checkedbits.
- An underscore between two digits stays (Djb2_64). Single-letter names stay (i, j, k, m, n).
- Types: PascalCase (BloomFilter, DataGenerator, QueryResult, ExperimentStats, ProbeSequence, HashStrategy).
- Constants and enum values: UPPER_CASE (MAX_DISPLAY_BITS, STANDARD).
- Never rename standard library names. Keep namespace bloom. No using namespace std in headers.
- Keep the required API names add(item) and might_contain(item) as wrappers of Add() and Mightcontain().
- If a new name would shadow or collide, choose a clear alternative (examples: Hashfn, Selectedstrategy, Testoutcome) and record it in docs/Coding_Style.md.
- #include lines written together. No blank lines inside functions or class bodies. At most one blank line between functions.
- 4 spaces. Opening brace on the same line. No function, getter, wrapper or loop body written on one line.
- Comments: short, simple English, prefer end-of-line, explain why or how. No decorative separators, no "// namespace" on closing braces. Keep algorithm attributions (FNV-1a, DJB2, MurmurHash3 fmix64).

## Algorithm rules

- Never change the baseline hash (FNV-1a + DJB2) or its constants silently; it is the documented baseline.
- Never change the hash function of an existing bit array; rebuild the filter instead (otherwise false negatives).
- Queries must not modify the filter. No false negatives are allowed in any test.
- Ground truth for TP, TN, FP, FN comes from the known dataset, never from the filter.
- FPR = FP / (FP + TN). A zero denominator is "undefined" (N/A), never 0%.
- Use "~=" for approximate formulas. Do not claim double hashing, prime m or hash mixing gives independent hashes.
- Do not claim that every compiler or platform produces identical generated data; report only what was actually compared.

## Tests

- Keep all existing tests (T01 to T55) and their expected results. Never change an expected value only to make a test pass.
- New tests need ID, name, description, expected, actual, PASS/FAIL, and must be meaningful (no padding).
- Expected values should come from independent calculation (hand calculation or tools/independent_hashes.py), not from the program's own output.
- The test program must return a nonzero exit code if any test fails.

## Academic integrity (mandatory)

- Never create fake evidence: no invented screenshots, logs, timings, benchmark numbers, signatures or student IDs.
- Never write Self-Explanation answers for the students, and never fill in student-owned items without real information from them.
- Never claim that Nhan or Luan wrote code that an AI wrote. Task assignment means responsibility for understanding, verifying and defending.
- Record every AI use in docs/AI_Usage_Log.md (date, tool, purpose, prompt summary, files, what was generated, verification, open issues).
- Screenshots and other evidence files are kept byte-for-byte unchanged (checksums in docs/evidence/windows/SHA256SUMS.txt).
- Distinguish program-generated hand-traces from the students' own hand calculations.

## Scope per week

- Do only the current week's scope. Do not implement later weeks early.
- Week 2: official 50,000 + 50,000 experiment, at least 4 (m, k) settings, several seeds, timing and memory (see docs/Week2_Plan.md).
- Week 3: measured vs theoretical FPR analysis, confidence intervals, charts, realistic use case.
- Week 4: final report, integration, defense preparation.

## Documentation

- Keep README.md, docs/Week1_Report.md (and later weekly reports), docs/PROJECT_PROGRESS.md and docs/AI_Usage_Log.md consistent with the code and results.
- Homework documents: plain English, short sentences, normal keyboard characters, no tables unless the lecturer's template requires them.
- Explanations to the team in chat: Vietnamese.
