import pandas as pd
import numpy as np


allgather = pd.read_csv("../results/mpi_allgather_final.csv")
ring = pd.read_csv("../results/mpi_ring_final.csv")

allgather = allgather.sort_values("body_id").reset_index(drop=True)
ring = ring.sort_values("body_id").reset_index(drop=True)

columns = ["x", "y", "z", "vx", "vy", "vz"]

results = []

for col in columns:
    error = np.abs(allgather[col] - ring[col])
    results.append({
        "Variable": col,
        "Maximum absolute error": error.max()
    })

overall = max(row["Maximum absolute error"] for row in results)

results.append({
    "Variable": "Overall",
    "Maximum absolute error": overall
})

df = pd.DataFrame(results)

df.to_csv("../results/validation_allgather_vs_ring.csv", index=False)

print(df)
print("\nValidation saved to ../results/validation_allgather_vs_ring.csv")