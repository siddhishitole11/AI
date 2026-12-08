#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
#include <iomanip>
using namespace std;

const int VEHICLES = 10;
const int CUSTOMERS = 30;
const int POP_SIZE = 100;
const int GENERATIONS = 500;

const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;
const double PENALTY = 1000000.0;

double battery[VEHICLES];
double capacity[VEHICLES];
double demand[CUSTOMERS];
double energy[CUSTOMERS + 1][CUSTOMERS + 1];

mt19937 rng(random_device{}());

struct Solution
{
    vector<int> route[VEHICLES];
    double totalEnergy;
    double totalPenalty;
    double cost;
};

// Calculate energy required by a vehicle route
double calculateRouteEnergy(vector<int> route)
{
    if(route.empty())
        return 0;

    double total = 0;

    total += energy[0][route[0]];

    for(int i = 0; i < (int)route.size() - 1; i++)
    {
        total += energy[route[i]][route[i + 1]];
    }

    total += energy[route.back()][0];

    return total;
}

// Decode chromosome and assign customers to vehicles
Solution decodeRoute(vector<int> chromosome)
{
    Solution sol;

    for(int i = 0; i < VEHICLES; i++)
        sol.route[i].clear();

    sol.totalEnergy = 0;
    sol.totalPenalty = 0;
    sol.cost = 0;

    double load[VEHICLES] = {0};
    double routeEnergy[VEHICLES] = {0};

    // Assign customers one by one
    for(int i = 0; i < CUSTOMERS; i++)
    {
        int customer = chromosome[i];

        int bestVehicle = -1;
        double bestIncrease = 1e18;

        // First try to find a vehicle satisfying both constraints
        for(int v = 0; v < VEHICLES; v++)
        {
            double previousReturn = 0;

            if(!sol.route[v].empty())
                previousReturn = energy[sol.route[v].back()][0];

            double increase;

            if(sol.route[v].empty())
            {
                increase = energy[0][customer] +
                           energy[customer][0];
            }
            else
            {
                increase = energy[sol.route[v].back()][customer]
                         + energy[customer][0]
                         - previousReturn;
            }

            double newEnergy = routeEnergy[v] + increase;
            double newLoad = load[v] + demand[customer - 1];

            if(newLoad <= capacity[v] &&
               newEnergy <= battery[v])
            {
                if(increase < bestIncrease)
                {
                    bestIncrease = increase;
                    bestVehicle = v;
                }
            }
        }

        // If no feasible vehicle is found, choose the
        // vehicle with the smallest constraint violation.
        if(bestVehicle == -1)
        {
            double bestScore = 1e18;

            for(int v = 0; v < VEHICLES; v++)
            {
                double previousReturn = 0;

                if(!sol.route[v].empty())
                    previousReturn = energy[sol.route[v].back()][0];

                double increase;

                if(sol.route[v].empty())
                {
                    increase = energy[0][customer] +
                               energy[customer][0];
                }
                else
                {
                    increase = energy[sol.route[v].back()][customer]
                             + energy[customer][0]
                             - previousReturn;
                }

                double newEnergy = routeEnergy[v] + increase;
                double newLoad = load[v] + demand[customer - 1];

                double excessLoad = max(0.0, newLoad - capacity[v]);
                double excessBattery = max(0.0, newEnergy - battery[v]);

                double score = excessLoad * 1000
                             + excessBattery * 1000
                             + increase;

                if(score < bestScore)
                {
                    bestScore = score;
                    bestVehicle = v;
                }
            }
        }

        // Assign customer to selected vehicle
        int v = bestVehicle;

        sol.route[v].push_back(customer);

        load[v] += demand[customer - 1];

        if(sol.route[v].size() == 1)
        {
            routeEnergy[v] = energy[0][customer]
                           + energy[customer][0];
        }
        else
        {
            int previous = sol.route[v][sol.route[v].size() - 2];

            routeEnergy[v] += energy[previous][customer]
                            + energy[customer][0]
                            - energy[previous][0];
        }
    }

    // Calculate total energy and constraint penalties
    for(int v = 0; v < VEHICLES; v++)
    {
        double usedEnergy = calculateRouteEnergy(sol.route[v]);

        sol.totalEnergy += usedEnergy;

        if(load[v] > capacity[v])
        {
            sol.totalPenalty += PENALTY
                              + (load[v] - capacity[v]) * 1000;
        }

        if(usedEnergy > battery[v])
        {
            sol.totalPenalty += PENALTY
                              + (usedEnergy - battery[v]) * 1000;
        }
    }

    sol.cost = sol.totalEnergy + sol.totalPenalty;

    return sol;
}

