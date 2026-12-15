"""Independent check of the Week 2 C++ results (no C++ code is used).

Re-implements mt19937_64, the DataGenerator word rule, FNV-1a 64, DJB2 64,
MurmurHash3 fmix64 and double hashing in plain Python, then recomputes
the dataset digest and the false positives for seed 42 and compares them
with results/week2/week2_experiment_results.csv and the validation file.
Usage: python tools/week2_independent_check.py   (from the project root)
"""
import csv
import math
import sys

MASK = (1 << 64) - 1


class Mt19937_64:
    """Standard 64-bit Mersenne Twister (same constants as std::mt19937_64)."""

    def __init__(self, seed):
        self.state = [0] * 312
        self.state[0] = seed & MASK
        for i in range(1, 312):
            prev = self.state[i - 1]
            self.state[i] = (6364136223846793005 * (prev ^ (prev >> 62)) + i) & MASK
        self.index = 312

    def twist(self):
        upper, lower = 0xFFFFFFFF80000000, 0x7FFFFFFF
        for i in range(312):
            x = (self.state[i] & upper) | (self.state[(i + 1) % 312] & lower)
            xa = x >> 1
            if x & 1:
                xa ^= 0xB5026F5AA96619E9
            self.state[i] = self.state[(i + 156) % 312] ^ xa
        self.index = 0

    def next(self):
        if self.index >= 312:
            self.twist()
        y = self.state[self.index]
        self.index += 1
        y ^= (y >> 29) & 0x5555555555555555
        y ^= (y << 17) & 0x71D67FFFEDA60000
        y ^= (y << 37) & 0xFFF7EEE000000000
        y ^= y >> 43
        return y & MASK


def generate(seed, members, nonmembers, min_len=5, max_len=10):
    rng = Mt19937_64(seed)
    used = set()
    lists = ([], [])
    for target, count in ((lists[0], members), (lists[1], nonmembers)):
        while len(target) < count:
            length = min_len + rng.next() % (max_len - min_len + 1)
            word = "".join(chr(97 + rng.next() % 26) for _ in range(length))
            if word not in used:
                used.add(word)
                target.append(word)
    return lists


def fnv1a64(data):
    h = 0xCBF29CE484222325
    for b in data:
        h ^= b
        h = (h * 0x100000001B3) & MASK
    return h


def djb2_64(data):
    h = 5381
    for b in data:
        h = (h * 33 + b) & MASK
    return h


def fmix64(x):
    x ^= x >> 33
    x = (x * 0xFF51AFD7ED558CCD) & MASK
    x ^= x >> 33
    x = (x * 0xC4CEB9FE1A85EC53) & MASK
    x ^= x >> 33
    return x


def base_hashes(word, strategy):
    data = word.encode()
    h1, h2 = fnv1a64(data), djb2_64(data)
    if strategy == "Mixed":
        return fmix64(h1), fmix64(h2)
    return h1, h2


def false_positives(members, nonmembers, m, k, strategy):
    bits = bytearray(m)
    def positions(word):
        h1, h2 = base_hashes(word, strategy)
        start, step = h1 % m, h2 % m or 1
        return [(start + i * step) % m for i in range(k)]
    for word in members:
        for p in positions(word):
            bits[p] = 1
    missing = sum(1 for word in members if not all(bits[p] for p in positions(word)))
    fp = sum(1 for word in nonmembers if all(bits[p] for p in positions(word)))
    return fp, missing, sum(bits)


def main():
    members, nonmembers = generate(42, 50000, 50000)
    digest = fnv1a64(("".join(w + "\n" for w in members) + "|" + "".join(w + "\n" for w in nonmembers)).encode())
    print("Seed 42 dataset digest (Python): 0x%016x" % digest)
    with open("results/week2/week2_dataset_validation.txt", encoding="utf-8") as f:
        cpp_ok = ("0x%016x" % digest) in f.read()
    print("Matches the C++ validation file:", "yes" if cpp_ok else "NO")
    rows = {}
    with open("results/week2/week2_experiment_results.csv", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            if row["seed"] == "42":
                rows[(row["id"], row["strategy"].split()[0])] = row
    failures = 0 if cpp_ok else 1
    for (exp_id, strategy), row in sorted(rows.items()):
        m, k = int(row["m"]), int(row["k"])
        fp, missing, set_bits = false_positives(members, nonmembers, m, k, strategy)
        theory = (1 - math.exp(-k * 50000 / m)) ** k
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
