#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <string>
#include <fstream>
#include "Body.h"

class Simulation
{
private:
    std::vector<Body> bodies;
    double dt;
    int steps;

    double computeKineticEnergy() const;
    double computePotentialEnergy() const;
    double computeTotalEnergy() const;

    void resetForces();
    void computeForces();
    void updateVelocitiesHalfStep();
    void updatePositions();
    void writeBodiesToCSV(std::ofstream& file, int step) const;
    void writeEnergyToCSV(std::ofstream& file, int step, double initialEnergy) const;

public:
    Simulation(double dt, int steps);

    void initializeTwoBodySystem();
    void initializeRandomBodies(int N);
    void run(const std::string& outputPath);
};

#endif