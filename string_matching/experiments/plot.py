from pathlib import Path
import pandas as pd
import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt

BASE = Path(__file__).resolve().parent
OUTPUT = BASE / "figures"
OUTPUT.mkdir(exist_ok=True)

df = pd.read_csv(BASE / "results.csv")

algorithms = ["Naive", "KMP", "Rabin-Karp"]

input_types = [
    "Random",
    "Repeated",
    "WorstCase",
    "NoMatch"
]

def draw(data, x, y, title, filename,
         xlabel, ylabel, xlog=False):

    fig, ax = plt.subplots(figsize=(8, 5))

    for algorithm in algorithms:
        sub = data[
            data["algorithm"] == algorithm
        ].sort_values(x)

        ax.plot(
            sub[x],
            sub[y],
            marker="o",
            linewidth=2,
            label=algorithm
        )

    if xlog:
        ax.set_xscale("log")
    else:
        ax.set_xticks([8, 32, 128])

    if y == "comparisons":
        ax.set_yscale("symlog", linthresh=1)
    else:
        ax.set_yscale("log")

    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.set_title(title)
    ax.legend()
    ax.grid(True, alpha=0.3)

    fig.tight_layout()
    fig.savefig(OUTPUT / filename, dpi=300)
    plt.close(fig)


for t in input_types:

    data = df[
        (df["input_type"] == t)
        & (df["pattern_length"] == 128)
    ]

    draw(
        data,
        "text_length",
        "time_us",
        f"Execution Time - {t}",
        f"time_{t}.png",
        "Text Length (n)",
        "Execution Time (us)",
        True
    )

    draw(
        data,
        "text_length",
        "comparisons",
        f"Character Comparisons - {t}",
        f"comparisons_{t}.png",
        "Text Length (n)",
        "Character Comparisons",
        True
    )

    data = df[
        (df["input_type"] == t)
        & (df["text_length"] == 1000000)
    ]

    draw(
        data,
        "pattern_length",
        "time_us",
        f"Effect of Pattern Length - {t}",
        f"pattern_{t}.png",
        "Pattern Length (m)",
        "Execution Time (us)"
    )

print("All 12 figures generated successfully!")
print(f"Saved to: {OUTPUT}")
