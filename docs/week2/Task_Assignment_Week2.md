# Week 2 Task Assignment

Written by Claude (AI) on 2026-12-15 from the team's Week 2 prompt and the lecturer's Week 1 feedback.

Assigned means: the student is responsible for understanding, checking, running and defending this part. It does not mean the student wrote the code. All Week 2 code, tests and documents in this repository were written by Claude (AI), unless a line says otherwise.

## 1. Lecturer's Week 2 requests (from the Week 1 review)

1. Each student explains every hash function and early exit without looking at the code, ready for the oral exam.
2. Each student changes or writes code or tests independently: at least one test the student designs, not only running existing ones.
3. Complete docs/Self_Explanation (now "not done yet").
4. The Week 2 handwritten work must be an independent calculation, with name, student ID and date.
5. Plan 50,000 + 50,000 items with at least 4 (m, k) settings; compare theory with the experiment and explain why they differ.

Items 1 to 4 can only be done by the students. Item 5 is done (section 3).

## 2. Areas

Nguyen Trong Nhan (25110047): BloomFilter.h/.cpp, HashFunctions.h/.cpp, FNV-1a, DJB2, Mixed, Toy, double hashing, Add, Mightcontain, Inspectquery, Query Trace, early exit, bit array, the Week 2 lab in the console (menu 9).

Phan Van Hai Luan (25110040): DataGenerator.h/.cpp, ExperimentStats.h/.cpp, Experiment.h/.cpp, membership evaluation at 50,000 + 50,000, duplicate and overlap checks, TP/TN/FP/FN, FPR, FNR, fill ratio, theory vs measured, analysis and charts.

## 3. Done by AI (Claude) in Week 2

- Code: include/Experiment.h, src/Experiment.cpp, tools/week2_experiments.cpp (bloom_week2), BloomFilter::Getstoragebytes(), the Week 2 lab and hand traces D and E in src/main.cpp.
- Tests T56 to T69 (T01 to T55 unchanged).
- Real runs: results/week2/ (Linux cloud workspace).
- Independent check in Python: tools/week2_independent_check.py.
- Charts: tools/make_week2_charts.py, docs/week2/charts/.
- Documents: docs/week2/*.md, docs/Week2_Report.md/.docx/.pdf, WEEK2_SUBMISSION_CONTENT.md, AI_DECLARATION_WEEK2.md.
- Windows script: tools/run_week2_windows.ps1 (run on Windows by Nhan on 2026-12-15).

## 4. To be done by each student (cannot be done by AI)

### Nhan

- [ ] Explain FNV-1a, DJB2, Mixed, Toy, double hashing and early exit without looking at the code (practice with docs/week2/Oral_Defense_Nhan.md).
- [x] Hand trace Part D on paper, with name, 25110047 and date; 5 photos in docs/week2/evidence/ (2026-12-15). Written with help of AI reference material; all values correct. Be ready to redo it without notes in the oral exam.
- [x] Answers in docs/Self_Explanation_Nhan.md (37 of 37), 2026-12-15, with declared AI help. Be ready to say each answer without notes.
- [x] Own test T-NHAN-01 (Query before and after insertion), written with help of ChatGPT; 70/70 PASS (results/week2/windows/Nhan_Personal_Test.txt). Be ready to explain why the expected value is "false, 1, true, 4".
- [x] Ran tools/run_week2_windows.ps1 on Windows; output in results/week2/windows/ (all checks passed).

### Luan

- [ ] Explain the dataset, the formulas and the Week 2 results without notes (practice with docs/week2/Oral_Defense_Luan.md).
- [x] Hand trace Part E on paper, with name, 25110040, date and signature; 4 photos and 5 bloom_demo screenshots in docs/week2/evidence/ (2026-12-15). Written with help of reference material and a ChatGPT GPT-6.2 solution; all values correct. Be ready to redo it without notes in the oral exam.
- [x] Answers in docs/Self_Explanation_Luan.md (32 of 32), 2026-12-15, with declared AI help. Be ready to say each answer without notes.
- [x] Own test T-LUAN-01 (FPR after additional true negatives), written with help of ChatGPT GPT-6.2; 71/71 PASS (results/week2/windows/Luan_Personal_Test.txt). Be ready to explain why FPR goes from 0.75 to 0.25.
- [x] Built and ran the 71 tests on Windows (log above).

### How to add your own test

1. Open tests/test_bloom.cpp. Find the line "return Tests;" near the end of Buildtests().
2. Copy the shape of an existing test (for example T62). Give it a new ID: T-NHAN-01 or T-LUAN-01.
3. Choose the input yourself. Compute the expected value by hand or with Python, NOT by running the program first.
4. Fill in: ID, name, description, expected, actual, and the Check(...) condition.
5. Build and run bloom_tests. If it fails, find out whether the test or the code is wrong. Do not change the expected value only to make it pass.
6. Write a short entry in docs/AI_Usage_Log.md saying the test is your own work and how you got the expected value.

Ideas (choose your own): a toy-hash query whose probe count you computed on paper; a filter with m = 1 or k = 1; ExperimentStats with counts you choose; a word with a byte above 127; the Wilson interval for a count you compute by hand.

## 5. Shared

- [ ] Read the official lecturer README, rubric and Week 2 submission rules if available, and adjust the package.
- [ ] Decide which hash to use as the default from Week 3 on. Week 2 data supports a prime m or the Mixed hash. Changing the default would change the Week 1 baseline, so it must be a team decision and documented.
- [ ] Review AI_DECLARATION_WEEK2.md and add the ChatGPT prompts of Week 2 if ChatGPT was used.
