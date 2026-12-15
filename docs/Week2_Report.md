# Week 2 Report - Bloom Filter for Approximate Membership

Data Structures and Algorithms (DASA240179E_01FIE). Lecturer: Huynh Xuan Phung. Date: 2026-12-15.

Every number in this report comes from the real output files in results/week2/ (Linux cloud workspace, 2026-12-15) and results/week2/windows/ (Windows runs, 2026-12-15). The code, tests T56-T69, Linux runs and this report were made by Claude (AI) at the team's request; see Section 27. Student-owned work for Week 2 is listed in Section 28. Done so far by Nhan: handwritten hand trace Part D (Section 24), own test T-NHAN-01 (Section 23) and the Windows run (Section 26). Done by Luan: own test T-LUAN-01 (Section 23) and handwritten hand trace Part E (Section 24). Both students answered their Self-Explanation worksheets (Section 25). Still to come: the oral explanation without notes.

## 1. Cover information

- Project: Bloom Filter for Approximate Membership.
- Course: Data Structures and Algorithms, class DASA240179E_01FIE, HCMC University of Technology and Education.
- Lecturer: Huynh Xuan Phung.
- Repository: https://github.com/nguyennhan9854-png/Bloom-Filter (Week 1 approved version: tag week1, commit 0b61c49).

## 2. Project information

- Language: C++17. Build: CMake (Linux, Windows) or g++ directly (tools/run_week2_windows.ps1).
- Programs: bloom_demo (BLOOM LAB console), bloom_tests (71 automated tests: T01-T69, Nhan's T-NHAN-01 and Luan's T-LUAN-01), bloom_week2 (Week 2 experiments), bloom_diagnostic (Week 1.1 hash diagnostic).
- Core: BloomFilter (m bits, k positions by double hashing), three hash strategies (Standard FNV-1a + DJB2, Mixed, Toy), DataGenerator, ExperimentStats, and the new Experiment module.

## 3. Team members

- Nguyen Trong Nhan, student ID 25110047. Area: core algorithm, hash functions, early exit, console.
- Phan Van Hai Luan, student ID 25110040. Area: data generation, statistics, experiments, analysis.

## 4. Week 1 summary

- Bloom filter with double hashing (FNV-1a + DJB2), early exit, Query Trace and three hash strategies.
- 55 automated tests: 55 PASS, exit code 0, on Linux and on Windows (g++ 16.2.0, MSYS2).
- Small membership evaluation: m = 1000, k = 7, 100 + 100 words: TP 100, TN 99, FP 1, FN 0, FPR 1.00%, theory 0.819%.
- Handwritten hand-trace Part C (a copy of an AI reference sheet, checked against the program).
- Known weakness found in Week 1.1: the lowest bits of FNV-1a and DJB2 are always equal (docs/Hash_Quality_Review.md).

## 5. Lecturer's review of Week 1 and how Week 2 answers it

The lecturer approved Week 1 after checking the repository (commits 0c09b7f and 0b61c49, the 55 tests against the log, the FPR value 0.819%, the honest AI log). Requests for Week 2:

| Lecturer request | Status | Where |
|---|---|---|
| Each student explains every hash function and early exit without looking at the code | Student-owned, not done yet. Study material prepared | docs/week2/Oral_Defense_*.md, Self_Explanation_Study_Guide_*.md |
| Change or write code/tests independently, at least one test designed by each student | Nhan: T-NHAN-01 added (written with help of ChatGPT). Luan: T-LUAN-01 added (written with help of ChatGPT GPT-6.2). Now 71/71 PASS on Windows and Linux. Both tests were written with AI help, so they are not claimed as fully independent work | Section 23; results/week2/windows/Nhan_Personal_Test.txt |
| Complete docs/Self_Explanation | Done 2026-12-15: Nhan 37 of 37, Luan 32 of 32 answers, written with declared AI help; the oral explanation without notes is still to come | docs/Self_Explanation_Nhan.md, docs/Self_Explanation_Luan.md |
| Week 2 handwritten work computed independently, with name, ID and date | Nhan: Part D handwritten with name, ID and date (2026-12-15), written with help of AI reference material, all values correct; independence not verified. Luan: Part E handwritten with name, ID, date (2026-12-15) and signature, written with help of a reference solution made with ChatGPT GPT-6.2, all values correct, checked against bloom_demo option 6; not claimed as fully independent | Section 24; docs/week2/evidence/ |
| 50,000 + 50,000 items, at least 4 (m, k) settings, theory vs experiment, explain the gap | Done (8 settings, 2 hashes, 5 seeds) | Sections 9 to 19, results/week2/ |

## 6. Week 2 goals

1. Run the official experiment: 50,000 members and 50,000 non-members.
2. At least four (m, k) settings; eight were used to study m and k separately.
3. Compare the measured FPR with the theory and explain the differences with data.
4. Measure time, memory and the effect of early exit.
5. Add meaningful tests, keep all Week 1 tests.
6. Prepare new hand-trace problems, study guides and oral-exam material.

## 7. Task assignment

