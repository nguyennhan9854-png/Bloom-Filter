# Week 2 Hand-Trace Answer Key (Parts D and E)

Generated on 2026-12-15 by a separate Python script written by Claude (AI). It does not use the C++ program. The program output (bloom_demo option 6) and tests T56 and T62 give the same values.

Use this page only AFTER your own calculation on paper. The lecturer asked for an independent hand calculation, so do not copy from here.

## Part D (Nhan): early exit

m = 13, k = 4. Inserted: hat, ram.

Empty array: 0000000000000 (positions 0 to 12, left to right).

### Insert "hat"

- ASCII: h=104, a=97, t=116. h1 = 104 + 97 + 116 = 317.
- First letter h = 104 = 7 x 14 + 6, so h2 = 1 + 6 = 7.
- Start = 317 mod 13: 317 = 13 x 24 + 5, so Start = 5. Step = 7 mod 13 = 7.
- Indices: 5; (5 + 7) mod 13 = 12; (12 + 7) mod 13 = 6; (6 + 7) mod 13 = 0. So [5, 12, 6, 0].
- Bits after: 1000011000001.

### Insert "ram"

- ASCII: r=114, a=97, m=109. h1 = 114 + 97 + 109 = 320.
- First letter r = 114 = 7 x 16 + 2, so h2 = 1 + 2 = 3.
- Start = 320 mod 13: 320 = 13 x 24 + 8, so Start = 8. Step = 3 mod 13 = 3.
- Indices: 8; (8 + 3) mod 13 = 11; (11 + 3) mod 13 = 1; (1 + 3) mod 13 = 4. So [8, 11, 1, 4].
- Bits after: 1100111010011.

Set bits after all inserts: 8 of 13. Positions: 0, 1, 4, 5, 6, 8, 11, 12.

### Queries

"hat" (member):

- ASCII: h=104, a=97, t=116. h1 = 104 + 97 + 116 = 317.
- First letter h = 104 = 7 x 14 + 6, so h2 = 1 + 6 = 7.
- Start = 317 mod 13: 317 = 13 x 24 + 5, so Start = 5. Step = 7 mod 13 = 7.
- Indices: 5; (5 + 7) mod 13 = 12; (12 + 7) mod 13 = 6; (6 + 7) mod 13 = 0. So [5, 12, 6, 0].
- Read: bit 5 = 1, bit 12 = 1, bit 6 = 1, bit 0 = 1. All 4 bits are 1, no early exit.
- Probes checked: 4 of 4. Answer: POSSIBLY PRESENT. Outcome: TP.

"ink" (non-member):

- ASCII: i=105, n=110, k=107. h1 = 105 + 110 + 107 = 322.
- First letter i = 105 = 7 x 15 + 0, so h2 = 1 + 0 = 1.
- Start = 322 mod 13: 322 = 13 x 24 + 10, so Start = 10. Step = 1 mod 13 = 1.
- Indices: 10; (10 + 1) mod 13 = 11; (11 + 1) mod 13 = 12; (12 + 1) mod 13 = 0. So [10, 11, 12, 0].
- Read: bit 10 = 0. The query stops at probe 1 (first 0 bit).
- Probes checked: 1 of 4. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"jam" (non-member):

- ASCII: j=106, a=97, m=109. h1 = 106 + 97 + 109 = 312.
- First letter j = 106 = 7 x 15 + 1, so h2 = 1 + 1 = 2.
- Start = 312 mod 13: 312 = 13 x 24 + 0, so Start = 0. Step = 2 mod 13 = 2.
- Indices: 0; (0 + 2) mod 13 = 2; (2 + 2) mod 13 = 4; (4 + 2) mod 13 = 6. So [0, 2, 4, 6].
- Read: bit 0 = 1, bit 2 = 0. The query stops at probe 2 (first 0 bit).
- Probes checked: 2 of 4. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"map" (non-member):

- ASCII: m=109, a=97, p=112. h1 = 109 + 97 + 112 = 318.
- First letter m = 109 = 7 x 15 + 4, so h2 = 1 + 4 = 5.
- Start = 318 mod 13: 318 = 13 x 24 + 6, so Start = 6. Step = 5 mod 13 = 5.
- Indices: 6; (6 + 5) mod 13 = 11; (11 + 5) mod 13 = 3; (3 + 5) mod 13 = 8. So [6, 11, 3, 8].
- Read: bit 6 = 1, bit 11 = 1, bit 3 = 0. The query stops at probe 3 (first 0 bit).
- Probes checked: 3 of 4. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"box" (non-member):

- ASCII: b=98, o=111, x=120. h1 = 98 + 111 + 120 = 329.
- First letter b = 98 = 7 x 14 + 0, so h2 = 1 + 0 = 1.
- Start = 329 mod 13: 329 = 13 x 25 + 4, so Start = 4. Step = 1 mod 13 = 1.
- Indices: 4; (4 + 1) mod 13 = 5; (5 + 1) mod 13 = 6; (6 + 1) mod 13 = 7. So [4, 5, 6, 7].
- Read: bit 4 = 1, bit 5 = 1, bit 6 = 1, bit 7 = 0. The query stops at probe 4 (first 0 bit).
- Probes checked: 4 of 4. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"pen" (non-member):

