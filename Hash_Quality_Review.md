# Hash Quality Review (Week 1.1)

Status: DIAGNOSTIC findings. These are not the official Week 2 benchmark results.
Notation: "~=" means "approximately equal". "mod" is the remainder.

## 1. Summary

- The baseline base hashes are h1 = FNV-1a 64-bit and h2 = DJB2 64-bit.
- For every input, the lowest bit of h1 equals the lowest bit of h2. This is proved below and was confirmed on 50,000 words.
- When m is even, this link makes the filter use the bits unevenly. The measured FPR is 1.2 to 7.9 times the uniform-hashing theory.
- When m is a prime near the same size, the measured FPR is close to theory.
- A mixed variant (both hashes passed through a 64-bit finalizer) brought the FPR near theory in this diagnostic, also for even m. Mixing does not make h1 and h2 independent; it only removed the parity link that was measured.
- The baseline is kept unchanged as the default, so Week 1 results stay reproducible.

## 2. Origin of the finding

- ChatGPT reported the parity link and the FPR numbers during an independent review (see AI_Usage_Log.md, entries 5 and 6).
- Claude reproduced it independently in Week 1.1 with tools/hash_diagnostic.cpp (target bloom_diagnostic).
- The reproduced numbers match the reported numbers exactly, false-positive count for false-positive count.
- Raw output: results/hash_diagnostic_results.txt.

Setup of the diagnostic:

- Data: DataGenerator(seed 42, word length 5 to 10), 50,000 members, 50,000 non-members, zero overlap.
- One run, one seed. No timing.
- Compiler and OS: g++ 13.3, C++17, Release, Ubuntu 24.04 Linux. Not run on Windows.

## 3. Measured results (diagnostic, one run)

Parity of base hashes over the 50,000 members:

- Baseline: lowest bit equal for 50,000 of 50,000. Second-lowest bit equal for 24,219 of 50,000 (about half, so no link there).
- Mixed: lowest bit equal for 24,853 of 50,000 (about half, no link).

Index parity with m = 500,000 and k = 7 (baseline):

- 25,045 of 50,000 members use ONLY even bit positions.

Baseline hash, even m (theory = uniform-hashing formula):

- m = 250,000, k = 3: theory 9.185%, observed 11.270% (5,635 / 50,000).
- m = 400,000, k = 5: theory 2.168%, observed 3.934% (1,967 / 50,000).
- m = 500,000, k = 7: theory 0.819%, observed 2.150% (1,075 / 50,000).
- m = 800,000, k = 11: theory 0.046%, observed 0.362% (181 / 50,000).

Baseline hash, prime m:

- m = 250,007, k = 3: theory 9.184%, observed 9.248% (4,624 / 50,000).
- m = 400,009, k = 5: theory 2.168%, observed 2.202% (1,101 / 50,000).
- m = 500,009, k = 7: theory 0.819%, observed 0.876% (438 / 50,000).
- m = 800,011, k = 11: theory 0.046%, observed 0.040% (20 / 50,000).

Mixed hash (experimental), even m:

- m = 250,000, k = 3: observed 9.002%.
- m = 400,000, k = 5: observed 2.170%.
- m = 500,000, k = 7: observed 0.798%.
- m = 800,000, k = 11: observed 0.050%.

Mixed hash (experimental), prime m:

- m = 250,007, k = 3: observed 9.146%.
- m = 400,009, k = 5: observed 2.064%.
- m = 500,009, k = 7: observed 0.856%.
- m = 800,011, k = 11: observed 0.054%.

All 16 configurations had 0 false negatives.

Sampling noise: with 50,000 queries and FPR p, one standard error is sqrt(p(1-p)/50000). For p = 0.8% this is about 0.04 percentage points. Differences of that size are noise, not evidence.

## 4. Why the lowest bits are linked (proof)

Write b0(x) for the lowest bit of x, which is x mod 2.

Arithmetic modulo 2^64 keeps the lowest bit correct, because 2 divides 2^64. So we can reason modulo 2.

FNV-1a. Each step is h = (h XOR byte) * P.

- P = 1099511628211 is odd. Multiplying by an odd number keeps the lowest bit.
- XOR changes the lowest bit by b0(byte).
- So each step does: b0(h) becomes b0(h) XOR b0(byte).
- The start value 14695981039346656037 is odd, so b0 starts at 1.
- Result: b0(FNV) = 1 XOR b0(byte 1) XOR b0(byte 2) XOR ... XOR b0(byte L).

DJB2. Each step is h = h * 33 + byte.

- 33 is odd, so h * 33 has the same lowest bit as h.
- Adding the byte changes the lowest bit by b0(byte) (addition modulo 2 is XOR).
- So each step does: b0(h) becomes b0(h) XOR b0(byte).
- The start value 5381 is odd, so b0 starts at 1.
- Result: b0(DJB2) = 1 XOR b0(byte 1) XOR ... XOR b0(byte L).

The two results are the same expression. So b0(h1) = b0(h2) for every string, including the empty string.

