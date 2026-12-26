# Week 4 hours: team confirmation and available evidence

Prepared by Claude (AI) on 2026-12-26 (23:20, UTC+7); updated 2026-12-27 (01:20) with the GitHub server times and the merge of 00:28. Lecturer request W4-R03: "Giờ công tuần 4 em ghi kèm mốc thời gian hoặc bằng chứng cụ thể, không chỉ ước tính."

Status of W4-R03: PARTIALLY COMPLETE. The totals are confirmed by the students, but only a small part of the time has time stamps or concrete evidence. This is stated openly; the confirmed totals are not presented as verified evidence.

## 1. Totals confirmed by the students (self-reported)

| Member | Total confirmed for Week 4 | Source |
|---|---|---|
| Nguyen Trong Nhan (25110047) | 15 hours | Nhan's written confirmation of 2026-12-26 (he also states that he forgot to keep some evidence of his working time and takes personal responsibility for the information) |
| Phan Van Hai Luan (25110040) | 15 hours | team confirmation of 2026-12-26 (through Nhan) |
| Total | 30 person-hours | |

Work described in the confirmation (not split into hours by the students):
- Nhan: assigned Week 4 tasks; ran the Windows evidence script on his own computer; checked the test, experiment and Linux comparison results; checked the Windows log and SHA-256; reviewed code, algorithm, hash strategy and results with Luan; practised the oral explanation with Luan.
- Luan: studied and did the Week 4 work together with Nhan; reviewed algorithm, code, data, method and results; analysed the technical evidence with Nhan; checked what had to be finished before submission; practised the oral defense with Nhan (questions, counter-arguments, agreed explanations). No Windows run by Luan is claimed: no log exists.

## 2. Time with concrete evidence (found by Claude)

| Member | Date | Time (UTC+7) | Activity | Evidence (checkable) |
|---|---|---|---|---|
| Nhan | 2026-12-26 | 22:09:45 | fetched the week4 bundle into his clone | Nhan's local git reflog (.git/logs/refs/heads/week4) |
| Nhan | 2026-12-26 | 22:10:17 | checked out branch week4 | Nhan's local git reflog (.git/logs/HEAD) |
| Nhan | 2026-12-26 | 22:17:53 to 22:18:40 | ran tools/collect_week4_windows_evidence.ps1 (47 s) | results/week4/windows/nhan/run_20261226_221753/environment.txt, SHA-256 verified |
| Nhan | 2026-12-26 | 22:14:38 (GitHub server time) | pushed branch week4 to GitHub (branch created at commit d83efa6) | GitHub repository activity API (gh api repos/nguyennhan9854-png/Bloom-Filter/activity) |
| Nhan | 2026-12-27 | 00:28:48 | merged the update bundle into week4 (fast-forward to 5173d86) | Nhan's local git reflog (.git/logs/HEAD and .git/logs/refs/heads/week4) |
| Nhan | 2026-12-27 | 00:28:37 (GitHub server time) | pushed the update to GitHub (d83efa6 to 5173d86) | GitHub repository activity API |

Nhan's computer clock and the GitHub server clock differ by a few seconds (the merge shows 00:28:48 on his computer, the push 00:28:37 on the server; the push must come after the merge, so his clock was at least 11 s ahead). The times are reported as each source records them.

So about 10 minutes of Nhan's Week 4 time have time stamps (2026-12-26, 22:09 to 22:19, plus the merge and push of 2026-12-27, 00:28, which take seconds). No time-stamped evidence was found for Luan's Week 4 time. The rest of the 30 hours is self-reported.

## 3. Hours_Log.csv

docs/week4/Hours_Log.csv only holds sessions with a start and end time entered and confirmed by the student. Claude does not enter or confirm rows for the students. Suggested row for Nhan to add himself if he agrees (status DRAFT until he confirms it):

    W4-N-01,Nguyen Trong Nhan,25110047,2026-12-26,22:09,22:19,UTC+7,0,"Fetch week4 bundle, check out week4, run Windows evidence script","ALL CHECKS PASSED, exit code 0","git reflog 22:09:45 and 22:10:17; run_20261226_221753/environment.txt 22:17:53-22:18:40",d83efa6,Claude wrote the scripts,Ran the commands and checked the output,DRAFT

## 4. Limits

- Most of the confirmed time has no time stamps, so W4-R03 is not fully met.
- For future work: write one row in Hours_Log.csv at the end of each session (start, end, evidence such as a commit, a run folder or a practice record).
