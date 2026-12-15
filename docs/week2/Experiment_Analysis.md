# Week 2 Experiment Analysis

Written by Claude (AI) on 2026-12-15 from the real output files in results/week2/. No number here was typed in by hand: the tables were generated from the CSV files. Charts: docs/week2/charts/.

Short answer:

- With the Mixed hash, the measured FPR matches the theory in all 8 settings. The largest gap is 0.048 percentage points (E05).
- With the Standard (baseline) hash and an even m, the measured FPR is 1.2 to 4.1 times the theory when k > 1.
- The gap of the Standard hash is explained by the parity link found in Week 1. A model of that link predicts the measured FPR within 0.05 percentage points.
- With a prime m (500,009) the Standard hash also matches the theory.
- FN = 0 in all 80 runs (4 million member queries).

## 1. Formulas

### 1.1 Probability that a bit is still 0

One insert sets k positions. If every position were chosen uniformly and independently:

- One position misses a given bit with probability 1 - 1/m.
- After n inserts there were kn positions: P(bit still 0) = (1 - 1/m)^(kn).
- Because (1 - 1/m)^m ~= e^(-1) for large m: P(bit still 0) ~= e^(-kn/m).

### 1.2 Theoretical FPR

A non-member is a false positive when all k of its bits are 1:

FPR ~= (1 - e^(-kn/m))^k

