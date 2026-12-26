# Project Progress

Last updated: 2026-12-26 (Week 4 on branch week4: sanitizer evidence fixed, Nhan's Windows log verified, hours confirmed but only partly time-stamped, final verification and reports done).
Rules for working on this project: CLAUDE.md.

## Overall status

- Week 1: complete and packaged for submission (Bloom-Filter-Week1-Ready-To-Submit.zip). Open student items are listed below.
- Week 1: approved by the lecturer after checking the repository (commits 0c09b7f, 0b61c49; tag week1).
- Week 2: technical part done on 2026-12-15 (code, 69 tests, 50,000 + 50,000 experiments, charts, report), confirmed on Windows by Nhan. Nhan added T-NHAN-01 (70 tests), then Luan added T-LUAN-01 (71 tests, 71/71 PASS on Windows and Linux). Other student-owned Week 2 items are open (see below).
- Week 2: approved by the lecturer (tag week2, commit 5075d5d on GitHub main).
- Week 3: technical part done on 2026-12-22 on branch week3 (pushed to GitHub by Nhan on 2026-12-22, https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week3): real dataset with a clear source, default hash strategy Mixed, real-data experiments, 81 tests (81/81 PASS on Linux), report. Hours (Nhan about 15 h, Luan about 16 h) and oral practice without notes confirmed by the team; fixes after ChatGPT GPT-6.2's independent review applied and rechecked.
- Week 4 (2026-12-26 to 2026-12-27, branch week4 on GitHub; pushed by Nhan on 2026-12-26 22:14 and 2026-12-27 00:28): lecturer's Week 3 review answered. W4-R01 sanitizer evidence: DONE (results/week4/sanitizer/). W4-R02 Windows log with SHA-256: DONE (Nhan's run of 2026-12-26 22:17:53, verified by Claude, 14/14 SHA-256). W4-R03 hours: PARTIALLY COMPLETE (Nhan 15 h, Luan 15 h confirmed; about 10 min time-stamped; docs/week4/Hours_Confirmation.md, Individual_Contribution_Nhan.md, Individual_Contribution_Luan.md). Oral practice confirmed by the team (2026-12-26 and 2026-12-27). Final report, Week 4 report, code review, regression, experiment audit, oral and demo material done by AI. Status details: docs/week4/Week4_Progress.md, docs/week4/Final_Quality_Gate.md.

## Week 1 history

- Week 1: C++17 Bloom filter, FNV-1a + DJB2 double hashing, 30 tests, hand trace, documents.
- Week 1.1: independent review by ChatGPT. Optimized queries to O(1) auxiliary space, fixed DataGenerator capacity checks, found and documented the FNV-1a/DJB2 parity link (docs/Hash_Quality_Review.md), 41 tests.
- Comment and coding-style refactoring: team naming style applied to 202 identifiers; machine code unchanged.
- Week 1 Final: QueryResult and Inspectquery (probe counting, early exit), Query Trace, hash strategy selection (Standard, Mixed, Toy), BLOOM LAB console, ExperimentStats, Membership Evaluation, hand-trace Part C, 55 tests.
- Windows evidence: Nhan ran the program and the 55 tests on Windows (55/55 PASS); 12 screenshots added to the report unchanged.
- Independent check by ChatGPT (reported by the team): clean CMake Release build with GCC 14.2.0, 55/55 tests, CTest pass, 12/12 images byte-identical, image paths valid.
- Submission preparation: Evidence_Index links fixed, DOCX and PDF report versions, CLAUDE.md, this file; package Bloom-Filter-Week1-Submission.zip.
- Ready-to-submit package: Windows test log added; WEEK1_SUBMISSION_CONTENT.md, AI_DECLARATION_WEEK1.md and STUDENT_REMAINING_TASKS.md created; backup of the previous version saved as Downloads\Bloom-Filter-Week1-Submission-BACKUP-2026-12-07.zip; package Bloom-Filter-Week1-Ready-To-Submit.zip.
- Final submission package (2026-12-07): handwritten Part C by Luan added (H01 to H03), Student IDs and AI models filled in, documents synchronized, final zip rebuilt.

## Week 2 history

- 2026-12-15: Experiment module and bloom_week2 runner; console menu 9 (Week 2 lab) and hand traces D and E; BloomFilter::Getstoragebytes(); tests T56-T69 (T01-T55 unchanged); 80 runs (E01-E08 x Standard/Mixed x 5 seeds), hash comparison (even 500,000 vs prime 500,009), benchmark; independent Python check; 8 charts; Week 2 report (MD, DOCX, PDF); hand-trace guides and answer key; study guides for the 69 Self-Explanation questions; oral-exam notes; Windows script; WEEK2_SUBMISSION_CONTENT.md and AI_DECLARATION_WEEK2.md. All by Claude (AI), entry 18 of the AI log.

