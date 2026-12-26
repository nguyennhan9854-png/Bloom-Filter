# Week 4: Initial audit

Prepared by Claude (AI) on 2026-12-26 at the start of Week 4, before any Week 4 change.

## 1. Repository state

- Working copy: Claude's Linux workspace, /home/claude/bf-w2 (clone of github.com/nguyennhan9854-png/Bloom-Filter).
- Remote (checked with git fetch and git ls-remote on 2026-12-26): main = 5075d5d, tag week1 = 0b61c49, tag week2 = 5075d5d, branch week3 = 8cde18d ("Update Week 3 documentation after GitHub push"), parent 73d4629. No week4 branch and no other tag existed.
- 8cde18d is still the newest commit of week3. Its file tree was checked on 2026-12-22 (identical to the verified Week 3 package, 202 files).
- Local branches main, week2, week3 and week3-github are older working branches; they are not pushed and not used for Week 4.
- Week 4 baseline: branch week4 created from origin/week3 (8cde18d). Working tree clean at creation.
- Size: about 236 MB with .git (mostly evidence images); 59 GB free disk.
- Student's local clone found on Nhan's computer: C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3 (used in the Windows guide).

## 2. Documents read

CLAUDE.md, README.md, CMakeLists.txt, docs/PROJECT_PROGRESS.md, docs/AI_Usage_Log.md (entries 1 to 28), Week 1, 2 and 3 reports, WEEK3_SUBMISSION_CONTENT.md, docs/week3/ (Evidence_Index, Hours_Log, Hash_Strategy_Decision, Real_Dataset, tests guide, oral guides), docs/Self_Explanation_Nhan.md and docs/Self_Explanation_Luan.md (read only, not changed), hand-trace documents, oral defense documents of Weeks 1 to 3, STUDENT_REMAINING_TASKS.md, src/, include/, tests/, tools/, results/ and all SHA256SUMS.txt files.

Lecturer requirement sources found in the repository: the original project requirements listed in docs/Week1_Report.md section 19.1; the lecturer's Week 1 review (docs/Week2_Report.md section 5); the Week 2 review (docs/Week3_Report.md section 2); the Week 3 review (Week 4 prompt). No separate rubric file from the lecturer is in the repository.

## 3. Issues found

| ID | Issue | Severity | Plan |
|---|---|---|---|
| A-01 | results/week3/week3_sanitizer_tests.txt is byte-identical to week3_test_results.txt (SHA-256 4dbd8f9d...); it holds stdout only and cannot prove that sanitizers were on, but Evidence_Index W3-03 called it an ASan + UBSan log (lecturer comment 1) | Critical | Logged sanitizer script with flags, ldd and canaries; real run on 8cde18d; correct W3-03 |
| A-02 | No verified Windows log for Week 3 (lecturer comment 2); no log found in Nhan's Downloads folder | Critical | Evidence collection script per student with SHA-256; guides; verifier; PENDING STUDENT ACTION |
| A-03 | Week 3 hours were estimates without time stamps (lecturer comment 3) | Critical | Time-stamped CSV log with checker; only real student data; PENDING STUDENT ACTION |
| A-04 | Week 2 sanitizer logs (week2_sanitizer_70/71_linux.txt) have the same weakness as A-01 | Medium | Approved files not changed; recorded here and in Sanitizer_Verification.md; Week 4 run covers all 81 tests |
| A-05 | Windows script writes to one fixed folder; a second run overwrites the first; stale CSV files could stay | Medium | -OutDir and -BuildDir parameters; folder emptied at start |
| A-06 | Week 3 report: "The lowest FPR with Mixed is at k = 7" is true only among m = 500,000 settings (E04 is lower overall); same wording in the approved Week 2 report | Low | Erratum in Final_Experiment_Analysis.md and correct wording in the final report; approved files not changed |
| A-07 | No final integrated report, Week 4 report, feedback response, final oral material, demo guide | High | Write them |
| A-08 | Hours and oral-practice status of Week 3 rest on team confirmation only | Low | Kept as confirmed; Week 4 uses evidence-based records |

No code defect was known at the start; the code review (docs/week4/Final_Code_Review.md) found none.

## 4. Done in earlier weeks (verified again in Week 4)

- Bloom filter core, three hash strategies, double hashing, early exit, console, hand traces A to E, 81 tests (Weeks 1 to 3).
- Week 2 and Week 3 experiments (80 runs each) reproduce exactly (results/week4/regression/).
- Real dataset with pinned source and SHA-256, downloaded by script (Week 3).

## 5. Missing at the start of Week 4

- Real sanitizer evidence (A-01), Windows evidence (A-02), time-stamped hours (A-03), final documents (A-07).

## 6. Risks

- The Windows run and the hours depend on the students; if they are not provided, W4-R02 and W4-R03 stay open.
- The rights to redistribute the word list are unclear; the list is downloaded, not stored.
- The lecturer's rubric for the final report is not in the repository; the final report follows the structure in the Week 4 prompt.
