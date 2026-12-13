import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "report"

ALGOS = ["fullSort", "minHeap", "quickSelect"]

LABELS = {
    "fullSort": "Full Sort",
    "minHeap": "Min Heap",
    "quickSelect": "Quickselect"
}

COLORS = {
    "fullSort": "#8796AD",
    "minHeap": "#27956C",
    "quickSelect": "#5485CE"
}

with open(OUT / "results.csv", encoding="utf-8") as f:
    rows = list(csv.DictReader(f))

assert len(rows) == 42
assert all(r["correct"] == "1" for r in rows)

for r in rows:
    for key in ["n", "k", "compares", "moves", "extraBytes"]:
        r[key] = int(r[key])
    r["millis"] = float(r["millis"])

plt.rcParams.update({
    "font.size": 11,
    "axes.spines.top": False,
    "axes.spines.right": False
})

def save(fig, name):
    fig.tight_layout()

    for ext in ["png", "svg"]:
        path = OUT / f"{name}.{ext}"
        fig.savefig(path, dpi=300, bbox_inches="tight")
        print("wrote", path.name)

    plt.close(fig)

def lineChart(scope, xkey, field, ylabel,
              title, name, log_y=True):

    fig, ax = plt.subplots(figsize=(8, 4.8))

    for algo in ALGOS:
        data = sorted(
            [r for r in rows
             if r["scope"] == scope
             and r["algo"] == algo],
            key=lambda r: r[xkey]
        )

        ax.plot(
            [r[xkey] for r in data],
            [r[field] for r in data],
            marker="o",
            linewidth=2,
            color=COLORS[algo],
            label=LABELS[algo]
        )

    ax.set_xscale("log")

    if log_y:
        ax.set_yscale("log")

    ax.set_xlabel(xkey.upper())
    ax.set_ylabel(ylabel)
    ax.set_title(title)
    ax.grid(True, alpha=0.25)
    ax.legend()

    save(fig, name)

def shapeChart(field, ylabel, title, name):

    kinds = [
        "random", "sorted",
        "reversed", "few-unique"
    ]

    x = np.arange(len(kinds))
    width = 0.25

    fig, ax = plt.subplots(figsize=(8, 4.8))

    for i, algo in enumerate(ALGOS):
        values = [
            next(
                r[field] for r in rows
                if r["scope"] == "input-shapes"
                and r["input"] == kind
                and r["algo"] == algo
            )
            for kind in kinds
        ]

        ax.bar(
            x + (i - 1) * width,
            values,
            width,
            label=LABELS[algo],
            color=COLORS[algo]
        )

    ax.set_xticks(x)
    ax.set_xticklabels([
        "Random", "Sorted",
        "Reversed", "Few unique"
    ])

    ax.set_ylabel(ylabel)
    ax.set_title(title)
    ax.set_yscale("log")
    ax.grid(axis="y", alpha=0.25)
    ax.legend()

    save(fig, name)

# Experiment 1: N growth
lineChart(
    "growth", "n", "millis",
    "Execution time (ms)",
    "Execution Time vs N (K=100)",
    "growth-time"
)

lineChart(
    "growth", "n", "compares",
    "Comparisons",
    "Comparisons vs N (K=100)",
    "growth-compares"
)

lineChart(
    "growth", "n", "moves",
    "Moves",
    "Moves vs N (K=100)",
    "growth-moves"
)

# Experiment 2: K growth
lineChart(
    "k-growth", "k", "millis",
    "Execution time (ms)",
    "Execution Time vs K (N=100,000)",
    "k-growth-time"
)

lineChart(
    "k-growth", "k", "compares",
    "Comparisons",
    "Comparisons vs K (N=100,000)",
    "k-growth-compares"
)

lineChart(
    "k-growth", "k", "extraBytes",
    "Additional allocated memory (bytes)",
    "Memory vs K (N=100,000)",
    "k-growth-memory",
    log_y=False
)

# Experiment 3: Input shapes
shapeChart(
    "millis", "Execution time (ms)",
    "Execution Time by Input Type",
    "input-shapes-time"
)

shapeChart(
    "compares", "Comparisons",
    "Comparisons by Input Type",
    "input-shapes-compares"
)

shapeChart(
    "moves", "Moves",
    "Moves by Input Type",
    "input-shapes-moves"
)

print("All charts generated successfully.")
