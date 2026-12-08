#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
#include <iomanip>
using namespace std;

const int N = 10;
const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;

double distanceMatrix[N + 1][N + 1];

mt19937 rng(random_device{}());

// Calculate total distance of a route
double calculateDistance(vector<int> route)
{
    double total = 0;

    // Distance from warehouse to first customer
    total += distanceMatrix[0][route[0]];

    // Distance between customers
    for(int i = 0; i < N - 1; i++)
    {
        total += distanceMatrix[route[i]][route[i + 1]];
    }

    // Distance from last customer back to warehouse
    total += distanceMatrix[route[N - 1]][0];

    return total;
}

// Fitness is higher for shorter routes
double calculateFitness(vector<int> route)
{
    double distance = calculateDistance(route);
    return 1.0 / (1.0 + distance);
}

// Generate initial random population
vector<vector<int>> createPopulation()
{
    vector<vector<int>> population;

    vector<int> route(N);
    iota(route.begin(), route.end(), 1);

    for(int i = 0; i < POP_SIZE; i++)
    {
        shuffle(route.begin(), route.end(), rng);
        population.push_back(route);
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

    // Copy a section from parent 1
    for(int i = left; i <= right; i++)
    {
        child[i] = parent1[i];
    }

    // Fill remaining positions using parent 2
    int pos = (right + 1) % N;

    for(int i = 0; i < N; i++)
    {
        int gene = parent2[(right + 1 + i) % N];

        if(find(child.begin() + left,
                child.begin() + right + 1,
                gene) == child.begin() + right + 1)
        {
            child[pos] = gene;
            pos = (pos + 1) % N;
        }
    }

    return child;
}

// Swap mutation
void mutation(vector<int>& route)
{
    uniform_real_distribution<double> prob(0.0, 1.0);

    if(prob(rng) < MUTATION_RATE)
    {
        uniform_int_distribution<int> dist(0, N - 1);

        int i = dist(rng);
        int j = dist(rng);

        swap(route[i], route[j]);
    }
}

// Find the best route in the population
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

// Display the best route
void displayRoute(vector<int> route)
{
    cout << "0 (Warehouse)";

    for(int i = 0; i < N; i++)
    {
        cout << " -> " << route[i];
    }

    cout << " -> 0 (Warehouse)\n";
}

// Display improvement in distance using an ASCII graph
void displayGraph(vector<double>& history)
{
    cout << "\n===== FITNESS IMPROVEMENT GRAPH =====\n";
    cout << "(Lower distance means better fitness)\n\n";

    double minDist = *min_element(history.begin(), history.end());
    double maxDist = *max_element(history.begin(), history.end());

    const int ROWS = 10;
    const int COLS = 60;

    vector<string> graph(ROWS, string(COLS, ' '));

    for(int col = 0; col < COLS; col++)
    {
        int index = col * (history.size() - 1) / (COLS - 1);
        double value = history[index];

        int row = 0;

        if(maxDist != minDist)
        {
            row = (int)((maxDist - value) /
                        (maxDist - minDist) * (ROWS - 1));
        }

        graph[row][col] = '*';
    }

    for(int i = 0; i < ROWS; i++)
    {
        double label = maxDist;

        if(ROWS > 1)
            label = maxDist - (maxDist - minDist) * i / (ROWS - 1);

        cout << fixed << setprecision(2) << setw(8) << label << " | ";

        for(int j = 0; j < COLS; j++)
        {
            cout << graph[i][j];
        }

        cout << endl;
    }

    cout << "         +------------------------------------------------------------\n";
    cout << "          Generation 0                              Generation "
         << GENERATIONS << endl;
}

int main()
{
    cout << "===== GENETIC ALGORITHM FOR DELIVERY ROUTE =====\n";

    cout << "\nLocations:\n";
    cout << "0 = Central Warehouse\n";
    cout << "1 to 10 = Customer Locations\n";

    cout << "\nEnter the 11 x 11 distance matrix:\n";

    for(int i = 0; i <= N; i++)
    {
        for(int j = 0; j <= N; j++)
        {
            cin >> distanceMatrix[i][j];

            if(distanceMatrix[i][j] < 0)
            {
                cout << "Invalid distance! Distance cannot be negative.\n";
                return 0;
            }
        }
    }

    // Check whether the distance matrix is valid
    for(int i = 0; i <= N; i++)
    {
        if(distanceMatrix[i][i] != 0)
        {
            cout << "Invalid matrix! Diagonal values must be zero.\n";
            return 0;
        }

        for(int j = i + 1; j <= N; j++)
        {
            if(distanceMatrix[i][j] != distanceMatrix[j][i])
            {
                cout << "Invalid matrix! Distances must be symmetric.\n";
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
    cout << "1. Chromosome: Permutation of 10 customers\n";
    cout << "2. Initial Population: Random routes\n";
    cout << "3. Fitness: 1 / (1 + Total Distance)\n";
    cout << "4. Selection: Tournament Selection\n";
    cout << "5. Crossover: Order Crossover (OX)\n";
    cout << "6. Mutation: Swap Mutation\n";
    cout << "7. Elitism: Best route is preserved\n";

    // Create initial population
    vector<vector<int>> population = createPopulation();

    vector<double> history;

    int bestIndex = findBest(population);
    vector<int> bestRoute = population[bestIndex];

    history.push_back(calculateDistance(bestRoute));

    // Run genetic algorithm
    for(int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Preserve the best chromosome
        bestIndex = findBest(population);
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

        // Update best route found so far
        bestIndex = findBest(population);

        if(calculateDistance(population[bestIndex]) <
           calculateDistance(bestRoute))
        {
            bestRoute = population[bestIndex];
        }

        history.push_back(calculateDistance(bestRoute));
    }

    // Display final result
    cout << "\n===== OPTIMIZED DELIVERY ROUTE =====\n";

    cout << "\nBest Route:\n";
    displayRoute(bestRoute);

    cout << fixed << setprecision(2);

    cout << "\nMinimum Total Distance: "
         << calculateDistance(bestRoute) << endl;

    cout << "Best Fitness: "
         << calculateFitness(bestRoute) << endl;

    cout << "\n===== GENERATION-WISE IMPROVEMENT =====\n";

    for(int i = 0; i <= GENERATIONS; i += 50)
    {
        cout << "Generation " << setw(3) << i
             << " -> Best Distance: "
             << history[i] << endl;
    }

    displayGraph(history);

    return 0;
}