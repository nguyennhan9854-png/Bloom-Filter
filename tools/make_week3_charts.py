"""Week 3 analysis and charts, read directly from the CSV files (no number is typed in by hand).

Inputs:  results/week3/*.csv (real word list) and results/week2/*.csv (random strings).
Outputs: results/week3/week3_vs_week2_comparison.csv, results/week3/week3_analysis.txt,
         docs/week3/charts/*.png
Usage (from the project root): python tools/make_week3_charts.py   (needs matplotlib)
"""
import csv
import math
import os
import statistics
import textwrap
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter

OUT = "docs/week3/charts"
STANDARD = "#257de0"   # Same categorical slots as the Week 2 charts
MIXED = "#f47230"
THEORY = "#666666"
TEXT = "#191919"
GRID = "#e6e6e6"
COLORS = {"Standard": STANDARD, "Mixed": MIXED}
IDS = ["E01", "E02", "E03", "E04", "E05", "E06", "E07", "E08"]

plt.rcParams.update({
    "font.size": 10, "axes.edgecolor": "#bbbbbb", "axes.linewidth": 0.8, "axes.titlesize": 12,
    "axes.titleweight": "bold", "axes.labelcolor": TEXT, "xtick.color": "#444444", "ytick.color": "#444444",
    "axes.grid": True, "grid.color": GRID, "grid.linewidth": 0.8, "axes.spines.top": False,
    "axes.spines.right": False, "legend.frameon": False, "savefig.dpi": 150,
})


def wilson(x, n, z=1.96):
    p = x / n
    c = (p + z * z / (2 * n)) / (1 + z * z / n)
    h = z / (1 + z * z / n) * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n))
    return max(0.0, c - h), min(1.0, c + h)


def read(path):
    with open(path, encoding="utf-8") as f:
        return list(csv.DictReader(f))


def pooled(path):
    """Pool FP and TN over the five seeds for each (id, strategy); keep per-seed FPR values."""
    pool = defaultdict(lambda: {"fp": 0, "tn": 0, "fn": 0, "seed_fpr": [], "fill": [], "saved": [], "nonprobes": 0})
    info = {}
    for r in read(path):
        key = (r["id"], r["strategy"].split()[0])
        p = pool[key]
        p["fp"] += int(r["fp"])
        p["tn"] += int(r["tn"])
        p["fn"] += int(r["fn"])
        p["seed_fpr"].append(float(r["fpr"]))
        p["fill"].append(float(r["fill_ratio"]))
        p["saved"].append(float(r["saved_ratio"]))
        p["nonprobes"] += int(r["nonmember_probes"])
        info[key] = r
    rows = {}
    for key, p in pool.items():
        n = p["fp"] + p["tn"]
        r = info[key]
        theory = float(r["theory_fpr"])
        ci = wilson(p["fp"], n)
        rows[key] = {
            "m": int(r["m"]), "k": int(r["k"]), "fp": p["fp"], "queries": n, "fn": p["fn"], "fpr": p["fp"] / n,
            "ci": ci, "theory": theory, "inside": ci[0] <= theory <= ci[1], "ratio": p["fp"] / n / theory,
            "seed_sd": statistics.stdev(p["seed_fpr"]), "seed_min": min(p["seed_fpr"]), "seed_max": max(p["seed_fpr"]),
            "fill": statistics.mean(p["fill"]), "expected_fill": float(r["expected_fill"]),
            "saved": statistics.mean(p["saved"]), "probes": p["nonprobes"] / n,
            "nonsaved": 1 - p["nonprobes"] / (n * int(r["k"])),  # members always use k probes, so only non-members save
        }
    return rows


def bench(path):
    return {(r["id"], r["strategy"].split()[0]): r for r in read(path)}


def comparison_pool(path):
    """Pool the hash comparison rows; the key is like 'Standard even m' or 'Mixed prime m'."""
    pool = defaultdict(lambda: {"fp": 0, "tn": 0, "even": [], "theory": 0.0})
    for r in read(path):
        words = r["label"].split()
        p = pool[words[0] + " " + words[-2] + " m"]
        p["fp"] += int(r["fp"])
        p["tn"] += int(r["tn"])
        p["even"].append(float(r["even_hit_share"]))
        p["theory"] = float(r["theory_fpr"])
    return {k: {"fpr": v["fp"] / (v["fp"] + v["tn"]), "ci": wilson(v["fp"], v["fp"] + v["tn"]),
                "even": statistics.mean(v["even"]), "theory": v["theory"]} for k, v in pool.items()}


