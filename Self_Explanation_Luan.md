# Week 1 Self-Explanation Worksheet - Phan Van Hai Luan

Role: Testing and Analysis (theory, tests, hand trace, DataGenerator).

How to use this sheet:

- Each section has a short reference note, written with AI help, to guide your study.
- Below each note are questions. Write the answers YOURSELF, in your own words.
- Do not copy the reference note as your answer. The instructor will ask these questions in person.
- Every answer marked "[TO BE COMPLETED BY LUAN]" is still empty.

## 1. Probability derivation

Reference note: see docs/Theoretical_Analysis.md, section 3.

Questions:

1. Derive P(bit still 0 after n inserts) step by step. Say which assumption each step uses.
   Answer: [TO BE COMPLETED BY LUAN]
2. Why do we raise the result to the power k at the end?
   Answer: [TO BE COMPLETED BY LUAN]
3. Show how (1 - 1/m)^(k*n) becomes e^(-k*n/m). When is this a good approximation?
   Answer: [TO BE COMPLETED BY LUAN]
4. Compute the theoretical FPR for m = 10, k = 3, n = 2 with both forms. Why do they differ?
   Answer: [TO BE COMPLETED BY LUAN]
5. Why is the formula an approximation and not a guarantee? Name at least two reasons for our implementation.
   Answer: [TO BE COMPLETED BY LUAN]
6. What is the optimal k for m/n = 10? What happens to the FPR if k is much smaller or much larger?
   Answer: [TO BE COMPLETED BY LUAN]

## 2. Complexity

Questions:

7. Give the time of add() and might_contain() for a string of length L. Why is L included?
   Answer: [TO BE COMPLETED BY LUAN]
8. What is the difference between the conceptual memory (m bits) and the real memory of our program?
   Answer: [TO BE COMPLETED BY LUAN]

## 3. Testing decisions

Reference note: tests/test_bloom.cpp has 55 tests (T01 to T30 from Week 1, T31 to T41 from Week 1.1, T42 to T55 from Week 1 Final). Expected hash values come from tools/independent_hashes.py and published FNV-1a test vectors, not from the C++ code itself.

Questions:

9. Why must expected values come from an independent source, and not from running the C++ code once and copying its output?
   Answer: [TO BE COMPLETED BY LUAN]
10. Pick three tests. For each, explain what bug it would catch.
    Answer: [TO BE COMPLETED BY LUAN]
11. Test T30 allows false positives but requires zero false negatives. Why is it wrong to require that every non-member returns false?
    Answer: [TO BE COMPLETED BY LUAN]
12. Test T18 uses a special hasher with h2 = 20 and m = 10. What rule does it check?
    Answer: [TO BE COMPLETED BY LUAN]
13. Which edge cases are covered? Is any important edge case still missing?
    Answer: [TO BE COMPLETED BY LUAN]
14. Why does the test program return exit code 1 when a test fails?
    Answer: [TO BE COMPLETED BY LUAN]

## 4. Hand trace

Questions:

15. Redo Part A of docs/Hand_Trace.md on paper. Did you get the same bits? Attach a photo.
    Answer: [TO BE COMPLETED BY LUAN]
16. Why do we use a toy hash for Part A? Why is it not used in experiments?
    Answer: [TO BE COMPLETED BY LUAN]
17. Explain why "sun" is a false positive and "pig" is a true negative.
    Answer: [TO BE COMPLETED BY LUAN]

## 5. DataGenerator

Questions:

18. How does the generator guarantee zero overlap between members and non-members?
    Answer: [TO BE COMPLETED BY LUAN]
19. Why does it avoid std::uniform_int_distribution? What does a fixed seed give us?
    Answer: [TO BE COMPLETED BY LUAN]
20. For Week 2: random strings or a real English word list? Give one advantage of each.
    Answer: [TO BE COMPLETED BY LUAN]

## 6. Week 1.1 additions

Questions:

21. Why is E[(X/m)^k] not equal to (E[X]/m)^k? Which one is larger, and why?
    Answer: [TO BE COMPLETED BY LUAN]
22. Derive k_opt = (m/n) * ln 2 step by step.
    Answer: [TO BE COMPLETED BY LUAN]
23. Explain the load-imbalance model for even m. Does it match the diagnostic numbers?
    Answer: [TO BE COMPLETED BY LUAN]
24. Why was DataGenerator(42, 1, 1).Generate(13, 1) rejected in Week 1? How does Week 1.1 handle it?
    Answer: [TO BE COMPLETED BY LUAN]

## 7. Week 1 Final additions (ExperimentStats, Membership Evaluation, Part C)

Questions:

25. Classify the four queries of hand-trace Part C (ant, bee, atn, fox) as TP, TN, FP or FN. Explain each.
    Answer: [TO BE COMPLETED BY LUAN]
26. Why is the FPR denominator FP + TN? What number would you get by dividing FP by all queries in Part C, and why is that not the FPR?
    Answer: [TO BE COMPLETED BY LUAN]
27. Why must the ground truth come from the dataset and not from the Bloom filter?
    Answer: [TO BE COMPLETED BY LUAN]
28. Why does Getfalsepositiverate() return std::optional? Why is N/A better than 0% when there are no non-members?
    Answer: [TO BE COMPLETED BY LUAN]
29. In the toy evaluation (m = 11, 100 members) the FPR was 100%. Explain with the fill ratio.
    Answer: [TO BE COMPLETED BY LUAN]
30. Why is 0 false positives out of 100 non-members not proof that the FPR is 0?
    Answer: [TO BE COMPLETED BY LUAN]
31. Why does Membership Evaluation use n = number of members, not the insert-call count, for the theoretical FPR?
    Answer: [TO BE COMPLETED BY LUAN]
32. How does T45 check the counters without trusting Evaluatemembership() alone? Design one more regression test of your own.
    Answer: [TO BE COMPLETED BY LUAN]

## Student declaration

I have read and can explain the parts listed under my name. My answers above are my own words.

Signature: [TO BE COMPLETED BY LUAN]   Date: [TO BE COMPLETED BY LUAN]
