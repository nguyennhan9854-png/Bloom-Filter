# Week 4: Response to the lecturer's Week 3 review

Prepared by Claude (AI) on 2026-12-26. Status on that date. Commits: see the final section of docs/week4/Week4_Progress.md.

## W4-R01: Sanitizer evidence

| Field | Content |
|---|---|
| Comment (verbatim) | "(1) File week3_sanitizer_tests.txt hiện trùng nội dung với log test thường (cùng SHA 4dbd8f9d) nhưng Evidence_Index W3-03 ghi là log ASan+UBSan; em chạy lại sanitizer, thay file cho đúng, hoặc sửa Evidence_Index nếu không chạy." |
| Problem | The two files are byte-identical (full SHA-256 4dbd8f9db5d326337801fffafa302bb8717f7d167a870b756d99521c504378f1). |
| Cause | Only the standard output of the sanitizer build was saved. Without sanitizer errors, that output is the same as a normal build, so the file proves nothing about the build flags. |
| Fix | New script tools/run_week4_sanitizers.sh: separate build with -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer -g -O1 (compile and link); logs date, time zone, OS, compiler, commit, working tree, full build commands, ldd (libasan, libubsan), three canary programs that must be caught (ASan, UBSan, LSan), stdout, stderr and exit codes of bloom_tests, CTest, bloom_week3 and bad-input runs. Run on the submitted Week 3 commit 8cde18d. W3-03 in docs/week3/Evidence_Index.md corrected and pointed to the new files. |
| Result | Canaries detected; 81 of 81 tests passed; 0 sanitizer reports in tests, CTest, the full bloom_week3 run, 4 bad-input runs and a console smoke test. The script reports failure on a copy with a planted bug. |
| Responsible | Run by Claude (AI). Nhan reads and explains the logs. |
| New evidence | results/week4/sanitizer/week3_baseline_sanitizer_build.txt, _tests.txt, _experiments.txt, script_self_check.txt, week4_final_sanitizer_*.txt; SHA-256 in results/week4/sanitizer/SHA256SUMS.txt; docs/week4/Sanitizer_Verification.md |
| Date | 2026-12-26 (Week 4 work; not presented as a Week 3 run) |
| Status | DONE (verified by Claude on Linux) |
| Remaining limits | Linux only; the Week 2 sanitizer logs have the same weakness and are not changed (approved week). |

## W4-R02: Windows verification

| Field | Content |
|---|---|
| Comment (verbatim) | "(2) Log chạy trên Windows tuần 3 em tự ghi là chưa xác minh — tuần 4 em chụp lại hoặc export log đầy đủ kèm SHA." |
| Problem | No Windows log of Week 3 was available; none was found in Nhan's Downloads folder on 2026-12-26. |
| Cause | The Week 3 run was reported by the team but its output was not kept or sent. |
| Fix | tools/collect_week4_windows_evidence.ps1 keeps a complete evidence folder per student and per run (environment with student, ID, time zone, commit, compiler; full console output; exit code; logs and CSV; SHA256SUMS.txt). tools/run_week3_windows.ps1 got separate output folders and clears stale files. tools/verify_week4_windows_evidence.py checks a returned folder against Linux. Guides: docs/week4/Windows_Guide_Nhan.md, Windows_Guide_Luan.md. |
| Responsible | Nhan runs it on his Windows computer (Luan optionally on his). Claude verifies. |
| New evidence | results/week4/windows/nhan/run_.../ (not yet received) |
| Status | PENDING STUDENT ACTION |
| Remaining limits | Claude has no Windows machine and no PowerShell; the scripts were reviewed, not executed, by Claude. |

## W4-R03: Actual working hours

| Field | Content |
|---|---|
| Comment (verbatim) | "(3) Giờ công tuần 4 em ghi kèm mốc thời gian hoặc bằng chứng cụ thể, không chỉ ước tính." |
| Problem | Week 3 hours were confirmed estimates without time stamps. |
| Fix | docs/week4/Hours_Log.csv: one row per real session with date, start, end (UTC+7), break, task, result, evidence, commit, AI help, student part, status. tools/summarize_hours.py checks the rows (format, end after start, no overlap, evidence present) and writes Hours_Log_Nhan.md, Hours_Log_Luan.md and Hours_Summary.md. Planned hours are kept apart in Task_Assignment_Week4.md. |
| Responsible | Nhan and Luan record their own sessions. Claude only checks and summarises; it does not fill in hours. |
| New evidence | docs/week4/Hours_Log.csv (no rows yet), Hours_Summary.md |
| Status | PENDING STUDENT ACTION |
| Remaining limits | Time stamps are self-reported; the evidence column (run folders with start and end time, commits, screenshots, practice records) makes them checkable. |

## Short text for the Week 4 report to the lecturer

- (1) Sanitizer: em đã xác định file W3-03 chỉ lưu stdout nên trùng với log test thường. Tuần 4 nhóm chạy lại sanitizer thật bằng script có ghi đầy đủ cờ biên dịch, lệnh build, ldd, chương trình canary phát hiện lỗi, stdout, stderr và exit code trên commit tuần 3 (8cde18d): 81/81 PASS, 0 lỗi ASan/UBSan/LSan. Evidence_Index W3-03 đã được sửa. Minh chứng: results/week4/sanitizer/ kèm SHA256SUMS.
- (2) Windows: nhóm đã chuẩn bị script thu log đầy đủ kèm SHA cho từng thành viên. [Điền sau khi chạy: ngày giờ, commit, kết quả, đường dẫn thư mục minh chứng.]
- (3) Giờ công: tuần 4 ghi theo từng phiên có giờ bắt đầu, giờ kết thúc và minh chứng trong docs/week4/Hours_Log.csv. [Điền tổng giờ sau khi có dữ liệu thật.]
