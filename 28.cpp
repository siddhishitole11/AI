#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <random>
using namespace std;

const int VMS = 10;
const int TASKS = 20;

const int POP_SIZE = 100;
const int GENERATIONS = 500;

const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;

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

VM vm[VMS];
Task task[TASKS];

mt19937 rng(time(0));

struct Result
{
    double cost;
    double cpuUsed[VMS];
    double memoryUsed[VMS];
    int overloaded;
};

// Calculate resource wastage and load imbalance
Result calculateCost(vector<int> chromosome)
{
    Result result;

    result.cost = 0;
    result.overloaded = 0;

    double totalUtilization = 0;
    double fragmentation = 0;

    for (int i = 0; i < VMS; i++)
    {
        result.cpuUsed[i] = 0;
        result.memoryUsed[i] = 0;
    }

    // Allocate tasks according to chromosome
    for (int i = 0; i < TASKS; i++)
    {
        int v = chromosome[i];

        result.cpuUsed[v] += task[i].cpu;
        result.memoryUsed[v] += task[i].memory;
    }

    // Calculate CPU and memory utilization
    for (int i = 0; i < VMS; i++)
    {
        double cpuUtil = result.cpuUsed[i] / vm[i].cpu;
        double memoryUtil = result.memoryUsed[i] / vm[i].memory;

        double avgUtil = (cpuUtil + memoryUtil) / 2.0;

        totalUtilization += avgUtil;

        // Resource fragmentation
        fragmentation += abs(cpuUtil - memoryUtil);

        // Penalty for overloaded VM
        if (cpuUtil > 1.0 || memoryUtil > 1.0)
        {
            result.overloaded++;

            if (cpuUtil > 1.0)
            {
                result.cost += 10000 * (cpuUtil - 1.0) *
                               (cpuUtil - 1.0);
            }

            if (memoryUtil > 1.0)
            {
                result.cost += 10000 * (memoryUtil - 1.0) *
                               (memoryUtil - 1.0);
            }
        }
    }

    // Average utilization of all VMs
    double avg = totalUtilization / VMS;

    // Load imbalance calculation
    double imbalance = 0;

    for (int i = 0; i < VMS; i++)
    {
        double cpuUtil = result.cpuUsed[i] / vm[i].cpu;
        double memoryUtil = result.memoryUsed[i] / vm[i].memory;

        double currentUtil = (cpuUtil + memoryUtil) / 2.0;

        imbalance += (currentUtil - avg) * (currentUtil - avg);
    }

    // Final cost: minimize fragmentation and load imbalance
    result.cost += (fragmentation / VMS) + (imbalance / VMS);

    return result;
}

// Fitness function
double calculateFitness(vector<int> chromosome)
{
    Result r = calculateCost(chromosome);

    return 1.0 / (1.0 + r.cost);
}

// Tournament selection
int selection(vector<vector<int>> population)
{
    int best = rand() % POP_SIZE;

    for (int i = 1; i < 5; i++)
    {
        int current = rand() % POP_SIZE;

        if (calculateFitness(population[current]) >
            calculateFitness(population[best]))
        {
            best = current;
        }
    }

    return best;
}

// Uniform crossover
vector<int> crossover(vector<int> p1, vector<int> p2)
{
    vector<int> child(TASKS);

    for (int i = 0; i < TASKS; i++)
    {
        if (rand() % 2 == 0)
        {
            child[i] = p1[i];
        }
        else
        {
            child[i] = p2[i];
        }
    }

    return child;
}

// Mutation: assign a task to another random VM
void mutation(vector<int> &chromosome)
{
    int taskNo = rand() % TASKS;
    int newVM = rand() % VMS;

    chromosome[taskNo] = newVM;
}

// Display allocation and utilization
void displayResult(vector<int> chromosome, string title)
{
    Result r = calculateCost(chromosome);

    cout << "\n===== " << title << " =====\n";

    cout << "\nTask Allocation:\n";

    for (int i = 0; i < VMS; i++)
    {
        cout << "\nVM " << i + 1 << ": ";

        bool found = false;

        for (int j = 0; j < TASKS; j++)
        {
            if (chromosome[j] == i)
            {
                cout << "T" << j + 1 << " ";
                found = true;
            }
        }

        if (!found)
        {
            cout << "No tasks";
        }

        cout << endl;
    }

    cout << "\n===== RESOURCE UTILIZATION =====\n";

    cout << left << setw(10) << "VM"
         << setw(18) << "CPU Usage"
         << setw(18) << "Memory Usage"
         << "Status\n";

    for (int i = 0; i < VMS; i++)
    {
        double cpuUtil = (r.cpuUsed[i] / vm[i].cpu) * 100;
        double memUtil = (r.memoryUsed[i] / vm[i].memory) * 100;

        cout << left << setw(10) << i + 1
             << setw(18) << fixed << setprecision(2)
             << cpuUtil
             << setw(18) << memUtil;

        if (cpuUtil > 100 || memUtil > 100)
        {
            cout << "Overloaded";
        }
        else
        {
            cout << "Feasible";
        }

        cout << endl;
    }

    cout << "\nResource Fragmentation: "
         << r.cost << endl;

    cout << "Overloaded VMs: " << r.overloaded << endl;
}

