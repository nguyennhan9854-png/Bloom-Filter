# Week 4 Report - Bloom Filter for Approximate Membership

Data Structures and Algorithms (DASA240179E_01FIE). Lecturer: Huynh Xuan Phung. Date: 2026-12-26.

This report covers only the work of Week 4. The integrated report of the whole project is docs/Final_Report.pdf. The Week 4 scripts, Linux runs, analysis and documents were made by Claude (AI) at the team's request (Section 10). The Windows run was made by Nhan on his own computer and verified by Claude. The hours and the oral practice are confirmed by the students; only part of the time has time stamps (Section 7). Updated 2026-12-27 (UTC+7).

## 1. Project information

- Team: Nguyen Trong Nhan (25110047), core algorithm; Phan Van Hai Luan (25110040), testing and analysis.
- Repository: https://github.com/nguyennhan9854-png/Bloom-Filter. Approved: tag week1 (0b61c49), tag week2 (5075d5d). Submitted Week 3: branch week3 (8cde18d). Week 4: branch week4 (created from 8cde18d).
- Code: the files in src/, include/, tests/ and CMakeLists.txt did not change in Week 4. Week 4 added scripts, logs and documents.

## 2. Lecturer's review of Week 3 and status

| ID | Lecturer request (verbatim) | Week 4 work | Status |
|---|---|---|---|
| W4-R01 | "(1) File week3_sanitizer_tests.txt hiện trùng nội dung với log test thường (cùng SHA 4dbd8f9d) nhưng Evidence_Index W3-03 ghi là log ASan+UBSan; em chạy lại sanitizer, thay file cho đúng, hoặc sửa Evidence_Index nếu không chạy." | Logged sanitizer script with flags, ldd and canaries; real run on 8cde18d; W3-03 corrected | DONE |
| W4-R02 | "(2) Log chạy trên Windows tuần 3 em tự ghi là chưa xác minh — tuần 4 em chụp lại hoặc export log đầy đủ kèm SHA." | Evidence script per student with SHA-256; Nhan's run on Windows 11 verified by Claude | DONE |
| W4-R03 | "(3) Giờ công tuần 4 em ghi kèm mốc thời gian hoặc bằng chứng cụ thể, không chỉ ước tính." | Confirmed totals (Nhan 15 h, Luan 15 h) and the time stamps that exist | PARTIALLY COMPLETE |

Details: docs/week4/Lecturer_Feedback_Response.md.

## 3. Week 4 goals

1. Answer the three lecturer requests with real evidence.
2. Final verification: code review, regression, sanitizers, re-check of all experiment numbers.
3. Final integrated report and Week 4 report.
4. Oral defense and demo preparation.
5. Evidence index with SHA-256 and a final quality gate.

## 4. Task assignment (responsibility; planned hours are a plan only)

- Nhan: core code review (BloomFilter, hashes, double hashing, early exit, default strategy, RealDataset, bloom_week3, console), reading the sanitizer logs, Windows run, README and GitHub, own hours, oral practice (algorithm).
- Luan: test suite and regression, data checks (uniqueness, disjointness, reproducibility), metrics and theory, Wilson interval, charts and CSV, SHA-256 and evidence index, optional Windows run, own hours, oral practice (testing and analysis).
- Full table with planned hours: docs/week4/Task_Assignment_Week4.md.

## 5. W4-R01: Sanitizer evidence

- Finding: results/week3/week3_sanitizer_tests.txt and week3_test_results.txt are byte-identical (SHA-256 4dbd8f9db5d326337801fffafa302bb8717f7d167a870b756d99521c504378f1). Only stdout had been saved; without sanitizer errors this is the same as a normal run, so the file did not prove that sanitizers were on. The Week 2 sanitizer logs have the same weakness (approved files, not changed).
- New script tools/run_week4_sanitizers.sh: separate build, -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer -g -O1 on compile and link, LeakSanitizer on; records time and time zone, OS, compiler, CMake, commit, working tree, full build commands, ldd, three canaries (heap overflow, signed overflow, leak), stdout, stderr and exit codes; reads the test count from the output; exits 1 on any failure.
- Run on the submitted Week 3 commit 8cde18d (2026-12-26 17:53, UTC+7, Ubuntu 24.04.5, g++ 13.3.0): sanitizer flags on 11 of 11 compile commands and on the links; libasan and libubsan loaded; all three canaries detected; 81 of 81 tests passed; 0 sanitizer reports in tests, CTest, the full bloom_week3 run (80 rows, FN = 0), four bad-input runs (exit code 2 each) and a console smoke test.
- Self-check: on a copy with a planted bug the script reported FAILED (78 of 81 tests).
- W3-03 in docs/week3/Evidence_Index.md now states that the old file is stdout only and points to results/week4/sanitizer/. The new run is dated 2026-12-26 and is not presented as a Week 3 run.
- Evidence: results/week4/sanitizer/ with SHA256SUMS.txt; docs/week4/Sanitizer_Verification.md.

