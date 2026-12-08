#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

const int AREAS = 5;
const int PIPELINES = 2;
const int DIM = AREAS * PIPELINES;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

double demand[AREAS];
double capacity[AREAS][PIPELINES];
double energyRate[AREAS][PIPELINES];

struct Particle
{
    double position[DIM];
    double velocity[DIM];

    double pBest[DIM];

    double fitness;
    double pBestFitness;
};

double randomValue(double low, double high)
{
    return low + (double)rand() / RAND_MAX * (high - low);
}

// Ensures demand and pipeline capacity constraints are satisfied
void repair(double position[])
{
    for (int i = 0; i < AREAS; i++)
    {
        int p1 = 2 * i;
        int p2 = 2 * i + 1;

        if (position[p1] < 0)
            position[p1] = 0;

        if (position[p1] > capacity[i][0])
            position[p1] = capacity[i][0];

        if (position[p2] < 0)
            position[p2] = 0;

        if (position[p2] > capacity[i][1])
            position[p2] = capacity[i][1];

        double total = position[p1] + position[p2];

        // If supplied water is greater than demand
        if (total > demand[i])
        {
            position[p1] = position[p1] * demand[i] / total;
            position[p2] = demand[i] - position[p1];
        }

        // If supplied water is less than demand
        else if (total < demand[i])
        {
            double remaining = demand[i] - total;

            double available1 = capacity[i][0] - position[p1];
            double available2 = capacity[i][1] - position[p2];

            double available = available1 + available2;

            if (available > 0)
            {
                double add1 = remaining * available1 / available;
                double add2 = remaining * available2 / available;

                position[p1] += add1;
                position[p2] += add2;
            }
        }
    }
}

// Calculates total pumping energy
double calculateEnergy(double position[])
{
    double totalEnergy = 0;

    for (int i = 0; i < AREAS; i++)
    {
        int p1 = 2 * i;
        int p2 = 2 * i + 1;

        double q1 = position[p1];
        double q2 = position[p2];

        totalEnergy += energyRate[i][0] * q1 * q1;
        totalEnergy += energyRate[i][1] * q2 * q2;
    }

    return totalEnergy;
}

// Creates an initial feasible water distribution
void createInitialDistribution(double position[])
{
    for (int i = 0; i < AREAS; i++)
    {
        int p1 = 2 * i;
        int p2 = 2 * i + 1;

        position[p1] = min(demand[i], capacity[i][0]);
        position[p2] = demand[i] - position[p1];
    }
}

// Creates an energy-efficient starting solution
void createEfficientDistribution(double position[])
{
    for (int i = 0; i < AREAS; i++)
    {
        int p1 = 2 * i;
        int p2 = 2 * i + 1;

        // Optimal split for the quadratic energy model
        double q1 = energyRate[i][1] * demand[i] /
                    (energyRate[i][0] + energyRate[i][1]);

        double minFlow = max(0.0, demand[i] - capacity[i][1]);
        double maxFlow = min(demand[i], capacity[i][0]);

        if (q1 < minFlow)
            q1 = minFlow;

        if (q1 > maxFlow)
            q1 = maxFlow;

        position[p1] = q1;
        position[p2] = demand[i] - q1;
    }
}

// Initializes the particles
void initializeParticles(Particle particles[])
{
    for (int i = 0; i < PARTICLES; i++)
    {
        for (int j = 0; j < DIM; j++)
        {
            if (i == 0)
                particles[i].position[j] = 0;
            else
                particles[i].position[j] =
                    randomValue(0, capacity[j / 2][j % 2]);
        }

        // First particle uses an energy-efficient feasible solution
        if (i == 0)
            createEfficientDistribution(particles[i].position);
        else
            repair(particles[i].position);

        for (int j = 0; j < DIM; j++)
        {
            particles[i].velocity[j] = randomValue(-5, 5);
            particles[i].pBest[j] = particles[i].position[j];
        }

        particles[i].fitness = calculateEnergy(particles[i].position);
        particles[i].pBestFitness = particles[i].fitness;
    }
}

// Displays water distribution
void displayDistribution(double position[])
{
    double totalEnergy = 0;

    cout << "\n--------------------------------------------------\n";
    cout << "       OPTIMIZED WATER DISTRIBUTION PLAN\n";
    cout << "--------------------------------------------------\n";

    cout << left << setw(12) << "Area"
         << setw(12) << "Demand"
         << setw(12) << "Pipe 1"
         << setw(12) << "Pipe 2"
         << "Supplied\n";

    for (int i = 0; i < AREAS; i++)
    {
        int p1 = 2 * i;
        int p2 = 2 * i + 1;

        double q1 = position[p1];
        double q2 = position[p2];

        double supplied = q1 + q2;

        cout << left << setw(12) << i + 1
             << setw(12) << demand[i]
             << setw(12) << q1
             << setw(12) << q2
             << supplied << "\n";

        totalEnergy += energyRate[i][0] * q1 * q1;
        totalEnergy += energyRate[i][1] * q2 * q2;
    }

    cout << "--------------------------------------------------\n";

    cout << "\nPIPELINE DETAILS:\n";

    for (int i = 0; i < AREAS; i++)
    {
        cout << "\nArea " << i + 1 << ":\n";

        for (int j = 0; j < PIPELINES; j++)
        {
            int index = 2 * i + j;

            cout << "Pipeline " << j + 1
                 << " | Flow: " << position[index]
                 << " | Capacity: " << capacity[i][j]
                 << " | Energy: "
                 << energyRate[i][j] * position[index] *
                    position[index] << "\n";
        }
    }

    cout << "\nTotal Pumping Energy: " << totalEnergy << "\n";
}

