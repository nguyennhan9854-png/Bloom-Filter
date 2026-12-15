# Week 1 Self-Explanation Worksheet – Nguyen Trong Nhan

**Student:** Nguyen Trong Nhan

**Student ID:** 25110047

**Role:** Core Algorithm (BloomFilter, HashFunctions, demo).

**Project:** Bloom Filter

## 1. Bloom filter design

### Question 1. In one or two sentences, what problem does a Bloom filter solve better than a hash set?

**Answer:**

A Bloom Filter performs approximate membership checking using much less memory than a hash set because it stores bits instead of the original elements.

The trade-off is that it allows false positives, but it does not produce false negatives under normal operation.

### Question 2. What exactly is stored inside our BloomFilter object? List the member variables and say what each is for.

**Answer:**

Our BloomFilter class contains seven private member variables.

| Member variable | Purpose |
|---|---|
| Bitcount | Stores the bit-array size m. |
| Hashcount | Stores the number of hash positions k. |
| Hasher | Stores the function pointer used to generate two base hashes. |
| Strategy | Identifies the current hash strategy: STANDARD, MIXED, TOY or CUSTOM. |
| Bits | Stores the packed bit array using std::vector<bool>. |
| Setbitcount | Counts the number of bits currently set to 1. |
| Insertcount | Counts the number of Add() calls, including duplicate insertions. |

The Bloom Filter does not store the original strings.

Source: include/BloomFilter.h.

## 2. Bit-array storage

### Question 3. How many bytes does m = 500,000 need with std::vector<bool>? With std::vector<int>?

**Answer:**

For std::vector<bool>, the theoretical storage requirement is:

500,000 / 8 = 62,500 bytes.

However, actual allocated storage depends on the standard library implementation and its storage block size.

| Environment | Storage block | Bit-array storage |
|---|---:|---:|
| Theoretical | — | 62,500 bytes |
| Windows (MinGW) | 32 bits | 62,500 bytes |
| Linux | 64 bits | 62,504 bytes |

For std::vector<int>, assuming a 4-byte integer:

500,000 × 4 = 2,000,000 bytes.

An integer array requires 32 times more theoretical element storage than a packed bit array.

These measurements exclude vector metadata and other runtime memory.

### Question 4. Why do we keep setBitCount_ as a counter instead of counting ones every time? When does it increase?

**Answer:**

Counting all the bits set to 1 every time would require scanning the entire bit array, which takes O(m) time.

Our implementation maintains a counter named Setbitcount, allowing the number of set bits to be obtained in O(1) time.

The counter increases only when a bit changes from 0 to 1.

```cpp
if (!Bits[Index]) {
    Bits[Index] = true;
    ++Setbitcount;
}
```

If the bit is already 1, the counter does not increase.

Clear() resets Setbitcount to zero.

The name setBitCount_ in the original question refers to Setbitcount in the current implementation.

### Question 5. Why can no outside code change the bits? Which C++ features make sure of this?

**Answer:**

The Bits member is declared private, so outside code cannot access or modify it directly.

The public inspection functions are const member functions.

For example:

```cpp
bool Getbit(std::size_t Index) const;
```

Getbit() returns a bool value rather than a reference to the original bit.

Therefore, callers cannot use its return value to modify the bit array.

The main C++ features used are:

- Encapsulation through private members.
- Const member functions.
- Returning values instead of mutable references.

Normal bit modifications are controlled by Add() and Clear().

## 3. Hash function choices

### Question 6. Write the FNV-1a loop and the DJB2 loop in your own pseudocode.

**Answer:**

**FNV-1a 64-bit pseudocode:**

```text
FNV1A64(text):
    hash = 14695981039346656037
    prime = 1099511628211

    for each unsigned byte in text:
        hash = hash XOR byte
        hash = hash * prime
        hash = hash mod 2^64

    return hash
```

FNV-1a performs XOR before multiplication.

**DJB2 64-bit pseudocode:**

```text
DJB2_64(text):
    hash = 5381

    for each unsigned byte in text:
        hash = hash * 33 + byte
        hash = hash mod 2^64

    return hash
```

Both functions process every byte of the input string and have O(L) time complexity.

Our project also supports three built-in hash strategies:

**Standard:**

```text
h1 = FNV1A64(text)
h2 = DJB2_64(text)
```

**Mixed:**

