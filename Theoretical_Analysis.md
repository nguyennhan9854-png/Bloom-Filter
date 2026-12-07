# Theoretical Analysis (Week 1.1)

Owner for review: Phan Van Hai Luan.
Status: drafted with AI help (Claude), corrected in Week 1.1 after an independent review (ChatGPT). Luan must check every step and be able to derive it on paper.
Notation: "~=" means "approximately equal". "^" is a power. "mod" is the remainder.

## 1. Notation

- m: number of bits in the array.
- k: number of hash positions per item.
- n: number of distinct items inserted.
- L: length of an item string in bytes.

## 2. How the implementation computes the k positions

```
(h1, h2) = base hashes of the item
start = h1 mod m
step  = h2 mod m
if step == 0: step = 1
index(i) = (start + i * step) mod m,   i = 0 .. k-1
```

- When step was not adjusted, index(i) equals (h1 + i * h2) mod m.
- When h2 mod m = 0 and step is replaced by 1, index(i) = (start + i) mod m. This is NOT equal to (h1 + i * h2) mod m, which would give the same index k times.
- The code never computes i * step. It adds step to the previous index and takes mod m each time. All values stay below m, so nothing overflows.

## 3. Assumptions behind the formula

- A1. Uniform hashing: each of the k*n positions is equally likely to be any of the m bits.
- A2. Independence: all k*n positions are independent of each other, and of the k positions of the query item.
- A3. The n inserted items are distinct (duplicates add no new bits).

How our implementation can break them:

- Double hashing: the k positions of one item form an arithmetic progression from one pair (h1, h2). They are not independent.
- Repeated positions: the progression repeats after m / gcd(step, m) values. If k is larger than that, one item uses fewer than k distinct bits.
- Hash quality: the baseline hashes FNV-1a and DJB2 always have the same lowest bit. With an even m this breaks A1 badly (see Hash_Quality_Review.md).

## 4. Derivation of the false-positive rate

Step 1. One position misses a given bit with probability 1 - 1/m (A1).

Step 2. Insertion uses k*n positions. Using A2:

```
P(bit still 0 after n inserts) = (1 - 1/m)^(k*n)
```

This is the EXPECTED fraction of 0 bits. So the expected fraction of 1 bits is:

```
q = 1 - (1 - 1/m)^(k*n)
```

Step 3. A non-member is a false positive when all k of its bits are 1. If the k query positions were independent and each hit a 1 bit with probability q, then:

```
FPR ~= [ 1 - (1 - 1/m)^(k*n) ]^k
```

Step 4. Use (1 - 1/m)^m ~= e^(-1) for large m. Then (1 - 1/m)^(k*n) ~= e^(-k*n/m):

```
FPR ~= ( 1 - e^(-k*n/m) )^k
```

Both lines use "~=". Neither is exact.

## 5. Why expected occupancy does not give the exact FPR

- After the inserts, let X be the number of 1 bits. X is random.
- For a fixed filter with X ones, a query whose k positions are independent and uniform is a false positive with probability (X/m)^k.
- The true FPR is the average over filters: E[(X/m)^k].
- Step 3 instead uses (E[X]/m)^k.
- Because t^k is convex for k >= 1, Jensen's inequality gives E[(X/m)^k] >= (E[X]/m)^k. So the classic formula slightly underestimates.
- Bose and others (2008) studied this exactly. The difference is small when m is large and visible when m is tiny.
- Also, the k bits of the query are not independent of each other (they come from double hashing), which the formula ignores.

Small example (m = 10, k = 3, n = 2), formula values only:

- Step 3 form: 1 - 0.9^6 = 0.4686, cubed ~= 0.103.
- Step 4 form: 1 - e^(-0.6) = 0.4512, cubed ~= 0.092.

For m = 500,000 the two forms agree to 3 decimal places in percent.

## 6. Optimal k

