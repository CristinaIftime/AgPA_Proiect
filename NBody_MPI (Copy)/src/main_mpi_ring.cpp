#include <iostream>
#include <vector>
#include <mpi.h>
#include <cmath>
#include <fstream>
#include <cstdlib>
#include <random>

const int VALUES_PER_BODY = 10;
const double G = 1.0;
const double EPSILON = 0.01;

void computeLocalForces(
    std::vector<double>& localBodies,
    const std::vector<double>& allBodies,
    int localBodyCount,
    int totalBodyCount
    )
{
    for (int i = 0; i < localBodyCount; i++)
    {
        int localBase = i * VALUES_PER_BODY;

        localBodies[localBase + 7] = 0.0;
        localBodies[localBase + 8] = 0.0;
        localBodies[localBase + 9] = 0.0;

        double xi = localBodies[localBase + 1];
        double yi = localBodies[localBase + 2];
        double zi = localBodies[localBase + 3];
        double mi = localBodies[localBase + 0];

        for (int j = 0; j < totalBodyCount; j++)
        {
            int globalBase = j * VALUES_PER_BODY;

            double mj = allBodies[globalBase + 0];
            double xj = allBodies[globalBase + 1];
            double yj = allBodies[globalBase + 2];
            double zj = allBodies[globalBase + 3];

            double dx = xj - xi;
            double dy = yj - yi;
            double dz = zj - zi;

            if (std::abs(dx) < 1e-12 &&
                std::abs(dy) < 1e-12 &&
                std::abs(dz) < 1e-12)
            {
                continue;
            }

            double distSqr = dx * dx + dy * dy + dz * dz + EPSILON * EPSILON;
            double dist = std::sqrt(distSqr);

            double force = G * mi * mj / distSqr;

            localBodies[localBase + 7] += force * dx / dist;
            localBodies[localBase + 8] += force * dy / dist;
            localBodies[localBase + 9] += force * dz / dist;
        }
    }
}

void updateLocalVelocitiesHalfStep(
    std::vector<double>& localBodies,
    int localBodyCount,
    double dt
)
{
    for (int i = 0; i < localBodyCount; i++)
    {
        int base = i * VALUES_PER_BODY;

        double mass = localBodies[base + 0];

        double ax = localBodies[base + 7] / mass;
        double ay = localBodies[base + 8] / mass;
        double az = localBodies[base + 9] / mass;

        localBodies[base + 4] += 0.5 * ax * dt;
        localBodies[base + 5] += 0.5 * ay * dt;
        localBodies[base + 6] += 0.5 * az * dt;
    }
}

void updateLocalPositions(
    std::vector<double>& localBodies,
    int localBodyCount,
    double dt
)
{
    for (int i = 0; i < localBodyCount; i++)
    {
        int base = i * VALUES_PER_BODY;

        localBodies[base + 1] += localBodies[base + 4] * dt;
        localBodies[base + 2] += localBodies[base + 5] * dt;
        localBodies[base + 3] += localBodies[base + 6] * dt;
    }
}

void writeGlobalBodiesToCSV(
    const std::vector<double>& allBodies,
    int totalBodyCount,
    const std::string& outputPath
)
{
    std::ofstream file(outputPath);

    if (!file.is_open())
    {
        std::cerr << "Error: could not open file " << outputPath << "\n";
        return;
    }

    file << "body_id,mass,x,y,z,vx,vy,vz,fx,fy,fz\n";

    for (int i = 0; i < totalBodyCount; i++)
    {
        int base = i * VALUES_PER_BODY;

        file << i << ","
             << allBodies[base + 0] << ","
             << allBodies[base + 1] << ","
             << allBodies[base + 2] << ","
             << allBodies[base + 3] << ","
             << allBodies[base + 4] << ","
             << allBodies[base + 5] << ","
             << allBodies[base + 6] << ","
             << allBodies[base + 7] << ","
             << allBodies[base + 8] << ","
             << allBodies[base + 9] << "\n";
    }

    file.close();
}

