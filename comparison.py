import os
import math
import matplotlib.pyplot as plt

DATA_DIR = os.path.dirname(os.path.abspath(__file__))
PLOTS_DIR = os.path.join(DATA_DIR, "plots")
os.makedirs(PLOTS_DIR, exist_ok=True)

SIZES = list(range(100, 3001, 100))

DATASETS = [
    ("rand", "Random"),
    ("back", "Reversed"),
    ("almost", "Almost sorted"),
    ("pref", "Common prefixes"),
]

SORTS = {
    1: "LCP MergeSort",
    2: "3-way String QuickSort",
    3: "MSD Radix Sort",
    4: "MSD Radix + QuickSort",
    5: "Standard QuickSort",
    6: "Standard MergeSort",
}


def load(dataset_prefix, sort_id):
    path = os.path.join(DATA_DIR, f"{dataset_prefix}{sort_id}.txt")
    times, cmps = [], []
    with open(path) as f:
        for line in f:
            t, c = line.strip().split()
            times.append(float(t))
            cmps.append(int(c))
    return times, cmps


def plot_time_all(dataset_prefix, dataset_title):
    plt.figure(figsize=(10, 6))
    for sid, name in SORTS.items():
        times, _ = load(dataset_prefix, sid)
        plt.plot(SIZES, times, marker="o", markersize=3, label=name)
    plt.title(f"Time comparison (all 6 sorts) - {dataset_title}")
    plt.xlabel("Array size")
    plt.ylabel("Time, microseconds")
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(PLOTS_DIR, f"time_all_{dataset_prefix}.png"), dpi=150)


def plot_cmp_compare(dataset_prefix, dataset_title):
    plt.figure(figsize=(10, 6))
    for sid in (1, 2, 5, 6):
        _, cmps = load(dataset_prefix, sid)
        plt.plot(SIZES, cmps, marker="o", markersize=3, label=SORTS[sid])
    plt.title(f"Character comparisons (sorts 1, 2, 5, 6) - {dataset_title}")
    plt.xlabel("Array size")
    plt.ylabel("Average character comparisons")
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(PLOTS_DIR, f"cmp_compare_{dataset_prefix}.png"), dpi=150)


SPECIALIZED = [1, 2, 3, 4]

THEORY = {
    1: ("n log n + N", lambda n: n * math.log2(n) + n * 105),
    2: ("n log n + N", lambda n: n * math.log2(n) + n * 105),
    3: ("N", lambda n: n * 105),
    4: ("N + n log n", lambda n: n * 105 + n * math.log2(n)),
}


def plot_sort_vs_theory(sort_id):
    fig, axes = plt.subplots(2, 2, figsize=(13, 9))
    fig.suptitle(f"{SORTS[sort_id]}: empirical vs theoretical")
    theo_label, theo_fn = THEORY[sort_id]
    for ax, (prefix, title) in zip(axes.flat, DATASETS):
        times, _ = load(prefix, sort_id)
        theo_raw = [theo_fn(n) for n in SIZES]
        scale = times[-1] / theo_raw[-1] if theo_raw[-1] > 0 else 1.0
        theo_scaled = [scale * v for v in theo_raw]
        ax.plot(SIZES, times, marker="o", markersize=3, label="empirical")
        ax.plot(SIZES, theo_scaled, linestyle="--", label=f"theoretical ~ {theo_label}")
        ax.set_title(title)
        ax.set_xlabel("Array size")
        ax.set_ylabel("Time, microseconds")
        ax.grid(True, linestyle="--", alpha=0.5)
        ax.legend()
    fig.tight_layout()
    fig.savefig(os.path.join(PLOTS_DIR, f"theory_sort{sort_id}.png"), dpi=150)


def main():
    for prefix, title in DATASETS:
        plot_time_all(prefix, title)
        plot_cmp_compare(prefix, title)
    for sid in SPECIALIZED:
        plot_sort_vs_theory(sid)
    plt.show()


if __name__ == "__main__":
    main()
