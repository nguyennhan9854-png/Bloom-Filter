# Week 4: Requirement Traceability Matrix

Prepared by Claude (AI) on 2026-12-26; updated 23:20 after Nhan's Windows run and the team's confirmation. Status words: VERIFIED (evidence checked by running or recomputing it in Week 4), IMPLEMENTED BUT NOT VERIFIED, PARTIALLY COMPLETE, PENDING STUDENT ACTION, BLOCKED, NOT APPLICABLE.

Sources:
- [P] Original project requirements (docs/Week1_Report.md, section 19.1: requirements 1 to 5, minimum test cases, deliverables 1 to 3).
- [L1] Lecturer's review of Week 1 (docs/Week2_Report.md, section 5).
- [L2] Lecturer's review of Week 2 (docs/Week3_Report.md, section 2).
- [L3] Lecturer's review of Week 3 (Week 4 prompt, "III. Việc cần làm").
- [T] Team decision (not a lecturer requirement).

Responsible: N = Nguyen Trong Nhan (core algorithm), L = Phan Van Hai Luan (testing and analysis), N+L = both. Responsibility means understanding and defending; the code was written by AI unless noted.

Week 4 regression evidence = results/week4/regression/regression_summary.txt (commit recorded inside). Commits: Week 1 0b61c49, Week 2 5075d5d, Week 3 8cde18d, Week 4 branch week4.