void writeTrajectorySnapshot(
    const std::vector<double>& bodies,
    int N,
    int step,
    const std::string& filename
    )
    {
        std::ofstream file(filename, std::ios::app);

        if (!file.is_open())
        {
            return;
        }

        for (int i = 0; i < N; i++)
        {
            int base = i * VALUES_PER_BODY;

            file << step << ","
                << i << ","
                << bodies[base + 0] << ","
                << bodies[base + 1] << ","
                << bodies[base + 2] << ","
                << bodies[base + 3] << ","
                << bodies[base + 4] << ","
                << bodies[base + 5] << ","
                << bodies[base + 6]
                << "\n";
        }

        file.close();
    }

void initializeRandomBodies(std::vector<double>& bodies, int N)
{
    bodies.resize(N * VALUES_PER_BODY);

    std::mt19937 generator(42);

    std::uniform_real_distribution<double> positionDist(-100.0, 100.0);
    std::uniform_real_distribution<double> velocityDist(-0.1, 0.1);
    std::uniform_real_distribution<double> massDist(0.5, 5.0);

    for (int i = 0; i < N; i++)
    {
        int base = i * VALUES_PER_BODY;

        bodies[base + 0] = massDist(generator);

        bodies[base + 1] = positionDist(generator);
        bodies[base + 2] = positionDist(generator);
        bodies[base + 3] = positionDist(generator);

        bodies[base + 4] = velocityDist(generator);
        bodies[base + 5] = velocityDist(generator);
        bodies[base + 6] = velocityDist(generator);

        bodies[base + 7] = 0.0;
        bodies[base + 8] = 0.0;
        bodies[base + 9] = 0.0;
    }
}

double computeLocalKineticEnergy(
    const std::vector<double>& localBodies,
    int localBodyCount
)
{
    double kineticEnergy = 0.0;

    for (int i = 0; i < localBodyCount; i++)
    {
        int base = i * VALUES_PER_BODY;

        double mass = localBodies[base + 0];

        double vx = localBodies[base + 4];
        double vy = localBodies[base + 5];
        double vz = localBodies[base + 6];

        double speedSqr = vx * vx + vy * vy + vz * vz;

        kineticEnergy += 0.5 * mass * speedSqr;
    }

    return kineticEnergy;
}

double computeLocalPotentialEnergy(
    const std::vector<double>& localBodies,
    const std::vector<double>& allBodies,
    int localBodyCount,
    int totalBodyCount,
    int globalStartIndex
)
{
    double potentialEnergy = 0.0;

    for (int i = 0; i < localBodyCount; i++)
    {
        int localBase = i * VALUES_PER_BODY;
        int globalI = globalStartIndex + i;

        double mi = localBodies[localBase + 0];
        double xi = localBodies[localBase + 1];
        double yi = localBodies[localBase + 2];
        double zi = localBodies[localBase + 3];

        for (int j = globalI + 1; j < totalBodyCount; j++)
        {
            int globalBase = j * VALUES_PER_BODY;

            double mj = allBodies[globalBase + 0];
            double xj = allBodies[globalBase + 1];
            double yj = allBodies[globalBase + 2];
            double zj = allBodies[globalBase + 3];

            double dx = xj - xi;
            double dy = yj - yi;
            double dz = zj - zi;

            double distSqr = dx * dx + dy * dy + dz * dz + EPSILON * EPSILON;
            double dist = std::sqrt(distSqr);

            potentialEnergy -= G * mi * mj / dist;
        }
    }

    return potentialEnergy;
}

