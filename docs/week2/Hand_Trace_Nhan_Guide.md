# Week 2 Hand-Trace A (Part D) - Guide for Nguyen Trong Nhan (25110047)

Written by Claude (AI) on 2026-12-15. This page gives the problem and the method only. It has NO answers.

The lecturer asked: the Week 2 hand trace must be your own independent calculation, with your name, student ID and date.

Rules:

- Work on paper by yourself. Do not look at the answer key or the program until you finish.
- Write at the top: Nguyen Trong Nhan, 25110047, and the date.
- When you finish, compare with the program (step 7). Circle any line that differs, then fix it on paper (do not erase).
- Send a clear photo of every page to the team. Only then is it added as evidence.

## Problem

- Toy hash, m = 13, k = 4.
- Insert: hat, ram.
- Query: hat, ink, jam, map, box, pen.
- Only hat and ram are inserted. All other words are non-members.

Topic of this trace: how double hashing makes k positions, and how early exit stops a query.

## Formulas (the same as the source code)

1. h1 = sum of the ASCII codes of all letters. No mod here.
2. h2 = 1 + (ASCII code of the first letter mod 7).
3. Start = h1 mod 13.
4. Step = h2 mod 13. If Step = 0, use Step = 1.
5. Index 0 = Start. Next index = (previous index + Step) mod 13.
6. A query reads the bits in index order. At the first 0 bit it stops: DEFINITELY NOT PRESENT.
7. If all 4 bits are 1: POSSIBLY PRESENT.

Source: Toybasehashes() in src/HashFunctions.cpp, Makeprobesequence() and Inspectquery() in src/BloomFilter.cpp.

## ASCII codes you need

- a = 97, b = 98, h = 104, i = 105, j = 106, k = 107
- m = 109, n = 110, o = 111, p = 112, r = 114, s = 115
- t = 116, x = 120, e = 101

## Step 1. Empty bit array

Draw 13 boxes with the positions under them:

```
position: 0 1 2 3 4 5 6 7 8 9 10 11 12
bits    : _ _ _ _ _ _ _ _ _ _ _  _  _
```

## Step 2. Insert "hat"

Write each line:

1. ASCII of h, a, t.
2. h1 = ...
3. First letter h: 104 mod 7 = ... (show 104 = 7 x ... + ...).
4. h2 = 1 + ...
5. Start = h1 mod 13 (show h1 = 13 x ... + ...).
6. Step = h2 mod 13. Is it 0?
7. Index 0, 1, 2, 3 (show each (previous + Step) mod 13).
8. Set those 4 bits to 1. Draw the new array with all 13 positions.

## Step 3. Insert "ram"

Same 8 lines as Step 2. Then draw the array again. Count the set bits.

## Step 4. Queries

For each of hat, ink, jam, map, box, pen:

1. Compute h1, h2, Start, Step and the 4 indices (same lines as Step 2).
2. Read the bits in order. Write the value of each bit you read.
3. Write where the query stops, and why.
4. Write: probes checked = ... of 4.
5. Write the answer (POSSIBLY PRESENT or DEFINITELY NOT PRESENT).
6. Write the outcome: TP, TN, FP or FN (you know the truth: only hat and ram were inserted).

## Step 5. Early exit summary

1. Total probes used by the 6 queries = ...
2. Without early exit every query reads 4 bits: 6 x 4 = ...
3. Saved probes = ... Saved ratio = ...
4. Which query was a member? Could it stop early? Why not?
5. Which query was rejected at the last probe? Did early exit save anything there?
6. Which word was a false positive? Explain in one line why a Bloom filter can say "possibly present" for a word that was never inserted.

## Step 6. Explain in your own words (write on paper)

1. Why can Step not be 0? What would happen to the 4 indices?
2. m = 13 is prime. Why does that make the 4 indices of one word all different?
3. Why does early exit never cause a false negative?

## Step 7. Check against the program

1. Build and run bloom_demo, choose [6] Hand-Trace Demonstration, read PART D.
2. Or open results/week2/week2_console_session.txt and find PART D.
3. Compare every line: h1, h2, Start, Step, indices, bit arrays, probes, outcomes, totals.
4. Write on the paper: "Checked against bloom_demo option 6, Part D, on (date): (all match / these lines differ: ...)".
5. Last, you may read docs/week2/Hand_Trace_Answer_Key.md, Part D.

## Your own test (lecturer's requirement)

The lecturer asked each student to write at least one test of their own. After this trace you know the expected values by hand. One idea: a test that inserts two words of your choice into a toy filter, then checks the probe count of one query you computed on paper. Write it yourself in tests/test_bloom.cpp (see docs/week2/Task_Assignment_Week2.md, section 4).