Responsibility (not authorship): Nhan for the filter, hashing, early exit and the console lab; Luan for data, statistics, experiments and analysis. The full list, including what only the students can do, is in docs/week2/Task_Assignment_Week2.md.

## 8. New features

- Experiment module (include/Experiment.h, src/Experiment.cpp): Runexperiment(), Week2suite(), Wilsoninterval(), Optimalhashcount(), Isprime(), Datasetdigest(), Analyzepositions(), CSV output.
- bloom_week2 (tools/week2_experiments.cpp): runs the whole suite, the hash comparison and the benchmark, checks every result and writes results/week2/.
- BloomFilter::Getstoragebytes(): bytes really reserved by the bit array.
- Console menu [9] Week 2 Experiment Lab: one experiment (preset E01-E08 or custom m, k), the full suite, the hash comparison, CSV export. Invalid input (0, negative, letters, too large) is rejected.
- Console menu [6] now also shows the Week 2 hand traces Part D (Nhan) and Part E (Luan).
- tools/week2_independent_check.py, tools/make_week2_charts.py, tools/run_week2_windows.ps1.
- Week 1 behaviour is unchanged: the 55 Week 1 tests still pass with the same expected values.

## 9. Experiment design

One run: build the filter, insert the 50,000 members (timed), query all 50,000 members and 50,000 non-members (timed, probes counted), compute the measures, discard the filter. The truth for TP, TN, FP, FN comes from the two word lists, never from the filter. Each setting runs with two hash strategies (Standard, Mixed) and five seeds: 80 runs, 8 million queries. Details: docs/week2/Experiment_Design.md.

## 10. Data generation

- DataGenerator(seed): lowercase words of length 5 to 10, std::mt19937_64 with plain %, one shared "used" set.
- Seeds 42, 1001, 2026, 31337, 777777. One dataset per seed, shared by every setting.
- Checked for every seed: exactly 50,000 + 50,000 words, no duplicates, no overlap, the same digest when generated again (results/week2/week2_dataset_validation.txt, test T61).
- Independent check: a Python re-implementation of mt19937_64 and the word rule produced the same digest for seed 42 (0x51cca0553ff3b55e).

## 11. The (m, k) settings

| ID | m | k | m / n | Purpose |
|---|---:|---:|---:|---|
| E01 | 250,000 | 3 | 5 | effect of m (k = 3) |
| E02 | 500,000 | 3 | 10 | effect of m; k = 3 point of the k series |
| E03 | 750,000 | 3 | 15 | effect of m |
| E04 | 1,000,000 | 3 | 20 | effect of m |
| E05 | 500,000 | 1 | 10 | effect of k (m = 500,000) |
| E06 | 500,000 | 5 | 10 | effect of k |
| E07 | 500,000 | 7 | 10 | k near k_opt = 6.93 |
| E08 | 500,000 | 10 | 10 | k above k_opt |

## 12. Experiment results

- 80 runs, all consistency checks passed (bloom_week2 exit code 0).
- FN = 0 and FNR = 0% in every run; TP = 50,000 in every run; TP + FN = 50,000, TN + FP = 50,000, total 100,000.
- Raw data: results/week2/week2_experiment_results.csv (35 columns per run). Readable summary: results/week2/week2_experiment_results.txt.
- An independent Python program recomputed the false positives and set bits of all 16 seed-42 runs and got the same numbers as the C++ program (results/week2/week2_independent_check.txt).

## 13. FPR comparison

FPR pooled over the five seeds (250,000 non-member queries per cell). Gap in percentage points. Parity model: Section 17.

| ID | m | k | m/n | k_opt | Theory FPR | Mixed FPR (95% CI) | Mixed gap | Standard FPR (95% CI) | Standard gap | Parity model |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| E01 | 250,000 | 3 | 5 | 3.47 | 9.185% | 9.208% (9.095 to 9.322) | +0.023 | 11.296% (11.172 to 11.420) | +2.111 | 11.342% |
| E02 | 500,000 | 3 | 10 | 6.93 | 1.741% | 1.759% (1.708 to 1.811) | +0.018 | 2.306% (2.247 to 2.365) | +0.565 | 2.333% |
| E03 | 750,000 | 3 | 15 | 10.40 | 0.596% | 0.624% (0.594 to 0.656) | +0.029 | 0.863% (0.827 to 0.900) | +0.267 | 0.824% |
| E04 | 1,000,000 | 3 | 20 | 13.86 | 0.270% | 0.278% (0.258 to 0.300) | +0.008 | 0.385% (0.362 to 0.410) | +0.115 | 0.380% |
| E05 | 500,000 | 1 | 10 | 6.93 | 9.516% | 9.468% (9.354 to 9.583) | -0.048 | 9.550% (9.435 to 9.666) | +0.034 | 9.516% |
| E06 | 500,000 | 5 | 10 | 6.93 | 0.943% | 0.947% (0.910 to 0.986) | +0.004 | 1.840% (1.788 to 1.893) | +0.896 | 1.837% |
| E07 | 500,000 | 7 | 10 | 6.93 | 0.819% | 0.840% (0.805 to 0.876) | +0.020 | 2.132% (2.076 to 2.189) | +1.313 | 2.166% |
| E08 | 500,000 | 10 | 10 | 6.93 | 1.019% | 1.046% (1.007 to 1.087) | +0.027 | 4.152% (4.074 to 4.231) | +3.133 | 4.137% |

