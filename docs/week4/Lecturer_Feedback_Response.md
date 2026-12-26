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
| Responsible | Nhan ran it on his Windows computer on 2026-12-26 (22:17:53 to 22:18:40, UTC+7). Claude verified the folder. |
| New evidence | results/week4/windows/nhan/run_20261226_221753/ (14 files, SHA256SUMS.txt) and results/week4/windows/verification_nhan_run_20261226_221753.txt |
| Result | commit d83efa6 (week4, same code as 8cde18d), clean tree, g++ 16.2.0 (MSYS2 UCRT64), Windows 11; 0 warnings; 81/81 tests; bloom_week3 exit 0; 80/80, 20/20 and 16/16 rows equal to Linux in all deterministic columns; 6/6 digests; FN = 0; 14/14 SHA-256 OK |
| Status | DONE |
| Remaining limits | One Windows machine (Luan did not run it; optional). No screenshots in the folder. environment.txt has values on the line after each label (script formatting bug, fixed for later runs; content complete). |

## W4-R03: Actual working hours

| Field | Content |
|---|---|
| Comment (verbatim) | "(3) Giờ công tuần 4 em ghi kèm mốc thời gian hoặc bằng chứng cụ thể, không chỉ ước tính." |
| Problem | Week 3 hours were confirmed estimates without time stamps. |
| Team confirmation | Nhan 15 h, Luan 15 h, total 30 h (2026-12-26). Nhan states that he forgot to keep some evidence of his working time. |
| Fix | docs/week4/Hours_Log.csv: one row per real session with date, start, end (UTC+7), break, task, result, evidence, commit, AI help, student part, status. tools/summarize_hours.py checks the rows (format, end after start, no overlap, evidence present) and writes Hours_Log_Nhan.md, Hours_Log_Luan.md and Hours_Summary.md. Planned hours are kept apart in Task_Assignment_Week4.md. |
| Responsible | Nhan and Luan record their own sessions. Claude only checks and summarises; it does not fill in hours. |
| New evidence | docs/week4/Hours_Confirmation.md: confirmed totals and the time stamps that exist (Nhan's git reflog 22:09:45 and 22:10:17, Windows run 22:17:53 to 22:18:40, push of week4 at 22:14:38 by GitHub server time; on 2026-12-27 merge 00:28:48 and push 00:28:37 by server time). Hours_Log.csv holds only rows entered by the students (none yet). Activity lists per member: Individual_Contribution_Nhan.md, Individual_Contribution_Luan.md, Team_Contribution_Summary.md; confirmations of 2026-12-26 and 2026-12-27: Student_Work_Confirmation.md. |
| Status | PARTIALLY COMPLETE |
| Remaining limits | Only about 10 minutes of Nhan's time have machine time stamps; Luan's time has none. The rest of the 30 hours is self-reported and is not presented as verified evidence. |

## Short text for the Week 4 report to the lecturer

- (1) Sanitizer: em đã xác định file W3-03 chỉ lưu stdout nên trùng với log test thường. Tuần 4 nhóm chạy lại sanitizer thật bằng script có ghi đầy đủ cờ biên dịch, lệnh build, ldd, chương trình canary phát hiện lỗi, stdout, stderr và exit code trên commit tuần 3 (8cde18d): 81/81 PASS, 0 lỗi ASan/UBSan/LSan. Evidence_Index W3-03 đã được sửa. Minh chứng: results/week4/sanitizer/ kèm SHA256SUMS.
- (2) Windows: Nhân đã chạy script thu log trên máy Windows 11 cá nhân ngày 26/12/2026 lúc 22:17:53 (commit d83efa6, GCC 16.2.0 MSYS2): 0 cảnh báo, 81/81 test PASS, 80/80 dòng thực nghiệm, 20/20 dòng so sánh hash, 16/16 dòng benchmark và 6/6 digest khớp Linux, FN = 0, exit code 0. Thư mục results/week4/windows/nhan/run_20261226_221753 có SHA256SUMS.txt cho 14 file, đã kiểm tra lại trên Linux: 14/14 khớp.
- (3) Giờ công: Nhân 15 giờ, Luân 15 giờ, tổng 30 giờ (hai bạn tự xác nhận). Phần có mốc thời gian cụ thể: lịch sử git của Nhân (22:09:45 lấy nhánh week4, 22:10:17 checkout) và log Windows (22:17:53 đến 22:18:40). Phần còn lại là tự khai, chưa có minh chứng thời gian; em ghi rõ giới hạn này trong docs/week4/Hours_Confirmation.md. Nguyên nhân: nhóm chưa lưu đủ minh chứng (giờ từng phiên, ảnh chụp) trong lúc làm. Danh sách công việc của từng người nằm trong Individual_Contribution_Nhan.md và Individual_Contribution_Luan.md.
