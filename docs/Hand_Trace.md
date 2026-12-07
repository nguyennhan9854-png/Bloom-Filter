# Week 1 Hand-Trace Verification

Owner for review: Phan Van Hai Luan.
Status: Part C was written on paper by Luan (photos H01 to H03, checked). Part A on paper is not required (team decision); it is shown by the program. Part B values are checked by a script.
Week 1.1: program output re-checked after the optimization. It is byte-identical to the Week 1 output.

Configuration for both parts: m = 10, k = 3.

Index rule used by the program:

```
start = h1 mod m
step  = h2 mod m   (if step is 0, use 1)
index(0) = start
index(i+1) = (index(i) + step) mod m
```

This equals (h1 + i * h2) mod m only when step was not adjusted. If h2 mod m = 0, step becomes 1 and the indices are (start + i) mod m.

None of the items in this hand trace needs the adjustment.

## Part A. Toy hash (computed by hand)

The production hash (FNV-1a 64-bit) multiplies 64-bit numbers. That is not practical on paper. So Part A uses a separate toy hash. It is only for teaching.

- h1 = sum of ASCII codes of all characters.
- h2 = 1 + (ASCII code of the first character mod 7).

Step 1. Initial bits: 0000000000

Step 2. add("cat")

- c = 99, a = 97, t = 116.
- h1 = 99 + 97 + 116 = 312.
- 99 mod 7 = 1, so h2 = 2.
- start = 312 mod 10 = 2. step = 2.
- Indices: 2, 4, 6.
- Bits: 0010101000

Step 3. add("dog")

- d = 100, o = 111, g = 103.
- h1 = 314.
- 100 mod 7 = 2, so h2 = 3.
- start = 4, step = 3.
- Indices: 4, 7, 0 (because 10 mod 10 = 0).
- Bits: 1010101100

Step 4. Queries (bits = 1010101100, so bits 0, 2, 4, 6, 7 are 1)

- "cat": indices 2, 4, 6. All 1. POSSIBLY PRESENT. True positive.
- "dog": indices 4, 7, 0. All 1. POSSIBLY PRESENT. True positive.
- "fox": f = 102, o = 111, x = 120. h1 = 333. 102 mod 7 = 4, h2 = 5. start 3, step 5. Indices 3, 8, 3. Bit 3 is 0. DEFINITELY NOT PRESENT. True negative.
- "pig": p = 112, i = 105, g = 103. h1 = 320. 112 mod 7 = 0, h2 = 1. Indices 0, 1, 2. Bit 1 is 0. DEFINITELY NOT PRESENT. True negative.
- "sun": s = 115, u = 117, n = 110. h1 = 342. 115 mod 7 = 3, h2 = 4. start 2, step 4. Indices 2, 6, 0. All 1. POSSIBLY PRESENT. "sun" was never inserted, so this is a FALSE POSITIVE.

Observations:

- "fox" gets index 3 twice. Its step 5 shares a factor with m = 10, so the sequence repeats after 2 values. This item uses only 2 distinct bits. The period is m / gcd(step, m) = 10 / 5 = 2. With a prime m and 1 <= step <= m - 1 the period is m, so the k indices are distinct as long as k <= m.
- "sun" is a false positive because "cat" set bits 2 and 6, and "dog" set bit 0.

## Part B. Production hash (FNV-1a 64 and DJB2 64)

These numbers are too big for paper. They were computed twice:

- by the C++ program (bloom_demo, option 6), and
- by tools/independent_hashes.py, a separate Python script that does not use the C++ code. Since Week 1.1 the script also asserts every value below, including "acb" (run it: exit code 0 means all checks pass; saved output in results/independent_hashes_output.txt).

Both give the same values. Test T25 checks them automatically.

- add("cat"): h1 = 17718013163177550631, h2 = 193488125. h1 mod 10 = 1, h2 mod 10 = 5. Indices 1, 6, 1. Bits 0100001000.
- add("dog"): h1 = 14604957094952335593, h2 = 193489663. h1 mod 10 = 3, h2 mod 10 = 3. Indices 3, 6, 9. Bits 0101001001.
- "fox": indices 0, 8, 6. Bit 0 is 0. DEFINITELY NOT PRESENT. True negative.
- "sun": indices 1, 4, 7. Bit 4 is 0. DEFINITELY NOT PRESENT. True negative.
- "acb": h1 = 16655379155269289421, h2 = 193485995. Indices 1, 6, 1. All 1. POSSIBLY PRESENT. Never inserted, so this is a FALSE POSITIVE.

Note: "acb" was found by searching all 3-letter strings for one that gives a false positive with these settings. It shows that false positives also happen with the real hash.

