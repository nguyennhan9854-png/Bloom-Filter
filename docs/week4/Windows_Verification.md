# Week 4: Windows verification (lecturer request W4-R02)

Status: PENDING STUDENT ACTION (2026-12-26). No Week 3 or Week 4 Windows log has been received or checked yet.

## 1. The lecturer's comment

"Log chạy trên Windows tuần 3 em tự ghi là chưa xác minh — tuần 4 em chụp lại hoặc export log đầy đủ kèm SHA."

## 2. Situation

- Week 3: the team said tools/run_week3_windows.ps1 had been run, but no log reached Claude. A search of Nhan's Downloads folder on 2026-12-26 found no week3_windows_checks.txt or results\week3\windows folder. So the Week 3 Windows run is still unverified, as the Week 3 report says.
- Claude has no Windows machine. The run must be made by Nhan (and, as an extra chosen by the team, by Luan).

## 3. Review of tools/run_week3_windows.ps1

Checked on 2026-12-26 against the list in the Week 4 prompt:

| Check | Status in the script |
|---|---|
| Finds the compiler (adds MSYS2 UCRT64 to PATH if needed) and records its version | yes |
| Builds bloom_tests, bloom_week3, bloom_demo with -Wall -Wextra -Wpedantic -Wshadow, stops on a build error, counts warnings | yes |
| Downloads the pinned word list if missing and checks its SHA-256 | yes |
| Runs all tests; checks the number of tests (81), the number passed and the exit code | yes |
| Runs bloom_week3 and checks its exit code | yes |
| Checks row counts (80, 20, 16) and FN = 0 | yes |
| Compares keys and all deterministic columns (TP, TN, FP, FN, set bits, FPR, ...) with the Linux results | yes |
| Compares the 6 dataset digests (fixed in Week 3: only lines with a value) | yes |
| Fails (exit 1) and does not print ALL CHECKS PASSED when the Linux results are missing | yes |
| Stale results from an older run could remain in the output folder | fixed in Week 4: the output folder is emptied at the start |
| One fixed output folder, so a second run overwrites the first | fixed in Week 4: new -OutDir and -BuildDir parameters |

Reproducibility between machines is checked by the Linux comparison: the same seeds must give the same members, non-members, set bits and false positives.

## 4. New Week 4 tools

- tools/collect_week4_windows_evidence.ps1 -Student nhan|luan: runs the check above and keeps a complete evidence folder per student and per run (results\week4\windows\<student>\run_<date>_<time>\) with environment.txt (student, ID, start and end time with time zone, git commit, branch, working tree, git and g++ versions, OS, command), console_output.txt, exit_code.txt, the logs and CSV files, and SHA256SUMS.txt (Linux sha256sum format). The user name and computer name are not recorded.
- tools/verify_week4_windows_evidence.py <run folder>: Claude's check of a returned folder (SHA-256 of every file, exit code, 81 tests, row counts, FN = 0, 4,000,000 member and 4,000,000 non-member queries, deterministic columns and digests equal to Linux, screenshot hashes). It was tested on a simulated folder made from Linux output (not kept as evidence): PASS on correct files, FAIL after one byte was added to a log.
- PowerShell is not installed in Claude's workspace, so the two .ps1 scripts were reviewed but not executed by Claude.

## 5. What the students must do

- Nhan: docs/week4/Windows_Guide_Nhan.md.
- Luan (optional second machine): docs/week4/Windows_Guide_Luan.md.

## 6. Results

| Student | Run folder | Commit | Exit code | Tests | Rows equal to Linux | Digests | Verified by Claude |
|---|---|---|---|---|---|---|---|
| Nhan | not received | - | - | - | - | - | PENDING STUDENT ACTION |
| Luan | not received | - | - | - | - | - | PENDING STUDENT ACTION (optional) |

Expected baseline when the logs arrive: 81 tests passed, 80 main runs (8 settings x 2 strategies x 5 seeds), 4,000,000 member and 4,000,000 non-member queries, FN = 0. Timings and allocated bytes may differ between machines and are not compared.
