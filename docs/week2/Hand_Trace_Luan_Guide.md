# Week 2 Hand-Trace B (Part E) - Guide for Phan Van Hai Luan (25110040)

Written by Claude (AI) on 2026-12-15. This page gives the problem and the method only. It has NO answers.

The lecturer asked: the Week 2 hand trace must be your own independent calculation, with your name, student ID and date. (In Week 1, Part C was copied from an AI sheet. This time it must be your own work.)

Rules:

- Work on paper by yourself. Do not look at the answer key or the program until you finish.
- Write at the top: Phan Van Hai Luan, 25110040, and the date.
- When you finish, compare with the program (step 7). Circle any line that differs, then fix it on paper (do not erase).
- Send a clear photo of every page to the team. Only then is it added as evidence.

## Problem

- Toy hash, m = 17, k = 3.
- Insert 4 words: cow, hen, owl, yak.
- Query the 4 members: cow, hen, owl, yak.
- Query 4 non-members: elk, emu, ape, ewe.

Topic of this trace: counting TP, TN, FP, FN, and comparing the measured FPR with the theory.

## Formulas

1. h1 = sum of the ASCII codes. h2 = 1 + (ASCII of the first letter mod 7).
2. Start = h1 mod 17. Step = h2 mod 17 (0 becomes 1).
3. Indices: Start, then (previous + Step) mod 17, three positions in total.
4. Query: stop at the first 0 bit.
5. FPR = FP / (FP + TN). FNR = FN / (FN + TP).
6. Fill ratio = set bits / m.
7. Theory FPR ~= (1 - e^(-k n / m))^k with n = 4 inserted words.

## ASCII codes you need

- a = 97, c = 99, e = 101, h = 104, k = 107, l = 108
- m = 109, n = 110, o = 111, p = 112, u = 117, w = 119, y = 121

## Step 1. Empty bit array

```
position: 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
bits    : _ _ _ _ _ _ _ _ _ _ _  _  _  _  _  _  _
```

## Step 2. Insert the 4 words

For each word in this order (cow, hen, owl, yak):

1. ASCII codes and h1.
2. h2 (show the "mod 7" step).
3. Start (show h1 = 17 x ... + ...) and Step.
4. The 3 indices.
5. Draw the full bit array after this insert.
6. If a bit is already 1, write "already 1". It stays 1.

At the end: count the set bits.

## Step 3. Query the 4 members

For each member: the 3 indices, the bit values, probes checked, answer. All must be POSSIBLY PRESENT. Explain in one line why a member can never be answered "definitely not present".

## Step 4. Query the 4 non-members

For each one: h1, h2, Start, Step, indices, each bit value read, where it stops, probes checked, answer, outcome (TN or FP).

## Step 5. Results

1. TP = ..., TN = ..., FP = ..., FN = ...
2. FPR = FP / (FP + TN) = ...
3. FNR = FN / (FN + TP) = ...
4. Fill ratio = set bits / 17 = ...
5. Theory: k n / m = 3 x 4 / 17 = ... ; e^(-...) = ... ; 1 - ... = ... ; (...)^3 = ...
6. Gap = measured FPR - theory = ... percentage points.

## Step 6. Explain the gap (write on paper)

1. How many non-members were tested? If one more non-member were a false positive, how much would the FPR change?
2. Compare: in the Week 2 experiment, 50,000 non-members per run gave an FPR close to theory (Mixed hash). Why does a sample of 4 not?
3. The toy hash uses only the letter sum and the first letter. Name one pair of different words that would get exactly the same positions.
4. Compare your fill ratio with the expected fill 1 - e^(-kn/m).

## Step 7. Check against the program

1. Build and run bloom_demo, choose [6] Hand-Trace Demonstration, read PART E.
2. Or open results/week2/week2_console_session.txt and find PART E.
3. Compare every line. Write on the paper: "Checked against bloom_demo option 6, Part E, on (date): (all match / these lines differ: ...)".
4. Last, you may read docs/week2/Hand_Trace_Answer_Key.md, Part E.

## Your own test (lecturer's requirement)

At least one test must be your own. One idea: a test that builds this m = 17 filter and checks one count you computed on paper, or a test of ExperimentStats with counts you choose. Write it yourself (see docs/week2/Task_Assignment_Week2.md, section 4).
