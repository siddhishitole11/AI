#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <random>
#include <iomanip>
#include <cmath>
using namespace std;

const int GENERATORS = 5;
const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double MUTATION_RATE = 0.20;
const double CROSSOVER_RATE = 0.85;

struct Generator
{
    double minPower, maxPower;
    double a, b, c;
};

using Chromosome = array<double, GENERATORS>;

Generator gen[GENERATORS];
double demand;

mt19937 rng(42);

// Random real number
double randomDouble(double low, double high)
{
    uniform_real_distribution<double> dist(low, high);
    return dist(rng);
}

// Calculate total generation
double totalPower(const Chromosome &ch)
{
    double total = 0;

    for (int i = 0; i < GENERATORS; i++)
        total += ch[i];

    return total;
}

// Calculate total generation cost
double calculateCost(const Chromosome &ch)
{
    double cost = 0;

    for (int i = 0; i < GENERATORS; i++)
    {
        double p = ch[i];

        cost += gen[i].a +
                gen[i].b * p +
                gen[i].c * p * p;
    }

    return cost;
}

// Fitness function
double fitness(const Chromosome &ch)
{
    return 1.0 / (1.0 + calculateCost(ch));
}

// Adjust chromosome to satisfy demand and capacity limits
void repair(Chromosome &ch)
{
    for (int i = 0; i < GENERATORS; i++)
    {
        ch[i] = max(gen[i].minPower,
                    min(gen[i].maxPower, ch[i]));
    }

    for (int step = 0; step < GENERATORS + 2; step++)
    {
        double difference = demand - totalPower(ch);

        if (fabs(difference) < 0.000001)
            break;

        double available = 0;

        for (int i = 0; i < GENERATORS; i++)
        {
            if (difference > 0)
                available += gen[i].maxPower - ch[i];
            else
                available += ch[i] - gen[i].minPower;
        }

        if (available <= 0)
            break;

        for (int i = 0; i < GENERATORS; i++)
        {
            double capacity;

            if (difference > 0)
                capacity = gen[i].maxPower - ch[i];
            else
                capacity = ch[i] - gen[i].minPower;

            double change = fabs(difference) *
                            capacity / available;

            if (difference > 0)
                ch[i] += change;
            else
                ch[i] -= change;
        }
    }
}

// Generate one valid chromosome
Chromosome createChromosome()
{
    Chromosome ch;
    double remaining = demand;

    for (int i = 0; i < GENERATORS; i++)
    {
        ch[i] = gen[i].minPower;
        remaining -= gen[i].minPower;
    }

    while (remaining > 0.000001)
    {
        int i = uniform_int_distribution<int>(
            0, GENERATORS - 1)(rng);

        double available = gen[i].maxPower - ch[i];

        if (available > 0)
        {
            double amount = min(remaining,
                                randomDouble(1.0, 20.0));

            amount = min(amount, available);

            ch[i] += amount;
            remaining -= amount;
        }
    }

    return ch;
}