- ASCII: p=112, e=101, n=110. h1 = 112 + 101 + 110 = 323.
- First letter p = 112 = 7 x 16 + 0, so h2 = 1 + 0 = 1.
- Start = 323 mod 13: 323 = 13 x 24 + 11, so Start = 11. Step = 1 mod 13 = 1.
- Indices: 11; (11 + 1) mod 13 = 12; (12 + 1) mod 13 = 0; (0 + 1) mod 13 = 1. So [11, 12, 0, 1].
- Read: bit 11 = 1, bit 12 = 1, bit 0 = 1, bit 1 = 1. All 4 bits are 1, no early exit.
- Probes checked: 4 of 4. Answer: POSSIBLY PRESENT. Outcome: FP.

### Summary D

- Outcomes: TP = 1, TN = 4, FP = 1, FN = 0.
- Probes used = 18. Without early exit = 6 x 4 = 24. Saved = 6 (25.0%).
- The member hat used all 4 probes: a member always does, because all its bits were set by Add().
- box was rejected at the 4th (last) probe: correct answer, but nothing was saved.
- pen is a false positive: its 4 positions were all set by hat and ram together.
- m = 13 is prime and every Step is between 1 and 12, so the 4 indices of one word are all different.

## Part E (Luan): TP, TN, FP, FN and theory

m = 17, k = 3. Inserted: cow, hen, owl, yak.

Empty array: 00000000000000000 (positions 0 to 16, left to right).

### Insert "cow"

- ASCII: c=99, o=111, w=119. h1 = 99 + 111 + 119 = 329.
- First letter c = 99 = 7 x 14 + 1, so h2 = 1 + 1 = 2.
- Start = 329 mod 17: 329 = 17 x 19 + 6, so Start = 6. Step = 2 mod 17 = 2.
- Indices: 6; (6 + 2) mod 17 = 8; (8 + 2) mod 17 = 10. So [6, 8, 10].
- Bits after: 00000010101000000.

### Insert "hen"

- ASCII: h=104, e=101, n=110. h1 = 104 + 101 + 110 = 315.
- First letter h = 104 = 7 x 14 + 6, so h2 = 1 + 6 = 7.
- Start = 315 mod 17: 315 = 17 x 18 + 9, so Start = 9. Step = 7 mod 17 = 7.
- Indices: 9; (9 + 7) mod 17 = 16; (16 + 7) mod 17 = 6. So [9, 16, 6].
- Bits after: 00000010111000001 (bit 6 was already 1).

### Insert "owl"

- ASCII: o=111, w=119, l=108. h1 = 111 + 119 + 108 = 338.
- First letter o = 111 = 7 x 15 + 6, so h2 = 1 + 6 = 7.
- Start = 338 mod 17: 338 = 17 x 19 + 15, so Start = 15. Step = 7 mod 17 = 7.
- Indices: 15; (15 + 7) mod 17 = 5; (5 + 7) mod 17 = 12. So [15, 5, 12].
- Bits after: 00000110111010011.

### Insert "yak"

- ASCII: y=121, a=97, k=107. h1 = 121 + 97 + 107 = 325.
- First letter y = 121 = 7 x 17 + 2, so h2 = 1 + 2 = 3.
- Start = 325 mod 17: 325 = 17 x 19 + 2, so Start = 2. Step = 3 mod 17 = 3.
- Indices: 2; (2 + 3) mod 17 = 5; (5 + 3) mod 17 = 8. So [2, 5, 8].
- Bits after: 00100110111010011 (bit 5, 8 was already 1).

Set bits after all inserts: 9 of 17. Positions: 2, 5, 6, 8, 9, 10, 12, 15, 16.

### Queries

"cow" (member):

- ASCII: c=99, o=111, w=119. h1 = 99 + 111 + 119 = 329.
- First letter c = 99 = 7 x 14 + 1, so h2 = 1 + 1 = 2.
- Start = 329 mod 17: 329 = 17 x 19 + 6, so Start = 6. Step = 2 mod 17 = 2.
- Indices: 6; (6 + 2) mod 17 = 8; (8 + 2) mod 17 = 10. So [6, 8, 10].
- Read: bit 6 = 1, bit 8 = 1, bit 10 = 1. All 3 bits are 1, no early exit.
- Probes checked: 3 of 3. Answer: POSSIBLY PRESENT. Outcome: TP.

"hen" (member):

- ASCII: h=104, e=101, n=110. h1 = 104 + 101 + 110 = 315.
- First letter h = 104 = 7 x 14 + 6, so h2 = 1 + 6 = 7.
- Start = 315 mod 17: 315 = 17 x 18 + 9, so Start = 9. Step = 7 mod 17 = 7.
- Indices: 9; (9 + 7) mod 17 = 16; (16 + 7) mod 17 = 6. So [9, 16, 6].
- Read: bit 9 = 1, bit 16 = 1, bit 6 = 1. All 3 bits are 1, no early exit.
- Probes checked: 3 of 3. Answer: POSSIBLY PRESENT. Outcome: TP.

