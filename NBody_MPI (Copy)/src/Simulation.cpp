#include "Simulation.h"
#include <cmath>
#include <iostream>
#include <random>

const double G = 1.0;
const double EPSILON = 0.01;

Simulation::Simulation(double dt, int steps)
{
    this->dt = dt;
    this->steps = steps;
}

void Simulation::initializeTwoBodySystem()
{
    Body sun;
    sun.mass = 1000.0;
    sun.x = 0.0;
    sun.y = 0.0;
    sun.z = 0.0;
    sun.vx = 0.0;
    sun.vy = 0.0;
    sun.vz = 0.0;
    sun.fx = 0.0;
    sun.fy = 0.0;
    sun.fz = 0.0;

    Body planet;
    planet.mass = 1.0;
    planet.x = 10.0;
    planet.y = 0.0;
    planet.z = 0.0;
    planet.vx = 0.0;
    planet.vy = 10.0;
    planet.vz = 0.0;
    planet.fx = 0.0;
    planet.fy = 0.0;
    planet.fz = 0.0;

    bodies.push_back(sun);
    bodies.push_back(planet);
}

void Simulation::initializeRandomBodies(int N)
{
    bodies.clear();

    std::mt19937 generator(42);

    std::uniform_real_distribution<double> position(-100.0, 100.0);
    std::uniform_real_distribution<double> velocity(-0.1, 0.1);
    std::uniform_real_distribution<double> mass(0.5, 5.0);

    for (int i = 0; i < N; i++)
    {
        Body body;

        body.mass = mass(generator);

        body.x = position(generator);
        body.y = position(generator);
        body.z = position(generator);

        body.vx = velocity(generator);
        body.vy = velocity(generator);
        body.vz = velocity(generator);

        body.fx = 0.0;
        body.fy = 0.0;
        body.fz = 0.0;

        bodies.push_back(body);
    }
}

void Simulation::resetForces()
{
    for (Body& body : bodies)
    {
        body.fx = 0.0;
        body.fy = 0.0;
        body.fz = 0.0;
    }
}

void Simulation::computeForces()
{
    resetForces();

    for (size_t i = 0; i < bodies.size(); i++)
    {
        for (size_t j = 0; j < bodies.size(); j++)
        {
            if (i == j)
            {
                continue;
            }

            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double distSqr = dx * dx + dy * dy + dz * dz + EPSILON * EPSILON;
            double dist = std::sqrt(distSqr);

            double force = G * bodies[i].mass * bodies[j].mass / distSqr;

            bodies[i].fx += force * dx / dist;
            bodies[i].fy += force * dy / dist;
            bodies[i].fz += force * dz / dist;
        }
    }
}

void Simulation::updateVelocitiesHalfStep()
{
    for (Body& body : bodies)
    {
        double ax = body.fx / body.mass;
        double ay = body.fy / body.mass;
        double az = body.fz / body.mass;

        body.vx += 0.5 * ax * dt;
        body.vy += 0.5 * ay * dt;
        body.vz += 0.5 * az * dt;
    }
}

void Simulation::updatePositions()
{
    for (Body& body : bodies)
    {
        body.x += body.vx * dt;
        body.y += body.vy * dt;
        body.z += body.vz * dt;
    }
}

void Simulation::writeBodiesToCSV(std::ofstream& file, int step) const
{
    for (size_t i = 0; i < bodies.size(); i++)
    {
        file << step << ","
             << i << ","
             << bodies[i].mass << ","
             << bodies[i].x << ","
             << bodies[i].y << ","
             << bodies[i].z << ","
             << bodies[i].vx << ","
             << bodies[i].vy << ","
             << bodies[i].vz << "\n";
    }
}

double Simulation::computeKineticEnergy() const
{
    double kineticEnergy = 0.0;

    for (const Body& body : bodies)
    {
        double speedSqr = body.vx * body.vx +
                          body.vy * body.vy +
                          body.vz * body.vz;

        kineticEnergy += 0.5 * body.mass * speedSqr;
    }

    return kineticEnergy;
}

double Simulation::computePotentialEnergy() const
{
    double potentialEnergy = 0.0;

    for (size_t i = 0; i < bodies.size(); i++)
    {
        for (size_t j = i + 1; j < bodies.size(); j++)
        {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double distSqr = dx * dx + dy * dy + dz * dz + EPSILON * EPSILON;
            double dist = std::sqrt(distSqr);

            potentialEnergy -= G * bodies[i].mass * bodies[j].mass / dist;
        }
    }

    return potentialEnergy;
}

double Simulation::computeTotalEnergy() const
{
    return computeKineticEnergy() + computePotentialEnergy();
}

void Simulation::writeEnergyToCSV(std::ofstream& file, int step, double initialEnergy) const
{
    double currentEnergy = computeTotalEnergy();
    double relativeDrift = std::abs((currentEnergy - initialEnergy) / initialEnergy) * 100.0;

    file << step << ","
         << currentEnergy << ","
         << relativeDrift << "\n";
}

void Simulation::run(const std::string& outputPath)
{
    std::ofstream outputFile(outputPath);
    std::ofstream energyFile("../results/energy.csv");

    if (!outputFile.is_open())
    {
        std::cerr << "Error: could not open output file: " << outputPath << "\n";
        return;
    }

    if (!energyFile.is_open())
    {
        std::cerr << "Error: could not open energy file.\n";
        return;
    }

    outputFile << "step,body_id,mass,x,y,z,vx,vy,vz\n";
    energyFile << "step,total_energy,relative_drift_percent\n";

    double initialEnergy = computeTotalEnergy();

    computeForces();

    for (int step = 0; step < steps; step++)
    {
        updateVelocitiesHalfStep();

        updatePositions();

        computeForces();

        updateVelocitiesHalfStep();

        writeBodiesToCSV(outputFile, step);
        writeEnergyToCSV(energyFile, step, initialEnergy);

        if (step % 100 == 0)
        {
            double currentEnergy = computeTotalEnergy();
            double relativeDrift = std::abs((currentEnergy - initialEnergy) / initialEnergy) * 100.0;

            std::cout << "Step " << step
                    << " | Energy drift: "
                    << relativeDrift << " %\n";
        }
    }

    outputFile.close();

    std::cout << "Simulation completed. Results saved to " << outputPath << "\n";

    energyFile.close();
}