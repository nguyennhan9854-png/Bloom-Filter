# Week 1 Development Notes - Nguyen Trong Nhan

Role: Core Algorithm and Console Application.

Important: the code described here was implemented by Claude (AI) on the team's request (AI_Usage_Log.md, entry 11). This file assigns responsibility for understanding, checking, changing and defending it. It is not evidence that Nhan wrote the code. Nhan must complete the checklist and the questions at the end personally.

## 1. Module responsibilities

- Bloom filter core: bit array, double hashing, Add(), Mightcontain(), Clear().
- QueryResult and Inspectquery(): membership query with probe counting.
- Early exit analysis.
- Query Trace in the console.
- Hash strategy selection (Standard, Mixed, Toy).
- BLOOM LAB console application.
- Complexity analysis of the membership query.

## 2. Relevant source files

- include/BloomFilter.h, src/BloomFilter.cpp
- include/HashFunctions.h, src/HashFunctions.cpp
- src/main.cpp

## 3. Important functions

- BloomFilter::Makeprobesequence(): hashes the item once, returns Start = h1 mod m and Step = h2 mod m (0 becomes 1).
- BloomFilter::Add(): sets k bits; counts only bits that change from 0 to 1.
- BloomFilter::Inspectquery(): checks bits in hash order, counts each probe, stops at the first 0 bit.
- BloomFilter::Mightcontain(): returns Inspectquery(Item).Possiblypresent. There is only one query algorithm.
- add() and might_contain(): wrappers with the names required by the project statement.
- BloomFilter(m, k, HashStrategy): builds a filter from a strategy. Gethashstrategy() reports it.
- Gethasher(), Getstrategyname(): map a strategy to its hash function and display name.
- main.cpp: Printdashboard(), Configurefilter(), Insertitem(), Checkitem() (Query Trace), Printbitarray(), Printstatistics(), Resetfilter(), Runhandtrace().

## 4. Algorithm explanation

QueryResult has two fields:

- Possiblypresent: the membership answer.
- Checkedbits: the number of probes actually made.

A struct is used because one query now produces two results. Returning a struct keeps the query read-only (const) and needs no extra memory.

Checkedbits counts probes, not distinct bits. With m = 10 and the toy hash, "fox" has indices [3, 8, 3]. After Add("fox") only 2 bits are set, but a query for "fox" makes 3 probes (test T51).

The counter is increased before the bit is read. So the probe that finds the 0 bit is counted too. A query that stops at the first bit reports Checkedbits = 1, not 0.

Early exit outcomes for k probes:

- Zero bit at probe p < k: negative, early exit YES, saved probes k - p.
- Zero bit at probe k (the last): negative, early exit NO, saved probes 0 (test T54).
- No zero bit: positive (possibly a false positive), Checkedbits = k, saved 0.

Hash strategy selection: the bits of a filter were placed by one hash function. If the hash function changed on the same bit array, an inserted item would be looked up at different positions and could return false: a false negative. So the console never changes the hash of an existing filter. Configure builds a new, empty filter after a warning. Reset (Clear) keeps m, k and the strategy (test T55).

Query Trace vs normal query: the trace also calls Gethashindices() to show all k positions. That allocates a vector and computes all k indices. This is display cost only. The real query cost is Inspectquery(), which stops early and uses O(1) extra memory.

## 5. Pseudocode

```
INSPECT_QUERY(x):
    (index, step) = PROBE_SEQUENCE(x)     (one hash call)
    result.Possiblypresent = false
    result.Checkedbits = 0
    repeat k times:
        result.Checkedbits = result.Checkedbits + 1
        if bit[index] == 0:
            return result                 (early exit)
        index = (index + step) mod m
    result.Possiblypresent = true
    return result

MIGHT_CONTAIN(x):
    return INSPECT_QUERY(x).Possiblypresent
```

## 6. Complexity of the membership query

- Hashing the string of length L: O(L), always paid.
- Best case: the first probe hits a 0 bit: O(L + 1).
- Worst case: all k bits are 1, or the 0 bit is the last probe: O(L + k).
- Auxiliary space: O(1) for Inspectquery(), Mightcontain() and Add().
- Gethashindices(): O(L + k) time and O(k) space; used for display and tests only.

## 7. Design decisions

- Mightcontain() calls Inspectquery() instead of having its own loop. One algorithm means the two can never disagree. The extra cost is one counter increment per probe.
- The hash strategy is stored in the filter, so the dashboard and Membership Evaluation always show the real strategy.
- A filter built with a function pointer that is not one of the three built-in hashes reports CUSTOM. BloomFilter(m, k, HashStrategy::CUSTOM) is rejected because there is no function for it.
- Getbit() is read-only and checks the index. It is used by the Query Trace (to show probed bit values) and by the density map for large arrays.
- Any answer other than y or yes counts as No, so data is never erased by accident. End of input also counts as No.
- No colors: the console stays readable on every Windows and Linux terminal.

## 8. Testing instructions

- Build: see README.md.
- Run build\bloom_tests.exe. The tests for this part are T42, T43, T44, T48, T49, T50, T51, T54, T55 (plus T01 to T41 for the core).
- Run build\bloom_demo.exe:
  - Option 2: insert cat and dog. Option 3: check cat, fox, sun, acb. Compare with results/week1_final_console_session.txt.
  - Option 1: choose m = 11, k = 3, strategy 3 (Toy). Insert ant and bee. Check aab (1 probe), fox (2 probes), aac (zero at the last probe), atn (false positive).
  - Option 7 and option 1 with existing data: check the warning and that "n" keeps the data.
  - Press Ctrl+Z then Enter (Windows) at any prompt: the program must exit cleanly.

## 9. Known limitations

- Windows: program and 55 tests run by Nhan on 2026-12-07 (report Figures 1 to 12). The full text log, compiler version and exit code are still to be saved.
- The Query Trace computes all k indices for display, so the trace itself is not O(1) extra space.
- The density map for large arrays reads every bit (O(m)); fine for the demo limit of 100 million bits, but slow at the top of that range.
- The toy strategy is for teaching only.

## 10. Checklist for Nhan (personal)

- [ ] Read BloomFilter.h/.cpp and HashFunctions.h/.cpp line by line. Mark any line you cannot explain.
- [ ] Draw the probe loop of Inspectquery() for "fox" in the m = 11 toy example on paper.
- [x] Build on Windows and run bloom_tests and bloom_demo (done 2026-12-07, screenshots in docs/evidence/windows).
- [ ] Save the full Windows test log as results/week1_final_test_results_windows.txt, with g++ --version and the exit code.
- [ ] Make one small change yourself (for example a new message in the Query Trace), rebuild, rerun all tests.
- [ ] Record your own verification and changes in AI_Usage_Log.md.
- [ ] Answer the questions below in Self_Explanation_Nhan.md.

## 11. Questions Nhan must answer personally

1. Why does Inspectquery() return a struct instead of a bool?
2. Why is Checkedbits increased before reading the bit? What would change if it were increased after?
3. Give an example where Checkedbits is larger than the number of distinct bits checked.
4. When is early exit YES, and when is a negative result reached with 0 saved probes?
5. Best and worst case time of Inspectquery()? Why is O(L) always paid?
6. Why must the filter be rebuilt when the hash strategy changes? Describe the false negative that would happen otherwise.
7. Why is the Query Trace output not the cost of a normal query?
8. Why does Mightcontain() reuse Inspectquery()? What is the cost?
