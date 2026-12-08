#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <queue>
#include <iomanip>
using namespace std;

const int ANTS = 10;
const int ITERATIONS = 2;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

mt19937 rng(42);

// Check whether destination is reachable without visiting an intersection twice
bool canReachDestination(int start, int destination,
                         const vector<bool>& visited,
                         const vector<vector<double>>& road,
                         int n) {
    vector<bool> seen(n, false);
    queue<int> q;

    q.push(start);
    seen[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (u == destination)
            return true;

        for (int v = 0; v < n; v++) {
            if (road[u][v] > 0 && !seen[v] &&
                (!visited[v] || v == start)) {
                seen[v] = true;
                q.push(v);
            }
        }
    }

    return false;
}

// Select the next intersection using ACO probability
int selectNextIntersection(int current,
                           const vector<int>& candidates,
                           const vector<vector<double>>& pheromone,
                           const vector<vector<double>>& road) {
    vector<double> weights;
    double total = 0.0;

    for (int next : candidates) {
        double visibility = 1.0 / road[current][next];

        double weight = pow(pheromone[current][next], ALPHA) *
                        pow(visibility, BETA);

        weights.push_back(weight);
        total += weight;
    }

    uniform_real_distribution<double> dist(0.0, total);
    double pick = dist(rng);

    for (int i = 0; i < (int)candidates.size(); i++) {
        pick -= weights[i];

        if (pick <= 0.0)
            return candidates[i];
    }

    return candidates.back();
}

// Construct one ant's route from hospital to emergency location
vector<int> buildRoute(int source, int destination,
                       const vector<vector<double>>& road,
                       const vector<vector<double>>& pheromone,
                       int n) {
    vector<int> route;
    vector<bool> visited(n, false);

    int current = source;

    route.push_back(current);
    visited[current] = true;

    while (current != destination) {
        vector<int> candidates;

        for (int next = 0; next < n; next++) {
            if (road[current][next] > 0 &&
                !visited[next] &&
                canReachDestination(next, destination, visited, road, n)) {
                candidates.push_back(next);
            }
        }

        if (candidates.empty())
            return {};

        int next = selectNextIntersection(
            current, candidates, pheromone, road
        );

        current = next;
        route.push_back(current);
        visited[current] = true;
    }

    return route;
}

// Calculate total travelling time of a route
double calculateTime(const vector<int>& route,
                     const vector<vector<double>>& road) {
    double total = 0.0;

    for (int i = 0; i + 1 < (int)route.size(); i++) {
        total += road[route[i]][route[i + 1]];
    }

    return total;
}

int main() {
    int n;

    cout << "===== AMBULANCE ROUTE OPTIMIZATION USING ACO =====\n\n";

    cout << "Enter number of intersections: ";
    cin >> n;

    if (!cin || n < 2 || n > 50) {
        cout << "Invalid number of intersections. Enter a value from 2 to 50.\n";
        return 0;
    }

    vector<vector<double>> road(n, vector<double>(n));

    cout << "\nEnter the travelling-time matrix (0 means no direct road):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> road[i][j];

            if (!cin || road[i][j] < 0) {
                cout << "Invalid travelling time. Values must be non-negative.\n";
                return 0;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (fabs(road[i][i]) > 1e-9) {
            cout << "Diagonal entries of the matrix must be 0.\n";
            return 0;
        }
    }

    int source, destination;

    cout << "\nEnter hospital intersection (1 to " << n << "): ";
    cin >> source;

    cout << "Enter emergency location intersection (1 to " << n << "): ";
    cin >> destination;

    if (!cin || source < 1 || source > n ||
        destination < 1 || destination > n ||
        source == destination) {
        cout << "Invalid hospital or emergency location.\n";
        return 0;
    }

    source--;
    destination--;

    vector<bool> noVisited(n, false);

    if (!canReachDestination(source, destination, noVisited, road, n)) {
        cout << "No route exists between the hospital and emergency location.\n";
        return 0;
    }

    // Initialize pheromone values
    vector<vector<double>> pheromone(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (road[i][j] > 0)
                pheromone[i][j] = 1.0;
        }
    }

    vector<int> bestRoute;
    double bestTime = 1e18;

    // Main ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        vector<vector<int>> antRoutes;
        vector<double> antTimes;

        // Each ant constructs a route
        for (int ant = 0; ant < ANTS; ant++) {
            vector<int> route = buildRoute(
                source, destination, road, pheromone, n
            );

            if (!route.empty()) {
                double routeTime = calculateTime(route, road);

                antRoutes.push_back(route);
                antTimes.push_back(routeTime);

                if (routeTime < bestTime) {
                    bestTime = routeTime;
                    bestRoute = route;
                }
            }
        }

        // Pheromone evaporation
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (road[i][j] > 0)
                    pheromone[i][j] *= (1.0 - RHO);
            }
        }

        // Pheromone deposition
        for (int a = 0; a < (int)antRoutes.size(); a++) {
            double deposit = Q / antTimes[a];

            for (int k = 0; k + 1 < (int)antRoutes[a].size(); k++) {
                int u = antRoutes[a][k];
                int v = antRoutes[a][k + 1];

                pheromone[u][v] += deposit;
            }
        }
    }

    // Display optimized route
    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of ants       : " << ANTS << "\n";
    cout << "Number of iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation rate     : " << RHO << "\n";

    cout << "\n========== OPTIMIZED AMBULANCE ROUTE ==========\n";

    cout << "Route: ";

    for (int i = 0; i < (int)bestRoute.size(); i++) {
        cout << bestRoute[i] + 1;

        if (i + 1 < (int)bestRoute.size())
            cout << " -> ";
    }

    cout << "\nEstimated travelling time: "
         << fixed << setprecision(2) << bestTime << " minutes\n";

    cout << "Route found successfully using ACO.\n";

    return 0;
}