# independent_hashes.py
# Independent re-implementation of FNV-1a 64 and DJB2 64 in Python.
# It does NOT use the C++ code. The C++ tests compare against these values.
#
# Run:  python tools/independent_hashes.py
# It prints the values and checks them with assert. Exit code 0 = all checks ok.

M64 = (1 << 64) - 1


def fnv1a64(data: bytes) -> int:
    h = 14695981039346656037
    for b in data:
        h ^= b
        h = (h * 1099511628211) & M64
    return h


def djb2_64(data: bytes) -> int:
    h = 5381
    for b in data:
        h = (h * 33 + b) & M64
    return h


def indices(h1: int, h2: int, m: int, k: int):
    start = h1 % m
    step = h2 % m
    if step == 0:
        step = 1
    return [(start + i * step) % m for i in range(k)]


def main():
    # 1. Published FNV-1a 64 test vectors and hand-computed DJB2 values.
    assert fnv1a64(b"") == 0xcbf29ce484222325
    assert fnv1a64(b"a") == 0xaf63dc4c8601ec8c
    assert fnv1a64(b"foobar") == 0x85944171f73967e8
    assert djb2_64(b"") == 5381
    assert djb2_64(b"a") == 5381 * 33 + 97
    assert djb2_64(b"ab") == (5381 * 33 + 97) * 33 + 98
    print("reference vectors: ok")

    # 2. Hand-trace with the production hash, m = 10, k = 3.
    m, k = 10, 3
    bits = [0] * m
    for w in [b"cat", b"dog"]:
        h1, h2 = fnv1a64(w), djb2_64(w)
        idx = indices(h1, h2, m, k)
        for i in idx:
            bits[i] = 1
        print("add", w.decode(), h1, h2, idx, "".join(map(str, bits)))
    assert "".join(map(str, bits)) == "0101001001"

    expected = {
        b"cat": (17718013163177550631, 193488125, [1, 6, 1], True),
        b"dog": (14604957094952335593, 193489663, [3, 6, 9], True),
        b"fox": (15902916278065163150, 193491858, [0, 8, 6], False),
        b"sun": (9399471027606505921, 193506203, [1, 4, 7], False),
        b"acb": (16655379155269289421, 193485995, [1, 6, 1], True),  # false positive
    }
    for w, (e1, e2, eidx, epos) in expected.items():
        h1, h2 = fnv1a64(w), djb2_64(w)
        idx = indices(h1, h2, m, k)
        positive = all(bits[i] for i in idx)
        print("query", w.decode(), h1, h2, idx, "possibly present" if positive else "not present")
        assert (h1, h2, idx, positive) == (e1, e2, eidx, epos), w
    print("hand trace incl. acb false positive: ok")

    # 3. Non-ASCII bytes (UTF-8 "e with acute" and raw high bytes).
    for data in [b"\xc3\xa9", b"\xff\x80abc"]:
        print("non-ascii", data.hex(), fnv1a64(data), djb2_64(data))
    # DJB2 of C3 A9 by hand: 5381*33 + 195 = 177768; 177768*33 + 169 = 5866513.
    assert djb2_64(b"\xc3\xa9") == 5866513
    assert fnv1a64(b"\xc3\xa9") == 775207407765167617
    assert fnv1a64(b"\xff\x80abc") == 11765716754628327582
    assert djb2_64(b"\xff\x80abc") == 210894668490
    print("non-ascii values: ok")

    # 4. Parity property of the baseline: lowest bits always equal.
    import random
    rng = random.Random(1)
    for _ in range(10000):
        data = bytes(rng.randrange(256) for _ in range(rng.randrange(0, 16)))
        assert (fnv1a64(data) & 1) == (djb2_64(data) & 1)
    print("baseline parity property (10000 random byte strings): lowest bits always equal")


if __name__ == "__main__":
    main()
