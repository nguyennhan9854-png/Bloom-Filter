"""Downloads the Week 3 word list into data/real/words_alpha.txt and checks its SHA-256.

Source: https://github.com/dwyl/english-words (file words_alpha.txt), pinned to commit
20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c so the bytes never change. The repository is published
under the Unlicense, but its README says the list comes from Infochimps and that copyright still
belongs to them, so the project does not redistribute the word list; this script gets it from the
source instead. The expected SHA-256 values are in data/real/SHA256SUMS.txt.

Usage (from the project root, needs internet):
  python tools/get_real_dataset.py           download words_alpha.txt if it is missing or different
  python tools/get_real_dataset.py --check   also download the license and README again and compare
Exit code 0 only if every checked file has the expected SHA-256.
"""
import hashlib
import os
import sys
import urllib.request

COMMIT = "20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c"
BASE = "https://raw.githubusercontent.com/dwyl/english-words/" + COMMIT + "/"
FOLDER = os.path.join("data", "real")
WORDS = ("words_alpha.txt", "words_alpha.txt")  # (name at the source, name in the project)
OTHERS = [("LICENSE.md", "UPSTREAM_LICENSE.md"), ("README.md", "UPSTREAM_README.md")]


def expected_hashes():
    values = {}
    with open(os.path.join(FOLDER, "SHA256SUMS.txt"), encoding="utf-8") as f:
        for line in f:
            value, name = line.split()
            values[name] = value
    return values


def sha256_of(path):
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def download(remote):
    return urllib.request.urlopen(BASE + remote, timeout=60).read()


def get_words(expected):
    remote, local = WORDS
    path = os.path.join(FOLDER, local)
    if os.path.exists(path) and sha256_of(path) == expected[local]:
        print("%-22s already present, sha256 OK" % local)
        return True
    data = download(remote)
    value = hashlib.sha256(data).hexdigest()
    if value != expected[local]:
        print("%-22s downloaded, sha256 %s DIFFERENT from SHA256SUMS.txt; file not written" % (local, value))
        return False
    temp = path + ".part"
    with open(temp, "wb") as f:  # binary: keep the CR LF bytes exactly
        f.write(data)
    os.replace(temp, path)
    print("%-22s downloaded, %d bytes, sha256 OK -> %s" % (local, len(data), path))
    return True


def check_others(expected):
    ok = True
    for remote, local in OTHERS:
        value = hashlib.sha256(download(remote)).hexdigest()
        same = value == expected[local] and sha256_of(os.path.join(FOLDER, local)) == expected[local]
        ok = ok and same
        print("%-22s source sha256 %s  %s" % (local, value, "same as project copy" if same else "DIFFERENT"))
    return ok


def main():
    expected = expected_hashes()
    ok = get_words(expected)
    if "--check" in sys.argv[1:]:
        ok = check_others(expected) and ok
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
