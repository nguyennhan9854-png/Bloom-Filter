# Week 3 Report - Bloom Filter for Approximate Membership

Data Structures and Algorithms (DASA240179E_01FIE). Lecturer: Huynh Xuan Phung. Date: 2026-12-22.

Every number in this report comes from the real output files in results/week3/ and results/week2/ (Linux cloud workspace). The Week 3 code, tests T70-T79, Linux runs, charts and this report were made by Claude (AI) at the team's request; ChatGPT GPT-6.2 checked the work independently (Section 23). The hours in Section 4 and the oral practice in Section 21 were confirmed by Nhan and Luan on 2026-12-22. The Week 3 Windows run was not verified by Claude (Section 19).

## 1. Cover information

- Project: Bloom Filter for Approximate Membership.
- Course: Data Structures and Algorithms, class DASA240179E_01FIE, HCMC University of Technology and Education.
- Lecturer: Huynh Xuan Phung.
- Team: Nguyen Trong Nhan, student ID 25110047 (core algorithm and console); Phan Van Hai Luan, student ID 25110040 (testing, data and analysis).
- Repository: https://github.com/nguyennhan9854-png/Bloom-Filter. Approved versions: tag week1 (0b61c49), tag week2 (5075d5d). Week 3: branch week3 on GitHub (https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week3).

## 2. Lecturer's review of Week 2 and how Week 3 answers it

The lecturer approved Week 2 and asked for three things from Week 3 on.

| Lecturer request | Status | Where |
|---|---|---|
| Record detailed hours for each member (Nhan and Luan) | Done: hours per member and per task, confirmed by the team (estimated actual hours: Nhan about 15 h, Luan about 16 h) | Section 4, docs/week3/Hours_Log.md |
| Choose the default hash strategy from the results | Done: Mixed is the default; Standard stays as the baseline | Section 7, docs/week3/Hash_Strategy_Decision.md |
| Run real data with a clear source instead of random strings | Done: dwyl/english-words words_alpha.txt, pinned commit, SHA-256, download script | Sections 8 to 10, docs/week3/Real_Dataset.md |
| Both members practise explaining the algorithm, code and results without notes | Done according to the team: Nhan and Luan practised together without notes. Practice guides were prepared by AI. No official oral result yet | Section 21, docs/week3/Oral_Defense_*_Week3.md |

## 3. Week 3 goals

1. Choose the default hash strategy with evidence from Week 2 and Week 3.
2. Add a real, public dataset with a verifiable source, version and license.
3. Read and clean the data in the program and split it into members and non-members in a reproducible way.
4. Run Standard and Mixed fairly on the real data with the same settings as Week 2 (E01-E08, 5 seeds, prime m comparison, timing).
5. Compare the real-data results with the theory and with Week 2.
6. Keep all 71 old tests passing and add meaningful new tests.
7. Record hours per member and prepare the oral practice.

## 4. Hours per member

Status: CONFIRMED (estimated actual hours). On 2026-12-22 Nhan and Luan confirmed their total time of study and work for Week 3 and that the split by task below is close to reality. Luan confirmed through Nhan. No dates or start and end times were recorded, so the table gives estimated hours, not a time sheet. The time of the AI is not counted; the "AI part" column shows what Claude prepared.

Nguyen Trong Nhan (core algorithm), about 15 hours:

| Code | Student task | Hours | Result (as confirmed) | AI part |
|---|---|---|---|---|
| N1 | Review Week 2 code and results | 2 | Re-read the Experiment module and Week 2 results | baseline run 71/71 |
| N2 | Study the default hash choice with Luan | 2 | Studied the reasons for Mixed | decision document, charts |
| N3 | Study the real-data reading and integration | 4 | Read and checked Loadwordlist, Splitwords, menu 9 | RealDataset code |
| N4 | Study the bloom_week3 flow | 3 | Compared program output with the Week 3 results | runner code |
| N5 | Check the functions and run the tests | 2 | Tests run, results consistent | tests, scripts |
| N6 | Practise explaining with Luan | 2 | Practised without notes | oral guide |
| | Total | 15 | | |

Phan Van Hai Luan (testing and analysis), about 16 hours:

