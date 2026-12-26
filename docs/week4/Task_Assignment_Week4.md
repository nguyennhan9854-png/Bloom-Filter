# Week 4 task assignment

Prepared by Claude (AI) on 2026-12-26 from the team's Week 4 prompt. Roles are the same as in Week 1. The assignment shows responsibility (understanding, checking, defending), not authorship: the code and documents were written by AI unless a file says otherwise.

Planned hours are a plan only. Actual hours are recorded with time stamps in docs/week4/Hours_Log.csv (see docs/week4/Hours_Summary.md); planned numbers are never copied there.

## Nguyen Trong Nhan (25110047) - Core Algorithm Developer

| Area | What to check or do | Main files | Planned |
|---|---|---|---|
| Core structure | BloomFilter, bit array, Add, Mightcontain, Reset (Clear), Inspectquery, early exit | include/BloomFilter.h, src/BloomFilter.cpp | 1.5 h |
| Hashes | FNV-1a, DJB2, Mixed (fmix64), Toy, double hashing, Step = 0 rule, default strategy | include/HashFunctions.h, src/HashFunctions.cpp | 1.5 h |
| Real data and runner | Normalizeword, Loadwordlist, Splitwords, bloom_week3 flow, console menu 9 | src/RealDataset.cpp, tools/week3_experiments.cpp, src/main.cpp | 1 h |
| Sanitizer (W4-R01) | Read the new sanitizer logs and explain how they prove ASan, UBSan and LSan were on | results/week4/sanitizer/, docs/week4/Sanitizer_Verification.md | 0.5 h |
| Windows (W4-R02) | Run the Windows evidence script, screenshots, commit | docs/week4/Windows_Guide_Nhan.md | 0.5 h |
| README and GitHub | Check build instructions, push branch week4 | README.md | 0.5 h |
| Hours (W4-R03) | Record every real session with start and end time | docs/week4/Hours_Log.csv | ongoing |
| Oral defense | Practise the algorithm questions | docs/week4/Oral_Defense_Nhan_Final.md | 2 h |

## Phan Van Hai Luan (25110040) - Testing & Analysis Developer

| Area | What to check or do | Main files | Planned |
|---|---|---|---|
| Tests | Test suite, regression, T70-T79, T-LUAN-01, mutation idea | tests/test_bloom.cpp, docs/week4/Final_Test_Report.md | 1.5 h |
| Data | DataGenerator, real data, cleaning, uniqueness, disjointness, split reproducibility | src/DataGenerator.cpp, src/RealDataset.cpp, docs/week3/Real_Dataset.md | 1 h |
| Analysis | TP, TN, FP, FN, FPR, FNR, theory, Wilson interval, charts, CSV, Week 2 vs Week 3 | results/week2/, results/week3/, docs/week4/Final_Experiment_Analysis.md | 1.5 h |
| Evidence | Check SHA-256 values and Evidence_Index | docs/week4/Evidence_Index.md | 0.5 h |
| Windows (optional second machine) | Run the script, compare one CSV row with Linux, write own notes | docs/week4/Windows_Guide_Luan.md | 0.5 h |
| Hours (W4-R03) | Record every real session with start and end time | docs/week4/Hours_Log.csv | ongoing |
| Oral defense | Practise the testing and analysis questions | docs/week4/Oral_Defense_Luan_Final.md | 2 h |

## Joint work

- Read the final report (docs/Final_Report.pdf) and the Week 4 report.
- Cross practice with docs/week4/Mock_Oral_Defense.md and record each session there.
- Check docs/AI_Usage_Log.md and AI_DECLARATION_WEEK4.md.
- Confirm in writing what each of you did; check the final package before submission.

## Done by AI in Week 4 (Claude, not student work)

Sanitizer script and runs, Windows scripts and verifier, hours checker, code review, regression runs, experiment re-check, reports, guides, oral question sets, demo guide, evidence index and packaging.