All code and documents were implemented or drafted by AI (Claude, with ChatGPT for specifications and reviews). See docs/AI_Usage_Log.md.

## Verified results so far

- Week 3, Linux (Claude, 2026-12-22): 81/81 tests, 0 warnings, ASan/UBSan clean, all experiment checks passed, FN = 0 in 80 runs on real words; Mixed matches the theory in 8/8 settings, Standard 1/8 (results/week3/, docs/Week3_Report.md). Rechecked after the review fixes (results/week3/week3_quality_checks.txt). No verified Windows log.
- Week 3, Linux (ChatGPT GPT-6.2, independent review of the first Week 3 package, reported by the team): g++ 14.2.0, 0 warnings, 81/81, bloom_week3 and bloom_week2 exit 0, deterministic CSV fields equal, dataset source and blob SHAs confirmed.
- Week 2, Linux (Claude, 2026-12-15): 69/69 tests, 0 warnings, ASan/UBSan clean, all experiment checks passed, FN = 0 in 80 runs; Mixed hash matches the theory in 8/8 settings; Standard hash with even m is 1.2 to 4.1 times the theory (parity link), prime m removes it (results/week2/, docs/Week2_Report.md).

- Linux (Claude): 55/55 tests, 0 warnings, ASan/UBSan clean (results/week1_final_test_results.txt).
- Windows (Nhan): 55/55 tests, exit code 0, g++.exe (Rev7, Built by MSYS2 project) 16.2.0 (Figure 4 of docs/Week1_Report.md; results/ Windows files).
- Linux (ChatGPT, GCC 14.2.0): 55/55 tests (as reported by the team).
- Membership Evaluation examples and the hash diagnostic: docs/Week1_Report.md Sections 13 and 7, docs/Hash_Quality_Review.md. These are small or diagnostic runs, not the official benchmark.

## Open items for Week 1 (student-owned)

- [x] Full Windows test log: results/week1_final_test_results_windows.txt (55/55 PASS).
- [x] Windows compiler version (g++.exe (Rev7, Built by MSYS2 project) 16.2.0) and test exit code (0): results/windows_compiler_version.txt, results/windows_exit_code.txt.
- [x] Handwritten hand-trace Part C (Luan, copied from an AI reference sheet, checked): docs/evidence/handwritten/.
- [x] Student IDs: Nguyen Trong Nhan 25110047, Phan Van Hai Luan 25110040.
- [x] AI models declared: Claude Opus 5.5, ChatGPT GPT-6.2 (AI_DECLARATION_WEEK1.md).
- [x] Source check before submission: no TODO or unfinished Week 1 function; 0 warnings, 55/55 tests, ASan/UBSan clean; code unchanged.
- Not required (team decision): handwritten Part A and the mod-10 check of Part B.
- [x] Self-Explanation answers (Nhan 37, Luan 32), added 2026-12-15 with declared AI help.
- [ ] Optional: personal entries written by the students in docs/AI_Usage_Log.md.
- [ ] Luan's own run and verification.
- [ ] Lecturer's official README, rubric and submission instructions; adjust the report format and file names if needed.

## Week 2 decisions (taken from the team's Week 2 prompt)

- Both hashes compared in the main suite (Standard baseline and Mixed); a separate even vs prime m comparison (500,000 vs 500,009).
- Data: DataGenerator, seeds 42, 1001, 2026, 31337, 777777.
- Settings: E01-E08 (m = 250k to 1000k at k = 3; k = 1, 3, 5, 7, 10 at m = 500k).

## Open items for Week 2 (student-owned)