| Code | Student task | Hours | Result (as confirmed) | AI part |
|---|---|---|---|---|
| L1 | Study the data source | 3 | Studied source, version, license, SHA-256 | data notes, download check |
| L2 | Study cleaning and the member/non-member split | 3 | Studied cleaning, uniqueness, disjointness | loader, validation file |
| L3 | Review the test cases | 2 | Read and checked T70-T79 | tests, tests guide |
| L4 | Run tests and check results with Nhan | 3 | Results consistent with the experiments | Linux results |
| L5 | Analyse FPR, FNR, TP, TN, FP, FN, charts, Week 2 vs Week 3 | 3 | Studied the analysis and charts | chart script, charts |
| L6 | Practise explaining with Nhan | 2 | Practised without notes | oral guide |
| | Total | 16 | | |

Team total: about 31 person-hours (estimated, confirmed).

## 5. Week 2 summary

- 50,000 + 50,000 random lowercase strings (DataGenerator), 8 settings E01-E08, Standard and Mixed, 5 seeds: 80 runs, FN = 0.
- Mixed matched the theory in 8 of 8 settings. Standard with an even m was 1.2 to 4.1 times the theory (parity link of FNV-1a and DJB2). A prime m removed the gap.
- 71 tests (T01-T69, T-NHAN-01, T-LUAN-01): 71 PASS on Linux and on Windows.
- The Week 2 report left the choice of the default hash to Week 3.

## 6. Task assignment

Responsibility, not authorship. All Week 3 code and documents were written by Claude (AI); each student is responsible for understanding, checking and defending their area.

- Nhan: Bloom filter and bit array, the four hashes, double hashing, early exit, the default hash choice, the data loader, the bloom_week3 flow, checking code, tests and results.
- Luan: the data source, preprocessing, the member/non-member split, uniqueness and disjointness, test cases, FPR, FNR, TP, TN, FP, FN, theory vs measurement, Standard vs Mixed, charts and the Week 2 vs Week 3 comparison.

## 7. Choice of the default hash strategy

Decision: the default strategy is Mixed (MurmurHash3 fmix64 applied to FNV-1a and DJB2). Standard (FNV-1a + DJB2) stays as the documented baseline. Toy stays for hand traces. Only the hash strategy changed; the console defaults m = 10, k = 3 and the settings E01-E08 did not change.

Reasons (numbers from Sections 11 to 14):

- Closeness to theory: Mixed has the theory inside the 95% interval in 8 of 8 settings on random strings and on real words. Standard does so in 1 of 8 (only k = 1).
- Size of the error: at E07 (m = 500,000, k = 7, n = 50,000) on real words, Standard 2.1636% (5,409 FP), Mixed 0.7900% (1,975 FP), theory ~= 0.819%; a relative reduction of about 63.49%.
- Cause known and measured: with an even m, Standard puts 71.4% of positions on even indices; Mixed 50.0%.
- Cost: no clear difference in time was seen (Mixed/Standard 0.96 for insert, 1.03 for query in Week 3; 1.01 and 0.98 in Week 2). Same memory.
- A prime m also fixes Standard (0.818%), but only if every user picks a prime m. Mixed fitted the theory with both the even and the prime m that were tested, so it is the safer default for the settings studied.
- Limit: Mixed does not make the positions independent; double hashing still has only two base hashes. The results show that Mixed fits better in the settings tested and removes the parity correlation that was found; they do not prove that Mixed is better for every dataset and every m (with a prime m both are close to the theory).

Code: DEFAULT_HASH_STRATEGY = HashStrategy::MIXED in include/HashFunctions.h, used by BloomFilter(m, k), ExperimentConfig and the console. Configure still offers Standard, Mixed and Toy; Reset keeps the current strategy. Hand traces keep the strategy named in their task (Part B is Standard, now named explicitly). Full reasoning: docs/week3/Hash_Strategy_Decision.md.

## 8. Real dataset and source

