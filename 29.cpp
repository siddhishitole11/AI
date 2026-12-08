#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <random>
#include <numeric>
#include <iomanip>
using namespace std;

const int SIGNALS = 4;
const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double CROSSOVER_RATE = 0.85;
const double MUTATION_RATE = 0.20;

using Chromosome = array<int, SIGNALS>;

int cycleTime, minGreen, maxGreen;
array<double, SIGNALS> traffic;

// Fixed seed gives reproducible output
mt19937 rng(42);

// Generate a random integer
int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

// Calculate average waiting time
double averageWaitingTime(const Chromosome &green)
{
    double totalVehicles = 0;
    double weightedWait = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        double red = cycleTime - green[i];

        // Average delay for uniform vehicle arrivals
        double wait = (red * red) / (2.0 * cycleTime);

        weightedWait += traffic[i] * wait;
        totalVehicles += traffic[i];
    }

    return weightedWait / totalVehicles;
}

// Fitness function
double fitness(const Chromosome &green)
{
    return 1.0 / (1.0 + averageWaitingTime(green));
}

// Correct chromosome if it violates the constraints
void repair(Chromosome &child)
{
    int total = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        child[i] = max(minGreen, min(maxGreen, child[i]));
        total += child[i];
    }

    while (total < cycleTime)
    {
        int i = randomInt(0, SIGNALS - 1);

        if (child[i] < maxGreen)
        {
            child[i]++;
            total++;
        }
    }

    while (total > cycleTime)
    {
        int i = randomInt(0, SIGNALS - 1);

        if (child[i] > minGreen)
        {
            child[i]--;
            total--;
        }
    }
}

// Generate one random valid chromosome
Chromosome createRandomChromosome()
{
    Chromosome child;
    child.fill(minGreen);

    int remaining = cycleTime - SIGNALS * minGreen;

    while (remaining > 0)
    {
        int i = randomInt(0, SIGNALS - 1);

        if (child[i] < maxGreen)
        {
            child[i]++;
            remaining--;
        }
    }

    return child;
}

// Create initial equal signal timings
Chromosome createInitialTiming()
{
    Chromosome timing;
    timing.fill(minGreen);

    int remaining = cycleTime - SIGNALS * minGreen;

    while (remaining > 0)
    {
        bool changed = false;

        for (int i = 0; i < SIGNALS && remaining > 0; i++)
        {
            if (timing[i] < maxGreen)
            {
                timing[i]++;
                remaining--;
                changed = true;
            }
        }

        if (!changed)
            break;
    }

    return timing;
}

