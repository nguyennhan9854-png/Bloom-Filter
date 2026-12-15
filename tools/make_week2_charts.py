"""Draw the Week 2 charts from the CSV files in results/week2 (no number is typed in by hand).

Usage (from the project root): python tools/make_week2_charts.py
Needs matplotlib. Output: docs/week2/charts/*.png
"""
import csv
import math
import os
import textwrap
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter

RESULTS = "results/week2"
OUT = "docs/week2/charts"
STANDARD = "#257de0"   # Categorical slot 1
MIXED = "#f47230"      # Categorical slot 2
THEORY = "#666666"     # Secondary text ink, dashed
TEXT = "#191919"
GRID = "#e6e6e6"
COLORS = {"Standard": STANDARD, "Mixed": MIXED}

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


def read(name):
    with open(os.path.join(RESULTS, name), encoding="utf-8") as f:
        return list(csv.DictReader(f))


def pct(decimals=1):
    return FuncFormatter(lambda v, _: ("%." + str(decimals) + "f%%") % (v * 100))


def pooled_rows():
    """Pool FP and TN over the five seeds for each (id, strategy)."""
    pool = defaultdict(lambda: {"fp": 0, "tn": 0, "fill": [], "saved": [], "nonprobes": 0})
    info = {}
    for r in read("week2_experiment_results.csv"):
        key = (r["id"], r["strategy"].split()[0])
        p = pool[key]
        p["fp"] += int(r["fp"])
        p["tn"] += int(r["tn"])
        p["fill"].append(float(r["fill_ratio"]))
        p["nonprobes"] += int(r["nonmember_probes"])
        info[key] = r
    rows = {}
    for key, p in pool.items():
        n = p["fp"] + p["tn"]
        r = info[key]
        rows[key] = {
            "m": int(r["m"]), "k": int(r["k"]), "fpr": p["fp"] / n, "ci": wilson(p["fp"], n),
            "theory": float(r["theory_fpr"]), "fill": sum(p["fill"]) / len(p["fill"]),
            "expected_fill": float(r["expected_fill"]), "probes_per_nonmember": p["nonprobes"] / n,
            "kopt": float(r["k_opt"]),
        }
    return rows


def label_end(ax, x, y, text, color, dy=0):
    ax.annotate(text, (x, y), xytext=(6, dy), textcoords="offset points", color=TEXT, fontsize=9,
                va="center", ha="left")
    ax.plot([], [])


def save(fig, name, note):
    width = int(fig.get_figwidth() * 15)
    lines = textwrap.wrap(note, width)
    fig.text(0.01, 0.01, "\n".join(lines), fontsize=8, color="#666666", ha="left", va="bottom")
    fig.tight_layout(rect=(0, 0.03 + 0.03 * len(lines), 1, 1))
    fig.savefig(os.path.join(OUT, name))
    plt.close(fig)
    print("saved", name)


SOURCE = "Source: results/week2/week2_experiment_results.csv, n = 50,000 members, 5 seeds pooled (250,000 non-member queries)."