// Generate initial random population
vector<vector<int>> createPopulation()
{
    vector<vector<int>> population;

    vector<int> chromosome(CUSTOMERS);

    iota(chromosome.begin(), chromosome.end(), 1);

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
    double bestCost = decodeRoute(population[best]).cost;

    for(int i = 1; i < 5; i++)
    {
        int candidate = dist(rng);
        double candidateCost = decodeRoute(population[candidate]).cost;

        if(candidateCost < bestCost)
        {
            best = candidate;
            bestCost = candidateCost;
        }
    }

    return best;
}

// Order Crossover (OX)
vector<int> crossover(vector<int> parent1, vector<int> parent2)
{
    uniform_int_distribution<int> dist(0, CUSTOMERS - 1);

    int left = dist(rng);
    int right = dist(rng);

    if(left > right)
        swap(left, right);

    vector<int> child(CUSTOMERS, -1);
    vector<int> used(CUSTOMERS + 1, 0);

    // Copy a section from parent 1
    for(int i = left; i <= right; i++)
    {
        child[i] = parent1[i];
        used[parent1[i]] = 1;
    }

    // Fill remaining positions from parent 2
    int pos = (right + 1) % CUSTOMERS;

    for(int i = 0; i < CUSTOMERS; i++)
    {
        int gene = parent2[(right + 1 + i) % CUSTOMERS];

        if(used[gene] == 0)
        {
            child[pos] = gene;
            used[gene] = 1;
            pos = (pos + 1) % CUSTOMERS;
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
        uniform_int_distribution<int> dist(0, CUSTOMERS - 1);

        int i = dist(rng);
        int j = dist(rng);

        swap(chromosome[i], chromosome[j]);
    }
}

// Find best chromosome
int findBest(vector<vector<int>>& population)
{
    int best = 0;
    double bestCost = decodeRoute(population[0]).cost;

    for(int i = 1; i < POP_SIZE; i++)
    {
        double currentCost = decodeRoute(population[i]).cost;

        if(currentCost < bestCost)
        {
            best = i;
            bestCost = currentCost;
        }
    }

    return best;
}

// Display optimized routes
void displaySolution(Solution sol)
{
    cout << fixed << setprecision(2);

    cout << "\n===== OPTIMIZED DELIVERY ROUTES =====\n";

    double totalEnergy = 0;
    double totalLoad = 0;

    for(int v = 0; v < VEHICLES; v++)
    {
        cout << "\nVehicle " << v + 1 << ":\n";

        cout << "Warehouse";

        for(int i = 0; i < (int)sol.route[v].size(); i++)
        {
            cout << " -> C" << sol.route[v][i];
        }

        cout << " -> Warehouse\n";

        double usedEnergy = calculateRouteEnergy(sol.route[v]);
        double usedLoad = 0;

        for(int i = 0; i < (int)sol.route[v].size(); i++)
        {
            usedLoad += demand[sol.route[v][i] - 1];
        }

        totalEnergy += usedEnergy;
        totalLoad += usedLoad;

        cout << "Customers: " << sol.route[v].size() << endl;

        cout << "Load: " << usedLoad
             << " / " << capacity[v] << endl;

        cout << "Energy Used: " << usedEnergy
             << " / " << battery[v] << endl;

        if(usedLoad <= capacity[v] && usedEnergy <= battery[v])
            cout << "Status: Feasible\n";
        else
            cout << "Status: Constraint Violated\n";
    }

    cout << "\n===== FINAL RESULT =====\n";

    cout << "Total Customers Assigned: " << CUSTOMERS << endl;
    cout << "Total Energy Consumption: " << totalEnergy << endl;
    cout << "Total Load Delivered: " << totalLoad << endl;
    cout << "Constraint Penalty: " << sol.totalPenalty << endl;
    cout << "Fitness Cost: " << sol.cost << endl;

    if(sol.totalPenalty == 0)
        cout << "Result: All vehicle constraints satisfied.\n";
    else
        cout << "Result: No fully feasible allocation found.\n";
}

int main()
{
    cout << "===== EV ROUTE OPTIMIZATION USING GENETIC ALGORITHM =====\n";

    cout << "\nNumber of Vehicles: " << VEHICLES;
    cout << "\nNumber of Customers: " << CUSTOMERS << endl;

    cout << "\nEnter battery capacity of 10 vehicles:\n";

    for(int i = 0; i < VEHICLES; i++)
    {
        cout << "Vehicle " << i + 1 << ": ";
        cin >> battery[i];

        if(battery[i] <= 0)
        {
            cout << "Invalid battery capacity!\n";
            return 0;
        }
    }

    cout << "\nEnter load capacity of 10 vehicles:\n";

    for(int i = 0; i < VEHICLES; i++)
    {
        cout << "Vehicle " << i + 1 << ": ";
        cin >> capacity[i];

        if(capacity[i] <= 0)
        {
            cout << "Invalid load capacity!\n";
            return 0;
        }
    }

    cout << "\nEnter energy requirement of 30 customers:\n";

    for(int i = 0; i < CUSTOMERS; i++)
    {
        cout << "Customer " << i + 1 << ": ";
        cin >> demand[i];

        if(demand[i] < 0)
        {
            cout << "Invalid customer demand!\n";
            return 0;
        }
    }

    cout << "\nEnter the 31 x 31 energy matrix:\n";
    cout << "0 = Warehouse, 1 to 30 = Customers\n";

    for(int i = 0; i <= CUSTOMERS; i++)
    {
        for(int j = 0; j <= CUSTOMERS; j++)
        {
            cin >> energy[i][j];

            if(energy[i][j] < 0)
            {
                cout << "Invalid energy value!\n";
                return 0;
            }
        }
    }

    // Validate energy matrix
    for(int i = 0; i <= CUSTOMERS; i++)
    {
        if(energy[i][i] != 0)
        {
            cout << "Diagonal values must be zero!\n";
            return 0;
        }

        for(int j = i + 1; j <= CUSTOMERS; j++)
        {
            if(energy[i][j] != energy[j][i])
            {
                cout << "Energy matrix must be symmetric!\n";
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
    cout << "1. Chromosome: Permutation of 30 customers\n";
    cout << "2. Initial Population: Random routes\n";
    cout << "3. Fitness: 1 / (1 + Energy + Penalty)\n";
    cout << "4. Selection: Tournament Selection\n";
    cout << "5. Crossover: Order Crossover (OX)\n";
    cout << "6. Mutation: Swap Mutation\n";
    cout << "7. Elitism: Best chromosome is preserved\n";

    // Create initial population
    vector<vector<int>> population = createPopulation();

    Solution bestSolution = decodeRoute(population[0]);

    // Run genetic algorithm
    for(int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Preserve best chromosome
        int bestIndex = findBest(population);

        newPopulation.push_back(population[bestIndex]);

        while(newPopulation.size() < POP_SIZE)
        {
            int p1 = selection(population);
            int p2 = selection(population);

            vector<int> child1 = population[p1];
            vector<int> child2 = population[p2];

            uniform_real_distribution<double> prob(0.0, 1.0);

            if(prob(rng) < CROSSOVER_RATE)
            {
                child1 = crossover(population[p1], population[p2]);
                child2 = crossover(population[p2], population[p1]);
            }

            mutation(child1);
            mutation(child2);

            newPopulation.push_back(child1);

            if(newPopulation.size() < POP_SIZE)
                newPopulation.push_back(child2);
        }

        population = newPopulation;

        int currentBest = findBest(population);

        Solution currentSolution = decodeRoute(population[currentBest]);

        if(currentSolution.cost < bestSolution.cost)
        {
            bestSolution = currentSolution;
        }
    }

    displaySolution(bestSolution);

    return 0;
}