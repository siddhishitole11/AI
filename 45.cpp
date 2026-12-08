#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;

const int ROUTERS = 10;
const int PARTICLES = 4;
const int ITERATIONS = 3;

// PSO parameters
const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double MAX_VELOCITY = 6.0;

// Network information
bool linkExists[ROUTERS][ROUTERS] = {};
double cost[ROUTERS][ROUTERS] = {};
double delay[ROUTERS][ROUTERS] = {};

// Particle structure
struct Particle {
    vector<int> position;
    vector<int> pBest;

    double velocity[ROUTERS][ROUTERS] = {};

    double pBestFitness;
};

// Check whether a directed edge is present in a path
bool hasEdge(const vector<int> &path, int u, int v) {

    for (int i = 0; i + 1 < (int)path.size(); i++) {
        if (path[i] == u && path[i + 1] == v)
            return true;
    }

    return false;
}

// Check whether destination can be reached
// without visiting already used routers
bool canReachDestination(int start, int destination,
                         const vector<bool> &visited) {

    vector<bool> seen(ROUTERS, false);
    vector<int> q;

    q.push_back(start);
    seen[start] = true;

    int front = 0;

    while (front < (int)q.size()) {

        int current = q[front++];

        if (current == destination)
            return true;

        for (int next = 0; next < ROUTERS; next++) {

            if (linkExists[current][next] &&
                !seen[next] &&
                (!visited[next] || next == destination)) {

                seen[next] = true;
                q.push_back(next);
            }
        }
    }

    return false;
}

// Generate a valid path using particle velocity
vector<int> generatePath(
    const double velocity[ROUTERS][ROUTERS],
    int source, int destination, mt19937 &rng) {

    vector<int> path;
    vector<bool> visited(ROUTERS, false);

    int current = source;

    path.push_back(current);
    visited[current] = true;

    while (current != destination) {

        vector<int> candidates;
        vector<double> weights;

        double totalWeight = 0;

        for (int next = 0; next < ROUTERS; next++) {

            if (linkExists[current][next] &&
                !visited[next] &&
                canReachDestination(next, destination, visited)) {

                candidates.push_back(next);

                // Convert velocity into probability
                double probability =
                    1.0 / (1.0 + exp(-velocity[current][next]));

                // Prefer links with lower cost and delay
                double weight =
                    probability /
                    (1.0 + cost[current][next] +
                     delay[current][next]);

                weights.push_back(weight);
                totalWeight += weight;
            }
        }

        // No valid next router
        if (candidates.empty())
            return {};

        // Select next router using roulette wheel selection
        uniform_real_distribution<double> dist(0.0, totalWeight);

        double randomValue = dist(rng);
        double cumulative = 0;

        int selected = candidates.back();

        for (int i = 0; i < (int)candidates.size(); i++) {

            cumulative += weights[i];

            if (randomValue <= cumulative) {
                selected = candidates[i];
                break;
            }
        }

        current = selected;

        path.push_back(current);
        visited[current] = true;
    }

    return path;
}

// Calculate total transmission cost
double calculateCost(const vector<int> &path) {

    double total = 0;

    for (int i = 0; i + 1 < (int)path.size(); i++) {
        total += cost[path[i]][path[i + 1]];
    }

    return total;
}

// Calculate total transmission delay
double calculateDelay(const vector<int> &path) {

    double total = 0;

    for (int i = 0; i + 1 < (int)path.size(); i++) {
        total += delay[path[i]][path[i + 1]];
    }

    return total;
}

// Fitness function: minimize cost and delay
double calculateFitness(const vector<int> &path) {

    if (path.empty())
        return 1e18;

    double totalCost = calculateCost(path);
    double totalDelay = calculateDelay(path);

    return totalCost + totalDelay;
}

// Initialize particles
void initializeParticles(vector<Particle> &swarm,
                         int source, int destination,
                         mt19937 &rng) {

    uniform_real_distribution<double> initialVelocity(-1.0, 1.0);

    for (int i = 0; i < PARTICLES; i++) {

        for (int u = 0; u < ROUTERS; u++) {
            for (int v = 0; v < ROUTERS; v++) {

                swarm[i].velocity[u][v] =
                    initialVelocity(rng);
            }
        }

        swarm[i].position =
            generatePath(swarm[i].velocity,
                         source, destination, rng);

        swarm[i].pBest = swarm[i].position;

        swarm[i].pBestFitness =
            calculateFitness(swarm[i].position);
    }
}

// Update particle velocities using pBest and gBest
void updateVelocity(Particle &p,
                    const vector<int> &gBest) {

    for (int u = 0; u < ROUTERS; u++) {

        for (int v = 0; v < ROUTERS; v++) {

            if (!linkExists[u][v])
                continue;

            int currentEdge =
                hasEdge(p.position, u, v) ? 1 : 0;

            int personalEdge =
                hasEdge(p.pBest, u, v) ? 1 : 0;

            int globalEdge =
                hasEdge(gBest, u, v) ? 1 : 0;

            double velocity =
                w * p.velocity[u][v]
                + c1 * r1 * (personalEdge - currentEdge)
                + c2 * r2 * (globalEdge - currentEdge);

            // Limit velocity
            velocity = max(-MAX_VELOCITY,
                           min(MAX_VELOCITY, velocity));

            p.velocity[u][v] = velocity;
        }
    }
}

