# Week 4 progress

Updated by Claude (AI) on 2026-12-26. Machine-readable copy: CHECKPOINT_WEEK4.json.

## Baseline and branch

- Baseline: origin/week3 = 8cde18dc543ddb62dffac46212ea1a186bff0684 (submitted Week 3).
- Branch: week4 (local in Claude's workspace; not pushed). Nhan pushes it with the bundle (CHECKLIST_NHAN_WEEK4.md).
- Code (src, include, tests, CMakeLists.txt) unchanged since 8cde18d.

## Phases

| Phase | Content | Status |
|---|---|---|
| 0 | Initial audit (Week4_Initial_Audit.md) | done |
| 1 | Requirement traceability matrix | done |
| 2 | Sanitizer evidence (W4-R01) | done |
| 3 | Windows evidence (W4-R02): tools and guides | done; student run PENDING |
| 4 | Hours system (W4-R03) | done; student data PENDING |
| 5 | Task assignment | done |
| 6 | Code review | done (no defect) |
| 7 | Final regression | done (18/18 checks) |
| 8 | Experiment analysis | done (audit 0 failed checks; erratum) |
| 9 | Dataset rights | done (download only; limits stated) |
| 10 | Final report and Week 4 report (MD, DOCX, PDF) | done (AI); student confirmation PENDING |
| 11 | Lecturer feedback response | done |
| 12-14 | Oral material Nhan, Luan, mock oral | done; practice PENDING |
| 15 | Demo guide | done (examples run) |
| 16 | AI log entry 29, AI_DECLARATION_WEEK4.md | done; student part PENDING |
| 17 | WEEK4_SUBMISSION_CONTENT.md | DRAFT |
| 18 | Evidence index with SHA-256 | done |
| 19 | Document check (render PDFs) | done |
| 20 | Git commits, bundle, review package | done |
| 21 | Final quality gate | done: NOT PASSED (Gates 1 and 5 pending students) |

## Tests and runs (all Linux, Claude)

- Sanitizer baseline on 8cde18d: PASSED (0 failed checks). Sanitizer on final Week 4 commit: PASSED.
- Regression: 18/18 checks (0 warnings, 81/81 Release and Debug, CTest, exact reproduction, Python checks, console).
- Experiment audit: 0 failed checks.

## Waiting for students

- Nhan: push week4; Windows run with collect_week4_windows_evidence.ps1; hours rows; oral practice; confirm reports.
- Luan: optional Windows run and own CSV check; hours rows; oral practice.

## Next step for Claude after the students' input

- Verify the Windows folders with tools/verify_week4_windows_evidence.py and fill docs/week4/Windows_Verification.md.
- Run tools/summarize_hours.py and fill the hours sections of the reports and the submission text.
- Update the RTM, feedback response, quality gate and evidence index; rebuild the reports; package as Final only if all gates pass.