```text
h1 = Mix64(FNV1A64(text))
h2 = Mix64(DJB2_64(text))
```

Mix64 applies additional XOR, shift and multiplication operations to improve hash-bit distribution.

**Toy:**

```text
h1 = sum of all byte values
h2 = 1 + (first byte mod 7)
```

For an empty string, the Toy hash uses h2 = 1.

The Toy strategy is used for educational hand-trace examples, not realistic performance experiments.

Source: src/HashFunctions.cpp.

### Question 7. Compute Djb2_64("ab") by hand. Show each step.

**Answer:**

The DJB2 formula is:

h = h × 33 + byte.

Initial hash:

h = 5381.

ASCII values:

'a' = 97.

'b' = 98.

**Step 1: Process 'a'.**

h = 5381 × 33 + 97

= 177573 + 97

= 177670.

**Step 2: Process 'b'.**

h = 177670 × 33 + 98

= 5863110 + 98

= 5863208.

Final result:

Djb2_64("ab") = 5863208.

No 64-bit overflow occurs in this example.

### Question 8. Why must the hash be deterministic? What would break if add() and might_contain() got different hashes for the same word?

**Answer:**

A deterministic hash produces the same output whenever it receives the same input.

Add() and Mightcontain() must generate the same hash positions for the same word.

If the hash values changed between insertion and querying, Mightcontain() could check different positions.

One of those positions might contain 0, causing the filter to reject an inserted word.

This would produce a false negative and violate the main correctness property of a Bloom Filter.

### Question 9. Why do the loops use unsigned char instead of char?

**Answer:**

The char type may be signed or unsigned depending on the compiler and platform.

If char is signed, byte values from 128 to 255 may be interpreted as negative numbers.

Using unsigned char ensures that each byte is interpreted correctly as a value from 0 to 255 on our target platforms.

This is important when processing non-ASCII bytes, including UTF-8 encoded text.

It also improves consistency between different compiler environments.

Our test suite includes non-ASCII byte verification in T39.

### Question 10. Why is overflow safe here, but would be a problem with signed int?

**Answer:**

Our hash functions use std::uint64_t, an unsigned 64-bit integer type.

Unsigned arithmetic wraps around modulo 2^64 when the result exceeds its representable range.

This behavior is defined by C++ and is intentional in our hash functions.

However, signed integer overflow causes undefined behavior.

Using signed integers could therefore produce unreliable results or allow the compiler to make incorrect assumptions about the intended arithmetic.

Using unsigned 64-bit arithmetic makes the hash operations consistent with their mathematical definitions.

## 4. Double hashing

### Question 11. Why are two base hashes enough? Why not compute k separate hashes?

**Answer:**

Double hashing generates k hash positions from two base hash values.

The mathematical formula is:

Index(i) = (h1 + i × h2) mod m.

Our implementation first calculates:

Start = h1 mod m.

Step = h2 mod m.

If Step is zero, it is changed to 1.

The remaining positions are generated using:

Index = (Index + Step) mod m.

Computing k separate hash functions would normally require processing the string k times, giving O(kL) hashing work.

Double hashing calculates two base hashes, which takes O(L), and generates the k positions in O(k).

Therefore, the total time is O(L + k).

The positions are not completely independent, but double hashing can provide good performance with suitable base hashes.

### Question 12. What is the purpose of "mod m"?

**Answer:**

The modulo operation converts a potentially large hash value into a valid index of the bit array.

For a bit array containing m bits:

0 ≤ index < m.

For example:

h1 = 333.

m = 10.

Start = 333 mod 10 = 3.

The modulo operation ensures that the program accesses a valid bit position.

### Question 13. What happens if step is 0? Show it with an example.

**Answer:**

If Step equals zero, every generated hash position will be the same.

For example, consider the special hasher used in test T18:

h1 = 3.

h2 = 20.

m = 10.

k = 3.

Start = 3 mod 10 = 3.

Step = 20 mod 10 = 0.

Without correction, the generated positions would be:

[3, 3, 3].

This means that only one distinct bit is used instead of three.

Our Makeprobesequence() function changes a zero step to 1.

```cpp
if (Sequence.Step == 0) {
    Sequence.Step = 1;
}
```

The corrected positions become:

[3, 4, 5].

This prevents the sequence from immediately repeating the same position when m is greater than 1.

