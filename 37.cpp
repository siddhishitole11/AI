#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <cmath>
using namespace std;

const int VMS = 10;
const int TASKS = 20;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double PENALTY = 10000.0;

mt19937 rng(42);
uniform_real_distribution<double> randomPosition(0.0, 9.0);
uniform_real_distribution<double> randomVelocity(-2.0, 2.0);

struct VM
{
    double cpu;
    double memory;
};

struct Task
{
    double cpu;
    double memory;
};

struct Allocation
{
    int vm[TASKS];

    double usedCPU[VMS];
    double usedMemory[VMS];

    double imbalance;
    double wastage;
    double penalty;
    double cost;

    bool feasible;
};

struct Particle
{
    double position[TASKS];
    double velocity[TASKS];

    double pBest[TASKS];

    double fitness;
    double pBestFitness;
};

VM machines[VMS];
Task tasks[TASKS];

// Convert particle positions into VM allocation
Allocation decodeParticle(double position[])
{
    Allocation a;

    for (int i = 0; i < VMS; i++)
    {
        a.usedCPU[i] = 0;
        a.usedMemory[i] = 0;
    }

    a.imbalance = 0;
    a.wastage = 0;
    a.penalty = 0;
    a.cost = 0;
    a.feasible = true;

    // Assign every task to one VM
    for (int i = 0; i < TASKS; i++)
    {
        int vm = (int)round(position[i]);

        if (vm < 0)
            vm = 0;

        if (vm >= VMS)
            vm = VMS - 1;

        a.vm[i] = vm;

        a.usedCPU[vm] += tasks[i].cpu;
        a.usedMemory[vm] += tasks[i].memory;
    }

    double avgUtilization = 0;

    double cpuUtil[VMS];
    double memoryUtil[VMS];
    double totalUtil[VMS];

    // Calculate resource utilization
    for (int i = 0; i < VMS; i++)
    {
        cpuUtil[i] = a.usedCPU[i] / machines[i].cpu;
        memoryUtil[i] = a.usedMemory[i] / machines[i].memory;

        totalUtil[i] = (cpuUtil[i] + memoryUtil[i]) / 2.0;

        avgUtilization += totalUtil[i];

        // Resource wastage due to CPU-memory mismatch
        a.wastage += abs(cpuUtil[i] - memoryUtil[i]);

        // Check VM capacity
        if (a.usedCPU[i] > machines[i].cpu ||
            a.usedMemory[i] > machines[i].memory)
        {
            a.feasible = false;

            double cpuExcess = max(0.0,
                a.usedCPU[i] - machines[i].cpu);

            double memoryExcess = max(0.0,
                a.usedMemory[i] - machines[i].memory);

            a.penalty += PENALTY *
                (cpuExcess / machines[i].cpu +
                 memoryExcess / machines[i].memory);
        }
    }

    avgUtilization = avgUtilization / VMS;

    // Calculate load imbalance
    for (int i = 0; i < VMS; i++)
    {
        double difference = totalUtil[i] - avgUtilization;
        a.imbalance += difference * difference;
    }

    // Final objective function
    a.cost = (100.0 * a.imbalance)
           + (50.0 * a.wastage)
           + a.penalty;

    return a;
}

// Initialize a particle
void initializeParticle(Particle &p)
{
    for (int i = 0; i < TASKS; i++)
    {
        p.position[i] = randomPosition(rng);
        p.velocity[i] = randomVelocity(rng);
        p.pBest[i] = p.position[i];
    }

    Allocation a = decodeParticle(p.position);

    p.fitness = a.cost;
    p.pBestFitness = a.cost;
}

// Create initial round-robin allocation
Allocation createInitialAllocation()
{
    double position[TASKS];

    for (int i = 0; i < TASKS; i++)
    {
        position[i] = i % VMS;
    }

    return decodeParticle(position);
}

// Display allocation and resource utilization
void displayAllocation(Allocation a)
{
    cout << fixed << setprecision(2);

    for (int i = 0; i < VMS; i++)
    {
        cout << "\nVM " << i + 1 << " : ";

        cout << "Tasks: ";

        bool found = false;

        for (int j = 0; j < TASKS; j++)
        {
            if (a.vm[j] == i)
            {
                cout << "T" << j + 1 << " ";
                found = true;
            }
        }

        if (!found)
            cout << "No tasks";

        double cpuUtil =
            (a.usedCPU[i] / machines[i].cpu) * 100;

        double memoryUtil =
            (a.usedMemory[i] / machines[i].memory) * 100;

        cout << "\nCPU Used: "
             << a.usedCPU[i] << " / " << machines[i].cpu;

        cout << " (" << cpuUtil << "%)";

        cout << "\nMemory Used: "
             << a.usedMemory[i] << " / " << machines[i].memory;

        cout << " (" << memoryUtil << "%)";

        if (a.usedCPU[i] <= machines[i].cpu &&
            a.usedMemory[i] <= machines[i].memory)
        {
            cout << "\nStatus: Feasible\n";
        }
        else
        {
            cout << "\nStatus: Capacity Exceeded\n";
        }
    }

    cout << "\nLoad Imbalance: " << a.imbalance;
    cout << "\nResource Wastage Measure: " << a.wastage;
    cout << "\nTotal Penalty: " << a.penalty;
    cout << "\nFitness Cost: " << a.cost;

    if (a.feasible)
        cout << "\nOverall Status: All VMs are within capacity\n";
    else
        cout << "\nOverall Status: Some VM capacity limits are exceeded\n";
}

