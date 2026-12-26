"""Checks a Week 4 Windows evidence folder made by tools/collect_week4_windows_evidence.ps1.

Usage: python tools/verify_week4_windows_evidence.py results/week4/windows/nhan/run_YYYYMMDD_HHMMSS
Checks: SHA256SUMS.txt matches every file; student and commit recorded; exit code 0; 81 tests run and
passed; CSV row counts; FN = 0; keys and every deterministic column equal to the Linux results in
results/week3; dataset digests equal. Timings and allocated bytes are machine dependent and not compared.
Exit code 0 only if every check passes. Written by Claude (AI).
"""
import csv
import hashlib
import os
import re
import sys

LINUX = os.path.join("results", "week3")
SKIP = {"insert_ms", "query_ms", "total_ms", "ns_per_insert", "ns_per_query", "storage_bytes", "filter_object_bytes"}
FILES = [("week3_experiment_results.csv", 80), ("week3_hash_comparison.csv", 20), ("week3_benchmark_results.csv", 16)]
DIGEST = re.compile(r"Digest[^:]*:\s*0x[0-9a-fA-F]+\s*$", re.I)


def read_text(path):
    with open(path, encoding="utf-8-sig", errors="replace") as f:
        return f.read()


def main():
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    run = sys.argv[1]
    failures = 0

    def check(ok, text):
        nonlocal failures
        print(("PASS  " if ok else "FAIL  ") + text)
        if not ok:
            failures += 1

    sums = os.path.join(run, "SHA256SUMS.txt")
    check(os.path.exists(sums), "SHA256SUMS.txt present")
    if os.path.exists(sums):
        listed = 0
        bad = 0
        for line in read_text(sums).splitlines():
            if not line.strip():
                continue
            value, name = line.split(None, 1)
            listed += 1
            path = os.path.join(run, name.strip())
            if not os.path.exists(path) or hashlib.sha256(open(path, "rb").read()).hexdigest() != value.lower():
                bad += 1
                print("      hash mismatch or missing: " + name.strip())
        extra = {"SHA256SUMS.txt", "SCREENSHOTS_SHA256.txt"}  # screenshots and student notes come after the script
        on_disk = sum(1 for root, _, files in os.walk(run) for f in files
                      if not (root == run and (f in extra or f.lower().endswith((".png", "_check_notes.txt")))))
        check(bad == 0 and listed == on_disk, "SHA-256 of %d listed files (files on disk: %d), mismatches: %d" % (listed, on_disk, bad))
    shots = os.path.join(run, "SCREENSHOTS_SHA256.txt")
    pngs = sorted(f for f in os.listdir(run) if f.lower().endswith(".png"))
    if os.path.exists(shots) or pngs:
        listed_shots = {}
        if os.path.exists(shots):
            for line in read_text(shots).splitlines():
                if line.strip():
                    value, name = line.split(None, 1)
                    listed_shots[name.strip()] = value.lower()
        ok = sorted(listed_shots) == pngs and all(
            hashlib.sha256(open(os.path.join(run, n), "rb").read()).hexdigest() == listed_shots[n] for n in pngs)
        check(ok, "screenshots: %d PNG file(s), SHA-256 in SCREENSHOTS_SHA256.txt %s" % (len(pngs), "match" if ok else "missing or different"))
    else:
        print("INFO  no screenshots in the run folder (optional)")
    env = read_text(os.path.join(run, "environment.txt")) if os.path.exists(os.path.join(run, "environment.txt")) else ""
    for key in ["Student", "Student ID", "Started", "Time zone", "Git commit", "Compiler", "Exit code"]:
        match = re.search(r"^%s\s*:\s*(.+)$" % re.escape(key), env, re.M)
        check(match is not None, "environment.txt records %s: %s" % (key, match.group(1).strip() if match else "missing"))
    code = re.search(r"exit code:\s*(-?\d+)", read_text(os.path.join(run, "exit_code.txt"))) if os.path.exists(os.path.join(run, "exit_code.txt")) else None
    check(code is not None and code.group(1) == "0", "run_week3_windows.ps1 exit code %s" % (code.group(1) if code else "missing"))
    week3 = os.path.join(run, "week3_run")
    tests = read_text(os.path.join(week3, "week3_test_results.txt")) if os.path.exists(os.path.join(week3, "week3_test_results.txt")) else ""
    total = re.search(r"Total tests\s*:\s*(\d+)", tests)
    passed = re.findall(r"Passed\s*:\s*(\d+)", tests)
    check(total is not None and total.group(1) == "81" and passed and passed[-1] == "81",
          "tests: total %s, passed %s (expected 81 and 81)" % (total.group(1) if total else "?", passed[-1] if passed else "?"))
    for name, rows in FILES:
        win_path = os.path.join(week3, name)
        if not os.path.exists(win_path):
            check(False, name + " missing")
            continue
        win = list(csv.DictReader(open(win_path, encoding="utf-8-sig")))
        lin = list(csv.DictReader(open(os.path.join(LINUX, name), encoding="utf-8")))
        check(len(win) == rows, "%s: %d rows (expected %d)" % (name, len(win), rows))
        cols = [c for c in lin[0] if c not in SKIP]
        diffs = [(i + 1, c) for i, (a, b) in enumerate(zip(lin, win)) for c in cols if a.get(c) != b.get(c)]
        check(not diffs and len(win) == len(lin), "%s: deterministic columns equal to Linux (%d columns, differences: %d%s)"
              % (name, len(cols), len(diffs), ", first at row %d column %s" % diffs[0] if diffs else ""))
        if name == "week3_experiment_results.csv":
            fn_bad = sum(1 for r in win if r.get("fn") != "0")
            members = sum(int(r["tp"]) + int(r["fn"]) for r in win)
            nonmembers = sum(int(r["tn"]) + int(r["fp"]) for r in win)
            check(fn_bad == 0, "rows with FN > 0: %d" % fn_bad)
            check(members == 4000000 and nonmembers == 4000000, "member queries %d, non-member queries %d (expected 4,000,000 each)" % (members, nonmembers))
    val_win = os.path.join(week3, "week3_dataset_validation.txt")
    lin_d = [l.strip() for l in read_text(os.path.join(LINUX, "week3_dataset_validation.txt")).splitlines() if DIGEST.search(l)]
    win_d = [l.strip() for l in read_text(val_win).splitlines() if DIGEST.search(l)] if os.path.exists(val_win) else []
    check(len(lin_d) == 6 and lin_d == win_d, "dataset digests equal to Linux: %d found, expected 6" % len(win_d))
    print("RESULT: %s (%d failed check(s))" % ("ALL CHECKS PASSED" if failures == 0 else "FAILED", failures))
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
