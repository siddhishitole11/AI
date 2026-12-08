#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;

const int PRODUCTS = 5;
const int MACHINES = 3;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double PENALTY = 10000.0;

mt19937 rng(42);
uniform_real_distribution<double> randomPosition(0.0, 2.0);
uniform_real_distribution<double> randomVelocity(-1.0, 1.0);

struct Machine
{
    double capacity;
};

struct Product
{
    double quantity;
};

struct Particle
{
    double position[PRODUCTS];
    double velocity[PRODUCTS];

    double pBest[PRODUCTS];

    double fitness;
    double pBestFitness;
};

struct ProductionPlan
{
    int machine[PRODUCTS];

    double machineTime[MACHINES];
    double machineCost[MACHINES];

    double totalCost;
    double makespan;
    double penalty;
    double fitness;

    bool feasible;
};

Machine machines[MACHINES];
Product products[PRODUCTS];

double processingTime[PRODUCTS][MACHINES];
double productionCost[PRODUCTS][MACHINES];

double totalCapacity = 0;
double maxPossibleCost = 0;

// Calculate production plan from particle position
ProductionPlan calculatePlan(double position[])
{
    ProductionPlan plan;

    plan.totalCost = 0;
    plan.makespan = 0;
    plan.penalty = 0;
    plan.fitness = 0;
    plan.feasible = true;

    for (int i = 0; i < MACHINES; i++)
    {
        plan.machineTime[i] = 0;
        plan.machineCost[i] = 0;
    }

    // Assign each product to a machine
    for (int i = 0; i < PRODUCTS; i++)
    {
        int m = (int)round(position[i]);

        if (m < 0)
            m = 0;

        if (m >= MACHINES)
            m = MACHINES - 1;

        plan.machine[i] = m;

        double time =
            products[i].quantity * processingTime[i][m];

        double cost =
            products[i].quantity * productionCost[i][m];

        plan.machineTime[m] += time;
        plan.machineCost[m] += cost;

        plan.totalCost += cost;
    }

    // Calculate machine completion time and capacity penalty
    for (int i = 0; i < MACHINES; i++)
    {
        plan.makespan = max(plan.makespan,
                            plan.machineTime[i]);

        if (plan.machineTime[i] > machines[i].capacity)
        {
            plan.feasible = false;

            double excess =
                plan.machineTime[i] - machines[i].capacity;

            plan.penalty += PENALTY *
                (excess / machines[i].capacity);
        }
    }

    // Normalize cost and completion time
    double normalizedCost = plan.totalCost / maxPossibleCost;
    double normalizedTime = plan.makespan / totalCapacity;

    // Minimize both cost and completion time
    plan.fitness = 0.5 * normalizedCost
                 + 0.5 * normalizedTime
                 + plan.penalty;

    return plan;
}

// Initialize one particle
void initializeParticle(Particle &p)
{
    for (int i = 0; i < PRODUCTS; i++)
    {
        p.position[i] = randomPosition(rng);
        p.velocity[i] = randomVelocity(rng);
        p.pBest[i] = p.position[i];
    }

    ProductionPlan plan = calculatePlan(p.position);

    p.fitness = plan.fitness;
    p.pBestFitness = plan.fitness;
}

// Create initial production allocation
ProductionPlan createInitialPlan()
{
    double position[PRODUCTS];

    // Initially assign products in round-robin order
    for (int i = 0; i < PRODUCTS; i++)
        position[i] = i % MACHINES;

    return calculatePlan(position);
}

// Display production plan
void displayPlan(ProductionPlan plan)
{
    cout << fixed << setprecision(2);

    cout << "\nProduct\tQuantity\tMachine\tProcessing Time\tCost\n";

    for (int i = 0; i < PRODUCTS; i++)
    {
        int m = plan.machine[i];

        double time =
            products[i].quantity * processingTime[i][m];

        double cost =
            products[i].quantity * productionCost[i][m];

        cout << "P" << i + 1 << "\t"
             << products[i].quantity << "\t\t"
             << "M" << m + 1 << "\t"
             << time << "\t\t"
             << cost << endl;
    }

    cout << "\nMachine Details:\n";

    for (int i = 0; i < MACHINES; i++)
    {
        cout << "\nMachine " << i + 1;

        cout << "\nOperating Time: "
             << plan.machineTime[i] << " hours";

        cout << "\nAvailable Capacity: "
             << machines[i].capacity << " hours";

        cout << "\nProduction Cost: "
             << plan.machineCost[i];

        if (plan.machineTime[i] <= machines[i].capacity)
            cout << "\nStatus: Within Capacity\n";
        else
            cout << "\nStatus: Capacity Exceeded\n";
    }

    cout << "\nTotal Production Cost: "
         << plan.totalCost;

    cout << "\nTotal Completion Time (Makespan): "
         << plan.makespan << " hours";

    cout << "\nFitness Cost: "
         << plan.fitness;

    if (plan.feasible)
        cout << "\nOverall Status: Feasible Production Plan\n";
    else
        cout << "\nOverall Status: Machine Capacity Violated\n";
}

