#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;

const int N = 10;
const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double CROSSOVER_RATE = 0.85;
const double MUTATION_RATE = 0.20;
const int INF = 1000000000;

int cost[N][N];
int source, destination;

mt19937 rng(42);

int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

double randomDouble()
{
    uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng);
}

// Calculate the total cost of a route
int routeCost(const vector<int> &path)
{
    int total = 0;

    for (int i = 0; i + 1 < (int)path.size(); i++)
    {
        total += cost[path[i]][path[i + 1]];
    }

    return total;
}

// Check whether a route is valid
bool isValidRoute(const vector<int> &path)
{
    if (path.empty() || path.front() != source ||
        path.back() != destination)
        return false;

    vector<bool> visited(N, false);

    for (int i = 0; i < (int)path.size(); i++)
    {
        int u = path[i];

        if (u < 0 || u >= N || visited[u])
            return false;

        visited[u] = true;

        if (i + 1 < (int)path.size() &&
            cost[u][path[i + 1]] <= 0)
            return false;
    }

    return true;
}

// Generate a random valid path using DFS
bool findRandomPath(int current, vector<bool> &visited,
                    vector<int> &path)
{
    if (current == destination)
        return true;

    vector<int> neighbours;

    for (int i = 0; i < N; i++)
    {
        if (cost[current][i] > 0 && !visited[i])
            neighbours.push_back(i);
    }

    shuffle(neighbours.begin(), neighbours.end(), rng);

    for (int next : neighbours)
    {
        visited[next] = true;
        path.push_back(next);

        if (findRandomPath(next, visited, path))
            return true;

        path.pop_back();
        visited[next] = false;
    }

    return false;
}

vector<int> createRandomRoute()
{
    vector<int> path;
    vector<bool> visited(N, false);

    path.push_back(source);
    visited[source] = true;

    findRandomPath(source, visited, path);

    return path;
}

// Fitness function
double fitness(const vector<int> &path)
{
    return 1.0 / (1.0 + routeCost(path));
}

