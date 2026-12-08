#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
using namespace std;

const int ANTS = 30;
const int ITERATIONS = 100;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

mt19937 rng(42);

// Select the next location using pheromone and distance
int selectNext(int current, const vector<int>& candidates,
               const vector<vector<double>>& pheromone,
               const vector<vector<double>>& distance) {
    vector<double> weights;
    double total = 0.0;

    for (int next : candidates) {
        double visibility = 1.0 / distance[current][next];

        double value = pow(pheromone[current][next], ALPHA) *
                       pow(visibility, BETA);

        weights.push_back(value);
        total += value;
    }

    uniform_real_distribution<double> dist(0.0, total);
    double randomValue = dist(rng);

    for (int i = 0; i < (int)candidates.size(); i++) {
        randomValue -= weights[i];

        if (randomValue <= 0.0)
            return candidates[i];
    }

    return candidates.back();
}

// Construct one ant's battery-feasible route
vector<int> constructRoute(
    int source, int destination, int n,
    double batteryCapacity,
    const vector<vector<double>>& distance,
    const vector<vector<double>>& energy,
    const vector<vector<double>>& pheromone,
    const vector<bool>& chargingStation) {

    vector<int> route;
    vector<bool> visited(n, false);

    int current = source;
    double battery = batteryCapacity;

    route.push_back(current);
    visited[current] = true;

    while (current != destination) {
        vector<int> candidates;

        // Find all reachable locations
        for (int next = 0; next < n; next++) {
            if (distance[current][next] > 0 &&
                !visited[next] &&
                energy[current][next] <= battery) {

                candidates.push_back(next);
            }
        }

        if (candidates.empty())
            return {};

        // Select next location using ACO
        int next = selectNext(
            current, candidates, pheromone, distance
        );

        // Consume battery for travelling
        battery -= energy[current][next];

        current = next;
        route.push_back(current);
        visited[current] = true;

        // Recharge at a charging station
        if (chargingStation[current] && current != destination) {
            battery = batteryCapacity;
        }
    }

    return route;
}

// Calculate total travelling distance
double calculateDistance(
    const vector<int>& route,
    const vector<vector<double>>& distance) {

    double total = 0.0;

    for (int i = 0; i + 1 < (int)route.size(); i++) {
        total += distance[route[i]][route[i + 1]];
    }

    return total;
}

// Calculate total energy consumed
double calculateEnergy(
    const vector<int>& route,
    const vector<vector<double>>& energy) {

    double total = 0.0;

    for (int i = 0; i + 1 < (int)route.size(); i++) {
        total += energy[route[i]][route[i + 1]];
    }

    return total;
}

