# Week 1 Self-Explanation Worksheet – Phan Van Hai Luan

**Student:** Phan Van Hai Luan

**Student ID:** 25110040

**Role:** Testing and Analysis (theory, tests, hand trace, DataGenerator).

**Project:** Bloom Filter

## 1. Probability derivation

### Question 1. Derive P(bit still 0 after n inserts) step by step. Say which assumption each step uses.

**Answer:**

A Bloom Filter contains m bits, initially set to 0.

Assuming uniform hashing, the probability that one hash position selects a particular bit is:

P(hit) = 1/m

The probability that it does not select that bit is:

P(miss) = 1 − 1/m

Each inserted element generates k hash positions. Assuming independent hash positions, the probability that the bit remains 0 after one insertion is:

P(bit remains 0) = (1 − 1/m)^k

After inserting n distinct elements, there are k × n hash positions.

Therefore:

P(bit remains 0 after n inserts) = (1 − 1/m)^(k × n)

This derivation assumes uniform hashing, independent hash positions and distinct inserted elements.

### Question 2. Why do we raise the result to the power k at the end?

**Answer:**

A Bloom Filter returns possibly present only when all k checked bits are 1.

The expected probability that one bit is 1 is:

q = 1 − (1 − 1/m)^(k × n)

Assuming independent query positions and using the expected occupancy approximation, the false-positive rate is:

FPR ≈ q^k

Therefore:

FPR ≈ [1 − (1 − 1/m)^(k × n)]^k

The power k represents the requirement that all k checked positions must contain 1.

### Question 3. Show how (1 − 1/m)^(k*n) becomes e^(−k*n/m). When is this a good approximation?

**Answer:**

We use the mathematical limit:

lim (1 − 1/m)^m = e^(−1), as m approaches infinity.

The original expression can be rewritten as:

(1 − 1/m)^(k × n)

= [(1 − 1/m)^m]^(k × n/m)

≈ (e^(−1))^(k × n/m)

= e^(−k × n/m)

This approximation is accurate when m is large and the higher-order logarithmic terms are sufficiently small.

It is less accurate when the bit array is very small, such as m = 10.

### Question 4. Compute the theoretical FPR for m = 10, k = 3, n = 2 with both forms. Why do they differ?

**Answer:**

Given:

- m = 10
- k = 3
- n = 2

First form:

FPR ≈ [1 − (1 − 1/10)^6]^3

= (1 − 0.9^6)^3

= (1 − 0.531441)^3

= 0.468559^3

≈ 0.102871

≈ 10.2871%

Exponential form:

FPR ≈ (1 − e^(−6/10))^3

= (1 − e^(−0.6))^3

≈ 0.091849

≈ 9.1849%

Difference:

10.2871% − 9.1849% = 1.1022 percentage points.

The results differ because the exponential form uses a large-m approximation, while m = 10 is very small.

Both FPR formulas are approximations.

### Question 5. Why is the formula an approximation and not a guarantee? Name at least two reasons for our implementation.

**Answer:**

The theoretical formula assumes uniform and independent hash positions.

However, our implementation uses double hashing, which generates k positions from only two base hash values. Therefore, the positions are not completely independent.

Another reason is that repeated hash positions can occur when the step and m have a common factor.

The Standard hash strategy also has a parity correlation between FNV-1a and DJB2. When m is even, this causes uneven bit usage and may increase the false-positive rate.

Finally, the classical formula uses expected bit occupancy instead of the complete probability distribution of occupied bits.

Therefore, the theoretical FPR is an estimate rather than a guaranteed experimental result.

### Question 6. What is the optimal k for m/n = 10? What happens to the FPR if k is much smaller or much larger?

**Answer:**

The optimal number of hash positions is approximately:

k_opt = (m/n) × ln(2)

= 10 × 0.693147

≈ 6.93

Since k must be an integer, a suitable choice is k = 7.

If k is too small, fewer bits are checked, increasing the possibility of false positives.

If k is too large, too many bits become 1, increasing the fill ratio and the false-positive rate.

The optimal value balances these two effects.

