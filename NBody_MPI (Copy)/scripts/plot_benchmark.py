import pandas as pd
import matplotlib.pyplot as plt


df = pd.read_csv("../results/benchmark_mpi.csv")

# Calcul speedup and efficiency per N
df["speedup"] = 0.0
df["efficiency"] = 0.0

for n in df["N"].unique():
    t1 = df[(df["N"] == n) & (df["processes"] == 1)]["time_seconds"].iloc[0]

    df.loc[df["N"] == n, "speedup"] = t1 / df[df["N"] == n]["time_seconds"]
    df.loc[df["N"] == n, "efficiency"] = df[df["N"] == n]["speedup"] / df[df["N"] == n]["processes"]


# ============================
# Execution time
# ============================

plt.figure(figsize=(10, 6))

for n in df["N"].unique():
    subset = df[df["N"] == n]
    plt.plot(
        subset["processes"],
        subset["time_seconds"],
        marker="o",
        label=f"N={n}"
    )

plt.xlabel("Number of processes")
plt.ylabel("Execution time (seconds)")
plt.title("MPI N-Body Execution Time")
plt.legend()
plt.grid(True)

plt.savefig("../results/execution_time.png", dpi=300)
plt.show()


# ============================
# Speedup
# ============================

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
plt.title("MPI N-Body Speedup")
plt.legend()
plt.grid(True)

plt.savefig("../results/speedup.png", dpi=300)
plt.show()


# ============================
# Efficiency
# ============================

plt.figure(figsize=(10, 6))

for n in df["N"].unique():
    subset = df[df["N"] == n]
    plt.plot(
        subset["processes"],
        subset["efficiency"] * 100,
        marker="o",
        label=f"N={n}"
    )

plt.xlabel("Number of processes")
plt.ylabel("Efficiency (%)")
plt.title("MPI N-Body Parallel Efficiency")
plt.legend()
plt.grid(True)

plt.savefig("../results/efficiency.png", dpi=300)
plt.show()


print(df)