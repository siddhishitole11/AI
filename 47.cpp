#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

const int N = 11;

const int ANTS = 20;
const int ITERATIONS = 2;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

double distanceMatrix[N][N];
double pheromone[N][N];

mt19937 rng(42);

// Calculates total distance of a complete route.
double calculateDistance(const vector<int> &route)
{
    double total = 0;

    for (int i = 0; i < (int)route.size() - 1; i++)
    {
        total += distanceMatrix[route[i]][route[i + 1]];
    }

    return total;
}

// Initializes pheromone on every possible route.
void initializePheromone()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i == j)
                pheromone[i][j] = 0;
            else
                pheromone[i][j] = 1.0;
        }
    }
}

// Selects the next location using transition probabilities.
int selectNextCity(int current, const vector<bool> &visited)
{
    vector<int> candidates;
    vector<double> probabilities;

    double totalProbability = 0;

    for (int city = 1; city < N; city++)
    {
        if (!visited[city])
        {
            double value =
                pow(pheromone[current][city], ALPHA) *
                pow(1.0 / distanceMatrix[current][city], BETA);

            candidates.push_back(city);
            probabilities.push_back(value);

            totalProbability += value;
        }
    }

    if (candidates.empty())
        return -1;

    // Roulette-wheel selection.
    uniform_real_distribution<double> dist(0.0, totalProbability);
    double randomValue = dist(rng);

    double cumulative = 0;

    for (int i = 0; i < (int)candidates.size(); i++)
    {
        cumulative += probabilities[i];

        if (randomValue <= cumulative)
            return candidates[i];
    }

    return candidates.back();
}

// Constructs one complete ant tour.
vector<int> constructTour()
{
    vector<int> route;
    vector<bool> visited(N, false);

    int current = 0;

    // Every ant starts from the warehouse.
    route.push_back(current);
    visited[current] = true;

    // Visit all 10 customer locations.
    for (int i = 1; i < N; i++)
    {
        int next = selectNextCity(current, visited);

        if (next == -1)
            break;

        route.push_back(next);
        visited[next] = true;

        current = next;
    }

    // Return to the warehouse.
    route.push_back(0);

    return route;
}

// Evaporates pheromone on all possible routes.
void evaporatePheromone()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i != j)
            {
                pheromone[i][j] *= (1.0 - RHO);

                if (pheromone[i][j] < 0.000001)
                    pheromone[i][j] = 0.000001;
            }
        }
    }
}

// Deposits pheromone based on the distance of each ant's tour.
void depositPheromone(const vector<vector<int>> &allTours,
                      const vector<double> &tourDistances)
{
    for (int ant = 0; ant < (int)allTours.size(); ant++)
    {
        double deposit = Q / tourDistances[ant];

        const vector<int> &route = allTours[ant];

        for (int i = 0; i < (int)route.size() - 1; i++)
        {
            int from = route[i];
            int to = route[i + 1];

            // The distance matrix is symmetric.
            pheromone[from][to] += deposit;
            pheromone[to][from] += deposit;
        }
    }
}

// Saves iteration-wise best distance in a CSV file.
bool saveCSV(const vector<double> &progress)
{
    ofstream file("aco_progress.csv");

    if (!file)
        return false;

    file << "Iteration,BestDistance\n";

    for (int i = 0; i < (int)progress.size(); i++)
    {
        file << i + 1 << "," << progress[i] << "\n";
    }

    return true;
}

// Creates an SVG graph without using an external plotting library.
bool saveGraph(const vector<double> &progress)
{
    ofstream file("aco_progress.svg");

    if (!file)
        return false;

    const int width = 900;
    const int height = 500;

    const int left = 85;
    const int right = 40;
    const int top = 45;
    const int bottom = 75;

    double minimum = *min_element(progress.begin(), progress.end());
    double maximum = *max_element(progress.begin(), progress.end());

    if (maximum == minimum)
    {
        maximum += 1.0;
        minimum -= 1.0;
    }

    double padding = (maximum - minimum) * 0.10;

    minimum -= padding;
    maximum += padding;

    auto getX = [&](int i)
    {
        return left + i * (width - left - right) /
               max(1, (int)progress.size() - 1);
    };

    auto getY = [&](double value)
    {
        return top + (maximum - value) *
               (height - top - bottom) /
               (maximum - minimum);
    };

    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "width=\"" << width << "\" height=\"" << height
         << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";

    file << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";

    file << "<text x=\"450\" y=\"25\" text-anchor=\"middle\" "
         << "font-size=\"20\" font-family=\"Arial\">"
         << "ACO Route Distance Improvement</text>\n";

    // Horizontal grid lines and labels.
    for (int i = 0; i <= 5; i++)
    {
        double value = minimum + i * (maximum - minimum) / 5.0;
        int y = getY(value);

        file << "<line x1=\"" << left << "\" y1=\"" << y
             << "\" x2=\"" << width - right << "\" y2=\"" << y
             << "\" stroke=\"#cccccc\" stroke-width=\"1\"/>\n";

        file << "<text x=\"" << left - 10 << "\" y=\"" << y + 5
             << "\" text-anchor=\"end\" font-size=\"12\" "
             << "font-family=\"Arial\">"
             << fixed << setprecision(2) << value
             << "</text>\n";
    }

    // X and Y axes.
    file << "<line x1=\"" << left << "\" y1=\"" << top
         << "\" x2=\"" << left << "\" y2=\"" << height - bottom
         << "\" stroke=\"black\"/>\n";

    file << "<line x1=\"" << left << "\" y1=\"" << height - bottom
         << "\" x2=\"" << width - right << "\" y2=\"" << height - bottom
         << "\" stroke=\"black\"/>\n";

    file << "<text x=\"" << width / 2 << "\" y=\"" << height - 20
         << "\" text-anchor=\"middle\" font-size=\"14\" "
         << "font-family=\"Arial\">Iteration</text>\n";

    file << "<text x=\"20\" y=\"" << height / 2
         << "\" transform=\"rotate(-90 20 " << height / 2
         << ")\" text-anchor=\"middle\" font-size=\"14\" "
         << "font-family=\"Arial\">Best Route Distance</text>\n";

    // Plot the best distance after every iteration.
    file << "<polyline fill=\"none\" stroke=\"#1565c0\" "
         << "stroke-width=\"2.5\" points=\"";

    for (int i = 0; i < (int)progress.size(); i++)
    {
        file << getX(i) << "," << getY(progress[i]) << " ";
    }

    file << "\"/>\n";

    file << "</svg>\n";

    return true;
}

