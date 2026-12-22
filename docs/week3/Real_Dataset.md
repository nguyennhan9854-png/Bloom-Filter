# Week 3: The real dataset

Date: 2026-12-22. Prepared by Claude (AI) for the team.

## 1. Source

- Name: words_alpha.txt, part of the "english-words" repository.
- Publisher: dwyl (organisation on GitHub).
- Repository: https://github.com/dwyl/english-words
- Version used: commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c. This was the head of the master branch on 2026-12-22. Pinning the commit means the bytes cannot change later.
- File URL: https://raw.githubusercontent.com/dwyl/english-words/20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c/words_alpha.txt
- Download date: 2026-12-22 (by Claude, from the cloud workspace).
- Origin stated by the publisher (UPSTREAM_README.md): a list of about 350,000 simple English words that was published by Infochimps; the README links an archived copy of the Infochimps page. words_alpha.txt is the version with letters only.
- License status (stated as precisely as we can):
  - The repository dwyl/english-words is published under the Unlicense, a public domain dedication (UPSTREAM_LICENSE.md).
  - Its README (UPSTREAM_README.md) also says that the word list comes from Infochimps and that "Copyright still belongs to them".
  - So the license of the repository is clear, but the rights to the underlying word list were not fully verified. We do not claim an unrestricted right to redistribute it.
  - For this reason the word list is not redistributed with the project (repository and ZIP). tools/get_real_dataset.py downloads the same pinned file into data/real/words_alpha.txt and writes it only if the SHA-256 matches. The tests T77-T79, bloom_week3 and the Python check need this download first. The license, README and SHA256SUMS.txt stay in data/real/.
- Personal data: none. The file holds dictionary words only.

Why this dataset:

- The lecturer asked for real data with a clear source instead of random strings.
- It is public, has a stated license (see the license status above) and a fixed version, and has far more than 100,000 distinct items.
- Words are a natural fit for approximate membership: "is this word in my set?" (for example a spell-checker or a list of banned words).
- It is easy to explain in the oral exam.
- Other candidates (Tranco list of domain names, Cisco or Majestic top sites) could not be downloaded from the workspace (the network blocks those hosts), so they were not used. Nothing was invented to replace them.

## 2. The raw file

- Expected at data/real/words_alpha.txt after the download (data/real/ keeps UPSTREAM_LICENSE.md, UPSTREAM_README.md and SHA256SUMS.txt; the word list itself is in .gitignore).
- Size 4,234,910 bytes. 370,105 lines. Windows line ends (CR LF).
- SHA-256: 3ed0c94610d8bcf7c11bbb49c56aa49c7234d32b66824df91f554169e572da48
- .gitattributes marks the three files "-text", so git keeps the bytes (and the SHA-256) the same on Windows and Linux.
- tools/get_real_dataset.py downloads the pinned file and checks its SHA-256 against SHA256SUMS.txt (with --check also the license and README). Run on 2026-12-22: all three identical; a damaged local copy was detected and replaced.

Checked content (Python, 2026-12-22): 370,105 non-empty lines, all made of the letters a-z only, no upper case, no duplicates, word length 1 to 31 letters, mean 9.44. (The random strings of Week 2 had length 5 to 10.)

## 3. Cleaning (Loadwordlist in src/RealDataset.cpp)

The file itself is never changed. The program cleans each line when it reads it:

1. The file is opened in binary mode, so Windows and Linux read the same bytes.
2. A CR at the end of a line is removed (Windows line end).
3. Spaces and tabs at both ends are removed.
4. The letters A-Z become a-z (ASCII only, no locale).
5. An empty line is skipped and counted.
6. A line that is not 1 to 64 letters a-z is skipped and counted as invalid (64 is the same limit as DataGenerator).
7. A word that was already seen is skipped and counted as a duplicate. The first copy is kept, in file order.

Errors: a missing file gives std::runtime_error; a file with no valid word gives std::invalid_argument.

Result for words_alpha.txt (results/week3/week3_dataset_validation.txt):

- Lines read 370,105; empty 0; invalid 0; duplicates 0.
- CR removed from 370,105 lines; no line changed by trimming or lower-casing.
- Distinct words kept: 370,105. Digest (FNV-1a of all kept words): 0xf5ecdb358601833b.

So nothing was dropped. The cleaning rules are still needed for other files, and tests T70-T74 check them with small files that do have blank lines, duplicates, upper case and bad characters.

## 4. Members and non-members (Splitwords)

- Splitwords(words, 50000, 50000, seed) copies the distinct words, shuffles the copy with std::mt19937_64(seed) (Fisher-Yates with plain %, the same method as DataGenerator, so it is portable), takes the first 50,000 words as members and the next 50,000 as non-members.
- The other 270,105 words are not used in that run.
- Members are inserted into the filter. Non-members are real words that were not inserted. They exist in the source file, which is correct for a membership test: the ground truth is "inserted or not".
- Seeds 42, 1001, 2026, 31337 and 777777 (the same as Week 2) give five different splits.
- 50,000 + 50,000 is the same size as Week 2, so the two weeks can be compared directly. It is our choice, not a rule of the lecturer.

Checks for every seed (results/week3/week3_dataset_validation.txt): 50,000 members, 50,000 non-members, no duplicate in either list, no overlap, the same split when made again. Seed 42 split digest: 0x21898f4caecaf87f.

## 5. Independent check

tools/week3_independent_check.py uses no C++ code. It cleans the file again in Python, splits it again with a Python mt19937_64, and compares:

- SHA-256 of the file: matches.
- Number and digest of the distinct words: match.
- Digests of all five splits: match; all five are distinct and disjoint.
- False positives and set bits of seed 42 for all 16 runs (E01-E08, Standard and Mixed): match.

Output: results/week3/week3_independent_check.txt.

## 6. How to reproduce

```
python tools/get_real_dataset.py
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
build/bloom_week3 data/real/words_alpha.txt results/week3
python tools/week3_independent_check.py
python tools/make_week3_charts.py
```

On Windows: powershell -ExecutionPolicy Bypass -File tools\run_week3_windows.ps1 (downloads the word list if it is missing and checks its SHA-256; writes results\week3\windows\; no verified Windows log yet).
