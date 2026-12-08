#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v;
    double cost, pheromone;
};

class DSU {
    vector<int> parent, rankValue;

public:
    DSU(int n) {
        parent.resize(n);
        rankValue.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (rankValue[a] < rankValue[b])
            swap(a, b);

        parent[b] = a;

        if (rankValue[a] == rankValue[b])
            rankValue[a]++;

        return true;
    }
};

int main() {
    int n, m;

    cout << "===== WATER DISTRIBUTION NETWORK USING ACO =====\n\n";

    cout << "Enter number of locations (including reservoir): ";
    cin >> n;

    if (!cin || n < 2 || n > 50) {
        cout << "Invalid number of locations.\n";
        return 0;
    }

    cout << "Enter number of possible pipelines: ";
    cin >> m;

    if (!cin || m < n - 1 || m > 200) {
        cout << "Invalid number of pipelines.\n";
        return 0;
    }

    vector<Edge> edges(m);

    cout << "\nEnter each pipeline as: location1 location2 installation_cost\n";
    cout << "Use location numbers from 1 to " << n << ".\n";

    for (int i = 0; i < m; i++) {
        int u, v;
        double cost;

        cout << "Pipeline " << i + 1 << ": ";
        cin >> u >> v >> cost;

        if (!cin || u < 1 || u > n || v < 1 || v > n ||
            u == v || cost <= 0) {
            cout << "Invalid pipeline details.\n";
            return 0;
        }

        // Initial pheromone value is 1.
        edges[i] = {u - 1, v - 1, cost, 1.0};
    }

    // Check whether all locations can be connected.
    DSU check(n);

    for (const Edge &e : edges)
        check.unite(e.u, e.v);

    int root = check.find(0);

    for (int i = 1; i < n; i++) {
        if (check.find(i) != root) {
            cout << "\nA connected network is not possible "
                 << "with the given pipelines.\n";
            return 0;
        }
    }

    // ACO parameters.
    const int ANTS = 40;
    const int ITERATIONS = 500;

    const double ALPHA = 1.0;
    const double BETA = 2.0;
    const double EVAPORATION = 0.5;
    const double Q = 100.0;

    const double MIN_PHEROMONE = 0.000001;

    mt19937 rng(42);
    uniform_real_distribution<double> randomValue(0.0, 1.0);

    vector<int> bestTree;
    double bestCost = 1e18;

    // Main ACO loop.
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> iterationTrees;
        vector<double> iterationCosts;

        for (int ant = 0; ant < ANTS; ant++) {

            DSU components(n);

            vector<int> tree;
            double totalCost = 0.0;

            // Each ant constructs a spanning tree.
            while ((int)tree.size() < n - 1) {

                vector<int> candidates;
                vector<double> weights;

                double totalWeight = 0.0;

                // Find pipelines that connect different components.
                for (int i = 0; i < m; i++) {

                    if (components.find(edges[i].u) !=
                        components.find(edges[i].v)) {

                        double heuristic = 1.0 / edges[i].cost;

                        double weight =
                            pow(edges[i].pheromone, ALPHA) *
                            pow(heuristic, BETA);

                        candidates.push_back(i);
                        weights.push_back(weight);

                        totalWeight += weight;
                    }
                }

                if (candidates.empty() || totalWeight <= 0)
                    break;

                // Roulette-wheel selection.
                double pick = randomValue(rng) * totalWeight;

                int selected = (int)candidates.size() - 1;

                for (int i = 0; i < (int)candidates.size(); i++) {
                    pick -= weights[i];

                    if (pick <= 0) {
                        selected = i;
                        break;
                    }
                }

                int edgeIndex = candidates[selected];

                components.unite(
                    edges[edgeIndex].u,
                    edges[edgeIndex].v
                );

                tree.push_back(edgeIndex);
                totalCost += edges[edgeIndex].cost;
            }

            // Store only complete spanning trees.
            if ((int)tree.size() == n - 1) {

                iterationTrees.push_back(tree);
                iterationCosts.push_back(totalCost);

                if (totalCost < bestCost) {
                    bestCost = totalCost;
                    bestTree = tree;
                }
            }
        }

        // Pheromone evaporation.
        for (Edge &e : edges) {
            e.pheromone *= (1.0 - EVAPORATION);

            if (e.pheromone < MIN_PHEROMONE)
                e.pheromone = MIN_PHEROMONE;
        }

        // Pheromone deposition.
        for (int i = 0; i < (int)iterationTrees.size(); i++) {

            double deposit = Q / iterationCosts[i];

            for (int edgeIndex : iterationTrees[i]) {
                edges[edgeIndex].pheromone += deposit;
            }
        }

        // Reinforce the best network found so far.
        if (!bestTree.empty()) {

            double deposit = Q / bestCost;

            for (int edgeIndex : bestTree) {
                edges[edgeIndex].pheromone += deposit;
            }
        }
    }

    // Kruskal's algorithm for exact minimum-cost verification.
    vector<int> sortedEdges(m);

    for (int i = 0; i < m; i++)
        sortedEdges[i] = i;

    sort(sortedEdges.begin(), sortedEdges.end(),
         [&](int a, int b) {
             return edges[a].cost < edges[b].cost;
         });

    DSU kruskalSet(n);

    vector<int> mst;
    double mstCost = 0.0;

    for (int edgeIndex : sortedEdges) {

        if (kruskalSet.unite(
                edges[edgeIndex].u,
                edges[edgeIndex].v)) {

            mst.push_back(edgeIndex);
            mstCost += edges[edgeIndex].cost;

            if ((int)mst.size() == n - 1)
                break;
        }
    }

    // Display ACO result.
    cout << fixed << setprecision(2);

    cout << "\n===== BEST PIPELINE NETWORK FOUND BY ACO =====\n";
    cout << "Selected pipelines:\n";

    for (int edgeIndex : bestTree) {
        const Edge &e = edges[edgeIndex];

        cout << "Location " << e.u + 1
             << " -- Location " << e.v + 1
             << " : Cost = " << e.cost << "\n";
    }

    cout << "\nACO total installation cost = " << bestCost << "\n";
    cout << "Total pipelines selected = " << bestTree.size() << "\n";
    cout << "All " << n << " locations are connected.\n";

    // Compare ACO result with exact MST.
    cout << "\nKruskal verification (exact minimum spanning tree):\n";
    cout << "Minimum possible installation cost = " << mstCost << "\n";

    if (fabs(bestCost - mstCost) < 0.000001)
        cout << "ACO found the minimum-cost network for this input.\n";
    else
        cout << "ACO found a feasible low-cost network; "
             << "Kruskal found a lower-cost network.\n";

    cout << "\nNote: ACO is a heuristic and does not guarantee "
         << "the global minimum.\n";

    return 0;
}