"owl" (member):

- ASCII: o=111, w=119, l=108. h1 = 111 + 119 + 108 = 338.
- First letter o = 111 = 7 x 15 + 6, so h2 = 1 + 6 = 7.
- Start = 338 mod 17: 338 = 17 x 19 + 15, so Start = 15. Step = 7 mod 17 = 7.
- Indices: 15; (15 + 7) mod 17 = 5; (5 + 7) mod 17 = 12. So [15, 5, 12].
- Read: bit 15 = 1, bit 5 = 1, bit 12 = 1. All 3 bits are 1, no early exit.
- Probes checked: 3 of 3. Answer: POSSIBLY PRESENT. Outcome: TP.

"yak" (member):

- ASCII: y=121, a=97, k=107. h1 = 121 + 97 + 107 = 325.
- First letter y = 121 = 7 x 17 + 2, so h2 = 1 + 2 = 3.
- Start = 325 mod 17: 325 = 17 x 19 + 2, so Start = 2. Step = 3 mod 17 = 3.
- Indices: 2; (2 + 3) mod 17 = 5; (5 + 3) mod 17 = 8. So [2, 5, 8].
- Read: bit 2 = 1, bit 5 = 1, bit 8 = 1. All 3 bits are 1, no early exit.
- Probes checked: 3 of 3. Answer: POSSIBLY PRESENT. Outcome: TP.

"elk" (non-member):

- ASCII: e=101, l=108, k=107. h1 = 101 + 108 + 107 = 316.
- First letter e = 101 = 7 x 14 + 3, so h2 = 1 + 3 = 4.
- Start = 316 mod 17: 316 = 17 x 18 + 10, so Start = 10. Step = 4 mod 17 = 4.
- Indices: 10; (10 + 4) mod 17 = 14; (14 + 4) mod 17 = 1. So [10, 14, 1].
- Read: bit 10 = 1, bit 14 = 0. The query stops at probe 2 (first 0 bit).
- Probes checked: 2 of 3. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"emu" (non-member):

- ASCII: e=101, m=109, u=117. h1 = 101 + 109 + 117 = 327.
- First letter e = 101 = 7 x 14 + 3, so h2 = 1 + 3 = 4.
- Start = 327 mod 17: 327 = 17 x 19 + 4, so Start = 4. Step = 4 mod 17 = 4.
- Indices: 4; (4 + 4) mod 17 = 8; (8 + 4) mod 17 = 12. So [4, 8, 12].
- Read: bit 4 = 0. The query stops at probe 1 (first 0 bit).
- Probes checked: 1 of 3. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"ape" (non-member):

- ASCII: a=97, p=112, e=101. h1 = 97 + 112 + 101 = 310.
- First letter a = 97 = 7 x 13 + 6, so h2 = 1 + 6 = 7.
- Start = 310 mod 17: 310 = 17 x 18 + 4, so Start = 4. Step = 7 mod 17 = 7.
- Indices: 4; (4 + 7) mod 17 = 11; (11 + 7) mod 17 = 1. So [4, 11, 1].
- Read: bit 4 = 0. The query stops at probe 1 (first 0 bit).
- Probes checked: 1 of 3. Answer: DEFINITELY NOT PRESENT. Outcome: TN.

"ewe" (non-member):

- ASCII: e=101, w=119, e=101. h1 = 101 + 119 + 101 = 321.
- First letter e = 101 = 7 x 14 + 3, so h2 = 1 + 3 = 4.
- Start = 321 mod 17: 321 = 17 x 18 + 15, so Start = 15. Step = 4 mod 17 = 4.
- Indices: 15; (15 + 4) mod 17 = 2; (2 + 4) mod 17 = 6. So [15, 2, 6].
- Read: bit 15 = 1, bit 2 = 1, bit 6 = 1. All 3 bits are 1, no early exit.
- Probes checked: 3 of 3. Answer: POSSIBLY PRESENT. Outcome: FP.

### Summary E

- TP = 4, TN = 3, FP = 1, FN = 0.
- FPR = FP / (FP + TN) = 1 / 4 = 25.00%. FNR = 0 / 4 = 0%.
- Fill ratio = 9 / 17 = 52.94%. Expected fill = 1 - e^(-12/17) = 0.5063 = 50.63%.
- Theory: k n / m = 12 / 17 = 0.7059; e^(-0.7059) = 0.4937; 1 - 0.4937 = 0.5063; 0.5063^3 = 0.1298 = 12.98%.
- Gap = 25.00% - 12.98% = +12.02 percentage points.
- Why the gap: only 4 non-members were tested, so one false positive is already 25%. One more or one less false positive moves the FPR by 25 points. The toy hash is also weak (it only uses the letter sum and the first letter). The 50,000-word experiment with the Mixed hash matches the theory; 4 queries cannot.