### Question 14. In the hand trace, "fox" gets indices 3, 8, 3. Explain why. With a prime m, when are the k indices guaranteed to be distinct?

**Answer:**

The Toy hash configuration in Part A is:

m = 10.

k = 3.

ASCII values:

f = 102.

o = 111.

x = 120.

Calculate the base hashes:

h1 = 102 + 111 + 120 = 333.

h2 = 1 + (102 mod 7)

= 1 + 4

= 5.

Therefore:

Start = 333 mod 10 = 3.

Step = 5 mod 10 = 5.

The generated positions are:

Index(0) = 3.

Index(1) = (3 + 5) mod 10 = 8.

Index(2) = (8 + 5) mod 10 = 3.

Final positions:

[3, 8, 3].

The period of a double-hashing sequence is:

Period = m / gcd(Step, m).

In this example:

Period = 10 / gcd(5, 10)

= 10 / 5

= 2.

Therefore, the sequence repeats after two distinct positions.

If m is prime and:

1 ≤ Step ≤ m − 1,

then:

gcd(Step, m) = 1.

The period becomes m.

Thus, all k positions are distinct as long as k ≤ m.

### Question 15. Why is the code written as index = (index + step) % m, instead of (h1 + i * h2) % m directly?

**Answer:**

The expression i × h2 may produce a very large integer and overflow before the modulo operation is applied.

This could produce a different result from the intended mathematical formula.

Our implementation generates positions incrementally:

```cpp
Index = (Index + Sequence.Step) % Bitcount;
```

This avoids computing the large multiplication.

The constructor also rejects bit-array sizes greater than SIZE_MAX / 2 to prevent overflow during the addition.

For m greater than 1, both Index and Step remain below m.

The incremental calculation produces the intended sequence:

Index(i) = (Start + i × Step) mod m.

When the original step is zero, the corrected sequence uses Step = 1.

### Question 16. What happens when two different words get the same index? When two words get all the same indices?

**Answer:**

When two different words share one hash position, they share the same bit.

If the bit is already 1, inserting the second word does not increase Setbitcount for that position.

This is normal Bloom Filter behavior.

However, if two different words generate all the same hash positions, the filter cannot distinguish them.

For example, in Hand Trace Part C:

"ant" produces [4, 0, 7].

"atn" also produces [4, 0, 7].

After inserting "ant", a query for "atn" returns possibly present even if "atn" was never inserted.

This produces a false positive.

## 5. add()

### Question 17. Write add() in pseudocode.

**Answer:**

```text
ADD(item):
    (start, step) = Makeprobesequence(item)

    index = start

    repeat k times:
        if Bits[index] == 0:
            Bits[index] = 1
            Setbitcount = Setbitcount + 1

        index = (index + step) mod m

    Insertcount = Insertcount + 1
```

The function calculates the base hashes, generates k positions and sets the corresponding bits to 1.

Setbitcount increases only when a bit changes from 0 to 1.

Insertcount increases once for every Add() call.

The lowercase add() function required by the project statement is a wrapper around Add().

Source: src/BloomFilter.cpp.

### Question 18. Why does adding the same word twice not break the filter?

**Answer:**

The hash functions are deterministic.

Therefore, adding the same word twice generates the same hash positions.

During the first insertion, the corresponding bits are set to 1.

During the second insertion, those bits are already 1 and remain unchanged.

Setbitcount does not increase because no additional bits are set.

However, Insertcount increases because it counts the number of insertion calls rather than distinct words.

The membership result remains correct.

## 6. might_contain()

### Question 19. Write might_contain() in pseudocode.

**Answer:**

In our current implementation, Mightcontain() uses Inspectquery().

```text
INSPECT_QUERY(item):
    (start, step) = Makeprobesequence(item)

    index = start

    result.Possiblypresent = false
    result.Checkedbits = 0

    repeat k times:
        result.Checkedbits = result.Checkedbits + 1

        if Bits[index] == 0:
            return result

        index = (index + step) mod m

    result.Possiblypresent = true

    return result
```

The membership function is:

```text
MIGHT_CONTAIN(item):
    return INSPECT_QUERY(item).Possiblypresent
```

The lowercase might_contain() function is a wrapper around Mightcontain().

The algorithm stops immediately when it finds a zero bit.

### Question 20. Why can it return false right away at the first 0 bit?

**Answer:**

When an element is inserted, all its hash positions are set to 1.