int main() {
    int n;

    cout << "===== EV ROUTE PLANNING USING ACO =====\n";

    cout << "\nEnter total number of locations: ";
    cin >> n;

    if (!cin || n < 2 || n > 50) {
        cout << "Invalid number of locations. Enter a value from 2 to 50.\n";
        return 0;
    }

    vector<vector<double>> distance(n, vector<double>(n));
    vector<vector<double>> energy(n, vector<double>(n));

    cout << "\nEnter distance matrix (0 means no direct road):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> distance[i][j];

            if (!cin || !isfinite(distance[i][j]) ||
                distance[i][j] < 0) {
                cout << "Invalid distance value.\n";
                return 0;
            }
        }
    }

    cout << "\nEnter energy consumption matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> energy[i][j];

            if (!cin || !isfinite(energy[i][j]) ||
                energy[i][j] < 0) {
                cout << "Invalid energy value.\n";
                return 0;
            }
        }
    }

    // Validate matrices and connectivity
    for (int i = 0; i < n; i++) {
        if (distance[i][i] != 0 || energy[i][i] != 0) {
            cout << "Diagonal values must be 0.\n";
            return 0;
        }

        for (int j = i + 1; j < n; j++) {
            if (fabs(distance[i][j] - distance[j][i]) > 1e-9 ||
                fabs(energy[i][j] - energy[j][i]) > 1e-9) {
                cout << "Matrices must be symmetric.\n";
                return 0;
            }

            if ((distance[i][j] == 0) != (energy[i][j] == 0)) {
                cout << "Distance and energy matrices must have the same connectivity.\n";
                return 0;
            }

            if (distance[i][j] == 0 && energy[i][j] != 0) {
                cout << "Invalid road information.\n";
                return 0;
            }
        }
    }

    int source, destination;

    cout << "\nEnter starting location (1 to " << n << "): ";
    cin >> source;

    cout << "Enter destination location (1 to " << n << "): ";
    cin >> destination;

    if (!cin || source < 1 || source > n ||
        destination < 1 || destination > n ||
        source == destination) {
        cout << "Invalid starting or destination location.\n";
        return 0;
    }

    source--;
    destination--;

    double batteryCapacity;

    cout << "Enter maximum battery capacity: ";
    cin >> batteryCapacity;

    if (!cin || !isfinite(batteryCapacity) || batteryCapacity <= 0) {
        cout << "Invalid battery capacity.\n";
        return 0;
    }

    int stationCount;

    cout << "\nEnter number of charging stations: ";
    cin >> stationCount;

    if (!cin || stationCount < 0 || stationCount > n) {
        cout << "Invalid number of charging stations.\n";
        return 0;
    }

    vector<bool> chargingStation(n, false);

    cout << "Enter charging station locations:\n";

    for (int i = 0; i < stationCount; i++) {
        int station;
        cin >> station;

        if (!cin || station < 1 || station > n) {
            cout << "Invalid charging station location.\n";
            return 0;
        }

        chargingStation[station - 1] = true;
    }

    // Initialize pheromone on existing roads
    vector<vector<double>> pheromone(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (distance[i][j] > 0)
                pheromone[i][j] = 1.0;
        }
    }

    vector<int> bestRoute;
    double bestDistance = 1e18;

    // Main ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> antRoutes;
        vector<double> antDistances;

        // Each ant constructs a feasible route
        for (int ant = 0; ant < ANTS; ant++) {

            vector<int> route = constructRoute(
                source, destination, n, batteryCapacity,
                distance, energy, pheromone, chargingStation
            );

            if (!route.empty()) {
                double totalDistance = calculateDistance(route, distance);

                antRoutes.push_back(route);
                antDistances.push_back(totalDistance);

                if (totalDistance < bestDistance) {
                    bestDistance = totalDistance;
                    bestRoute = route;
                }
            }
        }

        // Pheromone evaporation
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (distance[i][j] > 0)
                    pheromone[i][j] *= (1.0 - RHO);
            }
        }

        // Pheromone deposition on successful routes
        for (int a = 0; a < (int)antRoutes.size(); a++) {
            double deposit = Q / antDistances[a];

            for (int k = 0; k + 1 < (int)antRoutes[a].size(); k++) {
                int u = antRoutes[a][k];
                int v = antRoutes[a][k + 1];

                pheromone[u][v] += deposit;
                pheromone[v][u] += deposit;
            }
        }
    }

    // Check whether ACO found a feasible route
    if (bestRoute.empty()) {
        cout << "\nACO could not find a feasible route in the given iterations.\n";
        return 0;
    }

    double totalEnergy = calculateEnergy(bestRoute, energy);

    // Display ACO parameters
    cout << fixed << setprecision(2);

    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of ants       : " << ANTS << "\n";
    cout << "Number of iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation rate     : " << RHO << "\n";
    cout << "Initial pheromone    : 1.0\n";
    cout << "Battery capacity     : " << batteryCapacity << "\n";

    // Display optimized route
    cout << "\n========== OPTIMIZED EV ROUTE ==========\n";

    cout << "Route: ";

    for (int i = 0; i < (int)bestRoute.size(); i++) {
        int location = bestRoute[i];

        cout << location + 1;

        if (i < (int)bestRoute.size() - 1 &&
            chargingStation[location]) {
            cout << " (Charge)";
        }

        if (i + 1 < (int)bestRoute.size())
            cout << " -> ";
    }

    cout << "\nTotal travelling distance: " << bestDistance;
    cout << "\nTotal energy consumed   : " << totalEnergy;

    cout << "\n\nCharging stations selected: ";

    bool foundStation = false;

    for (int i = 1; i + 1 < (int)bestRoute.size(); i++) {
        int location = bestRoute[i];

        if (chargingStation[location]) {
            cout << location + 1 << " ";
            foundStation = true;
        }
    }

    if (!foundStation)
        cout << "None";

    cout << "\nBattery constraint satisfied: YES";
    cout << "\nDestination reached: YES";

    cout << "\n\nFeasible EV route found using ACO.\n";

    return 0;
}