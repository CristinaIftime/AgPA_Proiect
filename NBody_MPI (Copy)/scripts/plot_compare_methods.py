import pandas as pd
import matplotlib.pyplot as plt


df = pd.read_csv("../results/compare_methods.csv")

for n in df["N"].unique():
    subset = df[df["N"] == n]

    plt.figure(figsize=(10, 6))

    for method in subset["method"].unique():
        method_data = subset[subset["method"] == method]

        plt.plot(
            method_data["processes"],
            method_data["time_seconds"],
            marker="o",
            label=method
        )

    plt.xlabel("Number of processes")
    plt.ylabel("Execution time (seconds)")
    plt.title(f"Allgather vs Ring-pass Comparison (N={n})")
    plt.legend()
    plt.grid(True)

    output_path = f"../results/compare_methods_N{n}.png"
    plt.savefig(output_path, dpi=300)
    plt.show()

    print(f"Saved {output_path}")