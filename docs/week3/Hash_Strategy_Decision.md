# Week 3: Choice of the default hash strategy

Date: 2026-12-22. Prepared by Claude (AI) for the team. Nhan and Luan studied the decision together and the team keeps Mixed as the default (confirmed 2026-12-22).

## 1. What was decided

- The default hash strategy is now Mixed (MurmurHash3 fmix64 applied to FNV-1a and to DJB2).
- Standard (FNV-1a + DJB2) stays in the program as the documented baseline, for comparison.
- Toy stays for hand traces only.
- This is only the choice of the hash strategy. The default m and k of the console (m = 10, k = 3) and the experiment settings E01-E08 are not changed.

Where the default lives in the code:

- include/HashFunctions.h: constexpr HashStrategy DEFAULT_HASH_STRATEGY = HashStrategy::MIXED;
- include/BloomFilter.h: BloomFilter(m, k) without a hash function uses Gethasher(DEFAULT_HASH_STRATEGY).
- include/Experiment.h: ExperimentConfig starts with Strategy = DEFAULT_HASH_STRATEGY.
- src/main.cpp: the console starts with the default strategy; the strategy menus mark Mixed as the default and Standard as the baseline.
- Reset (Clear()) keeps the current strategy, as before. Configure still lets the user pick Standard, Mixed or Toy.

What was kept on purpose:

- Hand traces use the strategy named in their task: Parts A, C, D and E use Toy; Part B traces the Standard hash and now names HashStrategy::STANDARD explicitly, so its output is the same as in Week 2.
- tools/hash_diagnostic.cpp reports on the Standard baseline and now names it explicitly.
- bloom_week2 and bloom_week3 run both strategies explicitly, so the Week 2 results can be reproduced exactly.

## 2. Evidence

All numbers come from results/week2 (random strings) and results/week3 (real English words). The summary file results/week3/week3_analysis.txt is generated from the CSV files by tools/make_week3_charts.py.

Same settings in both weeks: n = 50,000 members, 50,000 non-members, 5 seeds, E01-E08 (m = 250,000 to 1,000,000; k = 1 to 10). Each pooled FPR uses 250,000 non-member queries.

### 2.1 Closeness to the theory (1 - e^(-kn/m))^k

The formula assumes that the k positions are uniform and independent. The 95% interval is a Wilson interval on the 250,000 pooled non-member queries; the 5 seeds sample from the same word list (or the same generator), so they are not fully independent, and the pooled interval is a model-based reference, not an exact test.

| Data | Strategy | Theory inside the 95% interval | Measured / theory | Largest gap |
|---|---|---|---|---|
| Week 2, random strings | Standard | 1 of 8 | 1.004 to 4.076 | 3.133 points |
| Week 2, random strings | Mixed | 8 of 8 | 0.995 to 1.048 | 0.048 points |
| Week 3, real words | Standard | 1 of 8 | 1.003 to 4.001 | 3.057 points |
| Week 3, real words | Mixed | 8 of 8 | 0.964 to 1.016 | 0.065 points |

The one setting where Standard matches the theory is E05 (k = 1). With k = 1 there is no step, so the parity link has no effect.

### 2.2 The cause: the FNV-1a / DJB2 parity link

The lowest bits of FNV-1a and DJB2 are always equal (proved in docs/Hash_Quality_Review.md, test T40). With an even m, Start and Step then have the same parity, so the k positions crowd onto even indices.

At k = 7 (pooled over 5 seeds, real words):

- Standard, m = 500,000 (even): FPR 2.164%, share of positions on even indices 71.4%.
- Mixed, m = 500,000 (even): FPR 0.790%, even share 50.0%.
- Standard, m = 500,009 (prime): FPR 0.818%, even share 50.1%.
- Mixed, m = 500,009 (prime): FPR 0.842%, even share 50.0%.
- Theory: 0.819%.

At E07 Mixed lowers the measured FPR from 2.1636% (5,409 FP in 250,000 queries) to 0.7900% (1,975 FP), a relative reduction of about 63.49%.

The parity model of Week 2 predicts the Standard values with even m on the real data too (E07: model 2.166%, measured 2.164%).

### 2.3 Other criteria

- False negatives: 0 for both strategies in all 160 runs (Week 2 and Week 3).
- Stability between seeds: the per-seed standard deviation of the FPR is of the same size for both strategies (results/week3/week3_vs_week2_comparison.csv, columns w2_seed_sd and w3_seed_sd).
- Time: Mixed adds two fmix64 calls per item (a few multiplications and shifts). In the Week 3 timing run (seed 42, median of 9 runs) the mean time per insert was 70.3 ns for Standard and 67.5 ns for Mixed, and per query 44.5 ns and 45.6 ns. In Week 2 it was 59.5 vs 60.3 ns and 39.1 vs 38.2 ns. The differences go both ways. The timing design (one shared machine, one run) is not strict enough to give them a cause; we only conclude that no clear extra cost was seen.
- Early exit: a non-member query with Mixed stops a little earlier (E07: 1.992 probes on average, 71.54% of the non-member probes saved; Standard 2.137 probes, 69.47%), because its filter has no crowding on even bits. The CSV column saved_ratio (E07: 35.77% vs 34.74%) is the share of all probes, members included; members always check k bits, so with equal numbers of members and non-members it is about half of the non-member share.
- Memory: the same for both (the bit array does not depend on the hash).

### 2.4 Why not "Standard with a prime m"

A prime m also removes the parity effect (0.818%). But it only helps when every user remembers to choose a prime m, and the console and tests use many even sizes. Mixed fitted the theory with both the even and the prime m that were tested. So Mixed is the safer default for the settings studied, and the prime-m result is kept in the report as a second confirmation of the cause.

## 3. Limits of this decision

- The results show that Mixed fits better in the settings that were tested (n = 50,000, m = 250,000 to 1,000,000, k = 1 to 10, random strings and English words) and removes the parity correlation that was found. They do not prove that Mixed is better than Standard for every dataset and every m (with a prime m both are close to the theory).

- Mixed does not make the k positions independent. It removes the known parity link; double hashing still uses only two base hashes.
- The theory is an approximation based on uniform, independent positions; agreement within the 95% interval in 8 of 8 settings is evidence, not a proof.
- The timing numbers are from one Linux cloud machine and are not compared across machines.
- Only one real dataset (English words) was used. Other kinds of keys (URLs, domain names) were not tested.

## 4. Effect on the tests

- New test T76 checks that the default is Mixed everywhere and that Standard and Toy are still available.
- Four Week 1 and Week 2 tests check properties of the Standard hash and used the old default implicitly: T17 (double hashing formula with Standard values), T25 (production hash vs Python values), T45 (recorded FP = 4 for Standard, m = 2003) and T60 (parity even share). They now name HashStrategy::STANDARD. Their inputs (other than the strategy) and expected values are unchanged.
- T30 uses the default filter and does not name a strategy. Its expected value ("0 false negatives") is unchanged; the printed count of positive non-members is now 132 of 200 with Mixed (it was 109 of 200 with Standard). For m = 64, k = 3 and 40 members the theory gives about 121 of 200.
- All 81 tests pass (results/week3/week3_test_results.txt).