- m = bits in the array, k = positions per item, n = distinct items inserted.
- It is an approximation because: (a) positions are not truly independent (double hashing uses only two base hashes); (b) the k positions of one item can repeat; (c) the number of 1-bits is random, and E[(X/m)^k] is a little larger than (E[X]/m)^k (Jensen's inequality); (d) e^(-1) replaces (1 - 1/m)^m.
- For our sizes (m >= 250,000) reasons (b), (c) and (d) change the value by far less than the sampling error. Reason (a) matters only if the two hashes are linked, as the Standard hash is.

### 1.3 Measured FPR, FNR and accuracy

- FPR = FP / (FP + TN). The denominator is the number of non-members.
- FNR = FN / (FN + TP). The denominator is the number of members.
- Accuracy = (TP + TN) / (TP + TN + FP + FN).

### 1.4 Optimal k

For a fixed ratio m / n, the FPR is lowest at k_opt = (m / n) ln 2.

| m | m / n | k_opt | Integer k near it |
|---:|---:|---:|---|
| 250,000 | 5 | 3.47 | 3 or 4 |
| 500,000 | 10 | 6.93 | 7 |
| 750,000 | 15 | 10.40 | 10 |
| 1,000,000 | 20 | 13.86 | 14 |

Only E07 uses k near its k_opt. E01 to E04 keep k = 3 on purpose, to see the effect of m alone.

### 1.5 Fill ratio

Fill ratio = set bits / m. The expected fill with uniform hashing is 1 - e^(-kn/m). At k = k_opt the expected fill is 50%.

### 1.6 Gap

- Signed gap = measured FPR - theory FPR.
- Absolute gap = |measured FPR - theory FPR|.
- The gap is given in percentage points (pp). Example: measured 2.132% and theory 0.819% give a gap of +1.313 pp. The same pair is 2.6 times the theory, which is a relative difference of +160%. Percentage points and percent are different things.

### 1.7 Early exit

- Maximum probes = total queries x k (the cost without early exit).
- Saved probes = maximum probes - actual probes.
- Saved ratio = saved probes / maximum probes.
- A member (TP) always checks k bits. A false positive also checks k bits. Only a true negative can stop early.
- If the bits were filled at random with ratio f, a non-member would stop at the first 0. The expected number of probes is 1 + f + f^2 + ... + f^(k-1) = (1 - f^k) / (1 - f).

### 1.8 95% confidence interval

The Wilson score interval is used for the FPR because it stays inside [0, 1] and works for small counts. Limits: the queries of one run use the same filter, so they are not fully independent. The interval describes the sampling error of the non-member sample for that filter. Pooling five seeds (five different filters and datasets) gives 250,000 non-member queries per setting.

## 2. Main results

FPR pooled over five seeds (250,000 non-member queries each). Gap in percentage points. Parity model: see section 4.

| ID | m | k | m/n | k_opt | Theory FPR | Mixed FPR (95% CI) | Mixed gap | Standard FPR (95% CI) | Standard gap | Parity model |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| E01 | 250,000 | 3 | 5 | 3.47 | 9.185% | 9.208% (9.095 to 9.322) | +0.023 | 11.296% (11.172 to 11.420) | +2.111 | 11.342% |
| E02 | 500,000 | 3 | 10 | 6.93 | 1.741% | 1.759% (1.708 to 1.811) | +0.018 | 2.306% (2.247 to 2.365) | +0.565 | 2.333% |
| E03 | 750,000 | 3 | 15 | 10.40 | 0.596% | 0.624% (0.594 to 0.656) | +0.029 | 0.863% (0.827 to 0.900) | +0.267 | 0.824% |
| E04 | 1,000,000 | 3 | 20 | 13.86 | 0.270% | 0.278% (0.258 to 0.300) | +0.008 | 0.385% (0.362 to 0.410) | +0.115 | 0.380% |
| E05 | 500,000 | 1 | 10 | 6.93 | 9.516% | 9.468% (9.354 to 9.583) | -0.048 | 9.550% (9.435 to 9.666) | +0.034 | 9.516% |
| E06 | 500,000 | 5 | 10 | 6.93 | 0.943% | 0.947% (0.910 to 0.986) | +0.004 | 1.840% (1.788 to 1.893) | +0.896 | 1.837% |
| E07 | 500,000 | 7 | 10 | 6.93 | 0.819% | 0.840% (0.805 to 0.876) | +0.020 | 2.132% (2.076 to 2.189) | +1.313 | 2.166% |
| E08 | 500,000 | 10 | 10 | 6.93 | 1.019% | 1.046% (1.007 to 1.087) | +0.027 | 4.152% (4.074 to 4.231) | +3.133 | 4.137% |

Other results in every one of the 80 runs: FN = 0, FNR = 0%, TP = 50,000, all consistency checks passed.

Per-seed FPR ranges (Mixed): E01 9.002% to 9.392%, E07 0.798% to 0.908%, E04 0.234% to 0.332%. One seed alone moves by about +-0.1 pp, which is why five seeds were pooled.

## 3. Effect of m and k (Mixed hash)

Effect of m (E01 to E04, k = 3), chart 02:

- Doubling m from 250,000 to 500,000 cut the FPR from 9.21% to 1.76%, about 5 times less.
- 1,000,000 bits gave 0.28%. More bits per item means a lower fill ratio, so a non-member is less likely to hit only 1-bits.

Effect of k (E05, E02, E06, E07, E08, m = 500,000), chart 03:

- k = 1: 9.47%. k = 3: 1.76%. k = 5: 0.95%. k = 7: 0.84% (lowest). k = 10: 1.05%.
- The minimum is at k = 7, next to k_opt = 6.93. This matches the theory.
- Too few positions: one bit is easy to hit by chance. Too many positions: the array fills up (63% at k = 10), so each bit is more likely to be 1.

Memory (chart 07): at k = 3, 5 bits per item gave 9.2%, 20 bits per item gave 0.28%.

## 4. Why the Standard hash is above the theory (even m)

### 4.1 The cause found in Week 1

For every string, the lowest bit of FNV-1a equals the lowest bit of DJB2 (test T40). With an even m, x mod m keeps the parity of x. So start and step always have the same parity:

- Start even and step even: all k positions are even.
- Start odd and step odd: positions alternate odd, even, odd, ...

Even bits receive more hits than odd bits.

### 4.2 The Week 2 measurement (k = 7, n = 50,000)

| Setting | m | Pooled FPR (95% CI) | Theory | Fill (expected) | Even-bit share | Items with all 7 positions even (avg) | Repeated positions per run (avg) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Standard even m | 500,000 | 2.132% (2.076 to 2.189) | 0.819% | 48.08% (50.34%) | 71.5% | 25037 | 1.8 |
| Mixed even m | 500,000 | 0.840% (0.805 to 0.876) | 0.819% | 50.32% (50.34%) | 50.0% | 12495 | 1.8 |
| Standard prime m | 500,009 | 0.812% (0.778 to 0.848) | 0.819% | 50.34% (50.34%) | 50.0% | 2092 | 0.0 |
| Mixed prime m | 500,009 | 0.828% (0.794 to 0.865) | 0.819% | 50.37% (50.34%) | 50.0% | 2036 | 0.0 |

Reading the table:

- Even-bit share: the model predicts 0.5 + 0.5 x floor(7/2) / 7 = 71.43% for Standard with even m. Measured: 71.5%. Mixed and both prime cases: 50.0%.
- All-even items: Standard with even m has about half of all items (25,037 of 50,000), because start and step are always both even or both odd. Mixed with even m has about a quarter (12,495), as expected when start and step have independent parity (1/2 x 1/2). With a prime m the count is lower again (about 2,000) because x mod m no longer keeps the parity.
- Fill ratio: Standard with even m sets fewer bits (48.08% instead of 50.34%). Many positions fall on the same crowded even bits.
- Repeated positions: about 2 per run with even m (a step that shares a factor with m, for example 250,000). None with prime m, because then every step from 1 to m - 1 gives k distinct positions.

### 4.3 The parity model

Load per bit for Standard with even m: even bits get lambda_even = n (k + floor(k/2)) / m hits, odd bits get lambda_odd = n ceil(k/2) / m. Half of the non-members check k even bits; the other half check ceil(k/2) odd and floor(k/2) even bits. So:

FPR ~= 0.5 x p_even^k + 0.5 x p_odd^ceil(k/2) x p_even^floor(k/2), with p = 1 - e^(-lambda).

The model column in section 2 is this formula. For every k >= 3 it is within 0.05 pp of the measured Standard FPR (largest difference E01: model 11.342%, measured 11.296%; E07: model 2.166%, measured 2.132%). For k = 1 there is no second position, so the parity link cannot matter: E05 gives 9.550% vs theory 9.516%.

The gap grows with k (E02 +0.565 pp, E06 +0.896, E07 +1.313, E08 +3.133), because every extra position lands on the crowded even bits more often.

### 4.4 Conclusion on hash quality

- Proven by this data: the Standard hash with an even m gives an FPR far above the theory, and the parity link explains the size of the effect.
- Also shown: a prime m, or the Mixed hash, removes the measured effect. Both match the theory within the 95% interval.
- Not shown: that Mixed or a prime m makes the k positions truly independent. Double hashing still derives k positions from two base hashes. The data only shows that the parity link is gone.
- Not shown: that one of Mixed or prime m is better than the other. Their FPRs overlap.

## 5. Why Mixed is still a little off the theory

The Mixed gaps are -0.048 to +0.029 pp. In every setting the theory is inside the 95% interval of the pooled result, and test T69 shows it is inside the 99.9% interval for all 8 settings with seed 42. Most of the small gap is sampling error. Jensen's inequality (section 1.2) adds a tiny positive bias, much smaller than the sampling error here.

## 6. Early exit

| ID | Mixed fill | Standard fill | Expected fill | Mixed probes per non-member | Standard probes per non-member | Mixed saved | Standard saved |
|---|---:|---:|---:|---:|---:|---:|---:|
| E01 | 45.12% | 44.01% | 45.12% | 1.657 | 1.683 | 22.38% | 21.95% |
| E02 | 25.91% | 25.55% | 25.92% | 1.326 | 1.341 | 27.89% | 27.66% |
| E03 | 18.13% | 17.95% | 18.13% | 1.217 | 1.222 | 29.72% | 29.63% |
| E04 | 13.92% | 13.82% | 13.93% | 1.160 | 1.163 | 30.66% | 30.61% |
| E05 | 9.51% | 9.52% | 9.52% | 1.000 | 1.000 | 0.00% | 0.00% |
| E06 | 39.31% | 38.13% | 39.35% | 1.632 | 1.692 | 33.68% | 33.08% |
| E07 | 50.32% | 48.08% | 50.34% | 1.998 | 2.137 | 35.73% | 34.74% |
| E08 | 63.22% | 58.50% | 63.21% | 2.690 | 3.060 | 36.55% | 34.70% |

- Members (TP): always k probes, never an early exit (checked in every run and in test T58).
- False positives: k probes.
- True negatives: stop at the first 0 bit.
- With k = 1 nothing can be saved.
- The model (1 - f^k) / (1 - f) gives 1.997 for E07 Mixed (measured 1.998) and 2.691 for E08 Mixed (measured 2.690). Even at k = 10 a non-member needs fewer than 3 probes on average.
- The saved ratio is counted over all 100,000 queries. Half of them are members and save nothing, so the saved ratio can never pass 50%.
- Standard needs more probes per non-member than the model predicts from its fill (E08: 3.060 measured, 2.399 from f = 58.50%), because its queries meet the crowded even bits more often than the average fill suggests.
- Early exit saves bit reads, not the hashing cost. Each query still hashes the whole word (O(L)).

## 7. Time

From results/week2/week2_benchmark_results.csv (seed 42, median of 9 runs, Linux cloud machine with 2 cores):

- Insert time per item grows with k: about 24 to 29 ns at k = 1, about 92 ns at k = 7, about 128 ns at k = 10.
- Query time per query grows more slowly (about 25 to 29 ns at k = 1, 52 ns at k = 7, 54 to 62 ns at k = 10), because early exit stops most non-member queries after 1 to 3 probes.
- With the same k, the Standard and Mixed times are close. Mixed does two extra fmix64 steps, which costs little next to hashing a word of 5 to 10 letters and reading the bits.
- Some rows are noisy (E04 Standard was faster than the other k = 3 rows). The machine is shared, so differences under about 30% between single rows are not meaningful. These are not portable benchmark numbers. The Windows script records its own times.

## 8. Memory

- Theory: m bits = m / 8 bytes. 250,000 bits = 31,250 bytes; 500,000 bits = 62,500 bytes; 1,000,000 bits = 125,000 bytes.
- Real storage: std::vector<bool> packs bits into 64-bit words on this compiler, so it reserves ceil(m / 64) x 8 bytes: 31,256, 62,504 and 125,000 bytes. That is at most 8 bytes more (test T59).
- The BloomFilter object itself is 88 bytes on this 64-bit Linux build (counters, sizes, hash pointer and the vector header). Other compilers can differ.
- The dataset (100,000 strings) is not part of the filter. A hash set storing the same 50,000 words would need more than 1.6 MB on a 64-bit system (each std::string object alone is 32 bytes, plus the table); the filter at 10 bits per item needs 62.5 kB.

## 9. Complexity of the implementation

L = length of the word, k = positions per item, m = bits, n = items inserted, q = queries.

| Operation | Time | Extra memory | Notes |
|---|---|---|---|
| Constructor | O(m) | O(m / 8) bytes | Bits.assign(m, false) writes every word of the array |
| Hash (FNV-1a, DJB2, fmix64, toy) | O(L) | O(1) | One pass over the bytes |
| Makeprobesequence | O(L) | O(1) | Two base hashes, one call |
| Add | O(L + k) | O(1) | Adds step each time, no k separate hashes |
| Mightcontain / Inspectquery | best O(L + 1), worst O(L + k) | O(1) | Early exit at the first 0 bit; a member always costs O(L + k) |
| Gethashindices (display only) | O(L + k) | O(k) | Allocates a vector of k positions |
| Clear (reset) | O(m) | O(1) | Writes every word again |
| DataGenerator.Generate | about O(N x L) expected, N = members + non-members | O(N x L) | Hash-set lookups to keep words distinct; retries are rare for sparse requests |
| Isvaliddataset | O(N x L) expected | O(N x L) | unordered_set |
| ExperimentStats.Recordresult | O(1) | O(1) | Four counters |
| One experiment run | O(m + n(L + k) + q(L + k)) | O(m / 8) + the dataset | Query time is usually much lower than q x k because of early exit |

- n does not appear in the time of Add or a query: the cost does not depend on how many items are already inside.
- Hashing reads the whole word, so the true query cost is O(L + k), not O(k).
- Average query cost for a non-member: O(L + (1 - f^k)/(1 - f)) with fill ratio f, which stays below 3 probes in all our settings.

## 10. Limits of this analysis

- One generator (random lowercase words). Real word lists may behave differently.
- Five seeds per setting. Enough for the pooled 95% intervals above, not for very small FPR values.
- Times come from one shared Linux machine. They show trends inside one run, not absolute speed.
- The Windows run (tools/run_week2_windows.ps1) has not been done yet. Its results go to results/week2/windows/.