## 2. Complexity

### Question 7. Give the time of add() and might_contain() for a string of length L. Why is L included?

**Answer:**

After the Week 1.1 optimization:

| Operation | Time complexity |
|---|---|
| add() | O(L + k) |
| might_contain() – Best case | O(L + 1) |
| might_contain() – Worst case | O(L + k) |

L represents the length of the input string in bytes.

It is included because FNV-1a and DJB2 must process the input string to calculate the base hash values.

The program then generates and processes up to k hash positions.

A negative membership query can stop immediately when it finds a zero bit.

Both operations use O(1) auxiliary memory after the Week 1.1 optimization.

### Question 8. What is the difference between the conceptual memory (m bits) and the real memory of our program?

**Answer:**

The conceptual memory requirement of a Bloom Filter is m bits.

Our implementation uses std::vector<bool>, which stores bits in a packed representation.

The bit storage requires approximately m/8 bytes, rounded according to the storage capacity.

However, the actual program also requires memory for vector metadata, configuration values, counters, hash function pointers, strings, datasets and other runtime components.

For example:

m = 500,000 bits

Conceptual memory = 500,000/8

= 62,500 bytes.

Therefore, the total memory used by the program is larger than the conceptual bit-array size.

## 3. Testing decisions

### Question 9. Why must expected values come from an independent source, and not from running the C++ code once and copying its output?

**Answer:**

If expected values come from the same C++ implementation, an existing programming error may appear in both the actual and expected results.

The test could pass even when the implementation is incorrect.

Our project uses independent Python calculations, published FNV-1a test vectors and manual calculations to determine expected results.

This makes the tests more reliable and helps detect implementation errors.

### Question 10. Pick three tests. For each, explain what bug it would catch.

**Answer:**

**T28 – DataGenerator: sizes, distinct, no overlap**

This test checks whether the generator creates 200 distinct members and 300 distinct non-members with zero overlap.

It can detect duplicate words, incorrect dataset sizes or a word appearing in both sets.

**T45 – Membership Evaluation Counters**

This test verifies TP, TN, FP, FN, total queries and the FPR calculation.

It can detect incorrect classification, incorrect counters, an incorrect FPR denominator or unexpected modifications to the filter during queries.

**T46 – Empty Non-member Set**

This test verifies the behavior when there are no non-members.

It can detect division by zero or an incorrect FPR of 0% when the rate should be undefined.

### Question 11. Test T30 allows false positives but requires zero false negatives. Why is it wrong to require that every non-member returns false?

**Answer:**

A Bloom Filter is a probabilistic data structure.

A non-member may have all its hash positions set to 1 by other inserted elements. In this case, the filter returns possibly present, producing a false positive.

This is normal Bloom Filter behavior.

However, every inserted element must still be found as long as the filter remains unchanged.

In T30, the recorded results were:

- False negatives: 0.
- Positive non-members: 109 out of 200.

Requiring every non-member to return false would incorrectly reject valid Bloom Filter behavior.

### Question 12. Test T18 uses a special hasher with h2 = 20 and m = 10. What rule does it check?

**Answer:**

T18 checks the zero-step correction rule.

The special hasher returns:

h1 = 3

h2 = 20

With m = 10:

Start = 3 mod 10 = 3

Step = 20 mod 10 = 0

The program replaces a zero step with 1.

For k = 3, the expected positions are:

[3, 4, 5]

Without the correction, all three generated positions would be 3.

The test confirms that the zero-step correction works correctly.

### Question 13. Which edge cases are covered? Is any important edge case still missing?

**Answer:**

The automated tests cover several edge cases:

- Invalid m = 0 and k = 0.
- Empty Bloom Filter.
- Empty strings.
- Duplicate insertion.
- Very small bit arrays with m = 1.
- Null hash functions.
- Excessively large m.
- Invalid generator lengths.
- Impossible dataset requests.
- Integer overflow.
- Non-ASCII bytes.
- Zero denominators in FPR and FNR.
- Repeated hash positions.
- Reset behavior.

One possible improvement is additional randomized stress testing with a wider range of configurations and unusual input strings.