void computeLocalForcesRing(
    std::vector<double>& localBodies,
    int localBodyCount,
    const std::vector<int>& bodyCounts,
    int rank,
    int size
)
{
    for (int i = 0; i < localBodyCount; i++)
    {
        int base = i * VALUES_PER_BODY;

        localBodies[base + 7] = 0.0;
        localBodies[base + 8] = 0.0;
        localBodies[base + 9] = 0.0;
    }

    std::vector<double> currentBuffer = localBodies;
    int currentCount = localBodyCount;

    int sendTo = (rank + 1) % size;
    int receiveFrom = (rank - 1 + size) % size;

    for (int pass = 0; pass < size; pass++)
    {
        for (int i = 0; i < localBodyCount; i++)
        {
            int localBase = i * VALUES_PER_BODY;

            double xi = localBodies[localBase + 1];
            double yi = localBodies[localBase + 2];
            double zi = localBodies[localBase + 3];
            double mi = localBodies[localBase + 0];

            for (int j = 0; j < currentCount; j++)
            {
                int bufferBase = j * VALUES_PER_BODY;

                double mj = currentBuffer[bufferBase + 0];
                double xj = currentBuffer[bufferBase + 1];
                double yj = currentBuffer[bufferBase + 2];
                double zj = currentBuffer[bufferBase + 3];

                double dx = xj - xi;
                double dy = yj - yi;
                double dz = zj - zi;

                if (std::abs(dx) < 1e-12 &&
                    std::abs(dy) < 1e-12 &&
                    std::abs(dz) < 1e-12)
                {
                    continue;
                }

                double distSqr = dx * dx + dy * dy + dz * dz + EPSILON * EPSILON;
                double dist = std::sqrt(distSqr);

                double force = G * mi * mj / distSqr;

                localBodies[localBase + 7] += force * dx / dist;
                localBodies[localBase + 8] += force * dy / dist;
                localBodies[localBase + 9] += force * dz / dist;
            }
        }

        if (pass < size - 1)
        {
            int nextOwner = (rank - pass - 1 + size) % size;
            int nextCount = bodyCounts[nextOwner];

            std::vector<double> receiveBuffer(nextCount * VALUES_PER_BODY);

            MPI_Sendrecv(
                currentBuffer.data(),
                currentCount * VALUES_PER_BODY,
                MPI_DOUBLE,
                sendTo,
                0,
                receiveBuffer.data(),
                nextCount * VALUES_PER_BODY,
                MPI_DOUBLE,
                receiveFrom,
                0,
                MPI_COMM_WORLD,
                MPI_STATUS_IGNORE
            );

            currentBuffer = receiveBuffer;
            currentCount = nextCount;
        }
    }
}

