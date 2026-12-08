#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>
#include <cmath>
using namespace std;

const int VEHICLES = 10;
const int CUSTOMERS = 30;
const int LOCATIONS = 31;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double PENALTY = 10000.0;

double battery[VEHICLES];
double energy[LOCATIONS][LOCATIONS];

mt19937 rng(42);
uniform_real_distribution<double> randomPosition(0.0, 1.0);
uniform_real_distribution<double> randomVelocity(-0.5, 0.5);

struct Solution
{
    vector<int> route[VEHICLES];

    double routeEnergy[VEHICLES];
    double totalEnergy;
    double penalty;
    double fitness;

    bool feasible;
};

struct Particle
{
    double position[CUSTOMERS];
    double velocity[CUSTOMERS];

    double pBest[CUSTOMERS];

    double fitness;
    double pBestFitness;
};

// Calculate energy required by one vehicle's complete route
double calculateRouteEnergy(vector<int> route)
{
    if (route.empty())
        return 0;

    double total = 0;
    int current = 0;

    for (int i = 0; i < route.size(); i++)
    {
        total += energy[current][route[i]];
        current = route[i];
    }

    // Return from the last customer to the warehouse
    total += energy[current][0];

    return total;
}

// Decode particle into 10 vehicle routes
Solution decodeParticle(double position[])
{
    Solution s;

    s.totalEnergy = 0;
    s.penalty = 0;
    s.fitness = 0;
    s.feasible = true;

    for (int i = 0; i < VEHICLES; i++)
    {
        s.route[i].clear();
        s.routeEnergy[i] = 0;
    }

    // Sort customers according to particle position
    // This gives the order in which customers are considered
    vector<pair<double, int> > order;

    for (int i = 0; i < CUSTOMERS; i++)
    {
        order.push_back({position[i], i + 1});
    }

    sort(order.begin(), order.end());

    // Assign each customer to a vehicle
    for (int i = 0; i < CUSTOMERS; i++)
    {
        int customer = order[i].second;

        int bestVehicle = -1;
        double minimumIncrease = 1e18;

        for (int v = 0; v < VEHICLES; v++)
        {
            vector<int> newRoute = s.route[v];
            newRoute.push_back(customer);

            double newEnergy = calculateRouteEnergy(newRoute);

            // Select a vehicle that can complete the route
            if (newEnergy <= battery[v])
            {
                double increase = newEnergy - s.routeEnergy[v];

                if (increase < minimumIncrease)
                {
                    minimumIncrease = increase;
                    bestVehicle = v;
                }
            }
        }

        // If no vehicle has enough remaining battery,
        // assign the customer to the vehicle with the
        // smallest additional energy requirement.
        if (bestVehicle == -1)
        {
            double minimumEnergy = 1e18;

            for (int v = 0; v < VEHICLES; v++)
            {
                vector<int> newRoute = s.route[v];
                newRoute.push_back(customer);

                double newEnergy = calculateRouteEnergy(newRoute);
                double increase = newEnergy - s.routeEnergy[v];

                if (increase < minimumEnergy)
                {
                    minimumEnergy = increase;
                    bestVehicle = v;
                }
            }
        }

        s.route[bestVehicle].push_back(customer);

        s.routeEnergy[bestVehicle] =
            calculateRouteEnergy(s.route[bestVehicle]);
    }

    // Calculate total energy and battery penalty
    for (int i = 0; i < VEHICLES; i++)
    {
        s.totalEnergy += s.routeEnergy[i];

        if (s.routeEnergy[i] > battery[i])
        {
            s.feasible = false;

            double excess = s.routeEnergy[i] - battery[i];
            s.penalty += excess * PENALTY;
        }
    }

    // Lower cost means a better solution
    s.fitness = s.totalEnergy + s.penalty;

    return s;
}

// Create a random particle
void initializeParticle(Particle &p)
{
    for (int i = 0; i < CUSTOMERS; i++)
    {
        p.position[i] = randomPosition(rng);
        p.velocity[i] = randomVelocity(rng);
        p.pBest[i] = p.position[i];
    }

    Solution s = decodeParticle(p.position);

    p.fitness = s.fitness;
    p.pBestFitness = s.fitness;
}

// Display delivery routes
void displaySolution(Solution s)
{
    cout << fixed << setprecision(2);

    for (int i = 0; i < VEHICLES; i++)
    {
        cout << "\nVehicle " << i + 1 << ": ";

        cout << "Warehouse";

        for (int j = 0; j < s.route[i].size(); j++)
        {
            cout << " -> C" << s.route[i][j];
        }

        cout << " -> Warehouse";

        cout << "\nEnergy Used: "
             << s.routeEnergy[i];

        cout << " / Battery Capacity: "
             << battery[i];

        if (s.routeEnergy[i] <= battery[i])
            cout << "  [Feasible]";
        else
            cout << "  [Battery Limit Exceeded]";

        cout << "\n";
    }

    cout << "\nTotal Energy Consumption: "
         << s.totalEnergy << endl;

    if (s.feasible)
        cout << "Delivery Status: All battery constraints satisfied\n";
    else
        cout << "Delivery Status: Battery constraints violated\n";
}

