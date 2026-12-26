"""Week 4 audit of the saved Week 2 and Week 3 experiment results (no new experiment is run).

Recomputes from the CSV files: counts, FPR, FNR, theory, expected fill, k_opt, Wilson intervals, probe
counts and early-exit savings, and checks the key facts quoted in the reports.
Usage: python tools/week4_experiment_audit.py   (writes results/week4/experiment_audit.txt; exit 0 if all checks pass)
Written by Claude (AI).
"""
import csv
import math
import os
import sys
from collections import defaultdict

OUT = os.path.join("results", "week4", "experiment_audit.txt")
SEEDS = {"42", "1001", "2026", "31337", "777777"}
lines = []
failures = 0


def check(ok, text):
    global failures
    lines.append(("PASS  " if ok else "FAIL  ") + text)
    if not ok:
        failures += 1


def wilson(fp, trials, z=1.96):  # same z as Wilsoninterval() in Experiment.h
    p = fp / trials
    denom = 1 + z * z / trials
    center = (p + z * z / (2 * trials)) / denom
    half = z / denom * math.sqrt(p * (1 - p) / trials + z * z / (4 * trials * trials))
    return max(0.0, center - half), min(1.0, center + half)


def audit(week):
    rows = list(csv.DictReader(open(os.path.join("results", week, week + "_experiment_results.csv"))))
    lines.append("")
    lines.append("== %s: %s_experiment_results.csv ==" % (week, week))
    keys = [(r["id"], r["seed"], r["strategy"]) for r in rows]
    check(len(rows) == 80 and len(set(keys)) == 80, "80 rows, 80 distinct (id, seed, strategy) keys")
    check({r["seed"] for r in rows} == SEEDS, "seeds are 42, 1001, 2026, 31337, 777777")
    check(len({r["id"] for r in rows}) == 8 and len({r["strategy"] for r in rows}) == 2, "8 settings x 2 strategies")
    bad = defaultdict(int)
    for r in rows:
        m, k, n = int(r["m"]), int(r["k"]), int(r["n"])
        tp, tn, fp, fn = int(r["tp"]), int(r["tn"]), int(r["fp"]), int(r["fn"])
        members, nonmembers = int(r["members"]), int(r["nonmembers"])
        bad["members = 50000 and non-members = 50000"] += not (members == 50000 and nonmembers == 50000 and n == 50000)
        bad["TP + FN = members"] += tp + fn != members
        bad["TN + FP = non-members"] += tn + fp != nonmembers
        bad["FN = 0"] += fn != 0
        bad["FPR = FP / (FP + TN) (6 decimals)"] += abs(float(r["fpr"]) - fp / (fp + tn)) > 5e-7
        bad["FNR = FN / (FN + TP) = 0"] += float(r["fnr"]) != 0.0
        theory = (1 - math.exp(-k * n / m)) ** k
        bad["theory FPR = (1 - e^(-kn/m))^k"] += abs(float(r["theory_fpr"]) - theory) > 5e-7
        bad["expected fill = 1 - e^(-kn/m)"] += abs(float(r["expected_fill"]) - (1 - math.exp(-k * n / m))) > 5e-7
        bad["k_opt = (m/n) ln 2"] += abs(float(r["k_opt"]) - m / n * math.log(2)) > 5e-4
        bad["set bits <= m and fill = set bits / m"] += not (int(r["set_bits"]) <= m and abs(float(r["fill_ratio"]) - int(r["set_bits"]) / m) < 5e-7)
        bad["member probes = k x members"] += int(r["member_probes"]) != k * members
        bad["non-member probes between non-members and k x non-members"] += not (nonmembers <= int(r["nonmember_probes"]) <= k * nonmembers)
        bad["max probes = k x queries, saved = max - actual"] += not (int(r["max_probes"]) == k * (members + nonmembers) and int(r["saved_probes"]) == int(r["max_probes"]) - int(r["actual_probes"]))
        low, high = wilson(fp, fp + tn)
        bad["per-run Wilson 95% interval"] += abs(float(r["fpr_ci_low"]) - low) > 5e-7 or abs(float(r["fpr_ci_high"]) - high) > 5e-7
    for text, count in bad.items():
        check(count == 0, "%s (rows failing: %d)" % (text, count))
    pooled = defaultdict(lambda: [0, 0, 0, 0, 0, 0, 0])
    for r in rows:
        p = pooled[(r["id"], r["strategy"].split()[0])]
        p[0] += int(r["fp"])
        p[1] += int(r["fp"]) + int(r["tn"])
        p[2] = float(r["theory_fpr"])
        p[3] += int(r["nonmember_probes"])
        p[4] += int(r["k"]) * int(r["nonmembers"])
        p[5] += int(r["saved_probes"])
        p[6] += int(r["max_probes"])
    lines.append("Pooled over 5 seeds (250,000 non-member queries each):")
    lines.append("  id  strategy  FP     FPR%     Wilson95%            theory%  inside  saved% non-members  saved% all queries")
    inside = defaultdict(int)
    for key in sorted(pooled):
        fp, trials, theory, nprobes, nmax, saved, maxp = pooled[key]
        low, high = wilson(fp, trials)
        ok = low <= theory <= high
        inside[key[1]] += ok
        lines.append("  %s %-8s %6d  %.4f  [%.4f, %.4f]  %.4f   %-5s   %6.2f              %6.2f" % (
            key[0], key[1], fp, 100 * fp / trials, 100 * low, 100 * high, 100 * theory, ok,
            100 * (1 - nprobes / nmax), 100 * saved / maxp))
    lines.append("  theory inside the pooled interval: Standard %d of 8, Mixed %d of 8" % (inside["Standard"], inside["Mixed"]))
    return pooled, inside


