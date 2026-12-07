# Week 2 Plan

Status: plan only. Nothing in this file has been implemented.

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