| ID | Source | Requirement | Week | Resp. | Implementation | Evidence | Status | Check result | Missing |
|---|---|---|---|---|---|---|---|---|---|
| R01 | [P] 1 | Bloom filter with configurable m and k | 1 | N | include/BloomFilter.h, src/BloomFilter.cpp, console option 1 | T01-T03, T31, T32; console smoke test | VERIFIED | 81/81 PASS in Week 4 | - |
| R02 | [P] 1 | Bit array of m bits | 1 | N | std::vector<bool> Bits | T04, T26; Final_Code_Review.md | VERIFIED | set bits <= m in all 160 runs | - |
| R03 | [P] 2 | Add / add | 1 | N | BloomFilter::Add, add wrapper | T05-T10, T49, T50 | VERIFIED | PASS | - |
| R04 | [P] 2 | Mightcontain / might_contain | 1 | N | Inspectquery, Mightcontain, wrapper | T42-T44, T49, T50 | VERIFIED | PASS | - |
| R05 | [P] | Reset | 1 | N | BloomFilter::Clear, console option 7 | T26, T55, T76 | VERIFIED | PASS; console smoke test | - |
| R06 | [P] 1 | k positions from 1 or 2 base hashes (double hashing) | 1 | N | Makeprobesequence, Step 0 -> 1 | T17, T18, T57 | VERIFIED | PASS | - |
| R07 | [P] | Early exit | 1 | N | Inspectquery stops at first 0 bit | T42-T44; probe columns in CSV | VERIFIED | experiment_audit.txt: member probes = k x members | - |
| R08 | [P] | Hash functions (FNV-1a, DJB2, Mixed, Toy) | 1-2 | N | src/HashFunctions.cpp | T25 (independent values), T40, T48 | VERIFIED | PASS | - |
| R09 | [P] | Hand trace, small example | 1-2 | N+L | console option 6 (A-E); handwritten C, D, E | docs/evidence/handwritten, docs/week2/evidence; console_hand_traces.txt | VERIFIED | program output identical to Week 3 commit; handwritten pages unchanged (SHA-256 OK) | - |
| R10 | [P] | Membership evaluation (TP, TN, FP, FN) | 1 | L | ExperimentStats, Evaluatemembership | T53, T62, T-LUAN-01 | VERIFIED | PASS | - |
| R11 | [P] 3 | 50,000 members | 2-3 | L | DataGenerator, Splitwords | experiment_audit.txt | VERIFIED | 50,000 in all 160 runs | - |
| R12 | [P] 3 | 50,000 non-members, disjoint | 2-3 | L | DataGenerator, Splitwords | T78; dataset validation files | VERIFIED | disjoint, digests match Python | - |
| R13 | [P] 4 | At least 4 (m, k) settings | 2 | L | 8 settings E01-E08 | results/week2, results/week3 | VERIFIED | 8 settings x 2 strategies x 5 seeds | - |
| R14 | [P] 5 | Theoretical FPR | 1-2 | L | Theoreticalfalsepositiverate | experiment_audit.txt | VERIFIED | recomputed for every row | - |
| R15 | [P] 5 | Measured FPR | 2-3 | L | Runexperiment | experiment_audit.txt | VERIFIED | FPR = FP/(FP+TN) in every row | - |
| R16 | [P] 5 | Explain the gap | 2-3 | N+L | parity analysis | Final_Experiment_Analysis.md, Hash_Quality_Review.md | VERIFIED | parity model matches Standard | - |
| R17 | [P] | Large-scale test | 2-3 | L | 100,000-item runs, T78, T79 | regression; sanitizer run of bloom_week3 | VERIFIED | PASS | - |
| R18 | [P] | Edge cases | 1-3 | L | invalid m/k, empty data, file errors | T02-T04, T31-T33, T52, T73; input error checks | VERIFIED | PASS; exit code 2 for bad input | - |
| R19 | [P] | Realistic use case | 3 | N+L | real English word list (word-list membership, e.g. spell checker or blocked words) | docs/week3/Real_Dataset.md, results/week3 | VERIFIED | experiments reproduce | no separate end-user application (not required) |
| R20 | [L1] | At least one test designed by each student | 2 | N, L | T-NHAN-01, T-LUAN-01 (written with AI help, declared) | tests_release.txt | VERIFIED | present, unchanged Expected, PASS | not fully independent (declared) |
| R21 | [L1] | Self-Explanation by each member | 2 | N, L | docs/Self_Explanation_Nhan.md (37), docs/Self_Explanation_Luan.md (32) | files | VERIFIED (present) | answered with declared AI help | - |
| R22 | [L1] | Explain hashes and early exit without code | 2-4 | N+L | oral guides | docs/week4/Oral_Defense_*_Final.md, Mock_Oral_Defense.md | PARTIALLY COMPLETE | material ready; practice confirmed by the team (2026-12-26) | no session records; official oral result by the lecturer |
| R23 | [L2] | Default hash chosen from results | 3 | N | DEFAULT_HASH_STRATEGY = MIXED | T76; Hash_Strategy_Decision.md | VERIFIED | PASS | - |
| R24 | [L2] | Real data with a clear source | 3 | L | words_alpha.txt, pinned commit, download script | data/README.md, SHA256SUMS | VERIFIED | SHA-256 OK; Python check all match | redistribution rights not fully verified (file not committed) |
| R25 | [L2] | Hours per member (Week 3) | 3 | N, L | docs/week3/Hours_Log.md | team confirmation | PARTIALLY COMPLETE | confirmed estimates, no time stamps | superseded by R26 for Week 4 |
| R26 | [L3] 3 | Week 4 hours with time stamps or concrete evidence | 4 | N, L | docs/week4/Hours_Log.csv, Hours_Confirmation.md, Hours_Summary.md, Individual_Contribution_Nhan.md, Individual_Contribution_Luan.md, Team_Contribution_Summary.md, Student_Work_Confirmation.md | git reflog and Windows run times (Nhan) | PARTIALLY COMPLETE | totals confirmed: Nhan 15 h, Luan 15 h; about 10 min of Nhan's time time-stamped | time stamps or evidence for the rest |
| R27 | [L3] 1 | Real sanitizer evidence (fix W3-03) | 4 | N (read and explain), AI (run) | tools/run_week4_sanitizers.sh | results/week4/sanitizer/; Sanitizer_Verification.md | VERIFIED | ASan/UBSan/LSan on, canaries detected, 81/81, 0 reports | - |
| R28 | [L3] 2 | Full Windows log with SHA-256 | 4 | N (L optional) | tools/collect_week4_windows_evidence.ps1 | results/week4/windows/nhan/run_20261226_221753/, verification_nhan_run_20261226_221753.txt | VERIFIED | 81/81, all deterministic rows and digests equal to Linux, 14/14 SHA-256 OK | - |
| R29 | [P] D1 | Source code with build and run instructions | 1-4 | N | README.md, CMakeLists.txt | regression from a clean build | VERIFIED | builds with 0 warnings | - |
| R30 | [P] D2 | Written report (final) | 4 | N+L | docs/Final_Report.md/.docx/.pdf | rendered PDF checked | VERIFIED | written and rendered by AI; students confirm they reviewed the final results (2026-12-26) | - |
| R31 | [P] D2 | AI Usage Log | 1-4 | N+L | docs/AI_Usage_Log.md, AI_DECLARATION_WEEK4.md | files | VERIFIED | entries 1 to 29 | students add their own Week 4 AI use if any |
| R32 | [P] D3 | Oral defense readiness | 4 | N+L | oral question sets, mock oral, demo guide | docs/week4/ | PARTIALLY COMPLETE | material ready; practice confirmed by the team on 2026-12-26 and 2026-12-27 (no dates, rounds or scores recorded) | official oral exam |
| R33 | [P] | Complexity analysis | 1, 4 | N | comments in code, reports | Final_Code_Review.md section 3 | VERIFIED | checked against code | - |
| R34 | [T] | Windows run by a second student | 4 | L | same script, -Student luan | none | NOT APPLICABLE | optional team choice, not done | - |
