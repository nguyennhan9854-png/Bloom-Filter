# Week 1 Self-Explanation Worksheet - Nguyen Trong Nhan

Role: Core Algorithm (BloomFilter, HashFunctions, demo).

How to use this sheet:

- Each section has a short reference note, written with AI help, to guide your study.
- Below each note are questions. Write the answers YOURSELF, in your own words.
- Do not copy the reference note as your answer. The instructor will ask these questions in person.
- Every answer marked "[TO BE COMPLETED BY NHAN]" is still empty.

## 1. Bloom filter design

Reference note: A Bloom filter stores a set approximately with m bits and k hash positions per item. It can say "definitely not present" or "possibly present". It never stores the items themselves.

Questions:

1. In one or two sentences, what problem does a Bloom filter solve better than a hash set?
   Answer: [TO BE COMPLETED BY NHAN]
2. What exactly is stored inside our BloomFilter object? List the member variables and say what each is for.
   Answer: [TO BE COMPLETED BY NHAN]

## 2. Bit-array storage

Reference note: We use std::vector<bool>, which packs bits. An int array would use 32 times more memory.

Questions:

3. How many bytes does m = 500,000 need with std::vector<bool>? With std::vector<int>?
   Answer: [TO BE COMPLETED BY NHAN]
4. Why do we keep setBitCount_ as a counter instead of counting ones every time? When does it increase?
   Answer: [TO BE COMPLETED BY NHAN]
5. Why can no outside code change the bits? Which C++ features make sure of this?
   Answer: [TO BE COMPLETED BY NHAN]

## 3. Hash function choices

Reference note: h1 = FNV-1a 64-bit, h2 = DJB2 64-bit. Both are deterministic and fast. Unsigned 64-bit overflow wraps modulo 2^64, which is defined behavior in C++.

Questions:

6. Write the FNV-1a loop and the DJB2 loop in your own pseudocode.
   Answer: [TO BE COMPLETED BY NHAN]
7. Compute Djb2_64("ab") by hand. Show each step.
   Answer: [TO BE COMPLETED BY NHAN]
8. Why must the hash be deterministic? What would break if add() and might_contain() got different hashes for the same word?
   Answer: [TO BE COMPLETED BY NHAN]
9. Why do the loops use unsigned char instead of char?
   Answer: [TO BE COMPLETED BY NHAN]
10. Why is overflow safe here, but would be a problem with signed int?
    Answer: [TO BE COMPLETED BY NHAN]

## 4. Double hashing

Reference note: start = h1 mod m, step = h2 mod m (0 becomes 1), index(i) = (start + i * step) mod m. Without the adjustment this equals (h1 + i * h2) mod m. The code adds step each time and never computes the large product. Double hashing does NOT give truly independent hashes. It works well enough in practice (Kirsch and Mitzenmacher, 2006).

Questions:

11. Why are two base hashes enough? Why not compute k separate hashes?
    Answer: [TO BE COMPLETED BY NHAN]
12. What is the purpose of "mod m"?
    Answer: [TO BE COMPLETED BY NHAN]
13. What happens if step is 0? Show it with an example.
    Answer: [TO BE COMPLETED BY NHAN]
14. In the hand trace, "fox" gets indices 3, 8, 3. Explain why. With a prime m, when are the k indices guaranteed to be distinct?
    Answer: [TO BE COMPLETED BY NHAN]
15. Why is the code written as index = (index + step) % m, instead of (h1 + i * h2) % m directly?
    Answer: [TO BE COMPLETED BY NHAN]
16. What happens when two different words get the same index? When two words get all the same indices?
    Answer: [TO BE COMPLETED BY NHAN]

## 5. add()

Questions:

17. Write add() in pseudocode.
    Answer: [TO BE COMPLETED BY NHAN]
18. Why does adding the same word twice not break the filter?
    Answer: [TO BE COMPLETED BY NHAN]

## 6. might_contain()

Questions:

19. Write might_contain() in pseudocode.
    Answer: [TO BE COMPLETED BY NHAN]
20. Why can it return false right away at the first 0 bit?
    Answer: [TO BE COMPLETED BY NHAN]
21. Why is "true" only "possibly present"? Why does the demo never print "DEFINITELY PRESENT"?
    Answer: [TO BE COMPLETED BY NHAN]
22. Prove in your own words that an inserted word can never give a false negative.
    Answer: [TO BE COMPLETED BY NHAN]

## 7. Time and space complexity

Questions:

23. Give the time of add(), might_contain(), and the constructor, using L (string length), k and m.
    Answer: [TO BE COMPLETED BY NHAN]
24. Does the time of add() depend on n (number of items already added)? Why?
    Answer: [TO BE COMPLETED BY NHAN]

## 8. Limitations

Reference note: no delete; repeated indices when k exceeds the period m / gcd(step, m); double hashing is not fully independent; m is fixed after creation; Gethashindices allocates a small vector each call; the toy hash is for teaching only.

Questions:

25. Why can a standard Bloom filter not delete items safely?
    Answer: [TO BE COMPLETED BY NHAN]
26. Pick one limitation and explain how you would fix it in a later week.
    Answer: [TO BE COMPLETED BY NHAN]

## 9. Week 1.1 additions

Questions:

27. Why do add() and might_contain() no longer call Gethashindices()? What is their auxiliary memory now?
    Answer: [TO BE COMPLETED BY NHAN]
28. Prove in your own words that the lowest bits of FNV-1a and DJB2 are always equal.
    Answer: [TO BE COMPLETED BY NHAN]
29. Why does a prime m remove the parity problem? What does a prime m still NOT guarantee?
    Answer: [TO BE COMPLETED BY NHAN]

## 10. Week 1 Final additions (QueryResult, Query Trace, hash strategy)

Questions:

30. Why does Inspectquery() return a QueryResult struct instead of a bool?
    Answer: [TO BE COMPLETED BY NHAN]
31. In Inspectquery(), Checkedbits is increased before the bit is read. Why? What would the trace show for "aab" (toy, m = 11) if it were increased after?
    Answer: [TO BE COMPLETED BY NHAN]
32. Trace Inspectquery("fox") on the m = 11 toy filter with ant and bee inserted. List each probe, the bit value, and why the loop stops.
    Answer: [TO BE COMPLETED BY NHAN]
33. Give the best and worst case time of Inspectquery(). Why does early exit not save the O(L) hashing cost?
    Answer: [TO BE COMPLETED BY NHAN]
34. "aac" is rejected at the last probe. Is that an early exit? How many probes were saved?
    Answer: [TO BE COMPLETED BY NHAN]
35. Why must the filter be reset or rebuilt when the hash strategy changes? Describe the false negative that could happen otherwise.
    Answer: [TO BE COMPLETED BY NHAN]
36. Why is the Query Trace (which shows all k indices) different from a normal query in cost? Which function is the real query?
    Answer: [TO BE COMPLETED BY NHAN]
37. Why does Mightcontain() call Inspectquery() instead of having its own loop?
    Answer: [TO BE COMPLETED BY NHAN]

## Student declaration

I have read and can explain the code listed under my name. My answers above are my own words.

Signature: [TO BE COMPLETED BY NHAN]   Date: [TO BE COMPLETED BY NHAN]
