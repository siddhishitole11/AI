#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <algorithm>
#include <cmath>
using namespace std;

const int GENERATORS = 5;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double EPS = 1e-8;

mt19937 rng(42);

struct Generator
{
    double minPower;
    double maxPower;

    double a, b, c;
};

struct Particle
{
    double position[GENERATORS];
    double velocity[GENERATORS];

    double pBest[GENERATORS];

    double fitness;
    double pBestFitness;
};

Generator gen[GENERATORS];
double demand;

// Calculate total generation cost
double calculateCost(double power[])
{
    double totalCost = 0;

    for (int i = 0; i < GENERATORS; i++)
    {
        double p = power[i];

        totalCost += gen[i].a
                   + gen[i].b * p
                   + gen[i].c * p * p;
    }

    return totalCost;
}

// Calculate total generated power
double calculatePower(double power[])
{
    double total = 0;

    for (int i = 0; i < GENERATORS; i++)
        total += power[i];

    return total;
}

// Repair generator outputs to satisfy all constraints
void repair(double power[])
{
    // First, keep each generator within its limits
    for (int i = 0; i < GENERATORS; i++)
    {
        if (power[i] < gen[i].minPower)
            power[i] = gen[i].minPower;

        if (power[i] > gen[i].maxPower)
            power[i] = gen[i].maxPower;
    }

    // Distribute the remaining demand
    for (int loop = 0; loop < 100; loop++)
    {
        double difference = demand - calculatePower(power);

        if (abs(difference) < EPS)
            break;

        int available = 0;

        // Count generators that can increase or decrease output
        for (int i = 0; i < GENERATORS; i++)
        {
            if (difference > 0 &&
                power[i] < gen[i].maxPower - EPS)
            {
                available++;
            }
            else if (difference < 0 &&
                     power[i] > gen[i].minPower + EPS)
            {
                available++;
            }
        }

        if (available == 0)
            break;

        double change = difference / available;

        // Distribute power equally among available generators
        for (int i = 0; i < GENERATORS; i++)
        {
            if (difference > 0 &&
                power[i] < gen[i].maxPower - EPS)
            {
                power[i] = min(gen[i].maxPower,
                               power[i] + change);
            }
            else if (difference < 0 &&
                     power[i] > gen[i].minPower + EPS)
            {
                power[i] = max(gen[i].minPower,
                               power[i] + change);
            }
        }
    }

    // Correct any small remaining floating-point difference
    double difference = demand - calculatePower(power);

    for (int i = 0; i < GENERATORS; i++)
    {
        double newPower = power[i] + difference;

        if (newPower >= gen[i].minPower - EPS &&
            newPower <= gen[i].maxPower + EPS)
        {
            power[i] = max(gen[i].minPower,
                           min(gen[i].maxPower, newPower));
            break;
        }
    }
}

// Initialize one particle
void initializeParticle(Particle &p)
{
    for (int i = 0; i < GENERATORS; i++)
    {
        uniform_real_distribution<double> dist(
            gen[i].minPower, gen[i].maxPower);

        p.position[i] = dist(rng);

        p.velocity[i] = 0;
    }

    repair(p.position);

    p.fitness = calculateCost(p.position);

    for (int i = 0; i < GENERATORS; i++)
        p.pBest[i] = p.position[i];

    p.pBestFitness = p.fitness;
}

// Display power distribution
void displaySchedule(double power[])
{
    cout << fixed << setprecision(2);

    cout << "\nGenerator\tPower Output\tOperating Cost\n";

    double totalCost = 0;

    for (int i = 0; i < GENERATORS; i++)
    {
        double p = power[i];

        double cost = gen[i].a
                    + gen[i].b * p
                    + gen[i].c * p * p;

        cout << "G" << i + 1 << "\t\t"
             << p << "\t\t"
             << cost << endl;

        totalCost += cost;
    }

    cout << "\nTotal Power Generated: "
         << calculatePower(power) << " MW";

    cout << "\nRequired Power Demand: "
         << demand << " MW";

    cout << "\nTotal Generation Cost: "
         << totalCost << endl;
}

