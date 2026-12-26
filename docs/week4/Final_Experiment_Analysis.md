# Week 4: Final experiment analysis

Prepared by Claude (AI) on 2026-12-26. No new experiment was run for this analysis. All numbers are recomputed from the saved files results/week2/*.csv and results/week3/*.csv by tools/week4_experiment_audit.py (output: results/week4/experiment_audit.txt, 0 failed checks). The Week 4 regression reran both suites and got the same deterministic values (results/week4/regression/).

## 1. Design (both weeks)

- n = 50,000 members and 50,000 non-members per run; members and non-members are disjoint.
- Week 2: random lowercase strings from DataGenerator (length 5 to 10). Week 3: real English words, words_alpha.txt from dwyl/english-words, commit 20f5cc9b, SHA-256 3ed0c946...e572da48, 370,105 distinct words after cleaning (checked again: T77 and the Week 3 independent check).
- 8 settings: E01-E04 m = 250,000 / 500,000 / 750,000 / 1,000,000 with k = 3; E05-E08 k = 1 / 5 / 7 / 10 with m = 500,000 (E02 is k = 3 at m = 500,000).
- 2 strategies (Standard = FNV-1a + DJB2, Mixed = fmix64 of both), 5 seeds (42, 1001, 2026, 31337, 777777): 80 runs per week, 4,000,000 member and 4,000,000 non-member queries per week.

## 2. Formulas (checked against every CSV row)

- FPR = FP / (FP + TN); FNR = FN / (FN + TP). A zero denominator is reported as undefined, never 0% (ExperimentStats returns std::optional).
- Theoretical FPR ~= (1 - e^(-kn/m))^k. Expected fill ratio ~= 1 - e^(-kn/m). Optimal k ~= (m/n) ln 2 (6.93 for m = 500,000, n = 50,000).
- These formulas assume that the k positions are uniform and independent. Double hashing only approximates this.
- Wilson 95% interval with z = 1.96, on the 250,000 pooled non-member queries of a setting. All five seeds sample from the same source (the same word list in Week 3, the same generator in Week 2), so the runs are not fully independent. The pooled interval is a model-based reference, not a proof that the model is right.
- Consistency checks that hold in all 160 rows: TP + FN = 50,000; TN + FP = 50,000; FN = 0; set bits <= m; member probes = k x 50,000 (members always check k bits); non-member probes between 50,000 and k x 50,000.

## 3. Results (pooled over 5 seeds, FPR in percent)

| Setting | m | k | Theory | W2 Mixed | W2 Standard | W3 Mixed | W3 Standard |
|---|---|---|---|---|---|---|---|
| E01 | 250,000 | 3 | 9.185 | 9.208 | 11.296 | 9.250 | 11.396 |
| E02 | 500,000 | 3 | 1.741 | 1.759 | 2.306 | 1.725 | 2.363 |
| E03 | 750,000 | 3 | 0.596 | 0.624 | 0.863 | 0.599 | 0.841 |
| E04 | 1,000,000 | 3 | 0.270 | 0.278 | 0.385 | 0.273 | 0.386 |
| E05 | 500,000 | 1 | 9.516 | 9.468 | 9.550 | 9.511 | 9.541 |
| E06 | 500,000 | 5 | 0.943 | 0.947 | 1.840 | 0.953 | 1.854 |
| E07 | 500,000 | 7 | 0.819 | 0.840 | 2.132 | 0.790 | 2.164 |
| E08 | 500,000 | 10 | 1.019 | 1.046 | 4.152 | 1.034 | 4.076 |

- Theory inside the pooled 95% interval: Mixed 8 of 8 in both weeks; Standard 1 of 8 in both weeks (only E05, k = 1).
- FN = 0 and FNR = 0 in all 160 runs.
- E07 (week 3): Standard 2.1636% (5,409 FP in 250,000), Mixed 0.7900% (1,975 FP); relative reduction about 63.49%.

## 4. Standard vs Mixed and the parity effect

- The lowest bit of FNV-1a and the lowest bit of DJB2 are always equal (docs/Hash_Quality_Review.md; test T40). FNV-1a XORs each byte into the hash and multiplies by an odd prime; DJB2 multiplies by 33 (odd) and adds the byte. In both cases the lowest bit after each step is the previous lowest bit plus the lowest bit of the byte (mod 2), starting from odd values, so the two lowest bits move together.
- With an even m, H mod m keeps the lowest bit of H, so Start and Step have the same parity. If both are even, every position is even; if both are odd, positions alternate odd, even, odd. Even indices therefore get more than half of the positions (71.4% at k = 7, week 3), the filled part of the array is crowded, and the FPR rises above the theory.
- Mixed applies fmix64 to both hashes. Its output bits depend on all input bits, so the parity link is removed (even share 50.0%).
- A prime m also removes the effect in the tested settings (Standard with m = 500,009: 0.818% in week 3, 0.812% in week 2), because H mod m no longer keeps the lowest bit.
- Neither Mixed nor a prime m makes the k positions independent: double hashing still derives all k positions from two base hashes. The results show that Mixed fits the theory better in the 8 settings and 2 datasets that were tested; they do not show that Mixed is better for every dataset and every m.

## 5. Early exit (two different denominators)

| Setting | k | W3 Mixed: saved share of non-member probes | W3 Mixed: saved share of all probes (CSV saved_ratio) |
|---|---|---|---|
| E01 | 3 | 44.82% | 22.41% |
| E02 | 3 | 55.78% | 27.89% |
| E03 | 3 | 59.53% | 29.77% |
| E04 | 3 | 61.37% | 30.69% |
| E05 | 1 | 0% | 0% |
| E06 | 5 | 67.37% | 33.68% |
| E07 | 7 | 71.54% | 35.77% |
| E08 | 10 | 73.13% | 36.57% |

- Members always check k bits, so only non-member queries can stop early. With equal numbers of members and non-members, the share of all probes is about half of the share of non-member probes. Both numbers are correct; they use different denominators and must not be mixed.
- k = 1 saves nothing: every query checks exactly one bit.

## 6. Erratum for earlier reports

- Week 3 report, section 12: "The lowest FPR with Mixed is at k = 7, next to k_opt = 6.93." Correct wording: among the settings with m = 500,000 (k = 1, 3, 5, 7, 10), the lowest Mixed FPR is at k = 7 (E07, 0.790%), next to k_opt = 6.93. Over all eight settings the lowest FPR is E04 (m = 1,000,000, k = 3, 0.273%), because it uses twice the memory. The same wording appears in the approved Week 2 report (Figure W2-3 caption and conclusion), where the figure itself is limited to m = 500,000. The approved and submitted reports are not changed; this erratum and the final report use the correct wording.

## 7. Memory and performance

- Bit storage: m bits, m / 8 bytes in theory (E02: 62,500 bytes); std::vector<bool> allocated 62,504 bytes on Linux (62,500 on Windows in Week 2). Program memory for datasets and duplicate checks is separate and larger.
- Timing (seed 42, median of 9 runs, one machine per run): week 3 insert 70.3 ns (Standard) vs 67.5 ns (Mixed), query 44.5 vs 45.6 ns; week 2 insert 59.5 vs 60.3 ns, query 39.1 vs 38.2 ns. The differences go both ways. One run on a shared machine is not a strict enough design to give them a cause; no clear extra cost of Mixed was seen.

## 8. Limits

- Two datasets only (random strings, English words); no URLs or domain names.
- Non-members come from the same source as members.
- Linux results only in this analysis; Windows is a pending student action.
- The theory is an approximation; agreement inside the intervals is evidence for these settings only.