## 14. Charts

All charts are drawn by tools/make_week2_charts.py directly from the CSV files.

![Figure W2-1](week2/charts/01_fpr_measured_vs_theory.png)

*Figure W2-1. Measured FPR of both hashes (95% interval) and the theory for E01-E08.*

![Figure W2-2](week2/charts/02_effect_of_m.png)

*Figure W2-2. Effect of m at k = 3.*

![Figure W2-3](week2/charts/03_effect_of_k.png)

*Figure W2-3. Effect of k at m = 500,000; lowest FPR at k = 7, next to k_opt = 6.93.*

![Figure W2-4](week2/charts/04_fill_ratio.png)

*Figure W2-4. Measured fill ratio vs the expected 1 - e^(-kn/m).*

![Figure W2-5](week2/charts/05_timing.png)

*Figure W2-5. Insert and query time per operation vs k (median of 9 runs).*

![Figure W2-6](week2/charts/06_early_exit.png)

*Figure W2-6. Average probes per non-member query vs k.*

![Figure W2-7](week2/charts/07_memory_vs_fpr.png)

*Figure W2-7. Memory (bits per item) vs FPR at k = 3.*

![Figure W2-8](week2/charts/08_hash_comparison.png)

*Figure W2-8. Even m vs prime m, Standard vs Mixed, k = 7: FPR and share of positions on even bits.*

## 15. Theory

- P(a bit is still 0) = (1 - 1/m)^(kn) ~= e^(-kn/m), assuming uniform and independent positions.
- Theoretical FPR ~= (1 - e^(-kn/m))^k. It is an approximation: double hashing positions are not independent, positions can repeat, E[(X/m)^k] >= (E[X]/m)^k by Jensen's inequality, and e^(-1) replaces (1 - 1/m)^m.
- Measured FPR = FP / (FP + TN). FNR = FN / (FN + TP). Accuracy = (TP + TN) / all queries.
- k_opt = (m / n) ln 2: 3.47 (m/n = 5), 6.93 (10), 10.40 (15), 13.86 (20).
- Fill ratio = set bits / m, expected 1 - e^(-kn/m).
- Gap = measured - theory, in percentage points; not the same as a relative difference in percent.
- 95% Wilson interval for the FPR. The queries of one run share one filter, so the interval describes the sampling error of the non-member sample, not every source of variation.
- Full derivations: docs/week2/Experiment_Analysis.md, Section 1.

## 16. Analysis of the measured results

- Mixed hash: the theory is inside the 95% interval in all 8 settings; the largest gap is 0.048 percentage points (E05).
- Effect of m (Mixed, k = 3): 9.21% (m = 250,000), 1.76%, 0.62%, 0.28% (m = 1,000,000).
- Effect of k (Mixed, m = 500,000): 9.47% (k = 1), 1.76% (3), 0.95% (5), 0.84% (7, the minimum), 1.05% (10). The best integer k is next to k_opt = 6.93.
- Standard hash: 1.2 to 4.1 times the theory for k > 1 (E08: 4.152% vs 1.019%). With k = 1 it matches the theory (9.550% vs 9.516%).
- One seed alone moves the FPR by about +-0.1 percentage points; this is why five seeds were pooled.

## 17. Gap analysis

- Cause for the Standard hash: the lowest bits of FNV-1a and DJB2 are always equal (test T40). With an even m, start and step always have the same parity. About half of the items use only even bits and the other half use alternating bits, so even bits carry more load than odd bits.
- Model: FPR ~= 0.5 p_even^k + 0.5 p_odd^ceil(k/2) p_even^floor(k/2) with lambda_even = n(k + floor(k/2))/m and lambda_odd = n ceil(k/2)/m. It predicts the measured Standard FPR within 0.05 percentage points for every k >= 3 (E07: 2.166% vs 2.132%).
- Evidence that the parity link is the cause, not chance: (1) the even-bit share is 71.5%, the model gives 71.43%; (2) with the prime m = 500,009 the Standard hash gives 0.812% (theory 0.819%); (3) k = 1 has no step and shows no gap; (4) the gap grows with k exactly as the model says.
- Mixed hash: the remaining gaps are within sampling error; Jensen's inequality adds a much smaller positive bias.
- Not concluded: that Mixed or a prime m makes the positions truly independent, or that one of them is better than the other (their intervals overlap).

## 18. Hash quality

