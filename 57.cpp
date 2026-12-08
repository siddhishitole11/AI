#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Tower {
    double cost;
    double pheromone;
    vector<int> areas;
};

int main() {

    cout << "===== TOWER PLACEMENT USING ACO =====\n\n";

    int n, m;

    cout << "Enter number of possible tower locations: ";
    cin >> n;

    cout << "Enter number of geographical areas: ";
    cin >> m;

    if (!cin || n < 1 || n > 100 || m < 1 || m > 500) {
        cout << "Invalid number of towers or areas.\n";
        return 0;
    }

    vector<Tower> towers(n);

    cout << "\nEnter installation cost of each tower:\n";

    double totalPossibleCost = 0;

    for (int i = 0; i < n; i++) {

        cout << "Tower " << i + 1 << ": ";
        cin >> towers[i].cost;

        if (!cin || towers[i].cost <= 0) {
            cout << "Invalid installation cost.\n";
            return 0;
        }

        towers[i].pheromone = 1.0;
        totalPossibleCost += towers[i].cost;
    }

    cout << "\nEnter coverage matrix (0 = not covered, 1 = covered):\n";

    for (int i = 0; i < n; i++) {

        cout << "Tower " << i + 1 << ": ";

        for (int j = 0; j < m; j++) {

            int value;
            cin >> value;

            if (!cin || (value != 0 && value != 1)) {
                cout << "Enter only 0 or 1 in coverage matrix.\n";
                return 0;
            }

            if (value == 1)
                towers[i].areas.push_back(j);
        }
    }

    // ACO parameters.
    const int ANTS = 40;
    const int ITERATIONS = 200;

    const double ALPHA = 1.0;
    const double BETA = 2.0;
    const double RHO = 0.5;
    const double Q = 100.0;

    mt19937 rng(42);
    uniform_real_distribution<double> randomValue(0.0, 1.0);

    vector<int> bestTowers;
    vector<int> bestCoverage(m, 0);

    int bestCovered = -1;
    double bestCost = 1e18;

    // Main ACO iterations.
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> antSolutions;
        vector<double> antCosts;
        vector<int> antCovered;

        for (int ant = 0; ant < ANTS; ant++) {

            vector<int> selected;
            vector<int> covered(m, 0);

            double totalCost = 0;

            // Each ant constructs a tower placement solution.
            while (true) {

                vector<int> candidates;
                vector<double> weights;

                double totalWeight = 0;

                // Find towers that cover at least one new area.
                for (int i = 0; i < n; i++) {

                    if (find(selected.begin(), selected.end(), i)
                        != selected.end())
                        continue;

                    int newAreas = 0;

                    for (int area : towers[i].areas) {
                        if (covered[area] == 0)
                            newAreas++;
                    }

                    if (newAreas == 0)
                        continue;

                    // Heuristic = new coverage / installation cost.
                    double heuristic =
                        (double)newAreas / towers[i].cost;

                    double weight =
                        pow(towers[i].pheromone, ALPHA) *
                        pow(heuristic, BETA);

                    candidates.push_back(i);
                    weights.push_back(weight);

                    totalWeight += weight;
                }

                // No more uncovered areas can be covered.
                if (candidates.empty() || totalWeight <= 0)
                    break;

                // Roulette-wheel selection.
                double pick = randomValue(rng) * totalWeight;

                int chosen = candidates.back();

                for (int i = 0; i < (int)candidates.size(); i++) {

                    pick -= weights[i];

                    if (pick <= 0) {
                        chosen = candidates[i];
                        break;
                    }
                }

                selected.push_back(chosen);
                totalCost += towers[chosen].cost;

                // Mark newly covered geographical areas.
                for (int area : towers[chosen].areas)
                    covered[area] = 1;
            }

            int coveredCount = 0;

            for (int value : covered)
                coveredCount += value;

            antSolutions.push_back(selected);
            antCosts.push_back(totalCost);
            antCovered.push_back(coveredCount);

            // Select maximum coverage first.
            // If coverage is equal, select minimum cost.
            if (coveredCount > bestCovered ||
                (coveredCount == bestCovered &&
                 totalCost < bestCost)) {

                bestCovered = coveredCount;
                bestCost = totalCost;
                bestTowers = selected;
                bestCoverage = covered;
            }
        }

        // Pheromone evaporation.
        for (int i = 0; i < n; i++) {
            towers[i].pheromone *= (1.0 - RHO);

            if (towers[i].pheromone < 0.000001)
                towers[i].pheromone = 0.000001;
        }

        // Pheromone deposition based on solution quality.
        for (int ant = 0; ant < ANTS; ant++) {

            if (antCosts[ant] <= 0)
                continue;

            double coverageQuality =
                (double)antCovered[ant] / m;

            double fitness =
                coverageQuality +
                0.001 * (1.0 - antCosts[ant] / totalPossibleCost);

            double deposit = Q * fitness / antCosts[ant];

            for (int tower : antSolutions[ant])
                towers[tower].pheromone += deposit;
        }

        // Reinforce the best solution found so far.
        if (bestCost > 0 && bestCovered >= 0) {

            double coverageQuality =
                (double)bestCovered / m;

            double fitness =
                coverageQuality +
                0.001 * (1.0 - bestCost / totalPossibleCost);

            double deposit = Q * fitness / bestCost;

            for (int tower : bestTowers)
                towers[tower].pheromone += deposit;
        }

        // Limit pheromone values.
        for (int i = 0; i < n; i++) {
            towers[i].pheromone =
                max(0.000001, min(100.0, towers[i].pheromone));
        }
    }

    // Display the best tower placement.
    cout << fixed << setprecision(2);

    cout << "\n===== OPTIMIZED TOWER PLACEMENT =====\n";

    if (bestTowers.empty()) {
        cout << "No tower can cover any geographical area.\n";
    }
    else {
        cout << "Selected tower locations:\n";

        for (int tower : bestTowers) {
            cout << "Tower " << tower + 1
                 << " (Installation cost = "
                 << towers[tower].cost << ")\n";
        }
    }

    cout << "\nTotal towers selected: "
         << bestTowers.size() << "\n";

    cout << "Total installation cost: "
         << bestCost << "\n";

    cout << "\n===== GEOGRAPHICAL COVERAGE =====\n";

    cout << "Covered areas: ";

    for (int i = 0; i < m; i++) {
        if (bestCoverage[i] == 1)
            cout << i + 1 << " ";
    }

    cout << "\nUncovered areas: ";

    for (int i = 0; i < m; i++) {
        if (bestCoverage[i] == 0)
            cout << i + 1 << " ";
    }

    cout << "\n";

    cout << "Total covered areas: " << bestCovered
         << " / " << m << "\n";

    double coveragePercentage =
        (double)bestCovered * 100.0 / m;

    cout << "Coverage percentage: "
         << coveragePercentage << "%\n";

    cout << "\nTower placement optimization completed.\n";

    return 0;
}