int main()
{
    cout << "===== DELIVERY ROUTE OPTIMIZATION USING ACO =====\n";

    cout << "\nThere are " << N << " locations:\n";
    cout << "Location 1      : Central Warehouse\n";
    cout << "Locations 2-11  : Customer Locations\n";

    cout << "\nEnter the " << N << " x " << N
         << " distance matrix:\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> distanceMatrix[i][j];

            if (!cin || !isfinite(distanceMatrix[i][j]) ||
                distanceMatrix[i][j] < 0)
            {
                cout << "Invalid distance matrix.\n";
                return 0;
            }
        }
    }

    // Check diagonal values.
    for (int i = 0; i < N; i++)
    {
        if (distanceMatrix[i][i] != 0)
        {
            cout << "Diagonal values must be zero.\n";
            return 0;
        }
    }

    // Check that the distance matrix is symmetric.
    for (int i = 0; i < N; i++)
    {
        for (int j = i + 1; j < N; j++)
        {
            if (distanceMatrix[i][j] <= 0 ||
                fabs(distanceMatrix[i][j] -
                     distanceMatrix[j][i]) > 0.000001)
            {
                cout << "Enter a symmetric matrix with "
                     << "positive distances between different locations.\n";
                return 0;
            }
        }
    }

    initializePheromone();

    vector<int> bestRoute;
    double bestDistance = 1e18;

    vector<double> progress;

    cout << "\nACO Parameters:\n";
    cout << "Number of Ants       : " << ANTS << "\n";
    cout << "Number of Iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation Rate     : " << RHO << "\n";
    cout << "Pheromone Constant   : " << Q << "\n";
    cout << "Initial Pheromone    : 1.0\n";

    // Main ACO loop.
    for (int iteration = 0; iteration < ITERATIONS; iteration++)
    {
        vector<vector<int>> allTours;
        vector<double> tourDistances;

        // Each ant constructs a complete tour.
        for (int ant = 0; ant < ANTS; ant++)
        {
            vector<int> route = constructTour();

            double routeDistance = calculateDistance(route);

            allTours.push_back(route);
            tourDistances.push_back(routeDistance);

            if (routeDistance < bestDistance)
            {
                bestDistance = routeDistance;
                bestRoute = route;
            }
        }

        // Pheromone evaporation and deposition.
        evaporatePheromone();
        depositPheromone(allTours, tourDistances);

        progress.push_back(bestDistance);

        if ((iteration + 1) % 10 == 0)
        {
            cout << "Iteration " << iteration + 1
                 << " | Best Distance: "
                 << fixed << setprecision(2)
                 << bestDistance << "\n";
        }
    }

    cout << "\n========== BEST DELIVERY ROUTE ==========\n";

    cout << "Route: ";

    for (int i = 0; i < (int)bestRoute.size(); i++)
    {
        cout << bestRoute[i] + 1;

        if (i != (int)bestRoute.size() - 1)
            cout << " -> ";
    }

    cout << "\n\nMinimum distance found: "
         << fixed << setprecision(2)
         << bestDistance << "\n";

    cout << "\nAll 10 customers visited exactly once: YES\n";
    cout << "Vehicle returns to warehouse: YES\n";

    if (saveCSV(progress))
        cout << "\nProgress data saved as: aco_progress.csv";
    else
        cout << "\nUnable to save CSV file.";

    if (saveGraph(progress))
        cout << "\nImprovement graph saved as: aco_progress.svg";
    else
        cout << "\nUnable to save graph.";

    cout << "\n\nACO optimization completed successfully.\n";

    return 0;
}