| Setting | m | Pooled FPR (95% CI) | Theory | Fill (expected) | Even-bit share | Items with all 7 positions even (avg) | Repeated positions per run (avg) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Standard even m | 500,000 | 2.132% (2.076 to 2.189) | 0.819% | 48.08% (50.34%) | 71.5% | 25037 | 1.8 |
| Mixed even m | 500,000 | 0.840% (0.805 to 0.876) | 0.819% | 50.32% (50.34%) | 50.0% | 12495 | 1.8 |
| Standard prime m | 500,009 | 0.812% (0.778 to 0.848) | 0.819% | 50.34% (50.34%) | 50.0% | 2092 | 0.0 |
| Mixed prime m | 500,009 | 0.828% (0.794 to 0.865) | 0.819% | 50.37% (50.34%) | 50.0% | 2036 | 0.0 |

- Items with all 7 positions even: about half for Standard with even m (start and step always share parity), about a quarter for Mixed with even m (independent parity, 1/2 x 1/2), about 2,000 with the prime m.
- Repeated positions inside one item: about 2 per run with the even m, 0 with the prime m.
- Standard with even m also sets fewer bits (48.08% instead of the expected 50.34%), because positions pile up on the even bits.

## 19. Early exit

| ID | Mixed fill | Standard fill | Expected fill | Mixed probes per non-member | Standard probes per non-member | Mixed saved | Standard saved |
|---|---:|---:|---:|---:|---:|---:|---:|
| E01 | 45.12% | 44.01% | 45.12% | 1.657 | 1.683 | 22.38% | 21.95% |
| E02 | 25.91% | 25.55% | 25.92% | 1.326 | 1.341 | 27.89% | 27.66% |
| E03 | 18.13% | 17.95% | 18.13% | 1.217 | 1.222 | 29.72% | 29.63% |
| E04 | 13.92% | 13.82% | 13.93% | 1.160 | 1.163 | 30.66% | 30.61% |
| E05 | 9.51% | 9.52% | 9.52% | 1.000 | 1.000 | 0.00% | 0.00% |
| E06 | 39.31% | 38.13% | 39.35% | 1.632 | 1.692 | 33.68% | 33.08% |
| E07 | 50.32% | 48.08% | 50.34% | 1.998 | 2.137 | 35.73% | 34.74% |
| E08 | 63.22% | 58.50% | 63.21% | 2.690 | 3.060 | 36.55% | 34.70% |

- Members and false positives always read k bits (checked in every run and in test T58). Only true negatives stop early.
- If the bits were random with fill ratio f, a non-member would need (1 - f^k)/(1 - f) probes on average. Mixed agrees closely: E07 1.998 measured vs 1.997, E08 2.690 vs 2.691.
- Even at k = 10, a non-member needs fewer than 3 probes on average with the Mixed hash. The saved ratio over all queries stays below 50% because members never save.
- Early exit does not save the O(L) hashing cost.

## 20. Performance

Seed 42, median of 9 runs, Linux cloud workspace (2 cores, shared). Times depend on the computer.

| ID | m | k | Strategy | Insert (ms, 50,000 items) | Query (ms, 100,000 queries) | ns per insert | ns per query | Bit array bytes (m/8) | Reserved bytes |
|---|---:|---:|---|---:|---:|---:|---:|---:|---:|
| E01 | 250,000 | 3 | Standard | 2.464 | 3.755 | 49.3 | 37.5 | 31,250 | 31,256 |
| E02 | 500,000 | 3 | Standard | 2.178 | 3.476 | 43.6 | 34.8 | 62,500 | 62,504 |
| E03 | 750,000 | 3 | Standard | 2.121 | 3.325 | 42.4 | 33.3 | 93,750 | 93,752 |
| E04 | 1,000,000 | 3 | Standard | 1.331 | 2.159 | 26.6 | 21.6 | 125,000 | 125,000 |
| E05 | 500,000 | 1 | Standard | 1.432 | 2.875 | 28.6 | 28.8 | 62,500 | 62,504 |
| E06 | 500,000 | 5 | Standard | 3.234 | 4.232 | 64.7 | 42.3 | 62,500 | 62,504 |
| E07 | 500,000 | 7 | Standard | 4.581 | 5.229 | 91.6 | 52.3 | 62,500 | 62,504 |
| E08 | 500,000 | 10 | Standard | 6.444 | 6.244 | 128.9 | 62.4 | 62,500 | 62,504 |
| E01 | 250,000 | 3 | Mixed | 2.219 | 2.574 | 44.4 | 25.7 | 31,250 | 31,256 |
| E02 | 500,000 | 3 | Mixed | 2.131 | 3.525 | 42.6 | 35.3 | 62,500 | 62,504 |
| E03 | 750,000 | 3 | Mixed | 2.093 | 3.477 | 41.9 | 34.8 | 93,750 | 93,752 |
| E04 | 1,000,000 | 3 | Mixed | 2.068 | 3.434 | 41.4 | 34.3 | 125,000 | 125,000 |
| E05 | 500,000 | 1 | Mixed | 1.221 | 2.495 | 24.4 | 25.0 | 62,500 | 62,504 |
| E06 | 500,000 | 5 | Mixed | 3.368 | 4.354 | 67.4 | 43.5 | 62,500 | 62,504 |
| E07 | 500,000 | 7 | Mixed | 4.641 | 5.276 | 92.8 | 52.8 | 62,500 | 62,504 |
| E08 | 500,000 | 10 | Mixed | 6.370 | 5.404 | 127.4 | 54.0 | 62,500 | 62,504 |

