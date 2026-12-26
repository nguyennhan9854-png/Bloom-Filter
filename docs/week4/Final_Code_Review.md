# Week 4: Final code review

Reviewer: Claude (AI), 2026-12-26. Code reviewed: commit 8cde18d (submitted Week 3). The files in src/, include/, tests/ and CMakeLists.txt were not changed in Week 4, so the review applies to the final Week 4 code as well. Tools: reading the code, GCC 13.3 -fanalyzer, clang-tidy 18 (bugprone, clang-analyzer), the sanitizer runs (docs/week4/Sanitizer_Verification.md) and the regression runs (docs/week4/Final_Test_Report.md). Raw tool output: results/week4/static_analysis.txt.

Result: no new defect was found. No code was changed. The review items are listed so that the students can explain them; no problem was invented.

## 1. Checked items

| Area | What was checked | Result |
|---|---|---|
| Invalid m, k | m = 0, k = 0, m > SIZE_MAX / 2, null hash function throw std::invalid_argument before allocation (BloomFilter.cpp lines 35 to 47) | OK (tests T02, T03, T31, T32) |
| Modulo by zero | Every % Bitcount runs after m > 0 is checked; Wilson interval and Optimalhashcount throw for 0 trials or n = 0 | OK |
| Index out of bounds | Start = H1 % m and Step = H2 % m are < m; Index = (Index + Step) % m stays < m | OK |
| Integer overflow | Index + Step < 2m <= SIZE_MAX because m <= SIZE_MAX / 2; no i * Step product is formed; DataGenerator checks member + non-member overflow and saturates its capacity count | OK |
| Unsigned arithmetic in hashes | FNV-1a, DJB2 and fmix64 use std::uint64_t, so wrap-around is defined behaviour | OK |
| Step = 0 | Changed to 1 (BloomFilter.cpp line 66), so the k positions never all repeat the start position | OK (T18, T57) |
| Early exit | Inspectquery counts the probe before reading the bit and returns at the first 0 bit; members always read k bits | OK (T42 to T44, probe counts in CSV) |
| Queries do not change the filter | Inspectquery and Mightcontain are const | OK |
| Reset | Clear() empties the bits and counters and keeps m, k and the strategy | OK (T26, T55, T76) |
| FPR, FNR | Return std::optional; a zero denominator gives "undefined", not 0% | OK (T52) |
| Empty, missing, invalid file | Loadwordlist: runtime_error for a missing file, invalid_argument when no valid word; bloom_week3 and console print a message and continue or exit with code 2 | OK (T73, input error checks) |
| Duplicate input | Loadwordlist keeps the first copy; Splitwords works on distinct words, so members and non-members are disjoint | OK (T72, T78) |
| Shuffle | Fisher-Yates over i = n down to 2 with j = Rng() % i and swap(All[i - 1], All[j]); correct uniform form. Modulo bias is below i / 2^64, negligible; % is used on purpose for portability | OK |
| Determinism | Same seed gives the same data on Linux (Python check) and the experiment repeats a run to check equal counts | OK |
| Resource management | Only standard containers and std::unique_ptr; LeakSanitizer reports no leak | OK |
| Exit codes | bloom_tests nonzero on a failed test; bloom_week3 0 / 1 / 2 / 3 as documented | OK |
| Compiler warnings | -Wall -Wextra -Wpedantic -Wshadow: 0 warnings | OK |
| Portability | C++17 only; no platform-specific code in the core; binary file reading; Windows behaviour still to be shown by the Week 4 Windows run | open (student run) |

## 2. Static analysis findings (reviewed, no change needed)

| ID | Tool and place | Message | Assessment |
|---|---|---|---|
| CR-01 | clang-tidy, Experiment.cpp:135 | integer division in floating context | Intended: (m + 1) / 2 is the number of even indices 0..m-1. Not a defect. |
| CR-02 | clang-tidy, week3_experiments.cpp:100-101 | integer division in floating context | Intended: k / 2 and (k + 1) / 2 are the counts of even and odd probe steps in the parity model. Not a defect. |
| CR-03 | clang-tidy, main.cpp:170 and 235 | (double + 0.5) cast for rounding | Values are in [0, 1] times a small width, never negative, so this rounds correctly. Display only. Not a defect. |
| CR-04 | GCC -fanalyzer, many lines in main.cpp, HashFunctions.cpp, week3_experiments.cpp, test_bloom.cpp | "use of uninitialized value '<unknown>'" and "leak of std::vector" | All are on std::string and std::vector temporaries. GCC 13 documents C++ support of -fanalyzer as experimental and these are known false positives. ASan, UBSan and LSan runs over the same code report nothing. Not a defect. |

## 3. Complexity (checked against the code)

L is the length of the item string.

- Hashing one item: O(L) (FNV-1a and DJB2 read every character once; fmix64 and Toy are O(1) after that).
- Add: O(L + k) time, O(1) extra space.
- Mightcontain / Inspectquery: best case O(L + 1), worst case O(L + k) time, O(1) extra space.
- Gethashindices: O(L + k) time and O(k) space (used for display and analysis only).
- Bloom filter bit storage: O(m) bits (std::vector<bool>, about m / 8 bytes plus a small fixed overhead). This is the filter only; the program also holds the datasets (O(total characters)), the hash set used to remove duplicates while loading, and the CSV rows.
- Loadwordlist: O(total characters) with expected O(1) set operations; Splitwords: O(N).

## 4. Known limits (not defects)

- Double hashing does not give k independent hash functions; Mixed removes the observed parity link only.
- Mixed fitted the theory better in the settings tested; this is not a proof for every dataset or every m.
- std::vector<bool> is used for simplicity; a packed std::vector<std::uint64_t> could be faster but is out of scope.
- Windows behaviour of the Week 3 code is still waiting for the student run (W4-R02).
