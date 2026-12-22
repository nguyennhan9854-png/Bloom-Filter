"""Independent check of the Week 3 C++ results on real data (no C++ code is used).

Cleans data/real/words_alpha.txt again in Python (strip CR, spaces and tabs,
lower-case A-Z, keep 1..64 letters a-z, drop duplicates), splits it again with a
Python mt19937_64 Fisher-Yates shuffle, recomputes the digests of all five splits
and the false positives of seed 42 for every setting, and compares them with
results/week3. Hash and generator code is reused from week2_independent_check.py.
Usage: python tools/week3_independent_check.py   (from the project root)
"""
import csv
import hashlib
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from week2_independent_check import Mt19937_64, fnv1a64, false_positives  # noqa: E402

WORDS = "data/real/words_alpha.txt"
RESULTS = "results/week3"
SEEDS = [42, 1001, 2026, 31337, 777777]
MEMBERS = NONMEMBERS = 50000


def clean(path):
    words, seen = [], set()
    with open(path, "rb") as f:
        for raw in f.read().split(b"\n"):
            word = raw.strip(b" \t\r").decode("ascii", "replace").translate(
                str.maketrans("ABCDEFGHIJKLMNOPQRSTUVWXYZ", "abcdefghijklmnopqrstuvwxyz"))
            if word and re.fullmatch(r"[a-z]{1,64}", word) and word not in seen:
                seen.add(word)
                words.append(word)
    return words


def split(words, seed):
    items = list(words)
    rng = Mt19937_64(seed)
    for i in range(len(items), 1, -1):
        j = rng.next() % i
        items[i - 1], items[j] = items[j], items[i - 1]
    return items[:MEMBERS], items[MEMBERS:MEMBERS + NONMEMBERS]


def digest(members, nonmembers):
    text = "".join(w + "\n" for w in members) + "|" + "".join(w + "\n" for w in nonmembers)
    return "0x%016x" % fnv1a64(text.encode())


def main():
    failures = 0
    sha = hashlib.sha256(open(WORDS, "rb").read()).hexdigest()
    with open("data/real/SHA256SUMS.txt", encoding="utf-8") as f:
        sha_ok = sha in f.read()
    print("SHA-256 of the word list:", sha, "matches data/real/SHA256SUMS.txt:", "yes" if sha_ok else "NO")
    failures += 0 if sha_ok else 1
    words = clean(WORDS)
    validation = open(RESULTS + "/week3_dataset_validation.txt", encoding="utf-8").read()
    all_digest = digest(words, [])
    ok = ("Distinct words kept   : %d" % len(words)) in validation and all_digest in validation
    print("Distinct words (Python): %d  digest %s  matches C++: %s" % (len(words), all_digest, "yes" if ok else "NO"))
    failures += 0 if ok else 1
    splits = {}
    for seed in SEEDS:
        members, nonmembers = split(words, seed)
        splits[seed] = (members, nonmembers)
        d = digest(members, nonmembers)
        disjoint = len(set(members)) == MEMBERS and len(set(nonmembers)) == NONMEMBERS and not set(members) & set(nonmembers)
        ok = d in validation and disjoint
        failures += 0 if ok else 1
        print("Seed %-6d split digest %s  distinct and disjoint %s  matches C++: %s"
              % (seed, d, "yes" if disjoint else "NO", "yes" if ok else "NO"))
    members, nonmembers = splits[42]
    rows = {}
    with open(RESULTS + "/week3_experiment_results.csv", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            if row["seed"] == "42":
                rows[(row["id"], row["strategy"].split()[0])] = row
    for (exp_id, strategy), row in sorted(rows.items()):
        m, k = int(row["m"]), int(row["k"])
        fp, missing, set_bits = false_positives(members, nonmembers, m, k, strategy)
        theory = (1 - math.exp(-k * MEMBERS / m)) ** k
        same = fp == int(row["fp"]) and set_bits == int(row["set_bits"]) and missing == 0
        same = same and abs(theory - float(row["theory_fpr"])) < 5e-7
        failures += 0 if same else 1
        print("%s %-8s m=%-7d k=%-2d FP %5d (C++ %5s)  set bits %6d (C++ %6s)  FN %d  theory %.6f  %s"
              % (exp_id, strategy, m, k, fp, row["fp"], set_bits, row["set_bits"], missing, theory,
                 "OK" if same else "MISMATCH"))
    print("Independent check:", "all match" if failures == 0 else "%d mismatches" % failures)
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