- Insert time grows with k (about 24 to 29 ns per item at k = 1, about 128 ns at k = 10).
- Query time grows more slowly thanks to early exit (about 25 to 29 ns at k = 1, 54 to 62 ns at k = 10).
- Standard and Mixed take about the same time for the same k.
- Single rows are noisy on a shared machine (E04 Standard was faster than the other k = 3 rows); differences below about 30% are not meaningful.

## 21. Memory

- Theory: m / 8 bytes. Real: std::vector<bool> reserves whole 64-bit words, so at most 8 bytes more (test T59). Example: 500,000 bits = 62,500 bytes in theory, 62,504 bytes reserved.
- The BloomFilter object itself: 88 bytes on this 64-bit Linux build.
- At k = 3: 5 bits per item gave 9.2% FPR, 10 bits 1.8%, 15 bits 0.62%, 20 bits 0.28% (Mixed).
- For comparison, a hash set of the same 50,000 words would need more than 1.6 MB.

## 22. Complexity

| Operation | Time | Extra memory |
|---|---|---|
| Constructor, Clear | O(m) | O(m / 8) bytes for the array |
| One base hash (FNV-1a, DJB2, fmix64, toy) | O(L) | O(1) |
| Add | O(L + k) | O(1) |
| Mightcontain / Inspectquery | best O(L + 1), worst O(L + k) | O(1) |
| Gethashindices (display only) | O(L + k) | O(k) |
| DataGenerator.Generate (sparse) | about O(N L) expected | O(N L) |
| One experiment run | O(m + n(L + k) + q(L + k)) | O(m / 8) plus the dataset |

L = word length, n = items inserted, q = queries, N = words generated. The time of Add and of a query does not depend on n. The hashing cost O(L) is always paid, so a query is O(L + k), not O(k). Details: docs/week2/Experiment_Analysis.md, Section 9.

## 23. Tests

- 71 tests: T01-T55 from Week 1 (inputs and expected values unchanged), T56-T69 new (written by AI), T-NHAN-01 (added by Nhan) and T-LUAN-01 (added by Luan).
- Result before T-NHAN-01: 69 PASS, 0 FAIL, exit code 0; CTest passes (results/week2/week2_test_results.txt).
- Result after T-NHAN-01: 70 PASS, 0 FAIL, exit code 0 on Windows (results/week2/windows/Nhan_Personal_Test.txt, run by Nhan) and on Linux (results/week2/week2_test_results_70_linux.txt, 0 warnings, CTest passes, ASan/UBSan clean: results/week2/week2_sanitizer_70_linux.txt).
- T-NHAN-01 "Query before and after insertion" (Nhan, written with help of ChatGPT): toy hash, m = 17, k = 4, item "nhan". Before Add the query is false after 1 probe; after Add it is true after 4 probes. Expected "false, 1, true, 4". Hand check: h1 = 110 + 104 + 97 + 110 = 421, h2 = 1 + (110 mod 7) = 6, indices 13, 2, 8, 14; bit 13 is 0 in the empty filter, so the query stops at the first probe.
- The test was copied into the repository from Nhan's file without changing its code (checked token by token; only the brace position was changed to the project style).
- Result after T-LUAN-01 (current): 71 PASS, 0 FAIL, exit code 0 on Windows (results/week2/windows/Luan_Personal_Test.txt) and on Linux (results/week2/week2_test_results_71_linux.txt, 0 warnings, CTest passes, ASan/UBSan clean: results/week2/week2_sanitizer_71_linux.txt). The two logs are equal except the Actual line of T59 (storage bytes, see Section 26).
- T-LUAN-01 "FPR after additional true negatives" (Luan, written with help of ChatGPT GPT-6.2): records 3 false positives and 1 true negative in ExperimentStats, so FPR = 3 / (3 + 1) = 0.75; then 8 more true negatives, so FPR = 3 / (3 + 9) = 0.25 and the total is 12 queries. Expected "0.75, 0.25, 3, 9, 12". The test shows that FPR uses only non-members and falls when more true negatives are recorded.
- T-LUAN-01 was copied into the repository from the team's file without changing its code (checked token by token; only the indentation and one empty line were fixed to the project style).

![Figure W2-L1](week2/evidence/Luan_Test_Code.png)

*Figure W2-L1. Source code of T-LUAN-01 (screenshot sent by the team).*

![Figure W2-L2](week2/evidence/Luan_Test_PASS.png)

*Figure W2-L2. T-LUAN-01 in Luan_Personal_Test.txt: Expected and Actual "0.75, 0.25, 3, 9, 12", PASS.*

![Figure W2-L3](week2/evidence/Luan_71_Tests_PASS.png)