Passing the current tests does not prove correctness for every possible input.

### Question 14. Why does the test program return exit code 1 when a test fails?

**Answer:**

Exit code 0 indicates successful execution with no failed tests.

Exit code 1 indicates that at least one test failed.

This allows scripts, build tools and automated testing systems to detect failures without reading the entire console output.

It makes automated verification and regression testing more reliable.

## 4. Hand trace

### Question 15. Redo Part A of docs/Hand_Trace.md on paper. Did you get the same bits? Attach a photo.

**Answer:**

Configuration:

m = 10, k = 3.

Toy hash formulas:

h1 = sum of ASCII values.

h2 = 1 + (ASCII value of the first character mod 7).

Index(i) = (Start + i × Step) mod m.

**Step 1: Initial bit array**

0000000000

**Step 2: Insert "cat"**

h1 = 99 + 97 + 116 = 312

h2 = 1 + (99 mod 7) = 2

Start = 312 mod 10 = 2

Step = 2

Indices = [2, 4, 6]

Bit array:

0010101000

**Step 3: Insert "dog"**

h1 = 100 + 111 + 103 = 314

h2 = 1 + (100 mod 7) = 3

Start = 314 mod 10 = 4

Step = 3

Indices = [4, 7, 0]

Final bit array:

1010101100

**Step 4: Verify the queries**

| Query | Hash positions | Classification |
|---|---|---|
| cat | [2, 4, 6] | True Positive |
| dog | [4, 7, 0] | True Positive |
| fox | [3, 8, 3] | True Negative |
| pig | [0, 1, 2] | True Negative |
| sun | [2, 6, 0] | False Positive |

These results match the documented program output.

According to docs/Hand_Trace.md, handwritten Part A is optional under the team's decision. The calculation is shown by the program.

Handwritten Part C evidence is available in the project evidence folder. A separate handwritten Part A photograph is not included here.

### Question 16. Why do we use a toy hash for Part A? Why is it not used in experiments?

**Answer:**

The toy hash uses simple ASCII calculations that are easy to perform manually.

This makes it useful for learning double hashing, checking bit positions and understanding false positives.

However, the toy hash has poor distribution and can produce many collisions.

For example, words with the same first character and the same sum of ASCII values can produce identical base hashes.

Therefore, the toy hash is suitable for educational demonstrations but not for realistic performance experiments.

### Question 17. Explain why "sun" is a false positive and "pig" is a true negative.

**Answer:**

After inserting "cat" and "dog", the bit array is:

1010101100

The query "sun" generates:

[2, 6, 0]

All three corresponding bits are 1.

Therefore, the filter returns possibly present.

However, "sun" was never inserted, so it is a false positive.

The query "pig" generates:

[0, 1, 2]

Bit 0 is 1, but bit 1 is 0.

The program stops at the second probe and returns definitely not present.

Since "pig" was never inserted, it is a true negative.

## 5. DataGenerator

### Question 18. How does the generator guarantee zero overlap between members and non-members?

**Answer:**

For random generation, the program uses one shared std::unordered_set named Used.

Whenever a word is generated, the program attempts to insert it into Used.

The word is accepted only when it has not appeared before.

Because members and non-members share the same Used set, duplicate words and overlap are prevented.

For dense datasets, the program enumerates all possible unique words, shuffles them and divides them into two separate groups.

Isvaliddataset() provides an additional check for duplicates and overlap.

### Question 19. Why does it avoid std::uniform_int_distribution? What does a fixed seed give us?

**Answer:**

The implementation avoids std::uniform_int_distribution because its output mapping may differ between C++ standard library implementations.

Instead, the program uses std::mt19937_64 with direct modulo operations.

A fixed seed allows the program to generate the same dataset again when the configuration remains unchanged.

This improves reproducibility and makes comparisons between Windows and Linux more reliable.

The modulo method may introduce a small statistical bias, but this trade-off is acceptable for our experiment.

### Question 20. For Week 2: random strings or a real English word list? Give one advantage of each.

**Answer:**