def chart_fpr_overview(rows):
    ids = ["E01", "E02", "E03", "E04", "E05", "E06", "E07", "E08"]
    fig, ax = plt.subplots(figsize=(9, 4.6))
    x = list(range(len(ids)))
    for offset, strategy in ((-0.12, "Standard"), (0.12, "Mixed")):
        ys = [rows[(i, strategy)]["fpr"] for i in ids]
        lo = [ys[j] - rows[(i, strategy)]["ci"][0] for j, i in enumerate(ids)]
        hi = [rows[(i, strategy)]["ci"][1] - ys[j] for j, i in enumerate(ids)]
        ax.errorbar([v + offset for v in x], ys, yerr=[lo, hi], fmt="o", ms=7, color=COLORS[strategy],
                    elinewidth=2, capsize=0, label=strategy + " hash (measured, 95% CI)")
    for j, i in enumerate(ids):
        t = rows[(i, "Mixed")]["theory"]
        ax.plot([j - 0.32, j + 0.32], [t, t], color=THEORY, lw=2, ls="--",
                label="Theory (1 - e^(-kn/m))^k" if j == 0 else None)
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(pct(1))
    ax.set_xticks(x)
    ax.set_xticklabels(["%s\nm=%dk, k=%d" % (i, rows[(i, "Mixed")]["m"] // 1000, rows[(i, "Mixed")]["k"]) for i in ids],
                       fontsize=8.5)
    ax.set_ylabel("False positive rate (log scale)")
    ax.set_title("Measured vs theoretical FPR, all eight settings")
    ax.legend(loc="upper right", fontsize=9)
    save(fig, "01_fpr_measured_vs_theory.png", SOURCE)


def chart_line(rows, ids, xkey, xlabel, title, name, kopt=None):
    fig, ax = plt.subplots(figsize=(7.5, 4.6))
    xs = [rows[(i, "Mixed")][xkey] for i in ids]
    th = [rows[(i, "Mixed")]["theory"] for i in ids]
    ax.plot(xs, th, color=THEORY, lw=2, ls="--")
    for strategy in ("Standard", "Mixed"):
        ys = [rows[(i, strategy)]["fpr"] for i in ids]
        ax.plot(xs, ys, color=COLORS[strategy], lw=2, marker="o", ms=7)
        label_end(ax, xs[-1], ys[-1], strategy, COLORS[strategy], dy=8 if strategy == "Standard" else -4)
    ax.annotate("Theory (dashed)", (xs[1], th[1]), xytext=(-4, -16), textcoords="offset points", ha="right",
                fontsize=9, color=TEXT)
    if kopt is not None:
        ax.axvline(kopt, color="#999999", lw=1, ls=":")
        ax.annotate("k_opt = %.2f" % kopt, (kopt, ax.get_ylim()[1]), xytext=(4, -12), textcoords="offset points",
                    fontsize=9, color=TEXT)
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(pct(1))
    ax.set_xticks(xs)
    if xkey == "m":
        ax.set_xticklabels(["%dk" % (v // 1000) for v in xs])
    ax.set_xlim(min(xs) - (max(xs) - min(xs)) * 0.05, max(xs) + (max(xs) - min(xs)) * 0.18)
    ax.set_xlabel(xlabel)
    ax.set_ylabel("False positive rate (log scale)")
    ax.set_title(title)
    save(fig, name, SOURCE)


def chart_fill(rows):
    ids = ["E05", "E01", "E02", "E06", "E07", "E08", "E03", "E04"]
    ids = sorted(ids, key=lambda i: rows[(i, "Mixed")]["expected_fill"])
    fig, ax = plt.subplots(figsize=(8.5, 4.6))
    x = list(range(len(ids)))
    for offset, strategy in ((-0.12, "Standard"), (0.12, "Mixed")):
        ax.plot([v + offset for v in x], [rows[(i, strategy)]["fill"] for i in ids], "o", ms=7,
                color=COLORS[strategy], label=strategy + " hash (measured)")
    for j, i in enumerate(ids):
        e = rows[(i, "Mixed")]["expected_fill"]
        ax.plot([j - 0.32, j + 0.32], [e, e], color=THEORY, lw=2, ls="--",
                label="Expected 1 - e^(-kn/m)" if j == 0 else None)
    ax.yaxis.set_major_formatter(pct(0))
    ax.set_xticks(x)
    ax.set_xticklabels(["%s\nk=%d, m=%dk" % (i, rows[(i, "Mixed")]["k"], rows[(i, "Mixed")]["m"] // 1000) for i in ids],
                       fontsize=8.5)
    ax.set_ylabel("Fill ratio (set bits / m)")
    ax.set_title("Fill ratio: Standard with even m sets fewer bits than expected")
    ax.legend(loc="upper left", fontsize=9)
    save(fig, "04_fill_ratio.png", SOURCE)


def chart_timing():
    bench = read("week2_benchmark_results.csv")
    ids = ["E05", "E02", "E06", "E07", "E08"]
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.4), sharey=True)
    for ax, column, title in ((axes[0], "ns_per_insert", "Insert time per item"),
                              (axes[1], "ns_per_query", "Query time per query")):
        for strategy in ("Standard", "Mixed"):
            rows = {r["id"]: r for r in bench if r["strategy"].startswith(strategy)}
            ks = [int(rows[i]["k"]) for i in ids]
            ys = [float(rows[i][column]) for i in ids]
            ax.plot(ks, ys, color=COLORS[strategy], lw=2, marker="o", ms=7, label=strategy)
        ax.set_xticks([1, 3, 5, 7, 10])
        ax.set_xlabel("k (m = 500,000)")
        ax.set_title(title)
    axes[0].set_ylabel("Nanoseconds (median of 9 runs)")
    axes[0].legend(loc="upper left", fontsize=9)
    save(fig, "05_timing.png", "Source: results/week2/week2_benchmark_results.csv, seed 42, Linux cloud workspace "
         "(2 cores). Times depend on the computer.")


def chart_early_exit(rows):
    ids = ["E05", "E02", "E06", "E07", "E08"]
    fig, ax = plt.subplots(figsize=(7.5, 4.6))
    ks = [rows[(i, "Mixed")]["k"] for i in ids]
    ax.plot(ks, ks, color=THEORY, lw=2, ls="--")
    label_end(ax, ks[-1], ks[-1], "No early exit (k probes)", THEORY)
    for strategy in ("Standard", "Mixed"):
        ys = [rows[(i, strategy)]["probes_per_nonmember"] for i in ids]
        ax.plot(ks, ys, color=COLORS[strategy], lw=2, marker="o", ms=7)
        label_end(ax, ks[-1], ys[-1], strategy, COLORS[strategy], dy=7 if strategy == "Standard" else -7)
    ax.set_xticks(ks)
    ax.set_xlim(0.5, 14.5)
    ax.set_xlabel("k (m = 500,000)")
    ax.set_ylabel("Average probes per non-member query")
    ax.set_title("Early exit: non-member queries stop after about 2 probes")
    save(fig, "06_early_exit.png", SOURCE + " Members always use k probes.")


def chart_memory(rows):
    ids = ["E01", "E02", "E03", "E04"]
    fig, ax = plt.subplots(figsize=(7.5, 4.6))
    kb = [rows[(i, "Mixed")]["m"] / 8 / 1000 for i in ids]
    for strategy in ("Standard", "Mixed"):
        ys = [rows[(i, strategy)]["fpr"] for i in ids]
        ax.plot(kb, ys, color=COLORS[strategy], lw=2, marker="o", ms=7)
        label_end(ax, kb[-1], ys[-1], strategy, COLORS[strategy], dy=7 if strategy == "Standard" else -7)
    ax.set_xticks(kb)
    ax.set_xticklabels(["%s\n%.1f kB\n%d bits/item" % (i, x, rows[(i, "Mixed")]["m"] // 50000)
                        for x, i in zip(kb, ids)], fontsize=8.5)
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(pct(1))
    ax.set_xlim(20, 150)
    ax.set_xlabel("Bit array memory m / 8 (k = 3, n = 50,000)")
    ax.set_ylabel("False positive rate (log scale)")
    ax.set_title("Memory vs FPR: more bits per item, fewer false positives")
    save(fig, "07_memory_vs_fpr.png", SOURCE + " std::vector<bool> reserves at most 8 bytes more.")


def chart_hash_comparison():
    data = read("week2_hash_comparison.csv")
    groups = [("Standard", "even"), ("Mixed", "even"), ("Standard", "prime"), ("Mixed", "prime")]
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.4))
    for j, (strategy, kind) in enumerate(groups):
        rows = [r for r in data if r["strategy"].startswith(strategy) and r["label"].endswith(kind + " m")]
        fp = sum(int(r["fp"]) for r in rows)
        n = fp + sum(int(r["tn"]) for r in rows)
        lo, hi = wilson(fp, n)
        axes[0].errorbar([j], [fp / n], yerr=[[fp / n - lo], [hi - fp / n]], fmt="o", ms=8, elinewidth=2,
                         color=COLORS[strategy])
        share = sum(float(r["even_hit_share"]) for r in rows) / len(rows)
        axes[1].plot([j], [share], "o", ms=8, color=COLORS[strategy])
        axes[1].annotate("%.1f%%" % (share * 100), (j, share), xytext=(0, 10), textcoords="offset points",
                         ha="center", fontsize=9, color=TEXT)
    theory = float(data[0]["theory_fpr"])
    axes[0].axhline(theory, color=THEORY, lw=2, ls="--")
    axes[0].annotate("Theory %.3f%%" % (theory * 100), (-0.45, theory), xytext=(0, -14), textcoords="offset points",
                     ha="left", fontsize=9, color=TEXT)
    axes[1].axhline(0.5, color=THEORY, lw=2, ls="--")
    labels = ["Standard\neven m", "Mixed\neven m", "Standard\nprime m", "Mixed\nprime m"]
    for ax in axes:
        ax.set_xticks(range(4))
        ax.set_xticklabels(labels, fontsize=9)
        ax.set_xlim(-0.5, 3.6)
    axes[0].yaxis.set_major_formatter(pct(1))
    axes[0].set_ylim(0, 0.025)
    axes[0].set_ylabel("Measured FPR (5 seeds pooled, 95% CI)")
    axes[0].set_title("FPR, k = 7")
    axes[1].yaxis.set_major_formatter(pct(0))
    axes[1].set_ylim(0.4, 0.8)
    axes[1].set_ylabel("Share of the k positions on even bits")
    axes[1].set_title("Even-bit share (ideal 50%)")
    save(fig, "08_hash_comparison.png", "Source: results/week2/week2_hash_comparison.csv. Even m = 500,000, "
         "prime m = 500,009, n = 50,000, k = 7.")


def main():
    os.makedirs(OUT, exist_ok=True)
    rows = pooled_rows()
    chart_fpr_overview(rows)
    chart_line(rows, ["E01", "E02", "E03", "E04"], "m", "Bit array size m (k = 3, n = 50,000)",
               "Effect of m: FPR falls as m grows (k = 3)", "02_effect_of_m.png")
    chart_line(rows, ["E05", "E02", "E06", "E07", "E08"], "k", "Number of hash positions k (m = 500,000)",
               "Effect of k: lowest FPR near k_opt (m = 500,000)", "03_effect_of_k.png",
               kopt=rows[("E07", "Mixed")]["kopt"])
    chart_fill(rows)
    chart_timing()
    chart_early_exit(rows)
    chart_memory(rows)
    chart_hash_comparison()


if __name__ == "__main__":
    main()