*Figure W2-L3. Summary of the same log: 71 tests, 71 passed, 0 failed.*
- New tests: T56 hand trace D (early exit at probes 1, 2, 3, 4), T57 constant non-zero step for 3 hashes and 6 values of m, T58 50,000 members found with k probes each, T59 storage bytes, T60 parity even-bit share, T61 dataset 50,000 + 50,000, T62 hand trace E, T63 experiment counters, T64 Wilson interval, T65 theory and k_opt, T66 prime check, T67 CSV row, T68 experiment input validation, T69 Mixed agrees with theory and Standard with even m does not.
- Expected values of the new tests come from Python or from formulas, not from the program's own output.
- Quality checks: 0 warnings with -Wall -Wextra -Wpedantic -Wshadow; AddressSanitizer and UndefinedBehaviorSanitizer clean for the tests, the suite and a console session; a deliberate mutation (early exit removed) makes 12 tests fail with exit code 1 (results/week2/week2_quality_checks.txt).

## 24. Hand-trace documents

- Part D (Nhan): toy hash, m = 13, k = 4, insert hat and ram, six queries that stop at probes 1, 2, 3, 4, plus a false positive. Guide: docs/week2/Hand_Trace_Nhan_Guide.md.
- Part E (Luan): toy hash, m = 17, k = 3, insert cow, hen, owl, yak, four members and four non-members, TP/TN/FP/FN, FPR, fill ratio, theory. Guide: docs/week2/Hand_Trace_Luan_Guide.md.
- The guides contain the problem and the method only. The answers are in a separate answer key (docs/week2/Hand_Trace_Answer_Key.md) made by an independent Python script, and in the program output (menu 6). Tests T56 and T62 check the same values.
- Luan's handwritten Part E: done 2026-12-15 (see below).

### Handwritten Part D by Nguyen Trong Nhan (25110047)

Five photos of paper pages, sent by Nhan on 2026-12-15 and kept unchanged (PNG, checksums in docs/week2/evidence/SHA256SUMS.txt). The pages carry his name, student ID, lecturer, date (15/12/2026) and signature.

How it was made, as far as can be checked: Nhan wrote the trace by hand on paper. The page layout (sections 1 to 11) follows an AI-made reference sheet that the team had before, so the work was done with the help of AI reference material. The pages show his own corrections (the Start value of "hat" and bit 5 after "hat" were rewritten, and the result of "pen" was changed from "Definitely not present" to "Possibly present, FP"). Whether every step was computed without looking at the reference cannot be verified, so this report does not call it a fully independent calculation.

![Figure W2-D1](week2/evidence/Nhan_Hand_Trace_Part_D_01.png)

*Figure W2-D1. Nhan, hand trace Part D, page 1: header, setup, ASCII table, formulas, empty array, insert "hat".*

![Figure W2-D2](week2/evidence/Nhan_Hand_Trace_Part_D_02.png)

*Figure W2-D2. Page 2: indices of "hat", array after "hat", insert "ram".*

![Figure W2-D3](week2/evidence/Nhan_Hand_Trace_Part_D_03.png)

*Figure W2-D3. Page 3: final bit array, fill ratio, the six queries and the result summary.*

![Figure W2-D4](week2/evidence/Nhan_Hand_Trace_Part_D_04.png)

*Figure W2-D4. Page 4: TP, TN, FP, FN, FPR, FNR, early exit and explanations.*

![Figure W2-D5](week2/evidence/Nhan_Hand_Trace_Part_D_05.png)

*Figure W2-D5. Page 5: last explanation, conclusion, program verification, date and signature.*

Check against the program (bloom_demo option 6, Part D; test T56) and an independent Python script:

| Value | Handwritten | Program | Result |
|---|---|---|---|
| m, k | 13, 4 | 13, 4 | match |
| hat: h1, h2, Start, Step, indices | 317, 7, 5, 7, [5, 12, 6, 0] | same | match |
| ram: h1, h2, Start, Step, indices | 320, 3, 8, 3, [8, 11, 1, 4] | same | match |
| Bits after hat / after ram | 1000011000001 / 1100111010011 | same | match |
| Set bits, fill ratio | 8, 61.54% | 8, 61.54% | match |
| Probes hat, ink, jam, map, box, pen | 4, 1, 2, 3, 4, 4 | same | match |
| TP, TN, FP, FN | 1, 4, 1, 0 | 1, 4, 1, 0 | match |
| FPR, FNR | 20%, 0% | 1/5 = 20%, 0/1 = 0% | match |
| Max, actual, saved probes | 24, 18, 6 (25%) | 24, 18, 6 (25%) | match |

Small notes, not calculation errors: the title says "EARLY EXIST" (should be "EXIT"); in section 11 the "Expected total probes" value is hard to read and looks like 16 (the correct value 18 is written on the next line).

### Handwritten Part E by Phan Van Hai Luan (25110040)

Four photos of paper pages and five screenshots of the bloom_demo run, sent by the team on 2026-12-15 and kept unchanged. The figures below show the corrected pages (version 2, photographed at about 21:39 after Luan fixed the notes listed at the end of this section); the first photos are kept as history (PNG, checksums in docs/week2/evidence/SHA256SUMS.txt). Page 1 carries his name, student ID, lecturer and date (15/12/2026); page 4 carries the program check, the date and his signature.