int main()
{
    cout << "===== ECONOMIC LOAD DISPATCH USING PSO =====\n";

    cout << "\nEnter required electricity demand (MW): ";
    cin >> demand;

    if (demand <= 0)
    {
        cout << "Invalid electricity demand!\n";
        return 0;
    }

    cout << "\nEnter minimum power, maximum power, and cost coefficients";
    cout << "\n(a, b, c) for 5 generators:\n";

    double totalMin = 0;
    double totalMax = 0;

    for (int i = 0; i < GENERATORS; i++)
    {
        cout << "\nGenerator " << i + 1 << ":\n";

        cout << "Minimum Power: ";
        cin >> gen[i].minPower;

        cout << "Maximum Power: ";
        cin >> gen[i].maxPower;

        cout << "Cost coefficient a: ";
        cin >> gen[i].a;

        cout << "Cost coefficient b: ";
        cin >> gen[i].b;

        cout << "Cost coefficient c: ";
        cin >> gen[i].c;

        if (gen[i].minPower < 0 ||
            gen[i].maxPower < gen[i].minPower ||
            gen[i].a < 0 || gen[i].b < 0 || gen[i].c < 0)
        {
            cout << "\nInvalid generator details!\n";
            return 0;
        }

        totalMin += gen[i].minPower;
        totalMax += gen[i].maxPower;
    }

    // Check whether the demand can be satisfied
    if (demand < totalMin - EPS ||
        demand > totalMax + EPS)
    {
        cout << "\nRequired demand cannot be satisfied!\n";

        cout << "Minimum total generation: " << totalMin << " MW\n";
        cout << "Maximum total generation: " << totalMax << " MW\n";

        return 0;
    }

    // Initialize the swarm
    Particle particles[PARTICLES];

    double globalBest[GENERATORS];
    double globalBestFitness = 1e18;

    for (int i = 0; i < PARTICLES; i++)
    {
        initializeParticle(particles[i]);

        if (particles[i].pBestFitness < globalBestFitness)
        {
            globalBestFitness = particles[i].pBestFitness;

            for (int j = 0; j < GENERATORS; j++)
                globalBest[j] = particles[i].position[j];
        }
    }

    cout << "\n========== PSO OPTIMIZATION ==========\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            for (int j = 0; j < GENERATORS; j++)
            {
                // Store old position
                double oldPosition = particles[i].position[j];

                // Velocity update
                particles[i].velocity[j] =
                    w * particles[i].velocity[j]
                    + c1 * r1 * (particles[i].pBest[j]
                    - particles[i].position[j])
                    + c2 * r2 * (globalBest[j]
                    - particles[i].position[j]);

                // Limit velocity
                double maxVelocity =
                    gen[j].maxPower - gen[j].minPower;

                if (particles[i].velocity[j] > maxVelocity)
                    particles[i].velocity[j] = maxVelocity;

                if (particles[i].velocity[j] < -maxVelocity)
                    particles[i].velocity[j] = -maxVelocity;

                // Position update
                particles[i].position[j] +=
                    particles[i].velocity[j];
            }

            // Repair position to satisfy demand and limits
            repair(particles[i].position);

            // Update velocity according to actual movement
            for (int j = 0; j < GENERATORS; j++)
            {
                particles[i].velocity[j] =
                    particles[i].position[j] -
                    (particles[i].position[j] -
                     particles[i].velocity[j]);
            }

            // Calculate new fitness
            particles[i].fitness =
                calculateCost(particles[i].position);

            // Update personal best
            if (particles[i].fitness < particles[i].pBestFitness)
            {
                particles[i].pBestFitness = particles[i].fitness;

                for (int j = 0; j < GENERATORS; j++)
                    particles[i].pBest[j] = particles[i].position[j];
            }

            // Update global best
            if (particles[i].pBestFitness < globalBestFitness)
            {
                globalBestFitness = particles[i].pBestFitness;

                for (int j = 0; j < GENERATORS; j++)
                    globalBest[j] = particles[i].pBest[j];
            }
        }

        cout << "Iteration " << iter + 1
             << " | Minimum Cost: "
             << fixed << setprecision(2)
             << globalBestFitness << endl;
    }

    // Display final result
    cout << "\n========== OPTIMAL POWER DISTRIBUTION ==========\n";

    displaySchedule(globalBest);

    cout << "\nBest Fitness (Minimum Generation Cost): "
         << fixed << setprecision(2)
         << globalBestFitness << endl;

    cout << "\n===== PSO OPTIMIZATION COMPLETED =====\n";

    return 0;
}