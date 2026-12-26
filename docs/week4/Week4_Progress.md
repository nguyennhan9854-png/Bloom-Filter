# Week 4 progress

Updated by Claude (AI) on 2026-12-27 (UTC+7). Contribution files added: Individual_Contribution_Nhan.md, Individual_Contribution_Luan.md, Team_Contribution_Summary.md, Student_Work_Confirmation.md. Machine-readable copy: CHECKPOINT_WEEK4.json.

## Baseline and branch

- Baseline: origin/week3 = 8cde18dc543ddb62dffac46212ea1a186bff0684 (submitted Week 3).
- Branch: week4 on GitHub. Nhan pushed d83efa6 (2026-12-26 22:14:38) and 5173d86 with his Windows evidence (2026-12-27 00:28:37, GitHub server times). The last documentation update (stale status lines, merge and push times) follows on the same branch.
- Code (src, include, tests, CMakeLists.txt) unchanged since 8cde18d.

## Phases

| Phase | Content | Status |
|---|---|---|
| 0 | Initial audit (Week4_Initial_Audit.md) | done |
| 1 | Requirement traceability matrix | done |
| 2 | Sanitizer evidence (W4-R01) | done |
| 3 | Windows evidence (W4-R02) | done: Nhan's run verified |
| 4 | Hours (W4-R03) | partly: 15 h + 15 h confirmed, about 10 min time-stamped |
| 5 | Task assignment | done |
| 6 | Code review | done (no defect) |
| 7 | Final regression | done (18/18 checks) |
| 8 | Experiment analysis | done (audit 0 failed checks; erratum) |
| 9 | Dataset rights | done (download only; limits stated) |
| 10 | Final report and Week 4 report (MD, DOCX, PDF) | done; updated with the verified Windows run |
| 11 | Lecturer feedback response | done |
| 12-14 | Oral material Nhan, Luan, mock oral | done; practice confirmed by the team |
| 15 | Demo guide | done (examples run) |
| 16 | AI log entries 29 and 30, AI_DECLARATION_WEEK4.md | done |
| 17 | WEEK4_SUBMISSION_CONTENT.md | done |
| 18 | Evidence index with SHA-256 | done |
| 19 | Document check (render PDFs) | done |
| 20 | Git commits, push to GitHub, review package | done |
| 21 | Final quality gate | done: Gate 1 partial (hours), others pass |

## Tests and runs (all Linux, Claude)

- Sanitizer baseline on 8cde18d: PASSED (0 failed checks). Sanitizer on final Week 4 commit: PASSED.
- Regression: 18/18 checks (0 warnings, 81/81 Release and Debug, CTest, exact reproduction, Python checks, console).
- Experiment audit: 0 failed checks.

## Remaining

- Students: read the reports and submit them on the school system; record future sessions with time stamps.
- The time-stamped hours request (W4-R03) stays partly met for Week 4.