How it was made, as declared by the team: Luan wrote the trace by hand on paper with the help of reference material and a solution made with ChatGPT GPT-6.2. The page layout follows that reference. Some small corrections are visible on the pages (for example the value of i2 for "owl" and the h2 line of "ape"). This report does not call it a fully independent calculation.

![Figure W2-E1](week2/evidence/Luan_Hand_Trace_Part_E_v2_01.png)

*Figure W2-E1. Luan, hand trace Part E, page 1: header, formulas, empty array, insert "cow" and "hen", start of "owl".*

![Figure W2-E2](week2/evidence/Luan_Hand_Trace_Part_E_v2_02.png)

*Figure W2-E2. Page 2: rest of "owl", insert "yak", final array, member queries, "elk" and start of "emu".*

![Figure W2-E3](week2/evidence/Luan_Hand_Trace_Part_E_v2_03.png)

*Figure W2-E3. Page 3: "emu", "ape", "ewe", statistics, theory, explanation of the gap and early exit.*

![Figure W2-E4](week2/evidence/Luan_Hand_Trace_Part_E_v2_04.png)

*Figure W2-E4. Page 4: check against bloom_demo option 6, date and signature.*

![Figure W2-E5](week2/evidence/Luan_Program_Check_Part_E_04.png)

*Figure W2-E5. bloom_demo option 6 on the team's Windows PC: Part E inserts (screenshot 4 of 5).*

![Figure W2-E6](week2/evidence/Luan_Program_Check_Part_E_05.png)

*Figure W2-E6. bloom_demo option 6: Part E queries, TP, TN, FP, FN, FPR, FNR, fill and theory (screenshot 5 of 5).*

Check against the program (screenshots above, bloom_demo option 6; test T62) and an independent Python script:

| Value | Handwritten | Program | Result |
|---|---|---|---|
| m, k, n | 17, 3, 4 | 17, 3, 4 | match |
| cow: h1, h2, Start, Step, indices | 329, 2, 6, 2, [6, 8, 10] | same | match |
| hen: h1, h2, Start, Step, indices | 315, 7, 9, 7, [9, 16, 6] | same | match |
| owl: h1, h2, Start, Step, indices | 338, 7, 15, 7, [15, 5, 12] | same | match |
| yak: h1, h2, Start, Step, indices | 325, 3, 2, 3, [2, 5, 8] | same | match |
| Bits after cow / hen / owl / yak | 00000010101000000 / 00000010111000001 / 00000110111010011 / 00100110111010011 | same | match |
| Probes elk, emu, ape, ewe | 2, 1, 1, 3 (ewe is FP) | checked 2/3, 1/3, 1/3, 3/3 | match |
| TP, TN, FP, FN | 4, 3, 1, 0 | 4, 3, 1, 0 | match |
| FPR, FNR, fill | 25%, 0%, 52.94% | 25.00%, 0.00%, 52.94% | match |
| Theory FPR, gap | 12.98%, +12.02 pp | 12.98% (T62: 0.129806) | match |
| Non-member probes, saved | 7 of 12, 5 saved (41.67%) | 2 + 1 + 1 + 3 = 7 of 4 x 3 = 12 | match |

The program does not print the probe total for Part E; the 7 of 12 comes from its "checked" counts. The "salt" / "slat" example on page 3 is also correct: both start with "s" and have the ASCII sum 436, so the toy hash gives them the same indices.

Notes on the first photos, not calculation errors: "Studen ID" (page 1), the twelfth 0 of the empty bit string looked like a 6 (page 1), "vetification", "Measered" and "FRR. theory" (page 3). Luan corrected all five by hand on the same paper (visible overwriting and correction fluid); the version 2 photos above show the corrected pages, and no calculation was changed. Old photos: docs/week2/evidence/Luan_Hand_Trace_Part_E_01-04.png.


## 25. Self-Explanation and study material

