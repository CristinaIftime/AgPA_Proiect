import pandas as pd
import numpy as np


seq = pd.read_csv("../results/seq_final.csv")
mpi = pd.read_csv("../results/mpi_final.csv")

last_step = seq["step"].max()
seq_final = seq[seq["step"] == last_step].copy()

seq_final = seq_final.sort_values("body_id").reset_index(drop=True)
mpi = mpi.sort_values("body_id").reset_index(drop=True)

columns = ["x", "y", "z", "vx", "vy", "vz"]

results = []

for col in columns:
    error = np.abs(seq_final[col] - mpi[col])
    max_error = error.max()

    results.append({
        "Variable": col,
        "Maximum absolute error": max_error
    })

overall_max = max(row["Maximum absolute error"] for row in results)

results.append({
    "Variable": "Overall",
    "Maximum absolute error": overall_max
})

validation_df = pd.DataFrame(results)

validation_df.to_csv("../results/validation_seq_vs_mpi.csv", index=False)

print("Comparison nbody_seq vs nbody_mpi -np 1")
print(f"Last sequential step: {last_step}")
print()
print(validation_df)
print()
print("Validation saved to ../results/validation_seq_vs_mpi.csv")