- Name: words_alpha.txt from the GitHub repository dwyl/english-words (https://github.com/dwyl/english-words).
- Version: commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c (head of master on 2026-12-22), downloaded 2026-12-22.
- Origin stated by the publisher: a list of about 350,000 English words from Infochimps (UPSTREAM_README.md).
- License status: the repository is published under the Unlicense (public domain dedication). Its README also says that the list comes from Infochimps and that "Copyright still belongs to them". The repository license is clear, but the rights to the word list itself were not fully verified, so we do not claim an unrestricted right to redistribute it. For this reason the word list is not redistributed with the project (repository and ZIP): tools/get_real_dataset.py downloads the same pinned file into data/real/words_alpha.txt and keeps it only if the SHA-256 matches. The tests T77-T79, bloom_week3 and the Python check need this download first; the Windows script does it automatically.
- Format: plain text, one word per line, Windows line ends. 4,234,910 bytes, 370,105 lines.
- SHA-256: 3ed0c94610d8bcf7c11bbb49c56aa49c7234d32b66824df91f554169e572da48.
- Content: letters a-z only, no duplicates, length 1 to 31 (mean 9.44). No personal data.
- tools/get_real_dataset.py downloads the pinned version and checks the SHA-256: identical on 2026-12-22. All Week 3 results were produced with this exact file.
- Why this dataset: public, stated license, fixed version, more than enough distinct items, and a natural membership use case (is this word in my word list, as in a spell-checker or a blocked-word list). Domain-name lists (Tranco) could not be downloaded from the workspace, so they were not used.

## 9. Preprocessing and split

Cleaning happens only in the program (Loadwordlist in src/RealDataset.cpp); the file is not changed:

- open in binary mode; remove a trailing CR; trim spaces and tabs; change A-Z to a-z;
- skip empty lines; skip lines that are not 1 to 64 letters a-z; skip duplicates (keep the first);
- missing file: std::runtime_error; no valid word: std::invalid_argument.

Result on words_alpha.txt: 370,105 lines read, 0 empty, 0 invalid, 0 duplicates, CR removed from 370,105 lines, 370,105 distinct words kept (digest 0xf5ecdb358601833b). The file was already clean; the rules are tested on small files with errors (T70-T74).

Split (Splitwords): copy the distinct words, shuffle with std::mt19937_64(seed) and Fisher-Yates with plain % (portable, like DataGenerator), take the first 50,000 as members and the next 50,000 as non-members. The other 270,105 words are not used in that run. Seeds 42, 1001, 2026, 31337, 777777 (as in Week 2). 50,000 + 50,000 was chosen to compare directly with Week 2.

Ground truth: a word is a member if it was inserted. Non-members are real words that were not inserted. TP, TN, FP and FN come from these lists, never from the filter.

## 10. Data validation

From results/week3/week3_dataset_validation.txt, for each of the 5 seeds: 50,000 members, 50,000 non-members, no duplicates, no overlap, the same split when made again. Line counts add up (read = empty + invalid + duplicate + kept).

Independent check (tools/week3_independent_check.py, Python, no C++ code): it recomputes the SHA-256, the cleaning, the five split digests and the false positives and set bits of all 16 seed-42 runs. Result: "Independent check: all match" (results/week3/week3_independent_check.txt).

## 11. Experiment design

- Program: bloom_week3 (tools/week3_experiments.cpp), built on the Week 2 Experiment module (Runexperiment, Wilsoninterval, Optimalhashcount, CSV output). Only the data source is new.
- Settings: E01-E04 m = 250,000 / 500,000 / 750,000 / 1,000,000 at k = 3; E05-E08 k = 1 / 5 / 7 / 10 at m = 500,000 (with E02 for k = 3). n = 50,000.
- Strategies: Standard and Mixed, on exactly the same members, non-members, order, m, k and machine.
- 5 seeds: 80 runs, 4 million member queries and 4 million non-member queries.
- Hash comparison at k = 7: even m = 500,000 vs prime m = 500,009.
- Timing: seed 42, median of 9 runs, compared only inside one run.
- Self checks in every run: FN = 0, TP + FN = members, TN + FP = non-members, set bits <= m, members check k bits, storage >= m/8, CSV read back equals the results. Exit code 0 only if all pass. Result: "Consistency checks: all passed".

Formulas:

- FPR = FP / (FP + TN). FNR = FN / (FN + TP). A zero denominator is "undefined", never 0%.
- Theory FPR ~= (1 - e^(-kn/m))^k. Expected fill ~= 1 - e^(-kn/m). k_opt ~= (m/n) ln 2.
- 95% interval: Wilson score interval on the pooled 250,000 non-member queries.

Assumptions: the theory formula assumes uniform and independent positions, which double hashing only approximates. The five seeds sample from the same word list, so the runs are not fully independent; the pooled Wilson interval is a model-based reference, not an exact test. Agreement with the interval is evidence for these settings, not a proof of correctness in every situation.

## 12. Results on real data

Pooled FPR over 5 seeds (250,000 non-member queries per cell), in percent:

| Setting | m | k | Theory | Mixed | Mixed 95% CI | Standard | Standard 95% CI |
|---|---|---|---|---|---|---|---|
| E01 | 250,000 | 3 | 9.185 | 9.250 | 9.137 - 9.364 | 11.396 | 11.272 - 11.521 |
| E02 | 500,000 | 3 | 1.741 | 1.725 | 1.675 - 1.777 | 2.363 | 2.304 - 2.423 |
| E03 | 750,000 | 3 | 0.596 | 0.599 | 0.570 - 0.630 | 0.841 | 0.806 - 0.878 |
| E04 | 1,000,000 | 3 | 0.270 | 0.273 | 0.253 - 0.294 | 0.386 | 0.362 - 0.411 |
| E05 | 500,000 | 1 | 9.516 | 9.511 | 9.397 - 9.627 | 9.541 | 9.426 - 9.657 |
| E06 | 500,000 | 5 | 0.943 | 0.953 | 0.915 - 0.992 | 1.854 | 1.802 - 1.908 |
| E07 | 500,000 | 7 | 0.819 | 0.790 | 0.756 - 0.825 | 2.164 | 2.107 - 2.221 |
| E08 | 500,000 | 10 | 1.019 | 1.034 | 0.995 - 1.075 | 4.076 | 3.999 - 4.154 |

- FN = 0 and FNR = 0% in all 80 runs.
- Mixed: measured / theory 0.964 to 1.016; largest gap 0.065 points; theory inside the interval in 8 of 8.
- Standard: measured / theory 1.003 to 4.001; theory inside the interval in 1 of 8 (E05).
- Fill ratio: Mixed matches 1 - e^(-kn/m) (E07: 50.35% vs 50.34%). Standard has fewer set bits than expected (E07: 48.05%), because its positions crowd onto even indices and collide more.
- The lowest FPR with Mixed is at k = 7, next to k_opt = 6.93.

![Figure W3-1](week3/charts/01_week3_fpr_vs_theory.png)

*Figure W3-1. Measured FPR on real words (95% interval) for both strategies and the theory, E01-E08.*

## 13. Comparison with Week 2 (random strings vs real words)

| | Week 2 random | Week 3 real |
|---|---|---|
| Mixed: theory inside 95% interval | 8 of 8 | 8 of 8 |
| Mixed: measured / theory | 0.995 - 1.048 | 0.964 - 1.016 |
| Standard: theory inside 95% interval | 1 of 8 | 1 of 8 |
| Standard: measured / theory | 1.004 - 4.076 | 1.003 - 4.001 |
| E07 Mixed | 0.840% | 0.790% |
| E07 Standard | 2.132% | 2.164% |
| FN | 0 | 0 |

- The two kinds of data give the same picture. Real words have shared prefixes and suffixes and lengths 1 to 31, but this does not change the result. So the Standard gap comes from the hash (parity link), not from the data.
- The per-seed standard deviation is of the same size in both weeks (results/week3/week3_vs_week2_comparison.csv).
- Timing: per-item times are a little higher on real words (insert about 70 ns vs 60 ns). Longer words (9.44 vs about 7.5 letters, hashing costs O(L)) are one possible reason, but the runs were made at different times on a shared machine, so the cause is not established.

![Figure W3-2](week3/charts/02_week2_vs_week3_ratio.png)

*Figure W3-2. Measured / theory per setting: real words (solid) and random strings (dashed).*

## 14. Hash comparison and the parity effect

k = 7, n = 50,000, pooled over 5 seeds (real words):

| Strategy and m | FPR | 95% CI | Share of positions on even indices |
|---|---|---|---|
| Standard, m = 500,000 (even) | 2.164% | 2.107 - 2.221 | 71.44% |
| Mixed, m = 500,000 (even) | 0.790% | 0.756 - 0.825 | 50.02% |
| Standard, m = 500,009 (prime) | 0.818% | 0.784 - 0.854 | 50.09% |
| Mixed, m = 500,009 (prime) | 0.842% | 0.807 - 0.879 | 49.96% |
| Theory | 0.819% | | |

The lowest bits of FNV-1a and DJB2 are always equal (docs/Hash_Quality_Review.md, test T40). With an even m, Start and Step then have the same parity, so the positions crowd onto even indices. The Week 2 parity model predicts the Standard values on real words too (E07: 2.166% predicted, 2.164% measured). A prime m or the Mixed hash removes the effect.

![Figure W3-3](week3/charts/03_week3_hash_comparison.png)

*Figure W3-3. k = 7: even vs prime m, Standard vs Mixed; FPR and even-index share.*

## 15. Performance, memory and early exit

- Timing (seed 42, median of 9 runs, mean over E01-E08): insert Standard 70.3 ns, Mixed 67.5 ns; query Standard 44.5 ns, Mixed 45.6 ns. The differences go both ways. One run on one shared machine is not a strict enough design to give them a cause.
- Memory: the same for both strategies, m/8 bytes for the bits (E02: 62,500 bytes in theory, 62,504 bytes allocated on Linux).
- Early exit: members always check k bits; a non-member query stops at the first 0 bit. With Mixed and k > 1, a non-member query checks 1.159 to 2.687 bits on average, which saves 44.82% (E01) to 73.13% (E08) of the non-member probes (E07: 1.992 bits, 71.54%). Exception: at k = 1 (E05) every query checks exactly 1 bit, so nothing is saved (0%). The CSV column saved_ratio is the saved share of all probes, members included (E07: 35.77%). With equal numbers of members and non-members it is about half of the non-member share; both are correct, but they measure different things.
- Complexity is unchanged: insert O(L + k), query O(L + 1) best and O(L + k) worst, memory O(m) bits. Loading the list is O(total characters) with expected O(1) duplicate checks; the split is O(N).

![Figure W3-4](week3/charts/04_week3_timing.png)

*Figure W3-4. Insert and query time per item, Standard vs Mixed (real words, seed 42).*

## 16. Code changes

- New: include/RealDataset.h and src/RealDataset.cpp (Normalizeword, Isvalidword, Parsewordlist, Loadwordlist, Splitwords, WordlistStats). Part of bloom_core.
- New: tools/week3_experiments.cpp (bloom_week3), tools/week3_independent_check.py, tools/make_week3_charts.py, tools/get_real_dataset.py, tools/run_week3_windows.ps1.
- Changed: include/HashFunctions.h (DEFAULT_HASH_STRATEGY; comments that still called Standard the default and Mixed experimental were corrected), include/BloomFilter.h and include/Experiment.h (use the default), src/main.cpp (default Mixed, menu texts, real-data option in menu 9 with a clear error for a missing file), tools/hash_diagnostic.cpp (names Standard), CMakeLists.txt (new files, BLOOM_SOURCE_DIR for tests), tools/run_week2_windows.ps1 (adds RealDataset.cpp so it still links).
- Fixes after the independent review (2026-12-22): bloom_week3 now checks the input before splitting. A word list with too few words, a missing or empty file, or an unusable output folder ends with a clear message and exit code 2 instead of an uncaught exception (exit 134 before); other errors give exit code 3. Console menu 9 gives the same clear message. tools/run_week3_windows.ps1 now fails (exit 1) unless every required check passes (Section 19).
- Second review (ChatGPT GPT-6.2 on the Ready-To-Submit package): the Windows script matched 7 "Digest" lines instead of 6 (it also matched the note at the end of the validation file); it now matches only lines with a digest value (checked on the saved log: 6). The word list is no longer stored in the repository or ZIP; tools/get_real_dataset.py downloads it with a SHA-256 check, the Windows script downloads it if missing, and bloom_tests, bloom_week3 and the console point to the script when the file is missing.
- Not changed: the Standard hash and its constants, the double hashing formula, early exit, the Week 2 experiment module and runner. No old function was removed.
- Style: the team style of CLAUDE.md (for example Loadwordlist, Splitwords, Keptwords). No mass refactoring.

## 17. Regression check

- Before any change: 71/71 PASS (results/week3/week3_baseline_tests.txt), the same as the Week 2 log.
- After the default changed, T17, T25 and T60 failed because they check the Standard hash but relied on the old default. They (and T45, whose description names Standard) now name HashStrategy::STANDARD. Their expected values were not changed.
- T30 uses the default filter. Its expected value ("0 false negatives") still passes; its printed count changed from 109 to 132 positive non-members out of 200 (theory about 121). Luan's Week 2 Self-Explanation answer 11 quotes the old 109 from the Week 1 record; it was not changed (student-owned).
- Hand traces A to E in menu 6: identical to the Week 2 build; only the dashboard strategy line differs.
- bloom_week2 output: identical to results/week2 except the timing columns.

## 18. Week 3 tests

10 new tests, T70-T79. Total 81 tests: 81 PASS, 0 FAIL, exit code 0 (results/week3/week3_test_results.txt).

- T70 cleaning of one line; T71 valid-word rule; T72 stream parse with blank, duplicate, invalid and CR lines; T73 file errors; T74 a CRLF file on disk.
- T75 split of 20 words with seed 42 (expected order from an independent Python mt19937_64), reproducibility, other seed, invalid requests.
- T76 default strategy is Mixed everywhere; Standard and Toy still available.
- T77 the real file: 370,105 words, digest 0xf5ecdb358601833b; T78 the seed-42 split: 50,000 + 50,000, distinct, disjoint, digest 0x21898f4caecaf87f.
- T79 Standard vs Mixed on the same real data (E07, seed 42): FN = 0, FP 1,117 vs 360 (from Python), CSV row correct.

Expected values come from hand counts or from the independent Python scripts. A mutation check showed that the tests catch real mistakes (Section 19). Explanation for the students: docs/week3/Week3_Tests_Guide.md.

## 19. Quality checks

From results/week3/week3_quality_checks.txt (Linux, g++ 13.3.0, CMake 3.28.3):

- Release build with -Wall -Wextra -Wpedantic -Wshadow: 0 warnings.
- bloom_tests 81/81, exit code 0; CTest passes.
- AddressSanitizer + UBSan: 81/81 tests and the full bloom_week3 run, no reports.
- bloom_week3: exit code 0, all consistency checks passed. Independent Python check: all match.
- Mutation check (each change undone): no lower-casing breaks T70, T72, T74; no duplicate removal breaks T72, T74; a wrong shuffle breaks T75, T78, T79; default back to Standard breaks T76.
- README build commands (CMake, g++) checked on Linux.
- Input errors (results/week3/week3_input_error_checks.txt): a two-word file, a missing file, an empty file and an output path that is a file each end with a clear message and exit code 2.
- Independent check by ChatGPT GPT-6.2 (as reported by the team, on the first Week 3 package): build with g++ 14.2.0 and no warnings, 81/81 tests, bloom_week3 and bloom_week2 exit code 0, all deterministic CSV fields equal, 5 split digests equal, Python check 16/16, ASan/UBSan clean on the tests (LeakSanitizer off in that environment), dataset source and Git blob SHA of the three data files confirmed on GitHub, the 71 Week 2 tests all present (67 unchanged, T17, T25, T45, T60 only name Standard). That review found the three problems fixed in Section 16 and the early-exit wording fixed in Section 15. Its result applies to that package; this version was checked again on Linux by Claude.
- Windows script: tools/run_week3_windows.ps1 now counts every required check: test count and passes, exit codes, row counts of the three CSV files, keys (id, seed, strategy, m, k) and all deterministic columns compared with Linux, dataset digests. Only timings and storage bytes are not compared. It prints ALL CHECKS PASSED only when all pass; without the Linux results it reports the comparison as not done. PowerShell was not available in Claude's workspace, so the new script itself was not run there.
- Second independent check by ChatGPT GPT-6.2 (as reported by the team, on the Ready-To-Submit package): ZIP and SHA-256 valid, PDF identical, 0 warnings, 81/81, all 80 Week 3 rows equal, Python check passed, input errors fixed. Its findings (digest count in the Windows script, wording, k = 1 exception, data redistribution) were fixed in this version.
- Windows run: the team said the script was run on Windows, but its log was not available to Claude, so no Week 3 Windows result is claimed here.

## 20. Evidence

Full list: docs/week3/Evidence_Index.md. Checksums: results/week3/SHA256SUMS.txt and data/real/SHA256SUMS.txt. Earlier evidence (results/week2, docs/week2/evidence, docs/evidence) is unchanged.

## 21. Oral practice

The lecturer asked both members to practise explaining the algorithm, the code and the results without notes. Two practice guides (Vietnamese) list the key ideas, practice questions, terms and self-checks:

- docs/week3/Oral_Defense_Nhan_Week3.md: bit array, hashes, double hashing, early exit, complexity, FP and FN, the default choice, the data loader, the experiment flow, the results.
- docs/week3/Oral_Defense_Luan_Week3.md: data source, cleaning, split, disjointness, fair method, formulas, m, n and k, charts, random vs real, Standard vs Mixed, Week 3 tests.

Status: done according to the team. On 2026-12-22 Nhan and Luan confirmed that they practised together, thoroughly and without notes, explaining the algorithm, the code and the results. The guides were prepared by AI; the practice was the students' own. There is no official oral result yet; the lecturer will judge it at the oral exam.

## 22. Limitations

- Hours are estimated actual hours confirmed by the team, without dates or a time sheet.
- No verified Windows result for Week 3 (the log was not available to Claude).
- One real dataset (English words). URLs, domain names or other keys were not tested.
- The rights to the word list itself were not fully verified (Section 8).
- Non-members come from the same word list, so they have the same style as members.
- Timings are from one Linux cloud machine and are not portable benchmarks.
- Mixed removes the known parity link but does not make the positions independent; the theory is an approximation, and the pooled intervals are model-based references.
- All Week 3 code and documents were written by AI. The students studied, checked and practised them; no official oral result yet.
- The lecturer's official rubric and submission format for Week 3 were not given to Claude; the report follows the Week 2 format.

## 23. AI usage

- Claude (Anthropic), model Claude Opus 5.5, on 2026-12-22, following the team's Week 3 prompts: found and downloaded the dataset, wrote the loader, runner, tests T70-T79, scripts, charts, the decision document, this report, the hours table, the tests guide and the oral practice guides, ran all Linux builds, tests and experiments, and made the fixes after the independent review.
- ChatGPT GPT-6.2 (OpenAI): helped the team analyse the lecturer's comment, write the master prompts, and checked the Week 3 package independently (Section 19).
- Nhan and Luan (as confirmed by the team): studied the algorithm, read and reviewed the code, ran the tests, compared the results with the experiments, and practised the explanation. They did not write the Week 3 code; it is not claimed as their independent programming work.
- Full record: docs/AI_Usage_Log.md (entries 25 to 28). Declaration for the weekly form: AI_DECLARATION_WEEK3.md.

## 24. Next steps (Week 4)

- Final report integrating Weeks 1 to 3.
- Defense preparation (oral exam).
- Optional: send the Week 3 Windows log (results/week3/windows/) so it can be checked against Linux.

## 25. References

- B. H. Bloom, "Space/Time Trade-offs in Hash Coding with Allowable Errors", Communications of the ACM 13(7), 1970.
- A. Kirsch and M. Mitzenmacher, "Less Hashing, Same Performance: Building a Better Bloom Filter", ESA 2006 (double hashing).
- G. Fowler, L. C. Noll, K.-P. Vo: FNV hash (FNV-1a). D. J. Bernstein: DJB2 hash. A. Appleby: MurmurHash3 (fmix64 finalizer).
- E. B. Wilson, "Probable Inference, the Law of Succession, and Statistical Inference", JASA 22, 1927 (Wilson interval).
- dwyl, english-words, https://github.com/dwyl/english-words, commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c (repository under the Unlicense; word list originally from Infochimps).

## 26. Conclusion

- The default hash strategy is now Mixed, chosen from the results of both weeks. Standard stays as the baseline for comparison.
- A real public word list with a pinned version, license and SHA-256 replaces random strings in the Week 3 experiment. Cleaning and splitting are reproducible and checked independently.
- On 50,000 + 50,000 real words, Mixed matches the theory in 8 of 8 settings; Standard with an even m is up to 4 times above the theory, the same as on random strings. FN = 0 in all runs.
- 81 tests pass (71 old, 10 new). Linux checks are clean.
- Hours per member (Nhan about 15 h, Luan about 16 h) and the oral practice without notes were confirmed by the team. The Week 3 Windows run is not verified by Claude.