The modulo step can be checked by hand: only the last digit of h1 and h2 matters when m = 10.

## Program output (real run)

See results/week1_hand_trace_output.txt for the saved output of bloom_demo option 6.

## To do by students

- Optional practice (not required, team decision): redo Part A on paper and check the "mod 10" step of Part B by hand using the last digits.

## Note on the hash parity link (Week 1.1)

m = 10 is even. With the baseline hash, start and step always have the same parity (see Hash_Quality_Review.md).

- "cat": start 1, step 5 (both odd). Indices 1, 6, 1.
- "dog": start 3, step 3 (both odd). Indices 3, 6, 9.
- "fox": start 0, step 8 (both even). Indices 0, 8, 6: all even.
- "sun": start 1, step 3 (both odd).
- "acb": start 1, step 5 (both odd).

This small example already shows the link: every item has start and step of equal parity.

## Part C. New toy example for student verification (Week 1 Final)

Status: computed twice, independently. First by a separate Python script written from the actual Toybasehashes() source code, then by the C++ program (bloom_demo option 6, Part C). Both agree. Automated test T47 checks it. The students must still redo it on paper.

Toy hash as implemented in src/HashFunctions.cpp (Toybasehashes):

- h1 = sum of the byte values of all characters.
- h2 = 1 + (byte value of the first character mod 7).

Configuration: m = 11, k = 3, toy hash.
Ground truth: inserted = {ant, bee}. Not inserted = {atn, fox}.

Step 1. Initial bits (positions 0 to 10): 00000000000

Step 2. add("ant")

- ASCII: a = 97, n = 110, t = 116.
- h1 = 97 + 110 + 116 = 323.
- 97 mod 7 = 6, so h2 = 7.
- start = 323 mod 11 = 4 (because 11 * 29 = 319).
- step = 7 mod 11 = 7.
- Indices: 4, then 4 + 7 = 11 mod 11 = 0, then 0 + 7 = 7. So [4, 0, 7].
- Bits: 10001001000

Step 3. add("bee")

- ASCII: b = 98, e = 101, e = 101.
- h1 = 300.
- 98 mod 7 = 0, so h2 = 1.
- start = 300 mod 11 = 3 (because 11 * 27 = 297). step = 1.
- Indices: [3, 4, 5].
- Bits: 10011101000 (bits 0, 3, 4, 5, 7 are 1).

Step 4. Queries

- "ant": indices [4, 0, 7]. All 1. 3 probes. POSSIBLY PRESENT. Inserted, so TRUE POSITIVE.
- "bee": indices [3, 4, 5]. All 1. 3 probes. POSSIBLY PRESENT. TRUE POSITIVE.
- "atn": a = 97, t = 116, n = 110, so h1 = 323 and h2 = 7, exactly like "ant". Indices [4, 0, 7]. All 1. 3 probes. POSSIBLY PRESENT. Not inserted, so FALSE POSITIVE.
- "fox": f = 102, o = 111, x = 120. h1 = 333. 102 mod 7 = 4, so h2 = 5. start = 333 mod 11 = 3 (11 * 30 = 330), step 5. Indices [3, 8, 2]. Probe 1: bit 3 is 1. Probe 2: bit 8 is 0, stop. 2 probes, 1 probe saved. DEFINITELY NOT PRESENT. TRUE NEGATIVE.

Step 5. Counts and rates

- TP = 2 (ant, bee). TN = 1 (fox). FP = 1 (atn). FN = 0.
- FPR = FP / (FP + TN) = 1 / (1 + 1) = 0.5 = 50%.
- FNR = FN / (FN + TP) = 0 / 2 = 0%.
- This FPR comes from only 2 non-members and a deliberately weak hash. It is not an estimate of the real FPR.

Why "atn" was chosen: the proposed queries give one false positive and one true negative. "atn" is an anagram of "ant" with the same first letter, so the toy hash cannot tell them apart. This shows a full hash collision, which is a hash weakness, not a Bloom filter error.

Program output (bloom_demo option 6, Part C) is saved in results/week1_final_hand_trace_output.txt.

To do by students:

- Redo Steps 2 to 5 on paper without looking at this page. Take a photo for the report.
- Explain why "fox" stops after 2 probes.
- Step-by-step guide for Luan (with the corrected mistakes of an earlier AI reference image): docs/Hand_Trace_Part_C_Guide_Luan.md. It is a guide, not evidence.

Handwritten status (2026-12-07): done by Luan as a handwritten copy of an AI reference sheet, with the early-exit line added. Photos: docs/evidence/handwritten/H01 to H03 (report Figures H1 to H3). Claude checked every value against bloom_demo option 6, Part C: all match. Not an independent calculation.
