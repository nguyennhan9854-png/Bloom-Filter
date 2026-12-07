# Week 1.1 Review Report

Date: 2026-12-07.
Scope: fixes after an independent review of the Week 1 code by ChatGPT. Corrections implemented by Claude. No student has verified this update yet.
Week 2 experiments were NOT implemented.

## 1. Issues found

Issue 1. Hash parity link (FNV-1a and DJB2)

- Severity: HIGH for experiments. It does not cause wrong answers (no false negatives), but it makes the measured FPR much higher than theory when m is even.
- Root cause: both hashes start from an odd value and multiply by an odd constant, so their lowest bits are always equal. With even m, start and step share parity, and half of all items use only even bits.
- Fix: no silent change. The baseline stays the default and is documented. Added an experimental Mixedbasehashes and a diagnostic tool. Documented that prime m or the mixed hash avoids the problem.
- Details: Hash_Quality_Review.md.

Issue 2. DataGenerator rejected feasible requests

- Severity: MEDIUM. Valid small or dense requests failed (for example 14 of 26 one-letter words).
- Root cause: the check required the request to be at most half of all possible words, even when enough words existed.
- Fix: the capacity check now only rejects impossible requests. Dense requests use full enumeration plus a seeded shuffle. Random generation has a bounded number of attempts.

Issue 3. Missing overflow and limit checks in DataGenerator

- Severity: MEDIUM. memberCount + nonMemberCount could overflow. Very long word lengths were not limited.
- Root cause: no checks for these cases.
- Fix: overflow-safe sum, saturating arithmetic in the capacity count, maximum word length 64, practical limits of 10 million words per call and 2 million words for enumeration.

Issue 4. add() and might_contain() built a temporary vector

- Severity: LOW (performance only; results were correct).
- Root cause: both called Gethashindices(), which allocates a vector of k indices. might_contain() could not stop generating indices early.
- Fix: a private helper Makeprobesequence() computes start and step once. add() and might_contain() generate indices in the loop. might_contain() stops at the first 0 bit. Gethashindices() is kept for debugging and tests and uses the same helper, so there is no duplicated set-up logic.

Issue 5. Inaccurate mathematical wording

- Severity: MEDIUM for the report and oral defense.
- Root cause: Week 1 documents said the implementation always equals (h1 + i * h2) mod m, said a prime m always avoids repeats, and used "=" for approximate formulas.
- Fix: documents and comments now state the zero-step exception, the condition k <= m for distinct indices with prime m, and use "~=" for approximations. Added the Jensen argument, the optimal-k derivation, and the difference between persistent, auxiliary and process memory.

## 2. Files modified

Code:

- include/BloomFilter.h, src/BloomFilter.cpp: optimized add() and might_contain(); private Makeprobesequence(); corrected comments.
- include/HashFunctions.h, src/HashFunctions.cpp: added Mix64() and Mixedbasehashes() (experimental, not default). Baseline unchanged.
- include/DataGenerator.h, src/DataGenerator.cpp: new capacity check, overflow checks, length limit, enumeration fallback, bounded retries, Possiblewordcount().
- tests/test_bloom.cpp: T01 to T30 unchanged; added T31 to T41.
- tools/hash_diagnostic.cpp: new diagnostic program (target bloom_diagnostic).
- tools/independent_hashes.py: now asserts all values, including "acb", non-ASCII strings and the parity property.
- CMakeLists.txt: added bloom_diagnostic target.

Documents:

- New: docs/Hash_Quality_Review.md, docs/Week1_Review.md.
- Updated: README.md, docs/Week1_Report.md, docs/Theoretical_Analysis.md, docs/Hand_Trace.md, docs/Oral_Defense_Week1.md, docs/AI_Usage_Log.md, docs/Task_Assignment_Week1.md, docs/Self_Explanation_Nhan.md, docs/Self_Explanation_Luan.md.

Results:

- results/week1_test_results.txt (41 tests), results/week1_hand_trace_output.txt, results/hash_diagnostic_results.txt, results/independent_hashes_output.txt, results/week1_1_equivalence_check.txt, results/week1_1_console_input_check.txt.

## 3. Complexity before and after

add(item):

- Before: O(L + k) time, O(k) auxiliary memory (vector).
- After: O(L + k) time, O(1) auxiliary memory.

might_contain(item):

