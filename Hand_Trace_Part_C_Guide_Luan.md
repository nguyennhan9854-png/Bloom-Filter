# Bloom Filter Hand-Trace Part C - Guide for Luan

Student: Phan Van Hai Luan, Student ID 25110040.
Date: 2026-12-07.

Status: GUIDE ONLY. This is not hand-trace evidence.
This guide was written by AI (Claude) and checked against the real program.
Luan must still do the calculation on paper by himself.
The official evidence is added only after Luan finishes and his values match the program.

Every number here was checked against bloom_demo, option 6, Part C, on 2026-12-07.
An earlier AI reference image (not included in this package) had many mistakes. Do not copy it.

## 1. Setup and rules from the source code

The rules come from Toybasehashes() in src/HashFunctions.cpp
and Makeprobesequence() in src/BloomFilter.cpp.

- m = 11 bits, positions 0 to 10.
- k = 3 probes per word.
- Insert: ant, bee.
- Query: ant, bee, atn, fox.
- Inserted: ant, bee. Not inserted: atn, fox.

The toy hash:

1. h1 = sum of the ASCII codes of all letters. Do not take mod m here.
2. h2 = 1 + (ASCII code of the FIRST letter mod 7). Only the first letter is used.
3. Start = h1 mod m.
4. Step = h2 mod m. If Step is 0, use Step = 1.
5. Index 0 = Start.
6. Each next index = (previous index + Step) mod m.
7. This is the same as Index(i) = (Start + i * Step) mod m.

ASCII codes you need:

- a = 97, b = 98, e = 101, f = 102
- n = 110, o = 111, t = 116, x = 120

A query checks the k bits in order.
If a bit is 0, it stops at once. This is the early exit.
The answer is then DEFINITELY NOT PRESENT.
If all k bits are 1, the answer is POSSIBLY PRESENT.

## 2. Mistakes in the AI reference image

The image used the wrong h2 formula, so most later values were wrong.
It also had mistakes inside its own work.

1. h2 formula. Image: sum of i * ord(c_i), mod m. Correct: 1 + (ord(first letter) mod 7).
2. h1. Image: sum of ord, mod m (h1 = 4). Correct: h1 is the raw sum (323). Mod m is taken in Start (4).
3. ant h2 and Step. Image: 5 and 5. Correct: h2 = 7, Step = 7.
4. ant indices. Image: 4, 9, 3. Correct: 4, 0, 7.
5. Bits after ant. Image: bit 4 not set. Correct: 10001001000 (bits 0, 4, 7).
6. bee h2 and Step. Image: 9 and 9. Correct: h2 = 1, Step = 1 (98 mod 7 = 0).
7. bee indices. Image: 3, 1, 10. Correct: 3, 4, 5.
8. Bits after bee. Image: 01010000011 (only 4 ones). Correct: 10011101000 (bits 0, 3, 4, 5, 7).
9. Query ant. Image: FP. Correct: TP. ant was inserted, so it can never be a false positive.
10. Query bee. Image indices: 3, 1, 10. Correct: 3, 4, 5. The TP label was right.
11. Query atn. Image reused h2 = 5 from ant. With its own formula it would be 659 mod 11 = 10. Correct: h2 = 7, same as ant. Indices 4, 0, 7. FP was right.
12. Query fox. Image: h2 = 2, indices 3, 5, 7. Correct: h2 = 5, indices 3, 8, 2.
13. Early exit. Image: not shown. Correct: fox reads bit 3 (1), then bit 8 (0), and stops. 2 of 3 probes. Bit 2 is never read.
14. TP and FP. Image labels give TP 1 and FP 2, but its summary says TP 2 and FP 1. Correct: TP = 2, TN = 1, FP = 1, FN = 0.
15. Fill ratio. Image: 5/11, but its own array had only 4 ones. Correct: 5/11 = 45.45%, from 10011101000.
16. Theory formula. Image: 1 - (1 - e^(-kn/m))^k. Correct: (1 - e^(-kn/m))^k. No "1 -" in front.
17. Exponent. Image: -3 * 2 / 111. Correct: -3 * 2 / 11.

What was right in the image:
m, k, the words, the ASCII codes, all h1 sums,
Start for ant (4), bee (3) and fox (3),
FPR = 50%, FNR = 0%, the fill value 45.45%, and the final theory value 7.43%.

