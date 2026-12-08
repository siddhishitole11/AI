#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
using namespace std;

const int N = 8;
const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;

int productivity[N][N];

mt19937 rng(random_device{}());

// Calculate total productivity of an assignment
int calculateFitness(vector<int> chromosome)
{
    int total = 0;

    for(int i = 0; i < N; i++)
    {
        total += productivity[i][chromosome[i]];
    }

    return total;
}

// Generate initial random population
vector<vector<int>> createPopulation()
{
    vector<vector<int>> population;

    vector<int> chromosome(N);
    iota(chromosome.begin(), chromosome.end(), 0);

    for(int i = 0; i < POP_SIZE; i++)
    {
        shuffle(chromosome.begin(), chromosome.end(), rng);
        population.push_back(chromosome);
    }

    return population;
}

// Tournament selection
int selection(vector<vector<int>>& population)
{
    uniform_int_distribution<int> dist(0, POP_SIZE - 1);

    int best = dist(rng);

    for(int i = 1; i < 5; i++)
    {
        int candidate = dist(rng);

        if(calculateFitness(population[candidate]) >
           calculateFitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Order Crossover (OX)
vector<int> crossover(vector<int> parent1, vector<int> parent2)
{
    uniform_int_distribution<int> dist(0, N - 1);

    int left = dist(rng);
    int right = dist(rng);

    if(left > right)
        swap(left, right);

    vector<int> child(N, -1);
    vector<int> used(N, 0);

    // Copy a section from parent 1
    for(int i = left; i <= right; i++)
    {
        child[i] = parent1[i];
        used[parent1[i]] = 1;
    }

    // Fill remaining positions using parent 2
    int pos = (right + 1) % N;

    for(int i = 0; i < N; i++)
    {
        int gene = parent2[(right + 1 + i) % N];

        if(used[gene] == 0)
        {
            child[pos] = gene;
            used[gene] = 1;
            pos = (pos + 1) % N;
        }
    }

    return child;
}

// Swap mutation
void mutation(vector<int>& chromosome)
{
    uniform_real_distribution<double> prob(0.0, 1.0);

    if(prob(rng) < MUTATION_RATE)
    {
        uniform_int_distribution<int> dist(0, N - 1);

        int i = dist(rng);
        int j = dist(rng);

        swap(chromosome[i], chromosome[j]);
    }
}

// Find the best chromosome
int findBest(vector<vector<int>>& population)
{
    int best = 0;

    for(int i = 1; i < POP_SIZE; i++)
    {
        if(calculateFitness(population[i]) >
           calculateFitness(population[best]))
        {
            best = i;
        }
    }

    return best;
}

// Display employee-task assignment
void displayAssignment(vector<int> chromosome)
{
    cout << "\nEmployee\tTask\tProductivity\n";

    int total = 0;

    for(int i = 0; i < N; i++)
    {
        int score = productivity[i][chromosome[i]];

        cout << "Employee " << i + 1
             << "\tTask " << chromosome[i] + 1
             << "\t" << score << endl;

        total += score;
    }

    cout << "\nTotal Productivity: " << total << endl;
}

// Verify the actual maximum by checking all assignments
vector<int> findOptimalAssignment()
{
    vector<int> chromosome(N);
    iota(chromosome.begin(), chromosome.end(), 0);

    vector<int> bestRoute = chromosome;
    int maxFitness = -1;

    do
    {
        int fitness = calculateFitness(chromosome);

        if(fitness > maxFitness)
        {
            maxFitness = fitness;
            bestRoute = chromosome;
        }

    } while(next_permutation(chromosome.begin(), chromosome.end()));

    return bestRoute;
}

int main()
{
    cout << "===== GENETIC ALGORITHM FOR EMPLOYEE-TASK ASSIGNMENT =====\n";

    cout << "\nEnter the 8 x 8 productivity matrix:\n";
    cout << "(Rows = Employees, Columns = Tasks)\n\n";

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            cin >> productivity[i][j];

            if(productivity[i][j] < 0)
            {
                cout << "Invalid productivity score!\n";
                return 0;
            }
        }
    }

    cout << "\n===== GENETIC ALGORITHM PARAMETERS =====\n";
    cout << "Population Size: " << POP_SIZE << endl;
    cout << "Generations: " << GENERATIONS << endl;
    cout << "Crossover Rate: " << CROSSOVER_RATE << endl;
    cout << "Mutation Rate: " << MUTATION_RATE << endl;

    cout << "\n===== GENETIC ALGORITHM OPERATORS =====\n";
    cout << "1. Chromosome: Permutation of 8 tasks\n";
    cout << "2. Initial Population: Random assignments\n";
    cout << "3. Fitness: Total productivity score\n";
    cout << "4. Selection: Tournament Selection\n";
    cout << "5. Crossover: Order Crossover (OX)\n";
    cout << "6. Mutation: Swap Mutation\n";
    cout << "7. Elitism: Best chromosome is preserved\n";

    // Create initial population
    vector<vector<int>> population = createPopulation();

    vector<int> bestRoute;

    // Run genetic algorithm
    for(int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Preserve the best chromosome
        int bestIndex = findBest(population);
        newPopulation.push_back(population[bestIndex]);

        while(newPopulation.size() < POP_SIZE)
        {
            int p1 = selection(population);
            int p2 = selection(population);

            vector<int> child1 = population[p1];
            vector<int> child2 = population[p2];

            uniform_real_distribution<double> prob(0.0, 1.0);

            // Apply crossover
            if(prob(rng) < CROSSOVER_RATE)
            {
                child1 = crossover(population[p1], population[p2]);
                child2 = crossover(population[p2], population[p1]);
            }

            // Apply mutation
            mutation(child1);
            mutation(child2);

            newPopulation.push_back(child1);

            if(newPopulation.size() < POP_SIZE)
                newPopulation.push_back(child2);
        }

        population = newPopulation;
    }

    // Find the best solution obtained by GA
    int bestIndex = findBest(population);
    bestRoute = population[bestIndex];

    cout << "\n===== BEST SOLUTION FOUND BY GENETIC ALGORITHM =====\n";
    displayAssignment(bestRoute);

    // Verify the globally optimal assignment
    vector<int> optimalRoute = findOptimalAssignment();

    cout << "\n===== OPTIMAL EMPLOYEE-TASK ALLOCATION =====\n";
    displayAssignment(optimalRoute);

    cout << "\nOptimal Productivity Score: "
         << calculateFitness(optimalRoute) << endl;

    cout << "\nAll 8! possible assignments were checked "
         << "to verify the maximum productivity.\n";

    return 0;
}