p2, in2 = audit("week2")
p3, in3 = audit("week3")
lines.append("")
lines.append("== Key facts quoted in the reports ==")


def rate(p, key):
    return 100 * p[key][0] / p[key][1]


check(in2["Mixed"] == 8 and in3["Mixed"] == 8 and in2["Standard"] == 1 and in3["Standard"] == 1,
      "theory inside the 95%% interval: Mixed 8/8 in both weeks, Standard 1/8 in both weeks (found W2 %d/%d, W3 %d/%d)" % (in2["Mixed"], in2["Standard"], in3["Mixed"], in3["Standard"]))
facts = [("E07 theory", p3[("E07", "Mixed")][2] * 100, 0.819), ("E07 Mixed week 2", rate(p2, ("E07", "Mixed")), 0.840),
         ("E07 Standard week 2", rate(p2, ("E07", "Standard")), 2.132), ("E07 Mixed week 3", rate(p3, ("E07", "Mixed")), 0.790),
         ("E07 Standard week 3", rate(p3, ("E07", "Standard")), 2.164)]
for name, value, quoted in facts:
    check(abs(value - quoted) < 0.0006, "%s: %.4f%% (quoted %.3f%%)" % (name, value, quoted))
red = (rate(p3, ("E07", "Standard")) - rate(p3, ("E07", "Mixed"))) / rate(p3, ("E07", "Standard")) * 100
check(abs(red - 63.49) < 0.01, "E07 week 3 relative reduction Standard -> Mixed: %.2f%% (quoted 63.49%%)" % red)
m500 = {i: rate(p3, (i, "Mixed")) for i in ["E02", "E05", "E06", "E07", "E08"]}
best500 = min(m500, key=m500.get)
check(best500 == "E07", "among the m = 500,000 settings (k = 1, 3, 5, 7, 10) the lowest Mixed FPR is %s (%.4f%%)" % (best500, m500[best500]))
allm = {i: rate(p3, (i, "Mixed")) for i in ["E01", "E02", "E03", "E04", "E05", "E06", "E07", "E08"]}
bestall = min(allm, key=allm.get)
check(bestall == "E04", "over all E01-E08 the lowest Mixed FPR is %s (%.4f%%, m = 1,000,000, k = 3), so E07 is not the lowest overall" % (bestall, allm[bestall]))
lines.append("")
lines.append("RESULT: %s (%d failed check(s))" % ("ALL CHECKS PASSED" if failures == 0 else "FAILED", failures))
os.makedirs(os.path.dirname(OUT), exist_ok=True)
with open(OUT, "w", encoding="utf-8") as f:
    f.write("WEEK 4 EXPERIMENT AUDIT (recomputed from the saved CSV files)\n" + "\n".join(lines) + "\n")
print("\n".join(lines[-12:]))
sys.exit(0 if failures == 0 else 1)