Error check: in the image, bit 4 is 0, but ant uses index 4.
So the image would answer ant as DEFINITELY NOT PRESENT.
That is a false negative, which a Bloom filter can never give.

## 3. Step 1 and 2: Initial bits and insert "ant"

Step 1. All 11 bits start at 0.

```
position: 0 1 2 3 4 5 6 7 8 9 10
bits    : 0 0 0 0 0 0 0 0 0 0 0
```

Step 2. Insert "ant". Write each line on paper.

1. ASCII: a = 97, n = 110, t = 116.
2. h1 = 97 + 110 + 116 = 323.
3. 97 mod 7: 7 * 13 = 91. 97 - 91 = 6.
4. h2 = 1 + 6 = 7.
5. Start = 323 mod 11: 11 * 29 = 319. 323 - 319 = 4. Start = 4.
6. Step = 7 mod 11 = 7. It is not 0, so Step = 7.
7. Index 0 = 4.
8. Index 1 = (4 + 7) mod 11 = 11 mod 11 = 0.
9. Index 2 = (0 + 7) mod 11 = 7.
10. Indices = 4, 0, 7. Set these 3 bits to 1.

```
position: 0 1 2 3 4 5 6 7 8 9 10
bits    : 1 0 0 0 1 0 0 1 0 0 0
```

Program string: 10001001000. Set bits now: 3.

## 4. Step 3: Insert "bee"

1. ASCII: b = 98, e = 101, e = 101.
2. h1 = 98 + 101 + 101 = 300.
3. 98 mod 7: 7 * 14 = 98. 98 - 98 = 0.
4. h2 = 1 + 0 = 1.
5. Start = 300 mod 11: 11 * 27 = 297. 300 - 297 = 3. Start = 3.
6. Step = 1 mod 11 = 1.
7. Index 0 = 3.
8. Index 1 = (3 + 1) mod 11 = 4.
9. Index 2 = (4 + 1) mod 11 = 5.
10. Indices = 3, 4, 5.
11. Bit 4 is already 1 from "ant". It stays 1. Only bits 3 and 5 are new.

```
position: 0 1 2 3 4 5 6 7 8 9 10
bits    : 1 0 0 1 1 1 0 1 0 0 0
```

Program string: 10011101000. Set bits now: 5 (positions 0, 3, 4, 5, 7).
The shared bit 4 is why the count is 5, not 6.

## 5. Step 4: Queries with early exit

Use the final bits: 1 0 0 1 1 1 0 1 0 0 0 (bits 0, 3, 4, 5, 7 are 1).

Query "ant" (inserted):

1. Same hash as Step 2. Indices = 4, 0, 7.
2. Probe 1: bit 4 = 1. Go on.
3. Probe 2: bit 0 = 1. Go on.
4. Probe 3: bit 7 = 1.
5. Checked 3 of 3. Answer: POSSIBLY PRESENT.
6. It was inserted, so this is a TRUE POSITIVE (TP).

Query "bee" (inserted):

1. Same hash as Step 3. Indices = 3, 4, 5.
2. Bits 3, 4, 5 are all 1. Checked 3 of 3.
3. Answer: POSSIBLY PRESENT. TRUE POSITIVE (TP).

Query "atn" (not inserted):

1. ASCII: a = 97, t = 116, n = 110.
2. h1 = 97 + 116 + 110 = 323. Same sum as "ant".
3. First letter is a. 97 mod 7 = 6. h2 = 7. Same as "ant".
4. Start = 4, Step = 7. Indices = 4, 0, 7.
5. Bits 4, 0, 7 are all 1. Checked 3 of 3.
6. Answer: POSSIBLY PRESENT.
7. It was not inserted, so this is a FALSE POSITIVE (FP).
8. Reason: "atn" has the same letters and the same first letter as "ant".
   The toy hash cannot tell them apart. This is a hash collision.

Query "fox" (not inserted):