- docs/Self_Explanation_Nhan.md (37 of 37) and docs/Self_Explanation_Luan.md (32 of 32): answered by the students on 2026-12-15 with AI help (each worksheet ends with the student's declaration that AI assistance was used to prepare and organize the explanations). The files were added unchanged as the team sent them.
- Claude checked the facts and numbers quoted in the answers against the code and the result files (member variables, E07 FPR values, prime m, parity model values, diagnostic values, Week 1 toy and Mixed evaluations, T-NHAN-01 and T-LUAN-01): they match. Nhan revised answer 3 the same evening: it now gives 62,500 bytes in theory, 62,500 bytes on Windows (MinGW, 32-bit blocks) and 62,504 bytes on Linux (64-bit blocks), which matches the measured runs (Section 26).
- AI-made study guides that explain the topic of each of the 69 questions, in Vietnamese, with code references and Week 2 data: docs/week2/Self_Explanation_Study_Guide_Nhan.md and docs/week2/Self_Explanation_Study_Guide_Luan.md.
- Oral-exam preparation: docs/week2/Oral_Defense_Nhan.md, docs/week2/Oral_Defense_Luan.md, docs/week2/Quick_Review.md.

## 26. Evidence

- Index with IDs W2-01 to W2-16, C01 to C08 (program output and checks) and S2-D1 to S2-E9 (student evidence): docs/week2/Evidence_Index.md. Checksums: results/week2/SHA256SUMS.txt and docs/week2/evidence/SHA256SUMS.txt.
- Student evidence: Nhan's handwritten Part D, five photos, and Luan's handwritten Part E, four photos and five program screenshots, in docs/week2/evidence/ (Section 24).
- Windows run: Nhan ran tools/run_week2_windows.ps1 on his Windows PC on 2026-12-15. Files: results/week2/windows/ (kept unchanged).
- Windows result: g++.exe (Rev7, Built by MSYS2 project) 16.2.0, Windows 11 Home; 0 warnings; bloom_tests 69/69 PASS, exit code 0; bloom_week2 exit code 0, "Consistency checks: all passed"; 80/80 experiment rows with the same FP, TN and set bits as Linux; dataset digests equal (True).
- Claude compared the Windows files with the Linux files (results/week2/week2_windows_vs_linux_check.txt): 31 of 35 experiment columns are equal in all 80 rows, including TP, TN, FP, FN, set bits, FPR and probes; the hash comparison is equal in all 22 columns. FN = 0 on Windows too.
- What differs: timings (different computer) and storage_bytes. std::vector<bool> keeps bits in 32-bit words with MinGW and in 64-bit words with Linux libstdc++, so the rounded byte count differs by up to 4 bytes (example E01: 31,252 vs 31,256). The theory size m/8 is the same. This is agreement for these two compilers only.
- All other Week 2 program evidence is output from the Linux cloud workspace.

## 27. AI usage

- Claude (Anthropic), model Claude Opus 5.5, wrote all Week 2 code, tests, scripts, charts and documents, and ran the Linux builds, tests and experiments, on 2026-12-15, following the team's Week 2 prompt.
- The students wrote the Week 2 prompt (with the lecturer's review), gave the requirements and must review the results.
- ChatGPT (OpenAI) helped Nhan write his own test T-NHAN-01, and ChatGPT GPT-6.2 helped Luan write T-LUAN-01. Claude copied both tests into the repository unchanged and checked them.
- Luan used reference material and a solution made with ChatGPT GPT-6.2 for his handwritten Part E. Nhan used an AI-made reference sheet for Part D.
- Full record: docs/AI_Usage_Log.md (entries 18 to 22). Declaration for the weekly form: AI_DECLARATION_WEEK2.md.

## 28. Current limitations

- Student-owned items not done yet: explaining the hash functions, early exit and their own work without notes (both students, oral exam).
- Done by both: Self-Explanation answers (Nhan 37, Luan 32), with declared AI help.
- Done by Nhan: handwritten Part D (with help of AI reference material), own test T-NHAN-01 (with help of ChatGPT), the Windows run.
- Done by Luan: own test T-LUAN-01 (with help of ChatGPT GPT-6.2), 71/71 PASS on Windows; handwritten Part E (with help of reference material and a ChatGPT GPT-6.2 solution), checked against bloom_demo.
- The lecturer asked for independent tests and independent handwritten work. All four student items were made with AI help, so this report does not claim that this requirement is fully met; the lecturer decides.
- One data source (random lowercase words); no real word list yet.
- Five seeds per setting; very small FPR values would need more queries.
- Timings come from one shared Linux machine and are not portable benchmarks.
- The default hash is still the Standard (baseline) hash, which has the parity problem with an even m. Changing the default is a team decision for Week 3.
- The Windows run used one compiler (g++ 16.2.0, MSYS2). MSVC was not tested.

## 29. Week 3 plan

- Decide the default hash setup (prime m, Mixed, or both) from the Week 2 data and document the decision.
- A realistic use case with a real word list (for example a spell-check or blocked-word filter), with the source and license of the data.
- Deeper statistics where useful: more seeds for small FPR values, confidence intervals per seed group.
- Keep all 71 tests passing.

## 30. Conclusion

- The 50,000 + 50,000 experiment was run for 8 (m, k) settings, 2 hash strategies and 5 seeds. No false negative occurred in 4 million member queries.
- With the Mixed hash the measured FPR matches (1 - e^(-kn/m))^k in every setting, and the lowest FPR is at k = 7, next to k_opt = 6.93.
- The baseline Standard hash is up to 4.1 times above the theory with an even m. The Week 1 parity model explains this gap within 0.05 percentage points, and a prime m removes it.
- Early exit reduces a non-member query to about 1 to 3 bit reads, as the fill-ratio model predicts.
- The technical part of Week 2 is complete and verified, on Linux and on Windows. Of the students' own Week 2 work, the handwritten Parts D (Nhan) and E (Luan), the two own tests (T-NHAN-01, T-LUAN-01), the Windows run and the Self-Explanation answers are done, all with declared AI help; the oral explanation without notes (Section 28) is still open.