During normal operation, these bits are never changed back to 0 by Add() or membership queries.

If a query finds a zero bit at any required position, the element cannot have been inserted into the current filter.

Checking the remaining positions cannot change this conclusion.

Therefore, the function can immediately return false.

This optimization is called Early Exit.

It reduces the number of probes required for many non-member queries.

### Question 21. Why is "true" only "possibly present"? Why does the demo never print "DEFINITELY PRESENT"?

**Answer:**

A true result means that all k checked bits contain 1.

However, those bits may have been set by different inserted elements.

A non-member can therefore have all its required bits set to 1 even though it was never inserted.

For example, in Part C, "atn" returns true because it shares all its hash positions with "ant".

Therefore, true means possibly present rather than definitely present.

The demo correctly uses two possible messages:

- POSSIBLY PRESENT.
- DEFINITELY NOT PRESENT.

Printing DEFINITELY PRESENT would incorrectly ignore the possibility of false positives.

### Question 22. Prove in your own words that an inserted word can never give a false negative.

**Answer:**

Suppose an element x is inserted into the Bloom Filter.

First, Add(x) calculates its k hash positions and sets all corresponding bits to 1.

Second, subsequent insertions can only set additional bits to 1. They do not change existing 1 bits back to 0.

Third, Mightcontain(x) uses the same deterministic hash functions and the same configuration, so it calculates exactly the same k positions.

All these positions must still contain 1.

Therefore, the query returns true.

An inserted element cannot produce a false negative as long as the filter has not been cleared or corrupted and the hash function, m and k remain unchanged.

The Week 2 experimental records also report zero false negatives.

## 7. Time and space complexity

### Question 23. Give the time of add(), might_contain(), and the constructor, using L (string length), k and m.

**Answer:**

L is the length of the input string in bytes.

k is the number of hash positions.

m is the bit-array size.

| Operation | Time complexity |
|---|---|
| Constructor | O(m) |
| Add() | O(L + k) |
| Mightcontain() – best case | O(L + 1) |
| Mightcontain() – worst case | O(L + k) |
| Inspectquery() – best case | O(L + 1) |
| Inspectquery() – worst case | O(L + k) |
| Gethashindices() | O(L + k) |

The constructor allocates and initializes the bit array.

Add() processes the input string and generates k hash positions.

Mightcontain() also processes the input string, but it can stop at the first zero bit.

The worst case occurs when all k probes must be performed.

The main bit array requires O(m) bits.

After the Week 1.1 optimization, Add(), Inspectquery() and Mightcontain() use O(1) auxiliary memory.

### Question 24. Does the time of add() depend on n (number of items already added)? Why?

**Answer:**

No.

Add() does not search or iterate through previously inserted elements.

It calculates the base hashes of the current input and processes exactly k hash positions.

Therefore, its algorithmic time complexity is:

O(L + k).

For fixed L and k, the complexity does not depend directly on n.

However, increasing n generally increases the fill ratio and the false-positive probability.

It may also affect practical execution times, but it does not change the asymptotic complexity of Add().

## 8. Limitations

### Question 25. Why can a standard Bloom filter not delete items safely?

**Answer:**

Different elements may share the same bit positions.

If an element is deleted by changing its corresponding bits from 1 to 0, those bits may also belong to other elements.

For example:

Element A uses positions [2, 4, 6].

Element B uses positions [4, 7, 9].

If A is deleted by clearing positions 2, 4 and 6, position 4 also becomes 0 for B.

A later query for B could incorrectly return false.

This would produce a false negative.

Therefore, a standard Bloom Filter cannot safely delete individual elements.

A Counting Bloom Filter is one possible solution because it uses counters instead of single bits.

### Question 26. Pick one limitation and explain how you would fix it in a later week.

**Answer:**

One important limitation of our original implementation is the parity correlation between FNV-1a and DJB2.

When m is even, the correlation can produce an uneven distribution of hash positions and increase the false-positive rate.

Our project addresses this problem using two approaches.

**Approach 1: Use a prime bit-array size.**

Choosing a prime m removes the even-modulus parity problem and prevents repeated positions within one sequence when k ≤ m.

**Approach 2: Use the Mixed hash strategy.**

The Mixed strategy applies Mix64 to both base hashes to improve their bit distribution.

The Week 2 E07 experimental comparison reported approximately:

| Configuration | FPR |
|---|---:|
| Standard, m = 500,000 | 2.132% |
| Mixed, m = 500,000 | 0.840% |
| Standard, prime m = 500,009 | 0.812% |
| Theoretical FPR, original configuration | 0.819% |

The results show that both approaches substantially reduce the observed parity-related problem in this experiment.

The Mixed strategy is useful because it improves distribution without requiring the user to select a prime m.

Neither approach guarantees perfectly independent hash positions.

## 9. Week 1.1 additions

### Question 27. Why do add() and might_contain() no longer call Gethashindices()? What is their auxiliary memory now?

**Answer:**

The original approach generated all k positions and stored them in a temporary vector using Gethashindices().

This required O(k) auxiliary memory and additional vector allocation.

After the Week 1.1 optimization, Add() and Inspectquery() use Makeprobesequence() to obtain Start and Step.

They generate each position directly inside the loop.

```cpp
Index = (Index + Sequence.Step) % Bitcount;
```

Only a fixed number of local variables are required.

Therefore, their auxiliary memory is now O(1).

The new query implementation can also stop without generating the remaining positions after encountering a zero bit.

Gethashindices() is still available for debugging, display and testing.

### Question 28. Prove in your own words that the lowest bits of FNV-1a and DJB2 are always equal.

**Answer:**

The lowest bit of an integer represents its parity.

An even number has a lowest bit of 0.

An odd number has a lowest bit of 1.

For FNV-1a:

h = (h XOR byte) × 1099511628211.

The FNV prime is odd, so multiplication by this value does not change parity.

Therefore, the new lowest bit is:

LowestBit(h) XOR LowestBit(byte).

For DJB2:

h = h × 33 + byte.

The number 33 is odd, so multiplication by 33 does not change parity.

Addition modulo 2 is equivalent to XOR.

Therefore, the new lowest bit is also:

LowestBit(h) XOR LowestBit(byte).

The initial FNV-1a value is:

14695981039346656037.

The initial DJB2 value is:

5381.

Both initial values are odd.

The two hash functions start with the same lowest bit and apply the same parity update for every input byte.

Therefore, their lowest bits are always equal for the same input string.

This also remains true under unsigned 64-bit overflow because 2^64 is even.

The behavior is verified by test T40.

### Question 29. Why does a prime m remove the parity problem? What does a prime m still NOT guarantee?

**Answer:**

When m is even, the operation x mod m preserves the parity of x.

Because FNV-1a and DJB2 have equal lowest bits, Start and Step normally have the same parity before the zero-step correction.

If both are even, all generated positions remain even.

If both are odd, the generated positions alternate between odd and even.

This produces an imbalance in the use of even and odd bit positions.

When m is an odd prime, the modulo operation does not necessarily preserve the original parity because the quotient can be odd or even.

Therefore, the direct parity relationship is broken.

A prime m also ensures that a nonzero step has a period of m, so the positions within one sequence do not repeat when k ≤ m.

However, a prime m does not guarantee:

- Completely independent base hashes.
- Perfectly uniform hash distribution.
- Zero false positives.
- No collisions between different elements.

It removes the specific even-modulus parity mechanism but does not solve every possible hashing weakness.

## 10. Week 1 Final additions (QueryResult, Query Trace, hash strategy)

### Question 30. Why does Inspectquery() return a QueryResult struct instead of a bool?

**Answer:**

A normal bool return value provides only the membership prediction.

Our Inspectquery() function also needs to report the number of probes performed.

Therefore, it returns a QueryResult structure containing two fields.

```cpp
struct QueryResult {
    bool Possiblypresent = false;
    std::size_t Checkedbits = 0;
};
```

Possiblypresent stores the membership result.

Checkedbits stores the number of probes actually performed, including the probe that finds a zero bit.

The structure supports Query Trace, Early Exit analysis, experimental statistics and automated testing.

It requires only O(1) auxiliary memory and does not require a dynamic allocation.

### Question 31. In Inspectquery(), Checkedbits is increased before the bit is read. Why? What would the trace show for "aab" (toy, m = 11) if it were increased after?

**Answer:**

Checkedbits must count every probe, including the probe that finds a zero bit.

Our implementation increases the counter before checking the bit:

```cpp
++Result.Checkedbits;

if (!Bits[Index]) {
    return Result;
}
```

For the Toy filter with m = 11 and k = 3, after inserting "ant" and "bee", the final bit array is:

10011101000.

For the query "aab":

h1 = 97 + 97 + 98 = 292.

h2 = 1 + (97 mod 7) = 7.

Start = 292 mod 11 = 6.

Step = 7.

The generated positions are:

[6, 2, 9].

The first position, bit 6, contains 0.

Therefore, the correct query result is:

| Measurement | Result |
|---|---|
| Possiblypresent | false |
| Checkedbits | 1 |
| Early Exit | YES |
| Saved probes | 2 |

If Checkedbits were increased only after passing the zero-bit check, the function would return before increasing it.

The incorrect result would be Checkedbits = 0 even though one bit was actually checked.

### Question 32. Trace Inspectquery("fox") on the m = 11 toy filter with ant and bee inserted. List each probe, the bit value, and why the loop stops.

**Answer:**

Configuration:

m = 11.

k = 3.

Inserted elements:

"ant" and "bee".

Final bit array:

10011101000.

The set-bit positions are:

[0, 3, 4, 5, 7].

For "fox":

f = 102.

o = 111.

x = 120.

Calculate the base hashes:

h1 = 102 + 111 + 120 = 333.

h2 = 1 + (102 mod 7)

= 1 + 4

= 5.

Start = 333 mod 11 = 3.

Step = 5 mod 11 = 5.

The generated positions are:

Index(0) = 3.

Index(1) = (3 + 5) mod 11 = 8.

Index(2) = (8 + 5) mod 11 = 2.

Full sequence:

[3, 8, 2].

**Actual query execution:**

| Probe | Index | Bit value | Action |
|---:|---:|---|---|
| 1 | 3 | 1 | Continue |
| 2 | 8 | 0 | Return false |
| 3 | 2 | Not checked | Skipped |

The loop stops at the second probe because bit 8 is zero.

Final result:

Possiblypresent = false.

Checkedbits = 2.

Maximum probes = 3.

Saved probes = 3 − 2 = 1.

Early Exit = YES.

Classification = True Negative.

The result matches Hand Trace Part C.

### Question 33. Give the best and worst case time of Inspectquery(). Why does early exit not save the O(L) hashing cost?

**Answer:**

The best case occurs when the first checked bit is 0.

Time complexity:

O(L + 1).

The worst case occurs when all k bits must be checked, either because the result is positive or the first zero bit occurs at the last probe.

Time complexity:

O(L + k).

The hashing cost O(L) is always required because the program must process the complete input string to calculate the base hashes.

Only after calculating Start and Step can it begin checking bits.

Therefore, Early Exit saves hash-position probes but does not remove the initial hashing cost.

### Question 34. "aac" is rejected at the last probe. Is that an early exit? How many probes were saved?

**Answer:**

Using the same Toy filter:

m = 11.

k = 3.

Final bit array:

10011101000.

For "aac":

h1 = 97 + 97 + 99 = 293.

h2 = 1 + (97 mod 7) = 7.

Start = 293 mod 11 = 7.

Step = 7.

Generated positions:

[7, 3, 10].

Query execution:

| Probe | Index | Bit value |
|---:|---:|---:|
| 1 | 7 | 1 |
| 2 | 3 | 1 |
| 3 | 10 | 0 |

The function returns false at the third probe.

However, all k probes have already been performed.

Saved probes = k − Checkedbits

= 3 − 3

= 0.

Therefore, the demo reports:

Early Exit = NO (zero bit at the last probe).

Although the query correctly rejects the element, no probes are saved.

This behavior is verified by T54.

### Question 35. Why must the filter be reset or rebuilt when the hash strategy changes? Describe the false negative that could happen otherwise.

**Answer:**

The existing bits were set using the previous hash strategy.

Changing the strategy may generate completely different positions for the same element.

For example, suppose a word was inserted using the Standard strategy and its positions were:

[2, 4, 6].

After switching to another strategy, suppose the same word generates:

[3, 5, 8].

If one of the new positions contains 0, the filter would incorrectly return false even though the word was previously inserted.

This would produce a false negative.

Our console avoids this problem by creating a new BloomFilter object when the configuration or strategy changes.

Configurefilter() warns the user before replacing a filter containing existing data.

Clear() only resets the bits and counters while preserving m, k and the current hash strategy.

To preserve the original membership set after changing the strategy, the original elements must be inserted again into the rebuilt filter.