1. ASCII: f = 102, o = 111, x = 120.
2. h1 = 102 + 111 + 120 = 333.
3. 102 mod 7: 7 * 14 = 98. 102 - 98 = 4. h2 = 1 + 4 = 5.
4. Start = 333 mod 11: 11 * 30 = 330. 333 - 330 = 3. Start = 3.
5. Step = 5 mod 11 = 5.
6. Indices: 3, then (3 + 5) mod 11 = 8, then (8 + 5) mod 11 = 13 mod 11 = 2. So 3, 8, 2.
7. Probe 1: bit 3 = 1. Go on.
8. Probe 2: bit 8 = 0. STOP here. This is the early exit.
9. Bit 2 is never read. Checked 2 of 3. One probe is saved.
10. Answer: DEFINITELY NOT PRESENT.
11. It was not inserted, so this is a TRUE NEGATIVE (TN).

Why early exit is safe:
an inserted word sets all k of its bits to 1.
Bits are never set back to 0.
So one 0 bit proves the word was never inserted.

## 6. Step 5: Counts, FPR, FNR and fill ratio

1. TP = 2 (ant, bee).
2. TN = 1 (fox).
3. FP = 1 (atn).
4. FN = 0. A Bloom filter never has false negatives.
5. FPR = FP / (FP + TN) = 1 / (1 + 1) = 1 / 2 = 0.5 = 50%.
6. FNR = FN / (FN + TP) = 0 / (0 + 2) = 0%.
7. Fill ratio = set bits / m = 5 / 11 = 0.4545 = 45.45%.

Note: FPR = 50% comes from only 2 non-members, and atn was picked on purpose to collide.
It is not a real estimate of the filter's FPR.

## 7. Step 6: Theoretical FPR

The theoretical FPR is about 7.43%. Use a calculator for e.

1. Formula: FPR = (1 - e^(-k * n / m))^k. There is no "1 -" in front of the bracket.
2. n = 2 inserted words, k = 3, m = 11.
3. k * n / m = 3 * 2 / 11 = 6 / 11 = 0.5455.
4. e^(-0.5455) = 0.5796.
5. 1 - 0.5796 = 0.4204. This is the expected fill ratio.
6. 0.4204^2 = 0.1767.
7. 0.1767 * 0.4204 = 0.0743.
8. Theoretical FPR = 0.0743 = 7.43%.

Compare with the real run:

- The real fill ratio is 45.45%, a bit higher than the expected 42.04%.
- Using the real fill: (5 / 11)^3 = 0.0939 = 9.39%.
- The observed FPR is 50%, much higher. The sample is tiny (2 non-members), and the toy hash is weak.
  So the theory and the small test do not need to match.

Optional check, best k: k_opt = (m / n) * ln 2 = (11 / 2) * 0.693 = 3.81.
So k = 3 or 4 is a fair choice here.

## 8. Check against the program and hand in

- [ ] Write Steps 1 to 6 on paper by hand, without copying this page line by line. Put your name and 25110040 at the top.
- [ ] Run bloom_demo, choose option 6, and read Part C. Or open results/week1_final_hand_trace_output.txt.
- [ ] Compare h1, h2, Start, Step, indices, bits after each insert, checked probes, and TP/TN/FP/FN with your paper. Circle any line that differs and fix it.
- [ ] Write one short line on paper: "Checked against program output on (date): all values match."
- [ ] Answer in your own words: why does fox stop after 2 probes, and why is atn a false positive?
- [ ] Take a clear photo of each page and send it to Nhan.

After Luan finishes and the values match, Nhan adds the photo to docs/evidence
and updates docs/Hand_Trace.md and the report.
Until then, the official hand-trace evidence stays marked as not done.

Values the program prints for Part C:

```
add("ant")  h1, h2 = 323, 7  start, step = 4, 7  indices [4, 0, 7]  bits 10001001000
add("bee")  h1, h2 = 300, 1  start, step = 3, 1  indices [3, 4, 5]  bits 10011101000
query("ant")  [4, 0, 7]  checked 3/3  POSSIBLY PRESENT  TRUE POSITIVE
query("bee")  [3, 4, 5]  checked 3/3  POSSIBLY PRESENT  TRUE POSITIVE
query("atn")  [4, 0, 7]  checked 3/3  POSSIBLY PRESENT  FALSE POSITIVE
query("fox")  [3, 8, 2]  checked 2/3  DEFINITELY NOT PRESENT  TRUE NEGATIVE
TP = 2, TN = 1, FP = 1, FN = 0
FPR = 1 / 2 = 50.00%
```