// Tournament selection
int selectParent(const vector<vector<int>> &population)
{
    int best = randomInt(0, POP_SIZE - 1);

    for (int i = 1; i < 5; i++)
    {
        int candidate = randomInt(0, POP_SIZE - 1);

        if (fitness(population[candidate]) >
            fitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Crossover at a common router
void crossover(const vector<int> &p1,
               const vector<int> &p2,
               vector<int> &child1,
               vector<int> &child2)
{
    child1 = p1;
    child2 = p2;

    if (randomDouble() > CROSSOVER_RATE)
        return;

    vector<pair<int, int>> common;

    for (int i = 1; i + 1 < (int)p1.size(); i++)
    {
        for (int j = 1; j + 1 < (int)p2.size(); j++)
        {
            if (p1[i] == p2[j])
                common.push_back({i, j});
        }
    }

    if (common.empty())
        return;

    int selected = randomInt(0, (int)common.size() - 1);

    int i = common[selected].first;
    int j = common[selected].second;

    vector<int> c1(p1.begin(), p1.begin() + i + 1);
    c1.insert(c1.end(), p2.begin() + j + 1, p2.end());

    vector<int> c2(p2.begin(), p2.begin() + j + 1);
    c2.insert(c2.end(), p1.begin() + i + 1, p1.end());

    if (isValidRoute(c1))
        child1 = c1;

    if (isValidRoute(c2))
        child2 = c2;
}

// Mutation: replace a route with another valid random route
void mutate(vector<int> &path)
{
    if (randomDouble() < MUTATION_RATE)
    {
        vector<int> newPath = createRandomRoute();

        if (isValidRoute(newPath))
            path = newPath;
    }
}

// Dijkstra's algorithm to verify the minimum-cost route
vector<int> dijkstra()
{
    vector<int> dist(N, INF);
    vector<int> parent(N, -1);
    vector<bool> visited(N, false);

    dist[source] = 0;

    for (int count = 0; count < N; count++)
    {
        int u = -1;

        for (int i = 0; i < N; i++)
        {
            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u]))
            {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        for (int v = 0; v < N; v++)
        {
            if (cost[u][v] > 0 && !visited[v])
            {
                int newCost = dist[u] + cost[u][v];

                if (newCost < dist[v])
                {
                    dist[v] = newCost;
                    parent[v] = u;
                }
            }
        }
    }

    vector<int> path;

    if (dist[destination] == INF)
        return path;

    int current = destination;

    while (current != -1)
    {
        path.push_back(current);
        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return path;
}

// Display route and its cost
void displayRoute(const vector<int> &path)
{
    if (path.empty())
    {
        cout << "No route found.\n";
        return;
    }

    for (int i = 0; i < (int)path.size(); i++)
    {
        cout << "R" << path[i] + 1;

        if (i + 1 < (int)path.size())
            cout << " -> ";
    }

    cout << "\nTotal routing cost: " << routeCost(path) << endl;
}

int main()
{
    cout << "===== NETWORK ROUTING USING GENETIC ALGORITHM =====\n";

    cout << "\nEnter source router (1-10): ";
    cin >> source;

    cout << "Enter destination router (1-10): ";
    cin >> destination;

    if (!cin || source < 1 || source > N ||
        destination < 1 || destination > N ||
        source == destination)
    {
        cout << "Invalid source or destination.\n";
        return 0;
    }

    source--;
    destination--;

    cout << "\nEnter the 10 x 10 link cost matrix:\n";
    cout << "(Enter 0 if there is no direct link.)\n\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> cost[i][j];

            if (!cin || cost[i][j] < 0 ||
                (i == j && cost[i][j] != 0))
            {
                cout << "Invalid link cost matrix.\n";
                return 0;
            }
        }
    }

    // Check that the network is undirected
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (cost[i][j] != cost[j][i])
            {
                cout << "The link cost matrix must be symmetric.\n";
                return 0;
            }
        }
    }

    // Check whether destination is reachable
    vector<int> verifiedPath = dijkstra();

    if (verifiedPath.empty())
    {
        cout << "\nNo connected route exists between source "
             << "and destination.\n";
        return 0;
    }

    // Generate initial population
    vector<vector<int>> population;

    for (int i = 0; i < POP_SIZE; i++)
    {
        population.push_back(createRandomRoute());
    }

    // Find best initial route
    int initialBest = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[initialBest]))
        {
            initialBest = i;
        }
    }

    vector<int> initialRoute = population[initialBest];

    // Genetic Algorithm
    for (int gen = 0; gen < GENERATIONS; gen++)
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

        vector<vector<int>> nextPopulation;

        // Elitism
        nextPopulation.push_back(population[best]);

        while (nextPopulation.size() < POP_SIZE)
        {
            int p1 = selectParent(population);
            int p2 = selectParent(population);

            vector<int> child1, child2;

            crossover(population[p1], population[p2],
                      child1, child2);

            mutate(child1);
            mutate(child2);

            if (isValidRoute(child1))
                nextPopulation.push_back(child1);
            else
                nextPopulation.push_back(population[p1]);

            if (nextPopulation.size() < POP_SIZE)
            {
                if (isValidRoute(child2))
                    nextPopulation.push_back(child2);
                else
                    nextPopulation.push_back(population[p2]);
            }
        }

        population = nextPopulation;
    }

    // Find best route obtained by GA
    int best = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[best]))
        {
            best = i;
        }
    }

    vector<int> gaRoute = population[best];

    // Display results
    cout << "\n========== INITIAL ROUTE ==========\n";
    displayRoute(initialRoute);

    cout << "\n========== BEST GA ROUTE ==========\n";
    displayRoute(gaRoute);

    cout << "\n========== VERIFIED MINIMUM-COST ROUTE ==========\n";
    displayRoute(verifiedPath);

    cout << "\n========== ROUTING COST COMPARISON ==========\n";

    cout << "Initial route cost: "
         << routeCost(initialRoute) << endl;

    cout << "GA route cost: "
         << routeCost(gaRoute) << endl;

    cout << "Minimum verified route cost: "
         << routeCost(verifiedPath) << endl;

    cout << "\nAll displayed routes contain valid connected links.\n";

    return 0;
}