## 6. W4-R02: Windows verification

- No Week 3 Windows log exists: none was found in Nhan's Downloads folder on 2026-12-26.
- tools/run_week3_windows.ps1 was reviewed against the required checks (compiler, build, warnings, 81 tests, exit codes, 80/20/16 rows, FN = 0, all deterministic columns and digests compared with Linux, failure without Linux results). Fixed: separate output and build folders (-OutDir, -BuildDir) and removal of stale files.
- New tools/collect_week4_windows_evidence.ps1 -Student nhan|luan: one folder per student and per run with environment.txt (student, ID, start and end with time zone, commit, branch, working tree, git, g++, OS), console_output.txt, exit_code.txt, the logs and CSV files, and SHA256SUMS.txt. No user or computer name is recorded.
- New tools/verify_week4_windows_evidence.py: Claude's check of a returned folder (hashes, exit code, 81 tests, rows, FN = 0, 4,000,000 queries of each kind, columns and digests equal to Linux). Tested on a simulated folder (PASS, then FAIL after one changed byte).
- Guides: docs/week4/Windows_Guide_Nhan.md, Windows_Guide_Luan.md. The second machine is a team choice, not a lecturer requirement.
- Nhan's run (2026-12-26, 22:17:53 to 22:18:40, UTC+7; Windows 11 Home, g++ 16.2.0 MSYS2 UCRT64; commit d83efa6 on week4, clean tree): 0 warnings; 81 of 81 tests passed; bloom_week3 exit code 0 in 5.7 s; 80 of 80 experiment rows, 20 of 20 hash-comparison rows and 16 of 16 benchmark rows equal to Linux in keys and all deterministic columns; 6 of 6 dataset digests equal; FN = 0; exit code 0; ALL CHECKS PASSED.
- Claude's check on Linux: SHA-256 of all 14 files in SHA256SUMS.txt match; tools/verify_week4_windows_evidence.py: 0 failed checks (results/week4/windows/verification_nhan_run_20261226_221753.txt). The folder is in the repository unchanged (results/week4/windows/nhan/run_20261226_221753/).
- Defect found: environment.txt puts each value on the line after its label (a comma binds before + in the PowerShell array). The content is complete and hashed, so the evidence was kept as it is; the script was fixed for later runs.
- Luan did not run the script (optional team choice). No screenshots were added (optional).
- Status: DONE.

## 7. W4-R03: Actual working hours

- docs/week4/Hours_Log.csv: one row per real session (work ID, name, ID, date, start, end, UTC+7, break, task, result, evidence, commit, AI help, student part, status).
- tools/summarize_hours.py checks every row (format, end after start, break, no overlapping sessions, evidence present, known student) and writes Hours_Log_Nhan.md, Hours_Log_Luan.md and Hours_Summary.md. Actual minutes = end - start - break; only CONFIRMED rows count. Tested with deliberately wrong rows (overlap, negative duration, missing evidence, wrong ID, wrong status): all detected.
- Planned hours stay in Task_Assignment_Week4.md and are never copied into the log.
- Team confirmation (2026-12-26 and 2026-12-27): Nhan 15 hours, Luan 15 hours, total 30 person-hours. Some evidence of the working time was not kept, by the team's mistake; Nhan takes responsibility for the information (docs/week4/Student_Work_Confirmation.md).
- Time stamps found: Nhan's git reflog (bundle fetched 22:09:45, week4 checked out 22:10:17), the Windows run (22:17:53 to 22:18:40) the push of week4 to GitHub (22:14:38, GitHub server time), and on 2026-12-27 the merge of the update (00:28:48) and its push (00:28:37, server time). That is about 10 minutes of Nhan's time; no time stamp was found for Luan.
- Hours_Log.csv contains only rows entered by the students; none yet. Claude did not enter rows for them.
- Status: PARTIALLY COMPLETE. The totals are self-reported and are not presented as verified evidence (docs/week4/Hours_Confirmation.md).

| Student | Confirmed total | Time with time stamps or concrete evidence |
|---|---|---|
| Nguyen Trong Nhan | 15 h | about 10 min (2026-12-26, 22:09 to 22:19) |
| Phan Van Hai Luan | 15 h | none found |
| Total | 30 h | about 10 min |

