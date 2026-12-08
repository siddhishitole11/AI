#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
using namespace std;

const int N = 9;           
const int ANTS = 20;
const int ITERATIONS = 2;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

mt19937 rng(42);

// Select the next tourist location using ACO probability
int selectNext(int current, const vector<int>& unvisited,
               const vector<vector<double>>& pheromone,
               const vector<vector<double>>& distance) {
    vector<double> probability;
    double total = 0.0;

    for (int next : unvisited) {
        double visibility = 1.0 / distance[current][next];

        double value = pow(pheromone[current][next], ALPHA) *
                       pow(visibility, BETA);

        probability.push_back(value);
        total += value;
    }

    uniform_real_distribution<double> dist(0.0, total);
    double randomValue = dist(rng);

    for (int i = 0; i < (int)unvisited.size(); i++) {
        randomValue -= probability[i];

        if (randomValue <= 0.0)
            return unvisited[i];
    }

    return unvisited.back();
}

// Construct a complete tourist tour
vector<int> constructTour(const vector<vector<double>>& distance,
                          const vector<vector<double>>& pheromone) {
    vector<int> tour;
    vector<int> unvisited;

    // Start from hotel (location 0)
    int current = 0;
    tour.push_back(current);

    // Add all tourist attractions to unvisited list
    for (int i = 1; i < N; i++) {
        unvisited.push_back(i);
    }

    // Visit every attraction exactly once
    while (!unvisited.empty()) {
        int next = selectNext(current, unvisited, pheromone, distance);

        tour.push_back(next);
        current = next;

        unvisited.erase(
            remove(unvisited.begin(), unvisited.end(), next),
            unvisited.end()
        );
    }

    // Return to hotel
    tour.push_back(0);

    return tour;
}

// Calculate total distance of the tour
double calculateDistance(const vector<int>& tour,
                         const vector<vector<double>>& distance) {
    double total = 0.0;

    for (int i = 0; i + 1 < (int)tour.size(); i++) {
        total += distance[tour[i]][tour[i + 1]];
    }

    return total;
}

int main() {
    vector<vector<double>> distance(N, vector<double>(N));
    vector<vector<double>> pheromone(N, vector<double>(N, 0.0));

    cout << "===== TOURIST ROUTE OPTIMIZATION USING ACO =====\n";

    cout << "\nLocations:\n";
    cout << "1 - Hotel\n";

    for (int i = 2; i <= N; i++) {
        cout << i << " - Tourist Attraction " << i - 1 << "\n";
    }

    cout << "\nEnter the 9 x 9 distance matrix (in km):\n";

    // Read distance matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> distance[i][j];

            if (!cin || !isfinite(distance[i][j]) ||
                distance[i][j] < 0) {
                cout << "Invalid distance value.\n";
                return 0;
            }
        }
    }

    // Validate diagonal and symmetry
    for (int i = 0; i < N; i++) {
        if (distance[i][i] != 0) {
            cout << "Diagonal values must be 0.\n";
            return 0;
        }

        for (int j = i + 1; j < N; j++) {
            if (distance[i][j] <= 0 ||
                fabs(distance[i][j] - distance[j][i]) > 1e-9) {
                cout << "Distances must be positive and symmetric.\n";
                return 0;
            }
        }
    }

    // Initialize pheromone on every possible route
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i != j)
                pheromone[i][j] = 1.0;
        }
    }

    vector<int> bestTour;
    double bestDistance = 1e18;

    // Main ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> antTours;
        vector<double> antDistances;

        // Each ant constructs a complete tour
        for (int ant = 0; ant < ANTS; ant++) {
            vector<int> tour = constructTour(distance, pheromone);

            double totalDistance = calculateDistance(tour, distance);

            antTours.push_back(tour);
            antDistances.push_back(totalDistance);

            // Store the best tour found so far
            if (totalDistance < bestDistance) {
                bestDistance = totalDistance;
                bestTour = tour;
            }
        }

        // Pheromone evaporation
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i != j)
                    pheromone[i][j] *= (1.0 - RHO);
            }
        }

        // Pheromone deposition on completed tours
        for (int a = 0; a < ANTS; a++) {
            double deposit = Q / antDistances[a];

            for (int k = 0; k + 1 < (int)antTours[a].size(); k++) {
                int u = antTours[a][k];
                int v = antTours[a][k + 1];

                pheromone[u][v] += deposit;
                pheromone[v][u] += deposit;
            }
        }
    }

    // Display optimized itinerary
    cout << fixed << setprecision(2);

    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of locations  : " << N << "\n";
    cout << "Number of ants       : " << ANTS << "\n";
    cout << "Number of iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation rate     : " << RHO << "\n";
    cout << "Initial pheromone    : 1.0\n";

    cout << "\n========== OPTIMIZED TOURIST ITINERARY ==========\n";

    for (int i = 0; i < (int)bestTour.size(); i++) {
        int location = bestTour[i];

        if (location == 0)
            cout << "Hotel";
        else
            cout << "Attraction " << location;

        if (i + 1 < (int)bestTour.size())
            cout << " -> ";
    }

    cout << "\n\nTotal travelling distance: "
         << bestDistance << " km\n";

    cout << "All 8 attractions visited exactly once: YES\n";
    cout << "Returned to hotel: YES\n";

    cout << "\nBest tourist route found using ACO.\n";

    return 0;
}