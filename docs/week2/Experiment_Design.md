# Week 2 Experiment Design

Written by Claude (AI) on 2026-12-15. Code: include/Experiment.h, src/Experiment.cpp, tools/week2_experiments.cpp.

## 1. Goal

- Insert n = 50,000 distinct words.
- Query all 50,000 members and 50,000 known non-members (100,000 queries per run).
- Compare the measured false positive rate (FPR) with the theory for at least 4 (m, k) settings.
- Explain every gap between measured and theory with data, not with guesses.

## 2. Data

- Generator: DataGenerator(seed), the Week 1 generator, unchanged.
- Words: lowercase a to z, length 5 to 10. There are about 1.5 x 10^14 possible words, so 100,000 words is a sparse request.
- One shared "used" set makes every word distinct and keeps members and non-members disjoint.
- Random numbers: std::mt19937_64 with plain %, no std::uniform_int_distribution (its output is not the same on every compiler).
- Seeds: 42, 1001, 2026, 31337, 777777.
- For one seed, every setting uses the same dataset, so the settings are compared fairly.

Checks before the experiment (results/week2/week2_dataset_validation.txt):

- 50,000 members and 50,000 non-members per seed.
- Isvaliddataset(): no duplicate and no overlap.
- Generated twice with the same seed: the same digest (FNV-1a of all words).
- Test T61 checks the same with std::set.
- tools/week2_independent_check.py re-creates the seed-42 data in Python and gets the same digest.

The words are not stored in the repository. The seed and the digest are enough to create them again and prove they are the same.

## 3. Settings

n = 50,000 in every setting.

| ID | m | k | m / n | Purpose |
|---|---:|---:|---:|---|
| E01 | 250,000 | 3 | 5 | effect of m (k fixed at 3) |
| E02 | 500,000 | 3 | 10 | effect of m, and the k = 3 point of the k series |
| E03 | 750,000 | 3 | 15 | effect of m |
| E04 | 1,000,000 | 3 | 20 | effect of m |
| E05 | 500,000 | 1 | 10 | effect of k (m fixed at 500,000) |
| E06 | 500,000 | 5 | 10 | effect of k |
| E07 | 500,000 | 7 | 10 | k near k_opt = (m / n) ln 2 = 6.93 |
| E08 | 500,000 | 10 | 10 | k above k_opt |

Every setting runs with two hash strategies and five seeds: 8 x 2 x 5 = 80 runs, 8 million queries in total.

- Standard: h1 = FNV-1a 64, h2 = DJB2 64. The documented Week 1 baseline.
- Mixed: MurmurHash3 fmix64 applied to both. Added in Week 1 after the parity problem was found.
- Toy: not used here. It is only for hand traces.

Why both strategies: Week 1 found that the lowest bits of FNV-1a and DJB2 are always equal (docs/Hash_Quality_Review.md). With an even m this should raise the FPR. All eight settings use an even m, so Week 2 measures how large this effect is at 50,000 items.

## 4. Hash comparison

- k = 7, n = 50,000, five seeds.
- m = 500,000 (even) and m = 500,009 (the next prime, found and checked by Isprime(); test T66).
- Standard and Mixed for both values of m.
- Extra measures from Analyzepositions(): the share of the k positions that fall on even bits, the number of items whose k positions are all even, and positions that repeat inside one item.

## 5. One run, step by step

1. Build a new filter: BloomFilter(m, k, strategy).
2. Insert the 50,000 members with Add(). Time this step.
3. Query every member with Inspectquery(). Record TP or FN, and count the probes.
4. Query every non-member. Record FP or TN, and count the probes. Time steps 3 and 4 together.
5. Compute the measures below.
6. The filter is destroyed at the end of the run. The next run builds a new one.

The truth (member or not) comes from the two lists, never from the filter.

## 6. Measures

All 30 measures asked for are in results/week2/week2_experiment_results.csv (35 columns).

- Counts: TP, TN, FP, FN, total queries.
- Accuracy = (TP + TN) / total.
- Measured FPR = FP / (FP + TN), with a 95% Wilson interval.
- Theory FPR ~= (1 - e^(-kn/m))^k.
- FNR = FN / (FN + TP).
- Gap = measured - theory, in percentage points.
- k_opt = (m / n) ln 2.
- Set bits, fill ratio = set bits / m, expected fill = 1 - e^(-kn/m).
- Memory: m / 8 bytes in theory, and the bytes std::vector<bool> really reserved (Getstoragebytes()).
- Time: insert, query and total in ms. Median of 3 runs in the suite and of 9 runs in the benchmark file.
- Probes: member probes, non-member probes, actual, maximum (queries x k), saved, saved ratio.

## 7. Timing rules

- Clock: std::chrono::steady_clock.
- Data generation, file writing and console output are outside the timed part.
- The timed loops do nothing else (no printing).
- The median of several runs reduces the effect of other programs.
- A repeated run must give the same counts. If not, the program stops with an error.
- Times depend on the computer. The Linux numbers come from a shared cloud machine with 2 cores. The Windows script records its own numbers in results/week2/windows/.

## 8. Built-in checks

bloom_week2 checks every run and returns exit code 1 if any check fails:

- FN = 0.
- TP + FN = 50,000, TN + FP = 50,000, TP + TN + FP + FN = 100,000.
- Set bits <= m.
- Actual probes <= maximum probes.
- Member probes = 50,000 x k (members never stop early).
- Reserved bytes >= m / 8.
- The CSV file is read back and every row is compared with the results in memory.

## 9. How to run

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
build/bloom_week2 results/week2
python tools/week2_independent_check.py
python tools/make_week2_charts.py
```

On Windows: powershell -ExecutionPolicy Bypass -File tools/run_week2_windows.ps1