Let f(k) = (1 - e^(-k*n/m))^k for fixed m and n. Minimize g(k) = ln f(k).

Step 1. Substitute p = e^(-k*n/m). Then k = -(m/n) * ln p, and:

```
g = k * ln(1 - p) = -(m/n) * ln(p) * ln(1 - p)
```

Step 2. Minimizing g means maximizing h(p) = ln(p) * ln(1 - p) for 0 < p < 1.

Step 3. Derivative:

```
h'(p) = ln(1 - p) / p  -  ln(p) / (1 - p)
```

Step 4. Set h'(p) = 0:

```
(1 - p) * ln(1 - p) = p * ln(p)
```

The function t * ln(t) takes this same value at t = p and t = 1 - p. On 0 < p < 1 the solution of interest is p = 1/2 (h is symmetric around 1/2 and its maximum is there; h tends to 0 at both ends).

Step 5. p = 1/2 means e^(-k*n/m) = 1/2, so:

```
k_opt = (m / n) * ln 2 ~= 0.693 * m / n
```

Step 6. At k_opt about half of the bits are 1, and FPR ~= (1/2)^k_opt ~= 0.6185^(m/n).

In practice k must be a whole number, so use the nearest integer and check both neighbours.

## 7. Complexity

Let L be the item length in bytes.

Hashing:

- FNV-1a and DJB2 each read the string once: O(L).

Before Week 1.1 (Week 1 version):

- add() and might_contain() called Gethashindices(), which built a vector of all k indices first.
- add(): O(L + k) time, O(k) auxiliary memory (heap allocation each call).
- might_contain(): O(L + k) time in every case, because all k indices were generated before checking. O(k) auxiliary memory.

After Week 1.1:

- Both operations hash once, then generate each index inside the loop.
- add(): O(L + k) time. O(1) auxiliary memory.
- might_contain(): worst case O(L + k) (all k bits are 1, or the first 0 is the last one). Best case O(L + 1) (the first index already hits a 0 bit). O(1) auxiliary memory.
- Gethashindices() still returns a vector, O(L + k) time and O(k) memory. It is used only for debugging, display and tests.

Other operations:

- Constructor: O(m) time to set m bits to 0.
- clear(): O(m) time.
- Getsetbitcount(), Getfillratio(): O(1), because a counter is kept.
- Getbitarraystring(): O(m), allowed only for m <= 128.

Time of add() and might_contain() does not depend on n.

## 8. Memory

Persistent memory (kept for the life of the filter):

- The bit array: m bits.
- A few fields: m, k, the hash function pointer, the set-bit counter, the insert counter.

Auxiliary memory (temporary, during one operation):

- Week 1: O(k) for the index vector in add() and might_contain().
- Week 1.1: O(1) (a few local variables).

Theoretical vs real memory:

- Theory says m bits. std::vector<bool> stores bits packed in machine words, so it uses about m/8 bytes, rounded up to a whole word.
- The vector also has its own small header (pointer and size).
- The heap allocator may reserve a bit more than requested and adds its own bookkeeping.
- The whole process also uses memory for the program code, the C++ runtime, the stack and the input data (for example the 50,000 words in Week 2).
- So the total memory of the running program is always larger than m/8 bytes. Week 2 should report the bit-array size separately from any measured process memory.

Example: m = 500,000 bits ~= 62.5 KB for the bit array alone.

## 9. Theoretical values for possible Week 2 settings (formula only)

These numbers are computed from the Step 4 formula with n = 50,000. They are not measurements.

- m = 250,000, k = 3: ~= 9.18%.
- m = 400,000, k = 5: ~= 2.17%.
- m = 500,000, k = 7: ~= 0.82%.
- m = 800,000, k = 11: ~= 0.046%.

Warning: with the baseline hash, even m values give much higher measured FPR. See Hash_Quality_Review.md. Use prime m or the mixed hash for the official experiment, and say which one in the report.
