# Project Progress

Last updated: 2026-12-07 (end of Week 1).
Rules for working on this project: CLAUDE.md.

## Overall status

- Week 1: complete and packaged for submission (Bloom-Filter-Week1-Ready-To-Submit.zip). Open student items are listed below.
- Week 2: not started.
- Week 3: not started.
- Week 4: not started.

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

All code and documents were implemented or drafted by AI (Claude, with ChatGPT for specifications and reviews). See docs/AI_Usage_Log.md.

## Verified results so far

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
- [ ] If required by the lecturer: Self-Explanation answers (Nhan 37 questions, Luan 32 questions).
- [ ] Optional: personal entries written by the students in docs/AI_Usage_Log.md.
- [ ] Luan's own run and verification.
- [ ] Lecturer's official README, rubric and submission instructions; adjust the report format and file names if needed.

## Decisions pending for Week 2

- [ ] Official hash setup: Standard with prime m, Mixed, or both as a comparison (background: docs/Hash_Quality_Review.md).
- [ ] Data source: DataGenerator with fixed seeds, or a real English word list.
- [ ] (m, k) settings and number of seeds.

## Next steps (Week 2)

See docs/Week2_Plan.md. Build a separate experiment program on top of BloomFilter, DataGenerator and ExperimentStats; no change to the core is expected.

## Known limitations carried forward

- Standard hash parity link with even m (documented baseline).
- Double hashing positions are not independent.
- No delete operation; m and k fixed per filter.
- Some test descriptions mention older function names (kept so test output stays comparable).