// Calculate total cluster utilization
void displayTotalUtilization()
{
    double totalCPU = 0;
    double totalMemory = 0;
    double usedCPU = 0;
    double usedMemory = 0;

    for (int i = 0; i < VMS; i++)
    {
        totalCPU += vm[i].cpu;
        totalMemory += vm[i].memory;
    }

    for (int i = 0; i < TASKS; i++)
    {
        usedCPU += task[i].cpu;
        usedMemory += task[i].memory;
    }

    cout << fixed << setprecision(2);

    cout << "Total CPU Utilization: "
         << (usedCPU / totalCPU) * 100 << "%\n";

    cout << "Total Memory Utilization: "
         << (usedMemory / totalMemory) * 100 << "%\n";
}

int main()
{
    srand(time(0));

    cout << "===== TASK ALLOCATION USING GENETIC ALGORITHM =====\n";

    // Input VM capacities
    cout << "\nEnter CPU and Memory capacity of 10 VMs:\n";

    for (int i = 0; i < VMS; i++)
    {
        cout << "VM " << i + 1 << " CPU and Memory: ";

        cin >> vm[i].cpu >> vm[i].memory;

        if (vm[i].cpu <= 0 || vm[i].memory <= 0)
        {
            cout << "Invalid VM capacity!\n";
            return 0;
        }
    }

    // Input task requirements
    cout << "\nEnter CPU and Memory requirements of 20 tasks:\n";

    for (int i = 0; i < TASKS; i++)
    {
        cout << "Task " << i + 1 << " CPU and Memory: ";

        cin >> task[i].cpu >> task[i].memory;

        if (task[i].cpu < 0 || task[i].memory < 0)
{
    cout << "Invalid task requirement!\n";
    return 0;
}
    }

    // Check whether each task can fit in at least one VM
    for (int i = 0; i < TASKS; i++)
    {
        bool possible = false;

        for (int j = 0; j < VMS; j++)
        {
            if (task[i].cpu <= vm[j].cpu &&
                task[i].memory <= vm[j].memory)
            {
                possible = true;
                break;
            }
        }

        if (!possible)
        {
            cout << "\nTask " << i + 1
                 << " cannot fit in any VM!\n";
            cout << "Please check the input capacities.\n";
            return 0;
        }
    }

    // Initial allocation using round-robin
    vector<int> initial(TASKS);

    for (int i = 0; i < TASKS; i++)
    {
        initial[i] = i % VMS;
    }

    cout << "\n===== BEFORE OPTIMIZATION =====\n";
    displayResult(initial, "INITIAL ROUND ROBIN ALLOCATION");

    cout << "\n===== GENETIC ALGORITHM PARAMETERS =====\n";
    cout << "Population Size: " << POP_SIZE << endl;
    cout << "Generations: " << GENERATIONS << endl;
    cout << "Crossover Rate: " << CROSSOVER_RATE << endl;
    cout << "Mutation Rate: " << MUTATION_RATE << endl;

    // Create initial population
    vector<vector<int>> population(POP_SIZE);

    for (int i = 0; i < POP_SIZE; i++)
    {
        for (int j = 0; j < TASKS; j++)
        {
            population[i].push_back(rand() % VMS);
        }
    }

    // Include round-robin allocation in initial population
    population[0] = initial;

    vector<int> bestChromosome;
    double bestFitness = -1;

    // Genetic Algorithm
    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Find best chromosome
        int bestIndex = 0;

        for (int i = 1; i < POP_SIZE; i++)
        {
            if (calculateFitness(population[i]) >
                calculateFitness(population[bestIndex]))
            {
                bestIndex = i;
            }
        }

        double currentFitness = calculateFitness(population[bestIndex]);

        if (currentFitness > bestFitness)
        {
            bestFitness = currentFitness;
            bestChromosome = population[bestIndex];
        }

        // Elitism
        newPopulation.push_back(population[bestIndex]);

        // Selection, crossover and mutation
        while (newPopulation.size() < POP_SIZE)
        {
            int p1 = selection(population);
            int p2 = selection(population);

            vector<int> child;

            if ((double)rand() / RAND_MAX < CROSSOVER_RATE)
            {
                child = crossover(population[p1], population[p2]);
            }
            else
            {
                child = population[p1];
            }

            if ((double)rand() / RAND_MAX < MUTATION_RATE)
            {
                mutation(child);
            }

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    // Check final population
    for (int i = 0; i < POP_SIZE; i++)
    {
        double currentFitness = calculateFitness(population[i]);

        if (currentFitness > bestFitness)
        {
            bestFitness = currentFitness;
            bestChromosome = population[i];
        }
    }

    cout << "\n===== AFTER OPTIMIZATION =====\n";

    displayResult(bestChromosome, "OPTIMIZED TASK ALLOCATION");

    cout << "\n===== CLUSTER UTILIZATION COMPARISON =====\n";

    cout << "\nBefore Optimization:\n";
    displayTotalUtilization();

    cout << "\nAfter Optimization:\n";
    displayTotalUtilization();

    Result finalResult = calculateCost(bestChromosome);

    cout << "\n===== FINAL RESULT =====\n";

    cout << "Best Fitness: " << bestFitness << endl;

    if (finalResult.overloaded == 0)
    {
        cout << "Result: All VMs are within their capacities.\n";
    }
    else
    {
        cout << "Result: Some VMs are overloaded.\n";
    }

    cout << "Resource Optimization Cost: "
         << finalResult.cost << endl;

    return 0;
}