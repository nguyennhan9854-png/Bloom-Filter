# Week 2 Plan

Status (2026-12-15): implemented by Claude (AI). See docs/Week2_Report.md and docs/week2/Experiment_Design.md. The decisions below were taken from the team's Week 2 prompt: both Standard and Mixed hash, even m in the main suite plus a prime-m comparison (500,009), DataGenerator with seeds 42, 1001, 2026, 31337, 777777, eight settings E01-E08. Differences from this plan: the runner is tools/week2_experiments.cpp (bloom_week2); results are CSV plus TXT in results/week2/; confidence intervals and charts were done in Week 2 because the lecturer asked to compare theory and experiment now.

## Goal

Requirements 3 and 4: insert about 50,000 words, test 50,000 known non-members, and measure the false-positive rate for at least 4 (m, k) settings.

## Decisions to make first (students)

- [ ] Hash setup for the official run: Standard with prime m, Mixed, or both as a comparison. Write down the reason. (Background: docs/Hash_Quality_Review.md.)
- [ ] Data source: DataGenerator with fixed seeds, or a real English word list split into members and non-members (record its source and license in data/README.md).
- [ ] The (m, k) settings. Candidates with n = 50,000: 5, 8, 10 and 16 bits per item, k near (m/n) * ln 2.
- [ ] Number of seeds per setting (for example 5).

## Work items

- [ ] New program tools/experiment.cpp (new CMake target), separate from bloom_diagnostic.
- [ ] Reuse BloomFilter, DataGenerator, ExperimentStats and Theoreticalfalsepositiverate(). No change to the core is expected.
- [ ] For each setting and seed: build, insert members, run Evaluatemembership(), record TP, TN, FP, FN, FPR, fill ratio and theory.
- [ ] Check FN = 0 in every run.
- [ ] Measure insertion time and query time with std::chrono (Release build).
- [ ] Report bit-array memory (m/8 bytes) separately from any measured process memory.
- [ ] Save raw results to results/week2_*.txt (CSV pipeline and charts are Week 3).
- [ ] Add tests for the experiment program where useful.

## Out of scope for Week 2

- Confidence intervals and charts (Week 3).
- Final four-week report (Week 4).