int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);

    int rank;
    int size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 100;

    if (argc > 1)
    {
        N = std::atoi(argv[1]);
    }
    
    if (rank == 0)
    {
        std::cout << "Running MPI N-Body with "
                << N
                << " bodies and "
                << size
                << " processes.\n";
    }

    std::vector<double> globalBodies;


    if (rank == 0)
    {
        initializeRandomBodies(globalBodies, N);
    }

    std::vector<int> bodyCounts(size);
    std::vector<int> sendCounts(size);
    std::vector<int> displacements(size);

    int baseCount = N / size;
    int remainder = N % size;

    for (int p = 0; p < size; p++)
    {
        bodyCounts[p] = baseCount + (p < remainder ? 1 : 0);
        sendCounts[p] = bodyCounts[p] * VALUES_PER_BODY;

        if (p == 0)
        {
            displacements[p] = 0;
        }
        else
        {
            displacements[p] = displacements[p - 1] + sendCounts[p - 1];
        }
    }

    int localBodyCount = bodyCounts[rank];

    int globalStartIndex = 0;

    for (int p = 0; p < rank; p++)
    {
        globalStartIndex += bodyCounts[p];
    }

    std::vector<double> localBodies(localBodyCount * VALUES_PER_BODY);

    MPI_Scatterv(
        globalBodies.data(),
        sendCounts.data(),
        displacements.data(),
        MPI_DOUBLE,
        localBodies.data(),
        localBodyCount * VALUES_PER_BODY,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD
    );

    std::vector<double> allBodies(N * VALUES_PER_BODY);

    double dt = 0.01;
    int steps = 100;

    if (rank == 0)
    {
        std::ofstream trajectoryFile("../results/mpi_trajectory.csv");

        trajectoryFile
            << "step,body_id,mass,x,y,z,vx,vy,vz\n";

        trajectoryFile.close();
    }

    if (rank == 0)
    {
        std::ofstream energyFile("../results/mpi_energy.csv");

        energyFile << "step,total_energy\n";

        energyFile.close();
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double startTime = MPI_Wtime();

    computeLocalForcesRing(localBodies, localBodyCount, bodyCounts, rank, size);

    for (int step = 0; step < steps; step++)
    {
        updateLocalVelocitiesHalfStep(localBodies, localBodyCount, dt);

        updateLocalPositions(localBodies, localBodyCount, dt);

        computeLocalForcesRing(localBodies, localBodyCount, bodyCounts, rank, size);

        updateLocalVelocitiesHalfStep(localBodies, localBodyCount, dt);

        if (step % 10 == 0)
        {
            MPI_Allgatherv(
                localBodies.data(),
                localBodyCount * VALUES_PER_BODY,
                MPI_DOUBLE,
                allBodies.data(),
                sendCounts.data(),
                displacements.data(),
                MPI_DOUBLE,
                MPI_COMM_WORLD
            );

            double localKinetic = computeLocalKineticEnergy(localBodies, localBodyCount);

            double localPotential = computeLocalPotentialEnergy(
                localBodies,
                allBodies,
                localBodyCount,
                N,
                globalStartIndex
            );

            double localEnergy = localKinetic + localPotential;
            double totalEnergy = 0.0;

            MPI_Reduce(
                &localEnergy,
                &totalEnergy,
                1,
                MPI_DOUBLE,
                MPI_SUM,
                0,
                MPI_COMM_WORLD
            );

            if (rank == 0)
            {
                writeTrajectorySnapshot(
                    allBodies,
                    N,
                    step,
                    "../results/mpi_trajectory.csv"
                );

                std::ofstream energyFile("../results/mpi_energy.csv", std::ios::app);

                if (energyFile.is_open())
                {
                    energyFile << step << ","
                            << totalEnergy << "\n";

                    energyFile.close();
                }
            }
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double endTime = MPI_Wtime();

    double localElapsedTime = endTime - startTime;
    double maxElapsedTime = 0.0;

    MPI_Reduce(
        &localElapsedTime,
        &maxElapsedTime,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

        MPI_Allgatherv(
        localBodies.data(),
        localBodyCount * VALUES_PER_BODY,
        MPI_DOUBLE,
        allBodies.data(),
        sendCounts.data(),
        displacements.data(),
        MPI_DOUBLE,
        MPI_COMM_WORLD
    );

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0)
    {
        std::cout << "\nFinal global bodies after simulation:\n";

        for (int i = 0; i < N; i++)
        {
            int base = i * VALUES_PER_BODY;

            std::cout << "  body mass="
                    << allBodies[base + 0]
                    << " x="
                    << allBodies[base + 1]
                    << " vx="
                    << allBodies[base + 4]
                    << "\n";
        }
        writeGlobalBodiesToCSV(allBodies, N, "../results/mpi_final.csv");

        std::cout << "MPI final results saved to ../results/mpi_final.csv\n";

        std::cout << "Execution time: "
                << maxElapsedTime
                << " seconds\n";

        std::ofstream benchmarkFile("../results/benchmark_mpi.csv", std::ios::app);

        if (benchmarkFile.is_open())
        {
            benchmarkFile << N << ","
                        << size << ","
                        << steps << ","
                        << maxElapsedTime << "\n";

            benchmarkFile.close();
        }
    }
    

    MPI_Finalize();

    return 0;
}