// Tournament selection
int selectParent(const vector<Chromosome> &population)
{
    int best = uniform_int_distribution<int>(
        0, POP_SIZE - 1)(rng);

    for (int i = 1; i < 5; i++)
    {
        int candidate = uniform_int_distribution<int>(
            0, POP_SIZE - 1)(rng);

        if (fitness(population[candidate]) >
            fitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Arithmetic crossover
void crossover(const Chromosome &p1,
               const Chromosome &p2,
               Chromosome &child1,
               Chromosome &child2)
{
    child1 = p1;
    child2 = p2;

    if (randomDouble(0, 1) < CROSSOVER_RATE)
    {
        for (int i = 0; i < GENERATORS; i++)
        {
            double alpha = randomDouble(0, 1);

            child1[i] = alpha * p1[i] +
                        (1 - alpha) * p2[i];

            child2[i] = alpha * p2[i] +
                        (1 - alpha) * p1[i];
        }
    }

    repair(child1);
    repair(child2);
}

// Mutation by transferring power between generators
void mutate(Chromosome &ch)
{
    if (randomDouble(0, 1) < MUTATION_RATE)
    {
        int from = uniform_int_distribution<int>(
            0, GENERATORS - 1)(rng);

        int to = uniform_int_distribution<int>(
            0, GENERATORS - 1)(rng);

        if (from != to)
        {
            double canReduce =
                ch[from] - gen[from].minPower;

            double canIncrease =
                gen[to].maxPower - ch[to];

            double amount = min(canReduce, canIncrease);

            if (amount > 0)
            {
                double change = randomDouble(
                    0, min(amount, 20.0));

                ch[from] -= change;
                ch[to] += change;
            }
        }
    }

    repair(ch);
}

// Find exact economic dispatch using lambda iteration
Chromosome findOptimalSchedule()
{
    double low = 1e9;
    double high = -1e9;

    for (int i = 0; i < GENERATORS; i++)
    {
        double minLambda = gen[i].b +
                           2 * gen[i].c * gen[i].minPower;

        double maxLambda = gen[i].b +
                           2 * gen[i].c * gen[i].maxPower;

        low = min(low, minLambda);
        high = max(high, maxLambda);
    }

    Chromosome result;

    for (int iteration = 0; iteration < 200; iteration++)
    {
        double lambda = (low + high) / 2.0;
        double total = 0;

        for (int i = 0; i < GENERATORS; i++)
        {
            double p = (lambda - gen[i].b) /
                       (2 * gen[i].c);

            p = max(gen[i].minPower,
                    min(gen[i].maxPower, p));

            total += p;
        }

        if (total > demand)
            high = lambda;
        else
            low = lambda;
    }

    double lambda = (low + high) / 2.0;

    for (int i = 0; i < GENERATORS; i++)
    {
        result[i] = (lambda - gen[i].b) /
                    (2 * gen[i].c);

        result[i] = max(gen[i].minPower,
                        min(gen[i].maxPower, result[i]));
    }

    repair(result);

    return result;
}

// Display generation schedule
void displaySchedule(const Chromosome &ch)
{
    cout << "\nGenerator\tPower Output (MW)\tGeneration Cost\n";

    for (int i = 0; i < GENERATORS; i++)
    {
        double p = ch[i];

        double cost = gen[i].a +
                      gen[i].b * p +
                      gen[i].c * p * p;

        cout << "G" << i + 1 << "\t\t"
             << fixed << setprecision(2) << p
             << "\t\t\t" << cost << endl;
    }

    cout << "\nTotal generation: "
         << totalPower(ch) << " MW\n";

    cout << "Total generation cost: "
         << calculateCost(ch) << " units/hour\n";
}

int main()
{
    cout << "===== ECONOMIC LOAD DISPATCH USING GENETIC ALGORITHM =====\n";

    cout << "\nEnter required electricity demand (MW): ";
    cin >> demand;

    if (!cin || demand <= 0)
    {
        cout << "Invalid demand.\n";
        return 0;
    }

    double totalMin = 0;
    double totalMax = 0;

    cout << "\nEnter details of 5 generators:\n";
    cout << "(Minimum Power Maximum Power a b c)\n";

    for (int i = 0; i < GENERATORS; i++)
    {
        cout << "\nGenerator " << i + 1 << ": ";

        cin >> gen[i].minPower
            >> gen[i].maxPower
            >> gen[i].a
            >> gen[i].b
            >> gen[i].c;

        if (!cin ||
            gen[i].minPower < 0 ||
            gen[i].maxPower <= gen[i].minPower ||
            gen[i].a < 0 ||
            gen[i].b < 0 ||
            gen[i].c <= 0)
        {
            cout << "Invalid generator details.\n";
            return 0;
        }

        totalMin += gen[i].minPower;
        totalMax += gen[i].maxPower;
    }

    // Check demand feasibility
    if (demand < totalMin || demand > totalMax)
    {
        cout << "\nDemand cannot be satisfied by the generators.\n";
        cout << "Minimum available generation: "
             << totalMin << " MW\n";
        cout << "Maximum available generation: "
             << totalMax << " MW\n";
        return 0;
    }

    // Generate initial population
    vector<Chromosome> population(POP_SIZE);

    for (int i = 0; i < POP_SIZE; i++)
    {
        population[i] = createChromosome();
    }

    // Calculate initial best schedule
    int initialBest = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[initialBest]))
        {
            initialBest = i;
        }
    }

    Chromosome initial = population[initialBest];

    // Genetic Algorithm
    for (int genNo = 0; genNo < GENERATIONS; genNo++)
    {
        int best = 0;

        for (int i = 1; i < POP_SIZE; i++)
        {
            if (fitness(population[i]) >
                fitness(population[best]))
            {
                best = i;
            }
        }

        vector<Chromosome> nextPopulation;

        // Elitism
        nextPopulation.push_back(population[best]);

        while (nextPopulation.size() < POP_SIZE)
        {
            int p1 = selectParent(population);
            int p2 = selectParent(population);

            Chromosome child1, child2;

            crossover(population[p1], population[p2],
                      child1, child2);

            mutate(child1);
            mutate(child2);

            nextPopulation.push_back(child1);

            if (nextPopulation.size() < POP_SIZE)
                nextPopulation.push_back(child2);
        }

        population = nextPopulation;
    }

    // Find best GA chromosome
    int best = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[best]))
        {
            best = i;
        }
    }

    Chromosome gaBest = population[best];

    // Verify using exact economic dispatch
    Chromosome optimal = findOptimalSchedule();

    cout << "\n========== INITIAL GENERATION SCHEDULE ==========";
    displaySchedule(initial);

    cout << "\n========== BEST GA GENERATION SCHEDULE ==========";
    displaySchedule(gaBest);

    cout << "\n========== VERIFIED MINIMUM-COST SCHEDULE ==========";
    displaySchedule(optimal);

    cout << "\n========== COST COMPARISON ==========\n";

    cout << "Initial generation cost: "
         << calculateCost(initial) << endl;

    cout << "GA generation cost: "
         << calculateCost(gaBest) << endl;

    cout << "Minimum verified cost: "
         << calculateCost(optimal) << endl;

    cout << "Cost reduction: "
         << calculateCost(initial) -
            calculateCost(optimal) << endl;

    cout << "\nAll generator capacity constraints are satisfied.\n";
    cout << "Total generation meets the required demand.\n";

    return 0;
}