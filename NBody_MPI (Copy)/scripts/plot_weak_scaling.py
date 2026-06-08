import pandas as pd
import matplotlib.pyplot as plt


df = pd.read_csv("../results/weak_scaling_mpi.csv")

baseline_time = df[df["processes"] == 1]["time_seconds"].iloc[0]

df["weak_efficiency"] = baseline_time / df["time_seconds"] * 100


plt.figure(figsize=(10, 6))

plt.plot(
    df["processes"],
    df["time_seconds"],
    marker="o"
)

plt.xlabel("Number of processes")
plt.ylabel("Execution time (seconds)")
plt.title("Weak Scaling Execution Time")
plt.grid(True)
plt.savefig("../results/weak_scaling_time.png", dpi=300)
plt.show()


plt.figure(figsize=(10, 6))

plt.plot(
    df["processes"],
    df["weak_efficiency"],
    marker="o"
)

plt.xlabel("Number of processes")
plt.ylabel("Weak scaling efficiency (%)")
plt.title("Weak Scaling Efficiency")
plt.grid(True)
plt.savefig("../results/weak_scaling_efficiency.png", dpi=300)
plt.show()


df.to_csv("../results/weak_scaling_with_metrics.csv", index=False)

print(df)
print("\nSaved:")
print("../results/weak_scaling_time.png")
print("../results/weak_scaling_efficiency.png")
print("../results/weak_scaling_with_metrics.csv")