// Create initial round-robin delivery solution
Solution createInitialSolution()
{
    Solution s;

    for (int i = 0; i < VEHICLES; i++)
    {
        s.route[i].clear();
        s.routeEnergy[i] = 0;
    }

    for (int i = 1; i <= CUSTOMERS; i++)
    {
        int v = (i - 1) % VEHICLES;
        s.route[v].push_back(i);
    }

    s.totalEnergy = 0;
    s.penalty = 0;
    s.feasible = true;

    for (int i = 0; i < VEHICLES; i++)
    {
        s.routeEnergy[i] = calculateRouteEnergy(s.route[i]);
        s.totalEnergy += s.routeEnergy[i];

        if (s.routeEnergy[i] > battery[i])
        {
            s.feasible = false;

            double excess = s.routeEnergy[i] - battery[i];
            s.penalty += excess * PENALTY;
        }
    }

    s.fitness = s.totalEnergy + s.penalty;

    return s;
}

int main()
{
    cout << "===== EV DELIVERY ROUTE OPTIMIZATION USING PSO =====\n";

    cout << "\nEnter battery capacity of 10 vehicles:\n";

    for (int i = 0; i < VEHICLES; i++)
    {
        cout << "Vehicle " << i + 1 << ": ";
        cin >> battery[i];

        if (battery[i] <= 0)
        {
            cout << "Invalid battery capacity!\n";
            return 0;
        }
    }

    cout << "\nEnter the 31 x 31 energy consumption matrix:\n";
    cout << "(Location 0 = Warehouse, Locations 1-30 = Customers)\n";

    for (int i = 0; i < LOCATIONS; i++)
    {
        for (int j = 0; j < LOCATIONS; j++)
        {
            cin >> energy[i][j];

            if (energy[i][j] < 0)
            {
                cout << "Energy values cannot be negative!\n";
                return 0;
            }
        }
    }

    // Check diagonal values
    for (int i = 0; i < LOCATIONS; i++)
    {
        if (energy[i][i] != 0)
        {
            cout << "Diagonal values of the matrix must be zero!\n";
            return 0;
        }
    }

    // Initial delivery solution
    Solution initial = createInitialSolution();

    cout << "\n========== BEFORE OPTIMIZATION ==========\n";
    displaySolution(initial);

    // Initialize particles
    Particle particles[PARTICLES];

    double globalBest[CUSTOMERS];
    double globalBestFitness = 1e18;

    for (int i = 0; i < PARTICLES; i++)
    {
        initializeParticle(particles[i]);

        if (particles[i].pBestFitness < globalBestFitness)
        {
            globalBestFitness = particles[i].pBestFitness;

            for (int j = 0; j < CUSTOMERS; j++)
                globalBest[j] = particles[i].position[j];
        }
    }

    cout << "\n========== PSO OPTIMIZATION ==========\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            for (int j = 0; j < CUSTOMERS; j++)
            {
                // Update velocity
                particles[i].velocity[j] =
                    w * particles[i].velocity[j]
                    + c1 * r1 * (particles[i].pBest[j]
                    - particles[i].position[j])
                    + c2 * r2 * (globalBest[j]
                    - particles[i].position[j]);

                // Limit velocity
                if (particles[i].velocity[j] > 0.5)
                    particles[i].velocity[j] = 0.5;

                if (particles[i].velocity[j] < -0.5)
                    particles[i].velocity[j] = -0.5;

                // Update position
                particles[i].position[j] += particles[i].velocity[j];

                // Keep position between 0 and 1
                if (particles[i].position[j] > 1)
                    particles[i].position[j] = 1;

                if (particles[i].position[j] < 0)
                    particles[i].position[j] = 0;
            }

            Solution current = decodeParticle(particles[i].position);

            // Update personal best
            if (current.fitness < particles[i].pBestFitness)
            {
                particles[i].pBestFitness = current.fitness;

                for (int j = 0; j < CUSTOMERS; j++)
                    particles[i].pBest[j] = particles[i].position[j];
            }

            // Update global best
            if (particles[i].pBestFitness < globalBestFitness)
            {
                globalBestFitness = particles[i].pBestFitness;

                for (int j = 0; j < CUSTOMERS; j++)
                    globalBest[j] = particles[i].pBest[j];
            }
        }

        Solution best = decodeParticle(globalBest);

        cout << "Iteration " << iter + 1
             << " | Best Energy: " << fixed << setprecision(2)
             << best.totalEnergy
             << " | Fitness Cost: " << best.fitness << endl;
    }

    // Final optimized solution
    Solution bestSolution = decodeParticle(globalBest);

    cout << "\n========== AFTER PSO OPTIMIZATION ==========\n";
    displaySolution(bestSolution);

    cout << "\n========== COMPARISON ==========\n";

    cout << fixed << setprecision(2);

    cout << "Before Optimization: "
         << initial.totalEnergy << " units\n";

    cout << "After Optimization:  "
         << bestSolution.totalEnergy << " units\n";

    if (initial.totalEnergy > 0)
    {
        double reduction =
            initial.totalEnergy - bestSolution.totalEnergy;

        double percentage =
            (reduction / initial.totalEnergy) * 100;

        cout << "Energy Saved: " << reduction << " units\n";
        cout << "Energy Reduction: " << percentage << "%\n";
    }

    cout << "\nBest Fitness Cost: "
         << bestSolution.fitness << endl;

    cout << "\n===== PSO OPTIMIZATION COMPLETED =====\n";

    return 0;
}