Random strings allow us to generate large datasets with controlled sizes, fixed seeds and zero overlap.

A real English word list represents more realistic input patterns and may reveal hash weaknesses related to natural language.

Our Week 2 experiment uses generated random strings with:

- 50,000 members.
- 50,000 non-members.

A real English word dataset could be used in future experiments for comparison.

## 6. Week 1.1 additions

### Question 21. Why is E[(X/m)^k] not equal to (E[X]/m)^k? Which one is larger, and why?

**Answer:**

X represents the number of bits set to 1 after insertion.

X is a random variable because different hash positions can produce different bit occupancies.

For independent and uniform query positions, the FPR averaged over filters is:

E[(X/m)^k]

The classical approximation uses:

(E[X]/m)^k

The function f(x) = x^k is convex for k ≥ 1.

According to Jensen's inequality:

E[(X/m)^k] ≥ (E[X]/m)^k

Therefore, the first expression is greater than or equal to the second.

For k > 1 and nonconstant X, the inequality is strict.

The difference is usually small for large filters but can be noticeable for small filters.

### Question 22. Derive k_opt = (m/n) × ln 2 step by step.

**Answer:**

Start with the theoretical FPR:

f(k) = (1 − e^(−kn/m))^k

Let:

p = e^(−kn/m)

Taking the natural logarithm:

ln(p) = −kn/m

Therefore:

k = −(m/n) × ln(p)

Taking the natural logarithm of the FPR:

ln(f(k)) = k × ln(1 − p)

Substituting k:

ln(f(k)) = −(m/n) × ln(p) × ln(1 − p)

Minimizing the FPR is equivalent to maximizing:

h(p) = ln(p) × ln(1 − p)

Taking the derivative:

h'(p) = ln(1 − p)/p − ln(p)/(1 − p)

Setting the derivative equal to zero:

(1 − p) × ln(1 − p) = p × ln(p)

The maximum occurs at:

p = 1/2

Therefore:

e^(−kn/m) = 1/2

−kn/m = −ln(2)

Finally:

k_opt = (m/n) × ln(2)

At the theoretical optimal value, approximately half of the bits are set to 1.

### Question 23. Explain the load-imbalance model for even m. Does it match the diagnostic numbers?

**Answer:**

The Standard hash strategy uses FNV-1a and DJB2.

These two base hashes have the same lowest bit.

When m is even, the start and step normally have the same parity before the zero-step correction.

If both are even, all generated positions are even.

If both are odd, the generated positions alternate between odd and even.

As a result, even positions receive more hash hits than odd positions.

The approximate loads are:

lambda_even = n × [k + floor(k/2)] / m

lambda_odd = n × ceil(k/2) / m

The estimated fill probabilities are:

p_even = 1 − e^(−lambda_even)

p_odd = 1 − e^(−lambda_odd)

The resulting FPR model is:

FPR ≈ 0.5 × p_even^k + 0.5 × p_odd^ceil(k/2) × p_even^floor(k/2)

Comparison with the diagnostic results:

| m | k | Model FPR | Observed FPR |
|---:|---:|---:|---:|
| 250,000 | 3 | 11.342% | 11.270% |
| 400,000 | 5 | 3.891% | 3.934% |
| 500,000 | 7 | 2.166% | 2.150% |
| 800,000 | 11 | 0.327% | 0.362% |

The predicted and observed results are close.

Therefore, the load-imbalance model explains most of the observed difference from uniform-hashing theory.

The model is still an approximation because it simplifies the behavior of hash positions and the zero-step correction.

### Question 24. Why was DataGenerator(42, 1, 1).Generate(13, 1) rejected in Week 1? How does Week 1.1 handle it?

**Answer:**

When the minimum and maximum word lengths are both 1, there are 26 possible lowercase words.

The request requires:

13 members + 1 non-member = 14 words.

Week 1 rejected this request because its conservative capacity rule did not allow requests exceeding half of the available words.

However, 14 distinct words can be generated from 26 possible words.

Week 1.1 improves the implementation by validating the actual capacity.

For dense feasible requests, it enumerates all possible words, shuffles them using the fixed seed and divides them into two disjoint groups.