int main()
{
    cout << "===== CLOUD TASK ALLOCATION USING PSO =====\n";

    // Input VM capacities
    cout << "\nEnter CPU and Memory capacity of 10 VMs:\n";

    for (int i = 0; i < VMS; i++)
    {
        cout << "\nVM " << i + 1 << " CPU Capacity: ";
        cin >> machines[i].cpu;

        cout << "VM " << i + 1 << " Memory Capacity: ";
        cin >> machines[i].memory;

        if (machines[i].cpu <= 0 ||
            machines[i].memory <= 0)
        {
            cout << "Invalid VM capacity!\n";
            return 0;
        }
    }

    // Input task requirements
    cout << "\nEnter CPU and Memory requirements of 20 tasks:\n";

    for (int i = 0; i < TASKS; i++)
    {
        cout << "\nTask " << i + 1 << " CPU Requirement: ";
        cin >> tasks[i].cpu;

        cout << "Task " << i + 1 << " Memory Requirement: ";
        cin >> tasks[i].memory;

        if (tasks[i].cpu < 0 || tasks[i].memory < 0)
        {
            cout << "Invalid task requirement!\n";
            return 0;
        }
    }

    // Before optimization
    Allocation initial = createInitialAllocation();

    cout << "\n========== BEFORE OPTIMIZATION ==========\n";
    displayAllocation(initial);

    // Initialize particles
    Particle particles[PARTICLES];

    double globalBest[TASKS];
    double globalBestFitness = 1e18;

    for (int i = 0; i < PARTICLES; i++)
    {
        initializeParticle(particles[i]);

        if (particles[i].pBestFitness < globalBestFitness)
        {
            globalBestFitness = particles[i].pBestFitness;

            for (int j = 0; j < TASKS; j++)
                globalBest[j] = particles[i].position[j];
        }
    }

    cout << "\n========== PSO OPTIMIZATION ==========\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            for (int j = 0; j < TASKS; j++)
            {
                // Velocity update
                particles[i].velocity[j] =
                    w * particles[i].velocity[j]
                    + c1 * r1 * (particles[i].pBest[j]
                    - particles[i].position[j])
                    + c2 * r2 * (globalBest[j]
                    - particles[i].position[j]);

                // Limit velocity
                if (particles[i].velocity[j] > 3.0)
                    particles[i].velocity[j] = 3.0;

                if (particles[i].velocity[j] < -3.0)
                    particles[i].velocity[j] = -3.0;

                // Position update
                particles[i].position[j] += particles[i].velocity[j];

                // Keep position within VM range
                if (particles[i].position[j] < 0)
                    particles[i].position[j] = 0;

                if (particles[i].position[j] > VMS - 1)
                    particles[i].position[j] = VMS - 1;
            }

            Allocation current = decodeParticle(particles[i].position);

            // Update personal best
            if (current.cost < particles[i].pBestFitness)
            {
                particles[i].pBestFitness = current.cost;

                for (int j = 0; j < TASKS; j++)
                    particles[i].pBest[j] = particles[i].position[j];
            }

            // Update global best
            if (particles[i].pBestFitness < globalBestFitness)
            {
                globalBestFitness = particles[i].pBestFitness;

                for (int j = 0; j < TASKS; j++)
                    globalBest[j] = particles[i].pBest[j];
            }
        }

        Allocation best = decodeParticle(globalBest);

        cout << "Iteration " << iter + 1
             << " | Best Fitness Cost: "
             << fixed << setprecision(4)
             << best.cost << endl;
    }

    // Final optimized allocation
    Allocation bestSolution = decodeParticle(globalBest);

    cout << "\n========== AFTER PSO OPTIMIZATION ==========\n";
    displayAllocation(bestSolution);

    // Compare before and after
    cout << "\n========== RESOURCE UTILIZATION COMPARISON ==========\n";

    cout << fixed << setprecision(2);

    cout << "\nBefore Optimization:\n";

    for (int i = 0; i < VMS; i++)
    {
        cout << "VM " << i + 1
             << " CPU: "
             << (initial.usedCPU[i] / machines[i].cpu) * 100
             << "%, Memory: "
             << (initial.usedMemory[i] / machines[i].memory) * 100
             << "%\n";
    }

    cout << "\nAfter Optimization:\n";

    for (int i = 0; i < VMS; i++)
    {
        cout << "VM " << i + 1
             << " CPU: "
             << (bestSolution.usedCPU[i] / machines[i].cpu) * 100
             << "%, Memory: "
             << (bestSolution.usedMemory[i] / machines[i].memory) * 100
             << "%\n";
    }

    cout << "\nBefore Optimization Fitness Cost: "
         << initial.cost;

    cout << "\nAfter Optimization Fitness Cost: "
         << bestSolution.cost;

    cout << "\n\n===== PSO OPTIMIZATION COMPLETED =====\n";

    return 0;
}