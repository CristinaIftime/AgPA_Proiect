#!/bin/bash

OUTPUT="../results/compare_methods.csv"

echo "method,N,processes,time_seconds" > "$OUTPUT"

Ns=(1000 5000)
Ps=(1 2 4 8 16)

for N in "${Ns[@]}"
do
    for P in "${Ps[@]}"
    do
        echo "Running Allgather: N=$N P=$P"

        if [ "$P" -gt 8 ]; then
            mpirun --oversubscribe -np "$P" ./nbody_mpi "$N"
        else
            mpirun -np "$P" ./nbody_mpi "$N"
        fi

        TIME=$(tail -n 1 ../results/benchmark_mpi.csv | cut -d',' -f4)
        echo "Allgather,$N,$P,$TIME" >> "$OUTPUT"


        echo "Running Ring-pass: N=$N P=$P"

        if [ "$P" -gt 8 ]; then
            mpirun --oversubscribe -np "$P" ./nbody_mpi_ring "$N"
        else
            mpirun -np "$P" ./nbody_mpi_ring "$N"
        fi

        TIME=$(tail -n 1 ../results/benchmark_mpi.csv | cut -d',' -f4)
        echo "Ring-pass,$N,$P,$TIME" >> "$OUTPUT"
    done
done

echo "Comparison saved to $OUTPUT"