- [ ] Each student explains every hash function and early exit without notes (lecturer).
- [x] Nhan: own test T-NHAN-01 "Query before and after insertion" in tests/test_bloom.cpp, written with help of ChatGPT; 70/70 PASS on Windows (results/week2/windows/Nhan_Personal_Test.txt) and on Linux (results/week2/week2_test_results_70_linux.txt).
- [x] Luan: own test T-LUAN-01 "FPR after additional true negatives" in tests/test_bloom.cpp, written with help of ChatGPT GPT-6.2; 71/71 PASS on Windows (results/week2/windows/Luan_Personal_Test.txt, screenshots in docs/week2/evidence/) and on Linux (results/week2/week2_test_results_71_linux.txt).
- [x] Self-Explanation answers in docs/Self_Explanation_Nhan.md (37/37) and docs/Self_Explanation_Luan.md (32/32): answered by the students on 2026-12-15 with AI help (each worksheet ends with the student's declaration that AI assistance was used to prepare and organize the explanations).
- [x] Nhan: handwritten hand trace Part D with name, ID and date (docs/week2/evidence/, 5 pages): written by hand with help of AI reference material (layout follows an AI-made sheet), own corrections visible, all values match the program; full independence not verified.
- [x] Luan: handwritten hand trace Part E with name, ID, date and signature (docs/week2/evidence/, 4 pages + 5 bloom_demo screenshots): written with help of reference material and a solution made with ChatGPT GPT-6.2, all values match the program; not claimed as fully independent.
- [ ] Lecturer's requirement that tests and handwritten work are independent: all four student items were made with AI help; not marked as met (lecturer decides).
- [x] Windows run by Nhan (tools/run_week2_windows.ps1, g++ 16.2.0 MSYS2, Windows 11): 0 warnings, 69/69 tests, 80/80 experiment rows equal to Linux in TP, TN, FP, FN, set bits, FPR and probes, digests equal, all checks passed (results/week2/windows/, comparison in results/week2/week2_windows_vs_linux_check.txt). Only timings and storage_bytes (vector<bool> word size) differ.
- [ ] Review AI_DECLARATION_WEEK2.md (ChatGPT was used for T-NHAN-01; add the model name if the form asks for it).

## Week 3 history

- 2026-12-22 (Claude, entry 25 of the AI log), following the lecturer's Week 2 comment:
  - Real dataset: data/real/words_alpha.txt from dwyl/english-words, commit 20f5cc9b, Unlicense, SHA-256 3ed0c946...; source notes in data/README.md and docs/week3/Real_Dataset.md; tools/get_real_dataset.py re-downloads and compares.
  - RealDataset module (Normalizeword, Isvalidword, Parsewordlist, Loadwordlist, Splitwords); bloom_week3 runner (E01-E08 x Standard/Mixed x 5 seeds, hash comparison, timing); independent Python check; 4 charts; week 2 vs week 3 comparison.
  - Default hash strategy changed to Mixed (DEFAULT_HASH_STRATEGY); Standard kept as baseline; console menu 9 offers real data.
  - Tests T70-T79 (81 total); T17, T25, T45, T60 name Standard explicitly, expected values unchanged.
  - Documents: docs/Week3_Report.md (.docx, .pdf), docs/week3/ (decision, dataset, hours, tests guide, two oral guides, evidence index), WEEK3_SUBMISSION_CONTENT.md, AI_DECLARATION_WEEK3.md, tools/run_week3_windows.ps1.

## Week 3 decisions

- Default hash strategy: Mixed (8/8 settings match the theory on random and real data; Standard 1/8). Default m and k unchanged.
- Data: words_alpha.txt, cleaned in the program, 50,000 + 50,000 per seed, seeds as in Week 2.

## Week 3 review fixes (2026-12-22, Claude, entry 26 of the AI log)

- Early exit: the report called saved_ratio (share of all probes, members included) a non-member saving; now both are given (E07 Mixed: 35.77% of all probes, 71.54% of non-member probes).
- tools/run_week3_windows.ps1: every required check now counts (test count, exit codes, row counts, keys and deterministic columns vs Linux, digests).
- bloom_week3: a too small or missing word list, an empty file or a bad output folder now end with a message and exit code 2 (was an uncaught exception, exit 134).
- HashFunctions.h comments, license status of the word list, statistical assumptions, .gitignore (build-week3-windows/).

- Second review (ChatGPT GPT-6.2 on the Ready-To-Submit package): Windows script digest pattern (6 values, not 7), "Mixed works for every m" wording, k = 1 exception for early exit in the form, and the word list is no longer redistributed (downloaded by tools/get_real_dataset.py with a SHA-256 check; removed from the unpushed week3 history).

## Week 3 student items (confirmed by the team on 2026-12-22)

- [x] Hours: Nhan about 15 h, Luan about 16 h (estimated actual hours; split per task close to reality; no dates recorded). docs/week3/Hours_Log.md.
- [x] Nhan: studied the algorithm with Luan, read and checked the code, checked the functions and ran the tests, compared program output with the Week 3 results (consistent).
- [x] Luan (through Nhan): studied the algorithm, reviewed the code, ran tests with Nhan, checked results against the experiments, studied the data and analysis.
- [x] Oral practice: both practised explaining the algorithm, code and results together, without notes. No official oral result yet.
- [ ] Optional: a Windows log of tools/run_week3_windows.ps1 (the team said it was run; the log was not available to Claude).
- [x] Branch week3 pushed to GitHub by Nhan (2026-12-22, one commit on top of week2). Claude cloned it and checked it (AI log entry 28).
- [ ] Optional: tag week3 after the lecturer approves, like week1 and week2.
- Note for Luan: T30 now prints 132 of 200 (Mixed default) instead of 109 of 200; his Week 2 Self-Explanation answer 11 quotes 109 from the Week 1 record.

## Next steps (Week 4)

- Final report integrating Weeks 1 to 3.
- Defense preparation.

## Known limitations carried forward

- Standard hash parity link with even m (documented baseline).
- Double hashing positions are not independent.
- No delete operation; m and k fixed per filter.
- Some test descriptions mention older function names (kept so test output stays comparable).