- Before: O(L + k) time in all cases (all k indices generated first), O(k) auxiliary memory.
- After: worst case O(L + k), best case O(L + 1) (stops at the first 0 bit), O(1) auxiliary memory.

Persistent memory is unchanged: m bits plus a few fields.

## 4. Proof that results did not change

- T38 compares add() and might_contain() with a reference built from Gethashindices(), for 15 (m, k) pairs. 0 mismatches.
- T17 compares indices with the formula computed directly in the test.
- A separate driver was compiled against the Week 1 sources and the Week 1.1 sources. For 11 configurations and 100,000 queries on the seed-42 data, set-bit counts and every query result were identical (results/week1_1_equivalence_check.txt).
- The hand-trace demo output is byte-identical to the Week 1 saved file.
- DataGenerator(42).Generate(50000, 50000) gives byte-identical data to Week 1, so the diagnostic is reproducible.

## 5. Regression test results (real run)

Environment: Ubuntu 24.04.5 LTS (Linux 6.18), g++ 13.3.0, C++17, CMake Release. Not run on Windows.

- bloom_tests: 41 of 41 PASS, exit code 0.
- CTest: 1 of 1 test passed.
- Compiler warnings with -Wall -Wextra -Wpedantic: 0 (g++ and clang++ 18).
- AddressSanitizer and UndefinedBehaviorSanitizer: no reports for bloom_tests, bloom_diagnostic, and a scripted bloom_demo session.
- independent_hashes.py: all assertions pass, exit code 0.
- Console input check: letters, negative numbers, empty lines, a 20-digit number, m = 0, k = 0, k = 65 and k = 1,000,000,000 are all rejected with a message. Saved in results/week1_1_console_input_check.txt.
- No false negatives in any test or diagnostic run.

New tests:

- T31 null hasher rejected.
- T32 m = SIZE_MAX/2 + 1 rejected before allocation.
- T33 empty dataset.
- T34 invalid generator lengths (0,5), (6,5), (1,65).
- T35 14 of 26 one-letter words works; 26 of 26 works and is reproducible.
- T36 27 of 26 rejected.
- T37 overflow and limit rejected; capacity saturates for lengths 1..64.
- T38 optimized operations equal the reference.
- T39 non-ASCII bytes hash to the independent Python values.
- T40 baseline parity link documented (a known defect, not a goal).
- T41 mixed hash: no parity link measured on 2000 words (971 of 2000 differ).

## 6. Hash-quality findings (diagnostic)

- Baseline lowest bits equal for 50,000 of 50,000 members.
- Baseline, even m: observed FPR 11.270%, 3.934%, 2.150%, 0.362% against theory 9.185%, 2.168%, 0.819%, 0.046%.
- Baseline, prime m: observed 9.248%, 2.202%, 0.876%, 0.040%. Close to theory.
- Mixed hash: close to theory for both even and prime m.
- A simple load-imbalance model predicts the even-m numbers closely (for example 2.166% vs 2.150%).
- These are diagnostic numbers from one seed, not the Week 2 benchmark.

## 7. Remaining limitations

- Not built or run on Windows.
- Baseline hash still has the parity link (kept on purpose as the baseline).
- Double hashing indices are not independent, even with prime m or the mixed hash.
- No delete operation.
- DataGenerator limits: word length 64, 10 million words per call, enumeration only up to 2 million possible words. A dense request above that is rejected.
- Random generation picks the word length uniformly, so short lengths are over-represented relative to their share of all words. This does not affect correctness.
- Week 2 experiments not started.

## 8. Student verification checklist

Nguyen Trong Nhan:

- [ ] Read the new add(), might_contain() and Makeprobesequence() and explain why auxiliary memory is now O(1).
- [ ] Explain the parity proof in Hash_Quality_Review.md section 4 in your own words.
- [ ] Build on Windows and run bloom_tests, bloom_demo and bloom_diagnostic.

Phan Van Hai Luan:

- [ ] Redo the optimal-k derivation and the Jensen argument on paper.
- [ ] Run bloom_diagnostic on Windows and compare with results/hash_diagnostic_results.txt.
- [ ] Run python tools/independent_hashes.py.
- [ ] Check T35 to T37 by reading DataGenerator.cpp.

Both:

- [ ] Decide for Week 2: prime m with the baseline, the mixed hash, or both. Write the decision and reason in the Week 2 plan.
- [ ] Update the AI Usage Log with anything you personally verify or change.