Therefore, this request now succeeds without duplicates or overlap.

This behavior is verified by T35.

## 7. Week 1 Final additions (ExperimentStats, Membership Evaluation, Part C)

### Question 25. Classify the four queries of hand-trace Part C (ant, bee, atn, fox) as TP, TN, FP or FN. Explain each.

**Answer:**

Configuration:

m = 11, k = 3.

Inserted elements: ant and bee.

Final bit array:

10011101000

**ant – True Positive**

Hash positions: [4, 0, 7].

All corresponding bits are 1, and ant was inserted.

**bee – True Positive**

Hash positions: [3, 4, 5].

All corresponding bits are 1, and bee was inserted.

**atn – False Positive**

Hash positions: [4, 0, 7].

The toy hash produces the same positions as ant.

All corresponding bits are 1, but atn was never inserted.

**fox – True Negative**

Hash positions: [3, 8, 2].

Bit 3 is 1, but bit 8 is 0.

The query stops after two probes and correctly returns definitely not present.

Summary:

| Query | Actual membership | Predicted membership | Classification |
|---|---|---|---|
| ant | Yes | Yes | TP |
| bee | Yes | Yes | TP |
| atn | No | Yes | FP |
| fox | No | No | TN |

Final counters:

TP = 2

TN = 1

FP = 1

FN = 0

FPR = 50%

FNR = 0%

The results match the Part C program output and the documented handwritten evidence.

### Question 26. Why is the FPR denominator FP + TN? What number would you get by dividing FP by all queries in Part C, and why is that not the FPR?

**Answer:**

The false-positive rate measures the probability that a non-member is incorrectly reported as possibly present.

Only non-member queries can become false positives.

Therefore:

FPR = FP / (FP + TN)

For Part C:

FPR = 1 / (1 + 1)

= 1/2

= 50%

If FP is divided by all queries:

FP / (TP + TN + FP + FN)

= 1/4

= 25%

The second result represents the proportion of all queries that are false positives, not the false-positive rate.

### Question 27. Why must the ground truth come from the dataset and not from the Bloom Filter?

**Answer:**

The dataset contains the actual membership information.

The Bloom Filter provides only a probabilistic prediction.

If the Bloom Filter is used as the ground truth, its predictions would be compared with themselves.

This would hide false positives and false negatives.

Our Evaluatemembership() function uses actual membership information from Dataset.Members and Dataset.Nonmembers.

It compares this information with the filter's prediction.

This allows accurate classification of TP, TN, FP and FN.

### Question 28. Why does Getfalsepositiverate() return std::optional? Why is N/A better than 0% when there are no non-members?

**Answer:**

The FPR denominator is FP + TN.

If there are no non-members:

FP + TN = 0

The false-positive rate cannot be calculated because division by zero is undefined.

The function returns an empty std::optional<double>, and the console displays N/A.

Displaying 0% would incorrectly suggest that non-members were tested and none produced a false positive.

N/A correctly indicates that no measurement is available.

### Question 29. In the toy evaluation (m = 11, 100 members) the FPR was 100%. Explain with the fill ratio.

**Answer:**

The Bloom Filter contains only 11 bits but receives 100 inserted elements.

With k = 3, the insertions generate 300 hash-position accesses.

In the recorded experiment, all 11 bits became 1.

Fill ratio = 11/11 = 100%.

When every bit is 1, every membership query returns possibly present.

The experimental results were:

| Measurement | Result |
|---|---:|
| Members | 100 |
| Non-members | 100 |
| TP | 100 |
| TN | 0 |
| FP | 100 |
| FN | 0 |
| Set bits | 11/11 |
| Fill ratio | 100% |

Therefore:

FPR = 100 / (100 + 0)

= 100%

The Bloom Filter is saturated and can no longer distinguish non-members.

### Question 30. Why is 0 false positives out of 100 non-members not proof that the FPR is 0?

**Answer:**

An experiment with 100 non-members is only a limited sample.

Even when the actual false-positive probability is greater than zero, a small sample may contain no false positives.