def pct(decimals=1):
    return FuncFormatter(lambda v, _: ("%." + str(decimals) + "f%%") % (v * 100))


def save(fig, name, note):
    for ax in fig.axes:
        if ax.patches:
            ax.grid(axis="x", visible=False) # No vertical lines through the bars
    fig.text(0.01, 0.01, "\n".join(textwrap.wrap(note, 120)), fontsize=7.5, color="#555555", ha="left", va="bottom")
    os.makedirs(OUT, exist_ok=True)
    fig.savefig(os.path.join(OUT, name))
    plt.close(fig)


def chart_fpr(w3):
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    fig.subplots_adjust(bottom=0.2, top=0.88)
    x = range(len(IDS))
    for offset, s in ((-0.18, "Standard"), (0.18, "Mixed")):
        vals = [w3[(i, s)]["fpr"] for i in IDS]
        lows = [w3[(i, s)]["fpr"] - w3[(i, s)]["ci"][0] for i in IDS]
        highs = [w3[(i, s)]["ci"][1] - w3[(i, s)]["fpr"] for i in IDS]
        ax.bar([v + offset for v in x], vals, width=0.34, color=COLORS[s], label=s, edgecolor="white", linewidth=2)
        ax.errorbar([v + offset for v in x], vals, yerr=[lows, highs], fmt="none", ecolor=TEXT, elinewidth=0.8, capsize=2)
    ax.scatter(list(x), [w3[(i, "Mixed")]["theory"] for i in IDS], marker="_", s=420, color=THEORY, linewidths=2,
               label="Theory (1 - e^(-kn/m))^k", zorder=5)
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(pct(1))
    ax.set_xticks(list(x))
    ax.set_xticklabels(["%s\nm=%dk k=%d" % (i, w3[(i, "Mixed")]["m"] // 1000, w3[(i, "Mixed")]["k"]) for i in IDS], fontsize=8)
    ax.set_ylabel("False positive rate (log scale)")
    ax.set_title("Week 3, real word list: measured FPR vs theory")
    ax.legend(loc="upper right", fontsize=9)
    save(fig, "01_week3_fpr_vs_theory.png", "Pooled over 5 seeds (250,000 non-member queries per bar), whiskers = Wilson 95% "
         "interval. Source: results/week3/week3_experiment_results.csv. n = 50,000 real English words.")


def chart_ratio(w2, w3):
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    fig.subplots_adjust(bottom=0.2, top=0.88, right=0.8)
    x = list(range(len(IDS)))
    for s in ("Standard", "Mixed"):
        for data, style, name in ((w3, "-", "real words (W3)"), (w2, "--", "random strings (W2)")):
            vals = [data[(i, s)]["ratio"] for i in IDS]
            ax.plot(x, vals, style, color=COLORS[s], linewidth=2, marker="o", markersize=5)
            dy = 7 if style == "-" else -7
            ax.annotate("%s, %s" % (s, name), (x[-1], vals[-1]), xytext=(8, dy), textcoords="offset points",
                        fontsize=8.5, color=TEXT, va="center")
    ax.axhline(1.0, color=THEORY, linewidth=1, linestyle=":")
    ax.set_xticks(x)
    ax.set_xticklabels(IDS)
    ax.set_ylabel("Measured FPR / theory FPR")
    ax.set_title("Same pattern on random and real data")
    save(fig, "02_week2_vs_week3_ratio.png", "Ratio 1.0 = matches theory. Mixed stays near 1.0 on both datasets; Standard "
         "with even m is 1.2x to 4x higher on both. Sources: results/week2 and results/week3 experiment CSV files.")


def chart_hash(c3):
    order = ["Standard even m", "Mixed even m", "Standard prime m", "Mixed prime m"]
    fig, ax = plt.subplots(figsize=(7.6, 4.4))
    fig.subplots_adjust(bottom=0.2, top=0.88)
    vals = [c3[k]["fpr"] for k in order]
    errs = [[c3[k]["fpr"] - c3[k]["ci"][0] for k in order], [c3[k]["ci"][1] - c3[k]["fpr"] for k in order]]
    ax.bar(range(4), vals, color=[COLORS[k.split()[0]] for k in order], width=0.55, edgecolor="white", linewidth=2)
    ax.errorbar(range(4), vals, yerr=errs, fmt="none", ecolor=TEXT, elinewidth=0.8, capsize=3)
    ax.axhline(c3[order[0]]["theory"], color=THEORY, linestyle="--", linewidth=1.2)
    ax.text(0.99, 0.97, "dashed line = theory %.3f%%" % (c3[order[0]]["theory"] * 100), transform=ax.transAxes,
            fontsize=8.5, color=TEXT, ha="right", va="top")
    for i, v in enumerate(vals):
        ax.annotate("%.3f%%\neven share %.1f%%" % (v * 100, c3[order[i]]["even"] * 100), (i, v), xytext=(0, 10),
                    textcoords="offset points", ha="center", fontsize=8, color=TEXT)
    ax.set_xticks(range(4))
    ax.set_xticklabels(["Standard\nm=500,000", "Mixed\nm=500,000", "Standard\nm=500,009 (prime)", "Mixed\nm=500,009 (prime)"],
                       fontsize=8.5)
    ax.yaxis.set_major_formatter(pct(1))
    ax.set_ylim(0, max(vals) * 1.35)
    ax.set_ylabel("False positive rate")
    ax.set_title("Week 3: parity problem of Standard with even m (k = 7)")
    save(fig, "03_week3_hash_comparison.png", "Real word list, n = 50,000, pooled over 5 seeds, whiskers = Wilson 95% interval. "
         "Even share = share of hash positions on even indices (0.5 expected). Source: results/week3/week3_hash_comparison.csv.")


def chart_timing(b3):
    fig, axes = plt.subplots(1, 2, figsize=(9.2, 4.2), sharey=True)
    fig.subplots_adjust(bottom=0.22, top=0.86, wspace=0.08)
    x = list(range(len(IDS)))
    for ax, col, title in ((axes[0], "ns_per_insert", "Insert"), (axes[1], "ns_per_query", "Query")):
        for offset, s in ((-0.18, "Standard"), (0.18, "Mixed")):
            ax.bar([v + offset for v in x], [float(b3[(i, s)][col]) for i in IDS], width=0.34, color=COLORS[s],
                   label=s, edgecolor="white", linewidth=1.5)
        ax.set_xticks(x)
        ax.set_xticklabels(IDS, fontsize=8)
        ax.set_title(title + " (ns per item)", fontsize=11)
    axes[0].set_ylabel("Median time per item (ns)")
    axes[1].legend(loc="upper right", fontsize=9)
    fig.suptitle("Week 3 timing on real words: Standard vs Mixed", fontweight="bold")
    save(fig, "04_week3_timing.png", "Seed 42, median of 9 runs on one Linux cloud machine. Times depend on the computer and "
         "its load; only compare bars from this one run. Source: results/week3/week3_benchmark_results.csv.")


def main():
    w2 = pooled("results/week2/week2_experiment_results.csv")
    w3 = pooled("results/week3/week3_experiment_results.csv")
    b2 = bench("results/week2/week2_benchmark_results.csv")
    b3 = bench("results/week3/week3_benchmark_results.csv")
    c2 = comparison_pool("results/week2/week2_hash_comparison.csv")
    c3 = comparison_pool("results/week3/week3_hash_comparison.csv")
    with open("results/week3/week3_vs_week2_comparison.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["id", "strategy", "m", "k", "theory_fpr", "w2_fpr", "w2_ci_low", "w2_ci_high", "w2_theory_inside_ci",
                    "w2_ratio", "w3_fpr", "w3_ci_low", "w3_ci_high", "w3_theory_inside_ci", "w3_ratio",
                    "w3_minus_w2_points", "w2_seed_sd", "w3_seed_sd", "w2_saved_all_queries", "w3_saved_all_queries",
                    "w2_saved_nonmembers", "w3_saved_nonmembers", "w2_fill", "w3_fill",
                    "w2_ns_insert", "w3_ns_insert", "w2_ns_query", "w3_ns_query"])
        for s in ("Standard", "Mixed"):
            for i in IDS:
                a, b = w2[(i, s)], w3[(i, s)]
                w.writerow([i, s, b["m"], b["k"], "%.6f" % b["theory"], "%.6f" % a["fpr"], "%.6f" % a["ci"][0],
                            "%.6f" % a["ci"][1], "yes" if a["inside"] else "no", "%.3f" % a["ratio"], "%.6f" % b["fpr"],
                            "%.6f" % b["ci"][0], "%.6f" % b["ci"][1], "yes" if b["inside"] else "no", "%.3f" % b["ratio"],
                            "%.4f" % ((b["fpr"] - a["fpr"]) * 100), "%.6f" % a["seed_sd"], "%.6f" % b["seed_sd"],
                            "%.4f" % a["saved"], "%.4f" % b["saved"], "%.4f" % a["nonsaved"],
                            "%.4f" % b["nonsaved"], "%.4f" % a["fill"], "%.4f" % b["fill"],
                            b2[(i, s)]["ns_per_insert"], b3[(i, s)]["ns_per_insert"], b2[(i, s)]["ns_per_query"],
                            b3[(i, s)]["ns_per_query"]])
    lines = ["WEEK 3 ANALYSIS (generated by tools/make_week3_charts.py from the CSV files)", ""]
    for name, data in (("Week 2 random strings", w2), ("Week 3 real words", w3)):
        for s in ("Standard", "Mixed"):
            inside = sum(1 for i in IDS if data[(i, s)]["inside"])
            ratios = [data[(i, s)]["ratio"] for i in IDS]
            fn = sum(data[(i, s)]["fn"] for i in IDS)
            gaps = [abs(data[(i, s)]["fpr"] - data[(i, s)]["theory"]) * 100 for i in IDS]
            lines.append("%s, %s: theory inside the 95%% interval in %d of 8 settings; measured/theory %.3f to %.3f; "
                         "largest |gap| %.3f points; FN total %d" % (name, s, inside, min(ratios), max(ratios), max(gaps), fn))
    lines.append("")
    lines.append("Per setting, pooled FPR (95% interval) | theory | ratio | per-seed SD:")
    for i in IDS:
        for s in ("Standard", "Mixed"):
            a, b = w2[(i, s)], w3[(i, s)]
            lines.append("  %s %-8s m=%-7d k=%-2d theory %.3f%% | W2 %.3f%% [%.3f, %.3f] x%.3f sd %.3f | "
                         "W3 %.3f%% [%.3f, %.3f] x%.3f sd %.3f"
                         % (i, s, b["m"], b["k"], b["theory"] * 100, a["fpr"] * 100, a["ci"][0] * 100, a["ci"][1] * 100,
                            a["ratio"], a["seed_sd"] * 100, b["fpr"] * 100, b["ci"][0] * 100, b["ci"][1] * 100,
                            b["ratio"], b["seed_sd"] * 100))
    lines.append("")
    lines.append("Hash comparison, k = 7 (pooled over 5 seeds):")
    for key in ("Standard even m", "Mixed even m", "Standard prime m", "Mixed prime m"):
        lines.append("  %-17s W2 %.3f%% (even share %.4f) | W3 %.3f%% [%.3f, %.3f] (even share %.4f) | theory %.3f%%"
                     % (key, c2[key]["fpr"] * 100, c2[key]["even"], c3[key]["fpr"] * 100, c3[key]["ci"][0] * 100,
                        c3[key]["ci"][1] * 100, c3[key]["even"], c3[key]["theory"] * 100))
    lines.append("")
    lines.append("Timing (seed 42, median of 9 runs, same machine within one run):")
    for name, b in (("W2", b2), ("W3", b3)):
        for col in ("ns_per_insert", "ns_per_query"):
            st = statistics.mean(float(b[(i, "Standard")][col]) for i in IDS)
            mx = statistics.mean(float(b[(i, "Mixed")][col]) for i in IDS)
            lines.append("  %s %-13s mean over E01-E08: Standard %.1f ns, Mixed %.1f ns (Mixed/Standard %.3f)"
                         % (name, col, st, mx, mx / st))
    lines.append("")
    lines.append("Early exit (W3): probes per non-member query; saved share of all probes (members + non-members,")
    lines.append("saved_ratio in the CSV) and saved share of non-member probes only (members always check k bits):")
    for i in IDS:
        lines.append("  %s Standard %.3f probes, saved %.2f%% of all, %.2f%% of non-member | "
                     "Mixed %.3f probes, saved %.2f%% of all, %.2f%% of non-member"
                     % (i, w3[(i, "Standard")]["probes"], w3[(i, "Standard")]["saved"] * 100,
                        w3[(i, "Standard")]["nonsaved"] * 100, w3[(i, "Mixed")]["probes"],
                        w3[(i, "Mixed")]["saved"] * 100, w3[(i, "Mixed")]["nonsaved"] * 100))
    with open("results/week3/week3_analysis.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines))
    chart_fpr(w3)
    chart_ratio(w2, w3)
    chart_hash(c3)
    chart_timing(b3)


if __name__ == "__main__":
    main()