### Question 36. Why is the Query Trace (which shows all k indices) different from a normal query in cost? Which function is the real query?

**Answer:**

The real membership query is performed by Inspectquery().

Mightcontain() calls Inspectquery() and returns its Possiblypresent field.

Inspectquery() calculates positions incrementally and can stop immediately at the first zero bit.

It uses O(1) auxiliary memory.

The console Query Trace also calls Gethashindices() to generate the complete list of k hash positions.

This is necessary to display positions that were not actually checked during an early exit.

Gethashindices() requires:

Time: O(L + k).

Auxiliary memory: O(k).

The Query Trace also creates display strings and prints information to the console.

Therefore, the full display operation has additional costs that are not part of the core membership query.

Early Exit performance should be evaluated using Inspectquery(), not the full console display time.

### Question 37. Why does Mightcontain() call Inspectquery() instead of having its own loop?

**Answer:**

Both functions need to perform the same membership algorithm.

If Mightcontain() had a separate implementation, the project would contain two similar query loops.

A future modification might update one loop but not the other, causing inconsistent membership results.

Our implementation avoids this duplication:

```cpp
bool BloomFilter::Mightcontain(
    const std::string& Item) const {
    return Inspectquery(Item).Possiblypresent;
}
```

Inspectquery() performs the membership check and counts the probes.

Mightcontain() returns only the membership prediction.

The lowercase might_contain() wrapper also uses the same algorithm.

This design improves maintainability and ensures consistent behavior.

The additional probe-counting operation does not change the time complexity or O(1) auxiliary memory requirement.

Test T50 verifies that the three query interfaces produce consistent membership results.

## Additional personal verification – Week 2

### Personal regression test: T-NHAN-01

**Test name:** Query before and after insertion.

**Purpose:**

Verify that the Bloom Filter returns the correct membership prediction and probe count before and after inserting an element.

**Configuration:**

m = 17.

k = 4.

Hash strategy = TOY.

Test item = "nhan".

**Implementation:**

```cpp
BloomFilter F(17, 4, HashStrategy::TOY);

QueryResult Before = F.Inspectquery("nhan");

F.Add("nhan");

QueryResult After = F.Inspectquery("nhan");

bool Passed =
    !Before.Possiblypresent
    && Before.Checkedbits == 1
    && After.Possiblypresent
    && After.Checkedbits == 4;
```

**Step 1: Query before insertion.**

The filter is empty.

All bits are 0.

Inspectquery("nhan") should stop at the first probe.

Expected result:

Possiblypresent = false.

Checkedbits = 1.

**Step 2: Insert "nhan".**

The ASCII values are:

n = 110.

h = 104.

a = 97.

n = 110.

Calculate the base hashes:

h1 = 110 + 104 + 97 + 110 = 421.

h2 = 1 + (110 mod 7) = 6.

Start = 421 mod 17 = 13.

Step = 6.

The four generated positions are:

[13, 2, 8, 14].

Add() sets all four positions to 1.

**Step 3: Query after insertion.**

The same four positions are checked.

All corresponding bits contain 1.

Expected result:

Possiblypresent = true.

Checkedbits = 4.

**Expected and recorded results:**

| Measurement | Expected | Actual |
|---|---|---|
| Membership before insertion | false | false |
| Probes before insertion | 1 | 1 |
| Membership after insertion | true | true |
| Probes after insertion | 4 | 4 |
| Test status | PASS | PASS |

The personal regression test T-NHAN-01 was added in Week 2 with assistance from ChatGPT.

According to the recorded Windows personal test log:

- Total tests: 70.
- Passed: 70.
- Failed: 0.
- Pass rate: 100.0%.

After the integration of T-LUAN-01, the combined Linux test log recorded 71/71 PASS.

Evidence files:

- tests/test_bloom.cpp
- results/week2/windows/Nhan_Personal_Test.txt
- results/week2/week2_test_results_71_linux.txt

This personal regression test verifies both the membership result and the Early Exit probe count before and after insertion.

## Student declaration

I confirm that the reported project activities, experimental results, testing evidence and implementation details reflect the actual project records.

AI assistance was used to prepare and organize the explanations in this worksheet. I am responsible for reviewing the explanations, understanding the relevant source code and being able to defend my assigned work during the oral examination.

**Signature: Nguyen Trong Nhan**

**Date: 12/15/2026**