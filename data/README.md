# data folder

Week 1 and Week 2 used generated random strings (DataGenerator with a fixed seed).
They are made in memory, so no file is stored for them.

Week 3 uses a real word list. It is NOT stored in the repository (the rights to redistribute it are not clear, see below). Download it into data/real/ first:

    python tools/get_real_dataset.py

The script gets the pinned version from the source and writes data/real/words_alpha.txt only if its SHA-256 matches SHA256SUMS.txt. data/real/ keeps the publisher's license and README and the checksums.

## data/real/words_alpha.txt

- Name: words_alpha.txt from the "english-words" repository.
- Published by: dwyl (GitHub organisation), https://github.com/dwyl/english-words
- Exact version: commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c (the master branch on 2026-12-22).
- Download URL: https://raw.githubusercontent.com/dwyl/english-words/20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c/words_alpha.txt
- First downloaded: 2026-12-22, by Claude (AI) for the team, from the cloud workspace (all Week 3 results use this file).
- Origin stated by the publisher: a word list of about 350,000 simple English words from
  Infochimps (see UPSTREAM_README.md, which links an archived copy of the Infochimps page).
- License: the repository is published under the Unlicense (public domain dedication), copy in
  UPSTREAM_LICENSE.md. Its README also says the list comes from Infochimps and that "Copyright still
  belongs to them", so the rights to the word list itself were not fully verified. For this reason the file is not
  redistributed with the project; tools/get_real_dataset.py downloads the same pinned file.
- Format: plain text, one word per line, Windows line ends (CR LF).
- Size: 4,234,910 bytes, 370,105 lines.
- SHA-256: see SHA256SUMS.txt (words_alpha.txt starts with 3ed0c946).
- Content checked on 2026-12-22: 370,105 non-empty lines, all made only of the letters a-z,
  no upper case, no duplicates, word length 1 to 31 (mean 9.44).
- No personal data: only dictionary words.

The script writes the file in binary mode, so the CR LF line ends and the SHA-256 are the same on
Windows and Linux. The files are also marked "-text" in .gitattributes, so git never changes
their line ends. data/real/words_alpha.txt is listed in .gitignore.

## How the program uses it (no change to the file)

1. Loadwordlist() reads the file in binary mode and cleans each line: removes CR, trims
   spaces and tabs, turns A-Z into a-z, skips empty lines, skips lines that are not 1..64
   letters a-z, and keeps only the first copy of a word. Result: 370,105 distinct words
   (0 empty, 0 invalid, 0 duplicates; all 370,105 lines had a CR that was removed).
2. Splitwords(words, 50000, 50000, seed) shuffles a copy with mt19937_64 (Fisher-Yates,
   plain %) and takes the first 50,000 words as members and the next 50,000 as non-members.
   Seeds 42, 1001, 2026, 31337, 777777 give five different splits. The other 270,105 words
   are not used in that run. Non-members are real words that were simply not inserted.

## Reproduce

- Get the file: python tools/get_real_dataset.py (needs internet). With --check it also compares the
  license and README with the source.
- Run the experiments: bloom_week3 data/real/words_alpha.txt results/week3
- Check the C++ results without C++: python tools/week3_independent_check.py