// Display a path
void displayPath(const vector<int> &path) {

    for (int i = 0; i < (int)path.size(); i++) {

        cout << path[i] + 1;

        if (i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << endl;
}

int main() {

    mt19937 rng(42);

    int edges;
    int source, destination;

    cout << "===== PSO NETWORK ROUTING OPTIMIZATION =====\n\n";

    cout << "Enter number of communication links: ";
    cin >> edges;

    if (edges < 1 || edges > 45) {
        cout << "Invalid number of links.\n";
        return 0;
    }

    cout << "\nEnter each link as:\n";
    cout << "Router1 Router2 TransmissionCost Delay\n";
    cout << "(Links are considered bidirectional.)\n\n";

    for (int i = 0; i < edges; i++) {

        int u, v;
        double c, d;

        cout << "Link " << i + 1 << ": ";
        cin >> u >> v >> c >> d;

        if (u < 1 || u > ROUTERS ||
            v < 1 || v > ROUTERS ||
            u == v || c < 0 || d < 0) {

            cout << "Invalid link information.\n";
            return 0;
        }

        u--;
        v--;

        if (linkExists[u][v]) {
            cout << "Duplicate link entered.\n";
            return 0;
        }

        linkExists[u][v] = true;
        linkExists[v][u] = true;

        cost[u][v] = cost[v][u] = c;
        delay[u][v] = delay[v][u] = d;
    }

    cout << "\nEnter source router (1-10): ";
    cin >> source;

    cout << "Enter destination router (1-10): ";
    cin >> destination;

    if (source < 1 || source > ROUTERS ||
        destination < 1 || destination > ROUTERS) {

        cout << "Invalid source or destination.\n";
        return 0;
    }

    source--;
    destination--;

    if (source == destination) {
        cout << "\nSource and destination are the same router.\n";
        cout << "Routing path: " << source + 1 << endl;
        cout << "Total Cost: 0\n";
        cout << "Total Delay: 0\n";
        return 0;
    }

    // Check whether a route exists
    vector<bool> visited(ROUTERS, false);

    if (!canReachDestination(source, destination, visited)) {
        cout << "\nNo valid path exists between the routers.\n";
        return 0;
    }

    // Initialize swarm
    vector<Particle> swarm(PARTICLES);

    initializeParticles(swarm, source, destination, rng);

    vector<int> gBest;
    double gBestFitness = 1e18;

    // Find initial global best
    for (int i = 0; i < PARTICLES; i++) {

        double fitness =
            calculateFitness(swarm[i].position);

        if (fitness < gBestFitness) {

            gBestFitness = fitness;
            gBest = swarm[i].position;
        }
    }

    cout << "\n----- PSO OPTIMIZATION STARTED -----\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++) {

        for (int i = 0; i < PARTICLES; i++) {

            double fitness =
                calculateFitness(swarm[i].position);

            // Update personal best
            if (fitness < swarm[i].pBestFitness) {

                swarm[i].pBestFitness = fitness;
                swarm[i].pBest = swarm[i].position;
            }

            // Update global best
            if (fitness < gBestFitness) {

                gBestFitness = fitness;
                gBest = swarm[i].position;
            }
        }

        // Update velocity and generate new paths
        for (int i = 0; i < PARTICLES; i++) {

            updateVelocity(swarm[i], gBest);

            swarm[i].position =
                generatePath(swarm[i].velocity,
                             source, destination, rng);
        }

        if ((iter + 1) % 10 == 0) {

            cout << "Iteration " << iter + 1
                 << " | Best Routing Objective: "
                 << fixed << setprecision(2)
                 << gBestFitness << endl;
        }
    }

    // Check final particle positions
    for (int i = 0; i < PARTICLES; i++) {

        double fitness =
            calculateFitness(swarm[i].position);

        if (fitness < gBestFitness) {

            gBestFitness = fitness;
            gBest = swarm[i].position;
        }
    }

    // Display final result
    cout << "\n----- OPTIMIZED ROUTING PATH -----\n";

    cout << "Source Router      : " << source + 1 << endl;
    cout << "Destination Router : " << destination + 1 << endl;

    cout << "Best Path          : ";
    displayPath(gBest);

    cout << "Total Transmission Cost : "
         << calculateCost(gBest) << endl;

    cout << "Total Transmission Delay: "
         << calculateDelay(gBest) << endl;

    cout << "Combined Routing Objective: "
         << calculateFitness(gBest) << endl;

    cout << "\n===== ROUTING OPTIMIZATION COMPLETED =====\n";

    return 0;
}