## 8. Final verification (AI work)

- Code review (docs/week4/Final_Code_Review.md): invalid parameters, modulo by zero, bounds, overflow, Step = 0, early exit, const queries, reset, undefined rates, file errors, duplicates, shuffle, determinism, resources, exit codes. No new defect; no code change. GCC -fanalyzer and clang-tidy warnings reviewed (intended integer divisions, rounding of non-negative values, known analyzer false positives on std::string and std::vector); raw output in results/week4/static_analysis.txt.
- Regression (tools/run_week4_regression.sh, results/week4/regression/): Release and Debug builds 0 warnings; 81/81 in both; CTest; 81 distinct IDs; no skip; all 71 Week 2 tests present with unchanged expected values; T-NHAN-01 and T-LUAN-01 pass; Week 2 and Week 3 experiments reproduce every deterministic value; both independent Python checks match; hand traces identical to 8cde18d; console smoke test passes.
- Experiment audit (tools/week4_experiment_audit.py, results/week4/experiment_audit.txt): counts, formulas, Wilson intervals and key numbers recomputed from the CSV files of both weeks: 0 failed checks.
- Erratum found: "the lowest FPR is at k = 7" (Week 2 and Week 3 reports) holds only among the m = 500,000 settings; over all settings E04 (m = 1,000,000) is lower. Recorded in docs/week4/Final_Experiment_Analysis.md and corrected in the final report; approved and submitted reports are not changed.
- Early exit: both denominators are reported (E07 Mixed: 71.54% of non-member probes, 35.77% of all probes; k = 1: 0%).
- Final sanitizer run on the Week 4 commit: results/week4/sanitizer/week4_final_sanitizer_*.txt.

## 9. Documents and preparation

- docs/Final_Report.md/.docx/.pdf (integrated report, Weeks 1 to 4).
- docs/week4/: Week4_Initial_Audit, Requirement_Traceability_Matrix, Lecturer_Feedback_Response, Sanitizer_Verification, Windows_Verification and guides, hours files, Task_Assignment_Week4, Final_Code_Review, Final_Test_Report, Final_Experiment_Analysis, Oral_Defense_Nhan_Final and Oral_Defense_Luan_Final (questions; answers in separate files), Mock_Oral_Defense (3 rounds, rubric, practice record), Final_Demo_Guide (every example run and checked), Evidence_Index, Final_Quality_Gate, Week4_Progress.
- Checklists for the students: CHECKLIST_NHAN_WEEK4.md, CHECKLIST_LUAN_WEEK4.md.

## 10. AI usage

- Claude (Anthropic), Claude Opus 5.5, 2026-12-26: all Week 4 scripts, runs on Linux, analysis and documents listed above.
- ChatGPT (OpenAI), GPT-6.2: used by the team to analyse the lecturer's Week 3 review and write the Week 4 master prompt and the final completion prompt.
- Nhan (Core Algorithm Developer), as he confirms: studied the algorithm, the code, m, n, k, double hashing, early exit and the hash strategies; ran the Windows evidence script (verified); checked the 81 tests, the experiment results, the Windows and Linux comparison, the log and the SHA-256; reviewed the reports and the final product; practised the oral defense with Luan. Full list: docs/week4/Individual_Contribution_Nhan.md.
- Luan (Testing and Analysis Developer), as the team confirms: studied testing methods and the dataset; checked the experiment method; analysed TP, TN, FP, FN, FPR, FNR, the theoretical FPR and Standard vs Mixed; reviewed the Windows and Linux results, the numbers, tables and conclusions with Nhan; practised the oral defense with Nhan. Full list: docs/week4/Individual_Contribution_Luan.md.
- The students did not write the Week 4 code or documents. Only Nhan's Windows run and git actions have technical evidence; the rest is self-reported (docs/week4/Team_Contribution_Summary.md).
- Details: docs/AI_Usage_Log.md (entries 29 to 32), AI_DECLARATION_WEEK4.md.

## 11. Limitations

- W4-R03 is only partly met: most of the 30 confirmed hours have no time stamps.
- Windows was verified on one machine (Nhan's).
- All Week 4 verification ran on Linux in Claude's workspace.
- No rubric for the final report was available; the structure follows the team's Week 4 prompt.

## 12. Next steps

- Done: Nhan pushed the update; GitHub week4 is at the final commit (see README).
- Students: read the reports, submit them on the school system, and record each future session with start and end time.
- Both: oral exam and final defense.
