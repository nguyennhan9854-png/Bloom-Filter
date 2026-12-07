# Week 1 — Windows Test Evidence

Project: Bloom Filter for Approximate Membership

Team: Nguyen Trong Nhan and Phan Van Hai Luan

Date of evidence: 2026-12-07 (based on uploaded screenshot filenames).

All 12 screenshots are unchanged copies of user-provided images; filenames alone were changed. The screenshots support the observed Windows test results, not a guarantee of correctness for all possible inputs.

| ID | Selected image | Original filename | Evidence |
|---|---|---|---|
| E01 | [ 01_Dashboard_Windows.webp ](windows/01_Dashboard_Windows.webp) | `image(20261207-062313).webp` | Windows console startup; default m=10, k=3, Standard hashing. |
| E02 | [ 02_Insert_Cat.png ](windows/02_Insert_Cat.png) | `image(20261207-063137).png` | Toy hashing m=10, k=3; cat indices [2,4,6], 3 new bits, 30% occupancy. |
| E03 | [ 03_Insert_Dog_True_Positive_Input_Validation.png ](windows/03_Insert_Dog_True_Positive_Input_Validation.png) | `image(20261207-063158).png` | dog indices [4,7,0], 2 new bits; array 1010101100; invalid menu input rejected; cat positive, 3/3 probes. |
| E04 | [ 04_True_Negative_Early_Exit.png ](windows/04_True_Negative_Early_Exit.png) | `image(20261207-063504).png` | fox negative after 1/3 probes, pig negative after 2/3; 2 and 1 saved probes respectively. |
| E05 | [ 05_False_Positive_Sun.png ](windows/05_False_Positive_Sun.png) | `image(20261207-063527).png` | sun not inserted, but all three probed bits are 1; false positive. |
| E06 | [ 06_Bit_Array_Statistics.png ](windows/06_Bit_Array_Statistics.png) | `image(20261207-064044).png` | Bit array 1010101100, 5/10 set bits, occupancy 50%, 2 insert calls, occupancy-based estimated FPR 12.5%. |
| E07 | [ 07_Hand_Trace_Part_A.png ](windows/07_Hand_Trace_Part_A.png) | `image(20261207-064119).png` | Program-generated toy hash hand-trace, cat/dog and membership queries. |
| E08 | [ 08_Hand_Trace_Part_B_C_Start.png ](windows/08_Hand_Trace_Part_B_C_Start.png) | `image(20261207-064135).png` | Program-generated production hash hand-trace and beginning of toy hash example ant/bee. |
| E09 | [ 09_Hand_Trace_Part_C_End.png ](windows/09_Hand_Trace_Part_C_End.png) | `image(20261207-064154).png` | Completion of ant/bee example: TP=2, TN=1, FP=1, FN=0, measured FPR=50%. |
| E10 | [ 10_Reset_And_Reconfigure.png ](windows/10_Reset_And_Reconfigure.png) | `image(20261207-064210).png` | Reset clears bits and insert calls, retains m/k/strategy; reconfiguration to m=1000, k=7, Mixed. |
| E11 | [ 11_Membership_Evaluation.png ](windows/11_Membership_Evaluation.png) | `image(20261207-064223).png` | m=1000, k=7, Mixed, seed=42; TP=100, TN=99, FP=1, FN=0; measured FPR 1%, theory ~0.819%. |
| E12 | [ 12_Automated_Tests_Summary.png ](windows/12_Automated_Tests_Summary.png) | `image(20261207-065758).png` | T54 and T55 PASS; summary 55 total, 55 passed, 0 failed, 100% pass rate. |

## Missing or separate evidence

- Original Windows text log: included as `results/week1_final_test_results_windows.txt` (see "Windows text evidence" below).
- Handwritten/manual calculation by the student: Part C added on 2026-12-07 (H01 to H03 below). Part A on paper is not required (team decision). E07–E09 show the program’s hand-trace output, not student-authored calculations.
- Official lecturer root README, final_project/README and any submission template: not available for verification in this task. The selection follows the stated project requirements, not a confirmed official file naming or formatting rule.
- Self-Explanation answers are not done yet (to be answered if the lecturer requires them). The AI Usage Log and AI_DECLARATION_WEEK1.md are completed.

## Suggested report use

Use E01–E06, E09–E12 as representative figures if space permits; keep E07–E09 together when showing the full hand-trace. The full automated test log should accompany E12. The selected images do not represent the official Week 2 benchmark.

## Windows text evidence (added 2026-12-07)

Files in results/ (paths relative to the project root):

- T01: results/week1_final_test_results_windows.txt. Full output of bloom_tests.exe on Windows, saved by Nguyen Trong Nhan with PowerShell Tee-Object (UTF-16 encoding). 55 tests, 55 passed, 0 failed, 100.0%. Kept unchanged.
- T02: results/windows_exit_code.txt. "Exit code: 0". Recorded on 2026-12-07 at 15:11 from a second run of the same bloom_tests.exe (UTF-16).
- T03: results/windows_compiler_version.txt. Output of g++ --version: g++.exe (Rev7, Built by MSYS2 project) 16.2.0 (MSYS2 UCRT64), recorded 2026-12-07 15:11 (UTF-16).

## Handwritten evidence (added 2026-12-07)

Folder: docs/evidence/handwritten/ (checksums in SHA256SUMS.txt). Photos are unchanged copies of the images sent by Nguyen Trong Nhan as Phan Van Hai Luan's handwritten work; only the file names were set.

| ID | Image | Evidence |
|---|---|---|
| H01 | [ H01_Hand_Trace_Part_C_Page1.png ](handwritten/H01_Hand_Trace_Part_C_Page1.png) | Part C page 1: formulas, ASCII, insert ant [4, 0, 7] and bee [3, 4, 5], bit arrays 10001001000 and 10011101000, queries ant/bee TP, atn FP, fox [3, 8, 2] with early exit at bit 8. |
| H02 | [ H02_Hand_Trace_Part_C_Page2.png ](handwritten/H02_Hand_Trace_Part_C_Page2.png) | Part C page 2: fox TN; TP 2, TN 1, FP 1, FN 0; FPR 50%, FNR 0%, fill 45.45%, theory 7.43%. |
| H03 | [ H03_Hand_Trace_Part_C_Comments.png ](handwritten/H03_Hand_Trace_Part_C_Comments.png) | Part C comments: tiny sample and toy hash collision (atn and ant), FPR 50% vs theory 7.43%. |

Origin: a handwritten copy of an AI-made reference sheet (Claude), not an independent calculation. Checked value by value against bloom_demo option 6, Part C: all match. No name, Student ID or date on the paper.
