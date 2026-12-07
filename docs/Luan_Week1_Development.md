# Week 1 Development Notes - Phan Van Hai Luan

Role: Testing and Membership Analysis.

Important: the code described here was implemented by Claude (AI) on the team's request (AI_Usage_Log.md, entry 11). This file assigns responsibility for understanding, checking, changing and defending it. It is not evidence that Luan wrote the code. Luan must complete the checklist and the questions at the end personally.

## 1. Module responsibilities

- DataGenerator: reproducible, distinct, disjoint member and non-member sets.
- ExperimentStats: TP, TN, FP, FN counts and the FPR and FNR.
- Membership Evaluation: a small Week 1 experiment in the console.
- Actual and theoretical FPR.
- Hand-trace verification (Parts A, B and the new Part C).
- Automated testing and test evidence.
- Probability analysis.

## 2. Relevant source files

- include/DataGenerator.h, src/DataGenerator.cpp
- include/ExperimentStats.h, src/ExperimentStats.cpp
- tests/test_bloom.cpp
- tools/independent_hashes.py, tools/hash_diagnostic.cpp
- src/main.cpp: Membershipevaluation(), Runhandtrace() Part C

## 3. Important functions

- ExperimentStats::Recordresult(Actualmembership, Predictedmembership): adds one query to TP, TN, FP or FN.
- Getfalsepositiverate(): FP / (FP + TN). Returns no value when FP + TN = 0.
- Getfalsenegativerate(): FN / (FN + TP). Returns no value when FN + TP = 0.
- Gettotalqueries(), Getmemberqueries(), Getnonmemberqueries(), Reset().
- Evaluatemembership(Filter, Data): queries all members (actual = true) and non-members (actual = false). It only reads the filter.
- Theoreticalfalsepositiverate(m, k, n): (1 - e^(-k*n/m))^k.
- DataGenerator::Generate(), Isvaliddataset().

## 4. Algorithm explanation

Classification (actual = ground truth, predicted = filter answer):

- actual true, predicted true: TP.
- actual false, predicted false: TN.
- actual false, predicted true: FP.
- actual true, predicted false: FN. Must be 0 for a correct Bloom filter.

Ground truth must come from the known dataset, never from the filter. If the filter decided what counts as a member, every answer would look correct and FP could never be measured.

Why the FPR denominator is FP + TN: the FPR is the probability that a NON-member is reported as possibly present. Only non-member queries can be false positives, so only they belong in the denominator. Dividing by all queries (TP + TN + FP + FN) gives a different number (an overall error share) that changes with the number of members queried.

Undefined rates: with no non-member queries, FP + TN = 0 and the FPR is undefined. The code returns an empty std::optional and the console prints N/A. It must not print 0%, because 0% would claim "no false positives were seen" when nothing was tested (tests T46, T52).

Membership Evaluation uses its own filter with the current m, k and strategy. The user's main filter is never changed.

Theoretical FPR uses n = number of members, because DataGenerator guarantees distinct members. Insert calls are not used for n, because repeated items would be counted twice.

## 5. Pseudocode

```
RECORD_RESULT(actual, predicted):
    if actual and predicted:         TP = TP + 1
    else if not actual and not predicted: TN = TN + 1
    else if not actual and predicted:     FP = FP + 1
    else:                            FN = FN + 1

FALSE_POSITIVE_RATE():
    if FP + TN == 0: return UNDEFINED
    return FP / (FP + TN)

EVALUATE_MEMBERSHIP(filter, members, nonmembers):
    stats = empty
    for each w in members:    RECORD_RESULT(true,  filter.MIGHT_CONTAIN(w))
    for each w in nonmembers: RECORD_RESULT(false, filter.MIGHT_CONTAIN(w))
    return stats
```

## 6. Design decisions

- std::optional<double> for the rates makes "undefined" impossible to ignore by accident.
- Evaluatemembership() takes a const filter, so it cannot change the bits.
- The evaluation is limited to 20,000 members and 20,000 non-members in the console. It is a module check, not the Week 2 benchmark.
- The console asks for counts and a seed; pressing Enter selects 100, 100 and seed 42.

## 7. Real results recorded on 2026-12-07 (Linux, one seed each)

From results/week1_final_console_session.txt:

- Toy, m = 11, k = 3, 100 + 100 words: all 11 bits set, TP 100, FP 100, TN 0, FN 0, FPR 100%. The filter is saturated.
- Mixed, m = 1000, k = 5, 100 + 100 words (seed 42): TP 100, TN 100, FP 0, FN 0, FPR 0.00%, theory ~0.943%.
- Standard, m = 100003, k = 7, 5000 + 5000 words (seed 7): TP 5000, TN 4999, FP 1, FN 0, FPR 0.02%, theory ~0.020%.

These are single small runs to check the module. Observed 0 FP with 100 non-members does not mean the FPR is 0.

## 8. Tests for this part

- Week 1 Final: T45 counters, T46 empty non-member set, T47 new hand trace, T52 zero denominators, T53 record and reset.
- Shared with Nhan: T42 to T44, T48 to T51, T54, T55.
- All 55 tests passed on 2026-12-07 (results/week1_final_test_results.txt). T01 to T41 output is identical to Week 1.1.

How the tests were designed:

- Each new test covers one behavior and gives expected and actual values.
- Expected values come from independent calculation (Python script or hand calculation), not from running the C++ code first.
- A mutation check was run: changing one expected probe count made the program report FAIL and exit with code 1. The change was not kept.

## 9. Testing instructions

- Run build\bloom_tests.exe and check the summary and exit code.
- Run python tools\independent_hashes.py (exit code 0 = all checks pass).
- Run bloom_demo option 8 three times with Standard, Mixed and Toy filters.
- Redo hand-trace Part C on paper (docs/Hand_Trace.md).

## 10. Known limitations

- One seed per run; no confidence intervals (planned for Week 3).
- The theoretical formula is an approximation (see Theoretical_Analysis.md).
- Windows: run on Nhan's PC only (report Figures 1 to 12). Luan has not yet run it on his own machine.

## 11. Checklist for Luan (personal)

- [ ] Read ExperimentStats.h/.cpp and DataGenerator.h/.cpp line by line.
- [ ] Redo hand-trace Part C on paper and photograph it.
- [ ] Run bloom_tests on Windows and save your own output.
- [ ] Break one new test on purpose, see FAIL and exit code 1, then undo it.
- [ ] Record your own verification in AI_Usage_Log.md.
- [ ] Answer the questions below in Self_Explanation_Luan.md.

## 12. Questions Luan must answer personally

1. Classify each query of hand-trace Part C as TP, TN, FP or FN and explain why.
2. Why is the FPR denominator FP + TN and not the total number of queries?
3. Why must ground truth come from the dataset and not from the filter?
4. Why does the program print N/A instead of 0% when there are no non-members?
5. Derive the theoretical FPR formula and say which assumptions it needs.
6. Why can a standard Bloom filter never produce a false negative?
7. Explain how T45 checks the counters without trusting Evaluatemembership() alone.
8. Why is 0 false positives out of 100 non-members not proof that the FPR is 0?
