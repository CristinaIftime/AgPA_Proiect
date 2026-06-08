import pandas as pd
import matplotlib.pyplot as plt


energy = pd.read_csv("../results/mpi_energy.csv")

initial_energy = energy["total_energy"].iloc[0]

energy["relative_drift_percent"] = (
    abs((energy["total_energy"] - initial_energy) / initial_energy) * 100.0
)

plt.figure(figsize=(10, 6))

plt.plot(
    energy["step"],
    energy["relative_drift_percent"],
    marker="o"
)

plt.xlabel("Simulation step")
plt.ylabel("Relative energy drift (%)")
plt.title("MPI Relative Energy Drift Over Time")
plt.grid(True)

plt.savefig("../results/mpi_energy_drift.png", dpi=300)
plt.show()

print(energy)
print("\nMPI energy drift plot saved to ../results/mpi_energy_drift.png")