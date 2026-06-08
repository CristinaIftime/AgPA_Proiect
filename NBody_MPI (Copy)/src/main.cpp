#include "Simulation.h"

int main()
{
    // Simulation simulation(0.01, 1000);

    // simulation.initializeTwoBodySystem();
    // simulation.run("../results/trajectory.csv");

    Simulation simulation(0.01, 100);

    simulation.initializeRandomBodies(1000);

    simulation.run("../results/seq_final.csv");

    return 0;

    
}