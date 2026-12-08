#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <queue>
#include <iomanip>
using namespace std;

const int N = 10;
const int ANTS = 20;
const int ITERATIONS = 2;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

mt19937 rng(42);

// Check whether destination is reachable without visiting a router twice
bool canReach(int start, int destination,
              const vector<bool>& visited,
              const vector<vector<double>>& cost) {
    vector<bool> seen(N, false);
    queue<int> q;

    q.push(start);
    seen[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (u == destination)
            return true;

        for (int v = 0; v < N; v++) {
            if (cost[u][v] > 0 && !seen[v] &&
                (!visited[v] || v == destination)) {
                seen[v] = true;
                q.push(v);
            }
        }
    }

    return false;
}

// Select next router using pheromone and heuristic information
int selectNext(int current, const vector<int>& candidates,
               const vector<vector<double>>& pheromone,
               const vector<vector<double>>& routingCost) {
    vector<double> probability;
    double total = 0.0;

    for (int next : candidates) {
        double heuristic = 1.0 / routingCost[current][next];

        double value = pow(pheromone[current][next], ALPHA) *
                       pow(heuristic, BETA);

        probability.push_back(value);
        total += value;
    }

    uniform_real_distribution<double> dist(0.0, total);
    double randomValue = dist(rng);

    for (int i = 0; i < (int)candidates.size(); i++) {
        randomValue -= probability[i];

        if (randomValue <= 0.0)
            return candidates[i];
    }

    return candidates.back();
}

// Construct a route from source router to destination router
vector<int> constructRoute(int source, int destination,
                           const vector<vector<double>>& cost,
                           const vector<vector<double>>& pheromone,
                           const vector<vector<double>>& routingCost) {
    vector<int> route;
    vector<bool> visited(N, false);

    int current = source;

    route.push_back(current);
    visited[current] = true;

    while (current != destination) {
        vector<int> candidates;

        for (int next = 0; next < N; next++) {
            if (cost[current][next] > 0 &&
                !visited[next] &&
                canReach(next, destination, visited, cost)) {
                candidates.push_back(next);
            }
        }

        if (candidates.empty())
            return {};

        int next = selectNext(
            current, candidates, pheromone, routingCost
        );

        current = next;
        route.push_back(current);
        visited[current] = true;
    }

    return route;
}

// Calculate total routing cost of a path
double calculateCost(const vector<int>& route,
                     const vector<vector<double>>& routingCost) {
    double total = 0.0;

    for (int i = 0; i + 1 < (int)route.size(); i++) {
        total += routingCost[route[i]][route[i + 1]];
    }

    return total;
}

int main() {
    vector<vector<double>> transmission(N, vector<double>(N));
    vector<vector<double>> delay(N, vector<double>(N));
    vector<vector<double>> routingCost(N, vector<double>(N, 0.0));
    vector<vector<double>> pheromone(N, vector<double>(N, 0.0));

    int source, destination;

    cout << "===== NETWORK ROUTING USING ANT COLONY OPTIMIZATION =====\n";

    cout << "\nEnter transmission cost matrix (0 means no link):\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> transmission[i][j];

            if (!cin || transmission[i][j] < 0) {
                cout << "Invalid transmission cost.\n";
                return 0;
            }
        }
    }

    cout << "\nEnter delay matrix:\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> delay[i][j];

            if (!cin || delay[i][j] < 0) {
                cout << "Invalid delay value.\n";
                return 0;
            }

            if (transmission[i][j] == 0 && delay[i][j] != 0) {
                cout << "Delay must be 0 where no link exists.\n";
                return 0;
            }

            if (transmission[i][j] > 0 && transmission[i][j] + delay[i][j] <= 0) {
                cout << "Invalid link routing cost.\n";
                return 0;
            }

            if (i == j && (transmission[i][j] != 0 || delay[i][j] != 0)) {
                cout << "Diagonal entries must be 0.\n";
                return 0;
            }
        }
    }

    // Calculate combined routing cost and initialize pheromones
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (transmission[i][j] > 0) {
                routingCost[i][j] = transmission[i][j] + delay[i][j];
                pheromone[i][j] = 1.0;
            }
        }
    }

    cout << "\nEnter source router (1 to 10): ";
    cin >> source;

    cout << "Enter destination router (1 to 10): ";
    cin >> destination;

    if (!cin || source < 1 || source > N ||
        destination < 1 || destination > N ||
        source == destination) {
        cout << "Invalid source or destination router.\n";
        return 0;
    }

    source--;
    destination--;

    // Check whether a path exists
    vector<bool> visited(N, false);

    if (!canReach(source, destination, visited, transmission)) {
        cout << "\nNo path exists between the source and destination.\n";
        return 0;
    }

    vector<int> bestRoute;
    double bestCost = 1e18;

    // Main ACO algorithm
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        vector<vector<int>> antRoutes;
        vector<double> antCosts;

        // Each ant finds a route
        for (int ant = 0; ant < ANTS; ant++) {
            vector<int> route = constructRoute(
                source, destination, transmission,
                pheromone, routingCost
            );

            if (!route.empty()) {
                double currentCost = calculateCost(route, routingCost);

                antRoutes.push_back(route);
                antCosts.push_back(currentCost);

                if (currentCost < bestCost) {
                    bestCost = currentCost;
                    bestRoute = route;
                }
            }
        }

        // Pheromone evaporation
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (transmission[i][j] > 0)
                    pheromone[i][j] *= (1.0 - RHO);
            }
        }

        // Deposit pheromone on successful paths
        for (int a = 0; a < (int)antRoutes.size(); a++) {
            double deposit = Q / antCosts[a];

            for (int k = 0; k + 1 < (int)antRoutes[a].size(); k++) {
                int u = antRoutes[a][k];
                int v = antRoutes[a][k + 1];

                pheromone[u][v] += deposit;
            }
        }
    }

    // Calculate total transmission cost and delay of best route
    double totalTransmission = 0.0;
    double totalDelay = 0.0;

    for (int i = 0; i + 1 < (int)bestRoute.size(); i++) {
        int u = bestRoute[i];
        int v = bestRoute[i + 1];

        totalTransmission += transmission[u][v];
        totalDelay += delay[u][v];
    }

    // Display result
    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of routers    : " << N << "\n";
    cout << "Number of ants       : " << ANTS << "\n";
    cout << "Number of iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation rate     : " << RHO << "\n";
    cout << "Initial pheromone    : 1.0\n";

    cout << "\n========== OPTIMIZED NETWORK PATH ==========\n";

    cout << "Route: ";

    for (int i = 0; i < (int)bestRoute.size(); i++) {
        cout << bestRoute[i] + 1;

        if (i + 1 < (int)bestRoute.size())
            cout << " -> ";
    }

    cout << fixed << setprecision(2);

    cout << "\nTotal transmission cost : " << totalTransmission;
    cout << "\nTotal delay             : " << totalDelay;
    cout << "\nTotal routing cost      : " << bestCost;

    cout << "\n\nOptimized path found successfully using ACO.\n";

    return 0;
}