// Main PSO algorithm
void applyPSO()
{
    Particle particles[PARTICLES];

    double gBest[DIM];
    double gBestFitness = 1e18;

    initializeParticles(particles);

    // Find initial global best
    for (int i = 0; i < PARTICLES; i++)
    {
        if (particles[i].pBestFitness < gBestFitness)
        {
            gBestFitness = particles[i].pBestFitness;

            for (int j = 0; j < DIM; j++)
                gBest[j] = particles[i].pBest[j];
        }
    }

    cout << "\nInitial Pumping Energy: "
         << gBestFitness << "\n";

    // PSO iterations
    for (int iter = 1; iter <= ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            double oldPosition[DIM];

            for (int j = 0; j < DIM; j++)
            {
                oldPosition[j] = particles[i].position[j];

                double velocity =
                    w * particles[i].velocity[j]
                    + c1 * r1 *
                    (particles[i].pBest[j] - particles[i].position[j])
                    + c2 * r2 *
                    (gBest[j] - particles[i].position[j]);

                // Limit velocity
                if (velocity > 10)
                    velocity = 10;

                if (velocity < -10)
                    velocity = -10;

                particles[i].velocity[j] = velocity;

                particles[i].position[j] += velocity;
            }

            // Apply pipeline and demand constraints
            repair(particles[i].position);

            // Update velocity after constraint repair
            for (int j = 0; j < DIM; j++)
            {
                particles[i].velocity[j] =
                    particles[i].position[j] - oldPosition[j];
            }

            particles[i].fitness =
                calculateEnergy(particles[i].position);

            // Update personal best
            if (particles[i].fitness < particles[i].pBestFitness)
            {
                particles[i].pBestFitness = particles[i].fitness;

                for (int j = 0; j < DIM; j++)
                    particles[i].pBest[j] =
                        particles[i].position[j];
            }

            // Update global best
            if (particles[i].pBestFitness < gBestFitness)
            {
                gBestFitness = particles[i].pBestFitness;

                for (int j = 0; j < DIM; j++)
                    gBest[j] = particles[i].pBest[j];
            }
        }

        cout << "Iteration " << iter
             << " | Minimum Energy: "
             << gBestFitness << "\n";
    }

    cout << "\n\nInitial Distribution:";
    double initial[DIM];
    createInitialDistribution(initial);
    displayDistribution(initial);

    cout << "\n\nAfter PSO Optimization:";
    displayDistribution(gBest);
}

int main()
{
    srand(42);

    cout << "===== WATER DISTRIBUTION OPTIMIZATION USING PSO =====\n";

    cout << "\nEnter water demand for 5 residential areas:\n";

    for (int i = 0; i < AREAS; i++)
    {
        cout << "Area " << i + 1 << ": ";
        cin >> demand[i];

        if (demand[i] <= 0)
        {
            cout << "Invalid water demand!\n";
            return 0;
        }
    }

    cout << "\nEnter pipeline capacity and energy coefficient "
         << "for each area:\n";

    cout << "(For each area, enter: Capacity1 Coefficient1 "
         << "Capacity2 Coefficient2)\n";

    for (int i = 0; i < AREAS; i++)
    {
        cout << "\nArea " << i + 1 << ":\n";

        for (int j = 0; j < PIPELINES; j++)
        {
            cout << "Pipeline " << j + 1
                 << " capacity: ";
            cin >> capacity[i][j];

            cout << "Pipeline " << j + 1
                 << " energy coefficient: ";
            cin >> energyRate[i][j];

            if (capacity[i][j] <= 0 || energyRate[i][j] <= 0)
            {
                cout << "Invalid pipeline data!\n";
                return 0;
            }
        }

        if (capacity[i][0] + capacity[i][1] < demand[i])
        {
            cout << "\nError: Total pipeline capacity for Area "
                 << i + 1 << " is insufficient to satisfy demand.\n";
            return 0;
        }
    }

    cout << "\nPSO Parameters:\n";
    cout << "Particles: " << PARTICLES << "\n";
    cout << "Iterations: " << ITERATIONS << "\n";
    cout << "w = " << w << ", c1 = " << c1
         << ", c2 = " << c2 << "\n";
    cout << "r1 = " << r1 << ", r2 = " << r2 << "\n";

    cout << fixed << setprecision(2);

    applyPSO();

    return 0;
}