For example, the Week 1 Mixed hash evaluation used:

- m = 1000.
- k = 5.
- 100 members.
- 100 non-members.
- Seed = 42.

The recorded results were:

TP = 100

TN = 100

FP = 0

FN = 0

Observed FPR = 0%

Theoretical FPR ≈ 0.943%

Therefore, observing zero false positives does not prove that the actual probability is zero.

More queries and different seeds are needed to obtain a more reliable estimate.

### Question 31. Why does Membership Evaluation use n = number of members, not the insert-call count, for the theoretical FPR?

**Answer:**

The theoretical FPR formula assumes that n represents the number of distinct inserted elements.

Inserting the same element repeatedly generates the same hash positions and does not set additional bits after its first insertion.

However, Insertcount increases every time Add() is called.

Using the insert-call count could overestimate the number of distinct inserted elements and produce a misleading theoretical FPR.

Our DataGenerator guarantees that all members are distinct.

Therefore, Membership Evaluation uses the number of members as n.

### Question 32. How does T45 check the counters without trusting Evaluatemembership() alone? Design one more regression test of your own.

**Answer:**

T45 creates a dataset containing 200 members and 300 non-members using seed 9.

The Bloom Filter configuration is:

m = 2003

k = 4

The test inserts all 200 members and calls Evaluatemembership().

It then separately queries all 300 non-members and counts the positive results.

The expected counters are:

TP = 200

FN = 0

FP = independently counted positive non-members

TN = 300 − FP

Total queries = 500

FPR = FP / 300

The test also verifies that the number of set bits remains unchanged after evaluation.

This checks the counters separately from Evaluatemembership(), although it still relies on the membership query function.

**Additional regression test: T-LUAN-01**

**Test name:** FPR after additional true negatives.

**Purpose:**

Verify that the false-positive rate decreases correctly when additional true negatives are recorded while the false-positive count remains unchanged.

**Implementation:**

```cpp
ExperimentStats S;

for (int i = 0; i < 3; ++i) {
    S.Recordresult(false, true);
}

S.Recordresult(false, false);

const double Before =
    S.Getfalsepositiverate().value();

for (int i = 0; i < 8; ++i) {
    S.Recordresult(false, false);
}

const double After =
    S.Getfalsepositiverate().value();

const bool Passed =
    std::abs(Before - 0.75) < 1e-9
    && std::abs(After - 0.25) < 1e-9
    && After < Before
    && S.Getfalsepositive() == 3
    && S.Gettruenegative() == 9
    && S.Gettotalqueries() == 12;
```

**Step 1: Initial results**

FP = 3

TN = 1

Total queries = 4

Initial FPR:

FPR = 3 / (3 + 1) = 0.75 = 75%

**Step 2: Record eight additional true negatives**

FP = 3

TN = 9

Total queries = 12

Final FPR:

FPR = 3 / (3 + 9) = 0.25 = 25%

**Expected and actual results:**

| Measurement | Expected | Actual |
|---|---:|---:|
| Initial FPR | 0.75 | 0.75 |
| Final FPR | 0.25 | 0.25 |
| False positives | 3 | 3 |
| True negatives | 9 | 9 |
| Total queries | 12 | 12 |
| Test status | PASS | PASS |

The expected and actual results match.

T-LUAN-01 was added in Week 2 with assistance from ChatGPT GPT-6.2.

According to the recorded Windows personal test log:

- Total tests: 71.
- Passed: 71.
- Failed: 0.
- Pass rate: 100.0%.

Evidence files:

- tests/test_bloom.cpp
- results/week2/windows/Luan_Personal_Test.txt

This regression test confirms that ExperimentStats updates the false-positive rate correctly when additional true negatives are recorded.

## Student declaration

I confirm that the reported project activities, experimental results, testing evidence and implementation details reflect the actual project records.

AI assistance was used to prepare and organize the explanations in this worksheet. I am responsible for reviewing the explanations, understanding the relevant implementation and being able to defend my assigned work during the oral examination.

**Signature: Phan Van Hai Luan**

**Date: 12/15/2026**