// Tournament selection
int selectParent(const vector<Chromosome> &population)
{
    int best = randomInt(0, (int)population.size() - 1);

    for (int i = 1; i < 5; i++)
    {
        int candidate = randomInt(0, (int)population.size() - 1);

        if (fitness(population[candidate]) >
            fitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// One-point crossover
void crossover(const Chromosome &p1, const Chromosome &p2,
               Chromosome &c1, Chromosome &c2)
{
    c1 = p1;
    c2 = p2;

    uniform_real_distribution<double> prob(0.0, 1.0);

    if (prob(rng) < CROSSOVER_RATE)
    {
        int point = randomInt(1, SIGNALS - 1);

        for (int i = point; i < SIGNALS; i++)
        {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }

        repair(c1);
        repair(c2);
    }
}

// Mutation by transferring green time between signals
void mutate(Chromosome &child)
{
    uniform_real_distribution<double> prob(0.0, 1.0);

    if (prob(rng) < MUTATION_RATE)
    {
        vector<int> donors, receivers;

        for (int i = 0; i < SIGNALS; i++)
        {
            if (child[i] > minGreen)
                donors.push_back(i);

            if (child[i] < maxGreen)
                receivers.push_back(i);
        }

        if (!donors.empty() && !receivers.empty())
        {
            int from = donors[randomInt(0, donors.size() - 1)];
            int to = receivers[randomInt(0, receivers.size() - 1)];

            if (from != to)
            {
                int amount = randomInt(
                    1,
                    min(child[from] - minGreen,
                        maxGreen - child[to])
                );

                child[from] -= amount;
                child[to] += amount;
            }
        }
    }
}

int main()
{
    cout << "===== TRAFFIC SIGNAL TIMING OPTIMIZATION USING GA =====\n\n";

    cout << "Enter total cycle time (seconds): ";
    cin >> cycleTime;

    cout << "Enter minimum green time (seconds): ";
    cin >> minGreen;

    cout << "Enter maximum green time (seconds): ";
    cin >> maxGreen;

    // Check whether valid timings are possible
    if (!cin || cycleTime <= 0 || minGreen <= 0 ||
        maxGreen < minGreen ||
        SIGNALS * minGreen > cycleTime ||
        SIGNALS * maxGreen < cycleTime)
    {
        cout << "Invalid input. Green time limits cannot fit "
             << "the total cycle time.\n";
        return 0;
    }

    cout << "\nEnter traffic volume for each signal "
         << "(vehicles per hour):\n";

    for (int i = 0; i < SIGNALS; i++)
    {
        cout << "Signal " << i + 1 << ": ";
        cin >> traffic[i];

        if (!cin || traffic[i] <= 0)
        {
            cout << "Traffic volume must be greater than zero.\n";
            return 0;
        }
    }

    // Calculate initial signal timings
    Chromosome initial = createInitialTiming();
    double initialWait = averageWaitingTime(initial);

    // Generate initial population
    vector<Chromosome> population(POP_SIZE);

    for (int i = 0; i < POP_SIZE; i++)
    {
        population[i] = createRandomChromosome();
    }

    // Genetic Algorithm
    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        int bestIndex = 0;

        // Find the best chromosome
        for (int i = 1; i < POP_SIZE; i++)
        {
            if (fitness(population[i]) >
                fitness(population[bestIndex]))
            {
                bestIndex = i;
            }
        }

        vector<Chromosome> nextPopulation;

        // Elitism: preserve the best chromosome
        nextPopulation.push_back(population[bestIndex]);

        while (nextPopulation.size() < POP_SIZE)
        {
            int p1 = selectParent(population);
            int p2 = selectParent(population);

            Chromosome child1, child2;

            // Crossover
            crossover(population[p1], population[p2],
                      child1, child2);

            // Mutation
            mutate(child1);
            mutate(child2);

            // Maintain constraints
            repair(child1);
            repair(child2);

            nextPopulation.push_back(child1);

            if (nextPopulation.size() < POP_SIZE)
            {
                nextPopulation.push_back(child2);
            }
        }

        population = nextPopulation;
    }

    // Find the best optimized chromosome
    int bestIndex = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[bestIndex]))
        {
            bestIndex = i;
        }
    }

    Chromosome best = population[bestIndex];

    double optimizedWait = averageWaitingTime(best);

    // Display initial timings
    cout << "\n--- Initial Signal Timings ---\n";

    for (int i = 0; i < SIGNALS; i++)
    {
        cout << "Signal " << i + 1 << ": "
             << initial[i] << " seconds\n";
    }

    cout << "Average waiting time: "
         << fixed << setprecision(2)
         << initialWait << " seconds\n";

    // Display optimized timings
    cout << "\n--- Optimized Signal Timings ---\n";

    for (int i = 0; i < SIGNALS; i++)
    {
        cout << "Signal " << i + 1 << ": "
             << best[i] << " seconds\n";
    }

    cout << "Average waiting time: "
         << optimizedWait << " seconds\n";

    cout << "\nTotal green time: "
         << accumulate(best.begin(), best.end(), 0)
         << " seconds\n";

    cout << "Waiting time reduction: "
         << initialWait - optimizedWait << " seconds\n";

    if (initialWait > 0)
    {
        cout << "Percentage reduction: "
             << ((initialWait - optimizedWait) /
                 initialWait) * 100.0 << "%\n";
    }

    // Display constraints
    cout << "\nConstraints used:\n";

    cout << "1. Each signal green time must be between "
         << minGreen << " and " << maxGreen << " seconds.\n";

    cout << "2. Sum of all four green times must equal "
         << cycleTime << " seconds.\n";

    cout << "3. Every signal receives a positive traffic volume.\n";

    cout << "4. All four signals share the fixed cycle time.\n";

    return 0;
}