Why only the lowest bit: P mod 4 = 3 but 33 mod 4 = 1, so the two recurrences behave differently. The measurement agrees: the second bit matches only about half the time.

## 5. Effect on double hashing when m is even

The implementation uses:

```
start = h1 mod m
step  = h2 mod m      (if step == 0 then step = 1)
index(i) = (start + i * step) mod m
```

If m is even, then x mod m has the same parity as x. So:

- parity(start) = b0(h1) and parity(step) = b0(h2), and these are equal.

Two kinds of items appear, each about half of all items:

- Class 0 (both even): start even, step even. Every index is even. The item uses only even bits.
- Class 1 (both odd): start odd, step odd. Indices alternate odd, even, odd, ... So ceil(k/2) indices are odd and floor(k/2) are even.

(The step = 0 adjustment changes a class 0 item's step to 1. With large m this is very rare.)

So even bits receive far more hits than odd bits. Load per bit:

```
even bits: lambda_even ~= n * (k + floor(k/2)) / m
odd bits:  lambda_odd  ~= n * ceil(k/2) / m
uniform:   lambda      =  n * k / m
```

A Bloom filter with uneven load has a higher FPR than one with even load at the same total, because the FPR grows faster than linearly in the fill of the bits a query checks.

Simple model (my derivation, using the exp approximation for each half):

```
p_even = 1 - e^(-lambda_even),   p_odd = 1 - e^(-lambda_odd)
FPR ~= 0.5 * p_even^k + 0.5 * p_odd^ceil(k/2) * p_even^floor(k/2)
```

Model prediction vs measurement (baseline, even m). These model values are calculations, not measurements:

- m = 250,000, k = 3: model 11.342%, observed 11.270%. Model fill 0.4402, observed 0.4394.
- m = 400,000, k = 5: model 3.891%, observed 3.934%. Model fill 0.4479, observed 0.4476.
- m = 500,000, k = 7: model 2.166%, observed 2.150%. Model fill 0.4809, observed 0.4807.
- m = 800,000, k = 11: model 0.327%, observed 0.362%. Model fill 0.4724, observed 0.4721.

The model explains almost all of the gap. Note the fill ratio is also lower than uniform theory (for example 0.4807 instead of 0.5034): more hits land on bits that are already 1.

## 6. gcd(step, m) and repeated indices

- The index sequence is start, start + step, start + 2*step, ... modulo m.
- It returns to start after m / gcd(step, m) values. This number is the period.
- If k is larger than the period, the item gets repeated indices and uses fewer than k distinct bits.
- Example from the hand trace: m = 10, step = 5, gcd = 5, period 2. "fox" gets 3, 8, 3.
- In class 0 above, gcd(step, m) is at least 2, so the period is at most m/2.

## 7. What prime m does and does not guarantee

Correction of the Week 1 wording: Week 1 said "a prime m avoids repeated indices for every step". The precise statement is:

- If m is prime and 1 <= step <= m - 1, then gcd(step, m) = 1 and the period is m.
- So the k indices are all distinct WHEN k <= m. If k > m, repeats are unavoidable.

Why prime m helps with this particular problem:

- For an odd m, the parity of x mod m is no longer equal to the parity of x. It also depends on floor(x / m).
- So the parity of start and step are no longer tied together, and both bit classes get even load.
- The measurement agrees: prime m brought the FPR back near theory in this diagnostic.

What prime m does NOT give:

- It does not make h1 and h2 independent.
- It does not make the k indices of one item independent random positions. Double hashing still produces an arithmetic progression.
- It does not fix other possible weaknesses of FNV-1a or DJB2 (for example chosen inputs).

## 8. Possible improvements (evaluated, not adopted)

The baseline default was NOT changed. Options:

1. Use a prime m. Cheap. Measured near theory for the baseline. Only changes the choice of m.
2. Mixed base hashes (Mixedbasehashes): h1 = Mix64(FNV-1a), h2 = Mix64(DJB2), where Mix64 is the MurmurHash3 64-bit finalizer. Available in HashFunctions.h but not the default. Measured near theory for both even and prime m. The two inputs are still FNV-1a and DJB2, so any link that survives mixing is not ruled out in general; the diagnostic only shows the parity link is gone.
3. Force an odd step when m is a power of two. Fixes the period for powers of two, but not the parity link of start and step.
4. Use one stronger 128-bit hash and split it into h1 and h2 (for example the approach in Kirsch and Mitzenmacher). More code; not needed for Week 1.

## 9. Recommendation for the team (decision belongs to the students)

- Keep Productionbasehashes as the documented Week 1 baseline.
- For the official Week 2 experiment, decide and write down one of: prime m with the baseline, or the mixed hash, or both as a comparison.
- Report the baseline with even m as a separate finding about hash quality. It is a good example for Requirement 5 ("explain any gap").
- Run more than one seed in Week 2 before drawing conclusions.

## 10. Separation from Week 2

- Everything in this file comes from one diagnostic run.
- The official Week 2 benchmark (Requirement 3 and 4) has NOT been run.
- Week 2 must rerun its own experiments and save them under a separate results file.
