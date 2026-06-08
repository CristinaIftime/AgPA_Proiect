import pandas as pd
import matplotlib.pyplot as plt


# ============================
# Plot trajectories
# ============================

trajectory = pd.read_csv("../results/trajectory.csv")

plt.figure(figsize=(8, 8))

for body_id in trajectory["body_id"].unique():
    body_data = trajectory[trajectory["body_id"] == body_id]

    plt.plot(
        body_data["x"],
        body_data["y"],
        label=f"Body {body_id}"
    )

plt.xlabel("x")
plt.ylabel("y")
plt.title("N-Body Trajectories")
plt.legend()
plt.grid(True)
plt.axis("equal")

plt.savefig("../results/trajectory.png", dpi=300)
plt.show()


# ============================
# Plot energy drift
# ============================

energy = pd.read_csv("../results/energy.csv")

plt.figure(figsize=(10, 6))

plt.plot(
    energy["step"],
    energy["relative_drift_percent"]
)

plt.xlabel("Simulation step")
plt.ylabel("Energy drift (%)")
plt.title("Relative Energy Drift Over Time")

plt.grid(True)

plt.savefig("../results/energy_drift.png", dpi=300)
plt.show()