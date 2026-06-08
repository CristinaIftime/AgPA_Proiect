import pandas as pd
import matplotlib.pyplot as plt


df = pd.read_csv("../results/strong_scaling_mpi.csv")

df["speedup"] = 0.0
df["efficiency"] = 0.0

for n in df["N"].unique():
    subset = df[df["N"] == n]
    t1 = subset[subset["processes"] == 1]["time_seconds"].iloc[0]

    df.loc[df["N"] == n, "speedup"] = t1 / df.loc[df["N"] == n, "time_seconds"]
    df.loc[df["N"] == n, "efficiency"] = (
        df.loc[df["N"] == n, "speedup"] / df.loc[df["N"] == n, "processes"] * 100
    )


plt.figure(figsize=(10, 6))

for n in df["N"].unique():
    subset = df[df["N"] == n]

    plt.plot(
        subset["processes"],
        subset["speedup"],
        marker="o",
        label=f"N={n}"
    )

plt.xlabel("Number of processes")
plt.ylabel("Speedup")
plt.title("Strong Scaling Speedup")
plt.legend()
plt.grid(True)
plt.savefig("../results/strong_scaling_speedup.png", dpi=300)
plt.show()


plt.figure(figsize=(10, 6))

for n in df["N"].unique():
    subset = df[df["N"] == n]

    plt.plot(
        subset["processes"],
        subset["efficiency"],
        marker="o",
        label=f"N={n}"
    )

plt.xlabel("Number of processes")
plt.ylabel("Efficiency (%)")
plt.title("Strong Scaling Efficiency")
plt.legend()
plt.grid(True)
plt.savefig("../results/strong_scaling_efficiency.png", dpi=300)
plt.show()


df.to_csv("../results/strong_scaling_with_metrics.csv", index=False)

print(df)
print("\nSaved:")
print("../results/strong_scaling_speedup.png")
print("../results/strong_scaling_efficiency.png")
print("../results/strong_scaling_with_metrics.csv")