int main()
{
    cout << "===== PRODUCTION OPTIMIZATION USING PSO =====\n";

    // Input machine capacities
    cout << "\nEnter operating capacity of 3 machines (hours):\n";

    for (int i = 0; i < MACHINES; i++)
    {
        cout << "Machine " << i + 1 << ": ";
        cin >> machines[i].capacity;

        if (machines[i].capacity <= 0)
        {
            cout << "Invalid machine capacity!\n";
            return 0;
        }

        totalCapacity += machines[i].capacity;
    }

    // Input product quantities
    cout << "\nEnter production quantity of 5 products:\n";

    for (int i = 0; i < PRODUCTS; i++)
    {
        cout << "Product " << i + 1 << ": ";
        cin >> products[i].quantity;

        if (products[i].quantity <= 0)
        {
            cout << "Invalid production quantity!\n";
            return 0;
        }
    }

    // Input processing times
    cout << "\nEnter processing time per unit for each product";
    cout << "\n(5 products x 3 machines):\n";

    for (int i = 0; i < PRODUCTS; i++)
    {
        cout << "\nProduct " << i + 1 << ":\n";

        for (int j = 0; j < MACHINES; j++)
        {
            cout << "Machine " << j + 1 << ": ";
            cin >> processingTime[i][j];

            if (processingTime[i][j] <= 0)
            {
                cout << "Invalid processing time!\n";
                return 0;
            }
        }
    }

    // Input production costs
    cout << "\nEnter production cost per unit for each product";
    cout << "\n(5 products x 3 machines):\n";

    for (int i = 0; i < PRODUCTS; i++)
    {
        cout << "\nProduct " << i + 1 << ":\n";

        for (int j = 0; j < MACHINES; j++)
        {
            cout << "Machine " << j + 1 << ": ";
            cin >> productionCost[i][j];

            if (productionCost[i][j] < 0)
            {
                cout << "Invalid production cost!\n";
                return 0;
            }
        }
    }

    // Calculate maximum possible cost for normalization
    for (int i = 0; i < PRODUCTS; i++)
    {
        double maximumCost = 0;

        for (int j = 0; j < MACHINES; j++)
        {
            maximumCost = max(maximumCost,
                              productionCost[i][j]);
        }

        maxPossibleCost += products[i].quantity * maximumCost;
    }

    if (maxPossibleCost <= 0)
        maxPossibleCost = 1;

    // Initial production plan
    ProductionPlan initial = createInitialPlan();

    cout << "\n========== BEFORE OPTIMIZATION ==========\n";
    displayPlan(initial);

    // Initialize particles
    Particle particles[PARTICLES];

    double globalBest[PRODUCTS];
    double globalBestFitness = 1e18;

    for (int i = 0; i < PARTICLES; i++)
    {
        initializeParticle(particles[i]);

        if (particles[i].pBestFitness < globalBestFitness)
        {
            globalBestFitness = particles[i].pBestFitness;

            for (int j = 0; j < PRODUCTS; j++)
                globalBest[j] = particles[i].position[j];
        }
    }

    cout << "\n========== PSO OPTIMIZATION ==========\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            for (int j = 0; j < PRODUCTS; j++)
            {
                // Update velocity
                particles[i].velocity[j] =
                    w * particles[i].velocity[j]
                    + c1 * r1 * (particles[i].pBest[j]
                    - particles[i].position[j])
                    + c2 * r2 * (globalBest[j]
                    - particles[i].position[j]);

                // Limit velocity
                if (particles[i].velocity[j] > 2)
                    particles[i].velocity[j] = 2;

                if (particles[i].velocity[j] < -2)
                    particles[i].velocity[j] = -2;

                // Update position
                particles[i].position[j] +=
                    particles[i].velocity[j];

                // Keep position within machine range
                if (particles[i].position[j] < 0)
                    particles[i].position[j] = 0;

                if (particles[i].position[j] > MACHINES - 1)
                    particles[i].position[j] = MACHINES - 1;
            }

            // Calculate new production plan
            ProductionPlan current =
                calculatePlan(particles[i].position);

            // Update personal best
            if (current.fitness < particles[i].pBestFitness)
            {
                particles[i].pBestFitness = current.fitness;

                for (int j = 0; j < PRODUCTS; j++)
                    particles[i].pBest[j] = particles[i].position[j];
            }

            // Update global best
            if (particles[i].pBestFitness < globalBestFitness)
            {
                globalBestFitness = particles[i].pBestFitness;

                for (int j = 0; j < PRODUCTS; j++)
                    globalBest[j] = particles[i].pBest[j];
            }
        }

        ProductionPlan best = calculatePlan(globalBest);

        cout << "Iteration " << iter + 1
             << " | Best Fitness: "
             << fixed << setprecision(4)
             << best.fitness << endl;
    }

    // Final optimized production plan
    ProductionPlan bestPlan = calculatePlan(globalBest);

    cout << "\n========== AFTER PSO OPTIMIZATION ==========\n";
    displayPlan(bestPlan);

    // Compare before and after optimization
    cout << "\n========== COMPARISON ==========\n";

    cout << fixed << setprecision(2);

    cout << "Before Optimization Cost: "
         << initial.totalCost;

    cout << "\nAfter Optimization Cost: "
         << bestPlan.totalCost;

    cout << "\nBefore Completion Time: "
         << initial.makespan << " hours";

    cout << "\nAfter Completion Time: "
         << bestPlan.makespan << " hours";

    cout << "\n\n===== PSO OPTIMIZATION COMPLETED =====\n";

    return 0;
}