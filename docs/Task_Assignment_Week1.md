# Week 1 Task Assignment (Final)

Important: all code and documents in this project were implemented or drafted with AI help (see AI_Usage_Log.md). This assignment lists who is responsible for reviewing, understanding, testing, changing, maintaining and defending each part. It does not claim that the student wrote that part.

## Nguyen Trong Nhan - Core Algorithm and Console Application

Assigned responsibilities:

- Bloom filter core (bit array, double hashing, Add, Mightcontain, Clear, compatibility wrappers add and might_contain).
- QueryResult and Inspectquery().
- Early exit probe counting.
- Query Trace.
- Hash strategy selection.
- BLOOM LAB console application.
- Algorithm integration.
- Complexity analysis of the membership query.

Files: include/BloomFilter.h, src/BloomFilter.cpp, include/HashFunctions.h, src/HashFunctions.cpp, src/main.cpp.
Study guide and personal checklist: docs/Nhan_Week1_Development.md.
Worksheet: docs/Self_Explanation_Nhan.md.

## Phan Van Hai Luan - Testing and Membership Analysis

Assigned responsibilities:

- DataGenerator.
- ExperimentStats.
- Membership Evaluation.
- TP, TN, FP, FN classification.
- Actual and theoretical FPR.
- Hand-trace verification (Parts A, B, C).
- Automated testing (T01 to T55) and test evidence.
- Probability analysis.

Files: include/DataGenerator.h, src/DataGenerator.cpp, include/ExperimentStats.h, src/ExperimentStats.cpp, tests/test_bloom.cpp, tools/independent_hashes.py, tools/hash_diagnostic.cpp, results/, docs/Theoretical_Analysis.md, docs/Hand_Trace.md, docs/Hash_Quality_Review.md.
Study guide and personal checklist: docs/Luan_Week1_Development.md.
Worksheet: docs/Self_Explanation_Luan.md.

## Shared

- Both read docs/Week1_Report.md, docs/Oral_Defense_Week1.md and docs/Week1_Review.md.
- Both must be able to explain the whole program, not only their own part.
- Both build and run the project on Windows and keep their own evidence.
- Both add AI Usage Log entries for anything they verify or change themselves.
- Commit your own changes to GitHub with clear messages.
