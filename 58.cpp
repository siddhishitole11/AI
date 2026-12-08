#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <cmath>
#include <limits>
using namespace std;

const int ANTS = 30;
const int ITERATIONS = 3;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

struct Result
{
    vector<int> timetable;
    long long penalty;
    int conflictPairs;
};

int main()
{
    int n, m;

    cout << "===== EXAMINATION TIMETABLE USING ACO =====\n";

    cout << "\nEnter number of subjects: ";
    cin >> n;

    cout << "Enter number of available time slots: ";
    cin >> m;

    if (n <= 0 || m <= 0)
    {
        cout << "Invalid number of subjects or time slots.\n";
        return 0;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<string> subjects(n);
    vector<string> slots(m);

    cout << "\nEnter subject names:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Subject " << i + 1 << ": ";
        getline(cin, subjects[i]);
    }

    cout << "\nEnter available time slot names:\n";
    for (int i = 0; i < m; i++)
    {
        cout << "Slot " << i + 1 << ": ";
        getline(cin, slots[i]);
    }

    // common[i][j] stores the number of common students
    // between subject i and subject j.

    vector<vector<int>> common(n, vector<int>(n, 0));

    cout << "\nEnter the number of common students between subject pairs:\n";
    cout << "(Enter 0 if the subjects have no common students.)\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            cout << subjects[i] << " and " << subjects[j] << ": ";
            cin >> common[i][j];

            if (common[i][j] < 0)
            {
                cout << "Invalid input. Common students cannot be negative.\n";
                return 0;
            }

            common[j][i] = common[i][j];
        }
    }

    // Pheromone value for assigning each subject to each slot.
    vector<vector<double>> pheromone(
        n, vector<double>(m, 1.0)
    );

    mt19937 rng(42);
    uniform_real_distribution<double> randomValue(0.0, 1.0);

    Result best;
    best.penalty = numeric_limits<long long>::max();
    best.conflictPairs = numeric_limits<int>::max();

    // ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++)
    {
        vector<Result> antResults;

        for (int ant = 0; ant < ANTS; ant++)
        {
            Result current;
            current.timetable.assign(n, -1);
            current.penalty = 0;
            current.conflictPairs = 0;

            // Random subject order for each ant.
            vector<int> order(n);
            for (int i = 0; i < n; i++)
                order[i] = i;

            shuffle(order.begin(), order.end(), rng);

            // Construct a complete timetable.
            for (int k = 0; k < n; k++)
            {
                int subject = order[k];

                vector<double> probability(m, 0.0);
                double totalWeight = 0.0;

                for (int s = 0; s < m; s++)
                {
                    long long addedPenalty = 0;

                    // Calculate conflicts with already scheduled subjects.
                    for (int j = 0; j < n; j++)
                    {
                        if (current.timetable[j] == s)
                            addedPenalty += common[subject][j];
                    }

                    double heuristic = 1.0 / (1.0 + addedPenalty);

                    double weight =
                        pow(pheromone[subject][s], ALPHA) *
                        pow(heuristic, BETA);

                    probability[s] = weight;
                    totalWeight += weight;
                }

                // Select a time slot using roulette wheel selection.
                double pick = randomValue(rng) * totalWeight;
                double cumulative = 0.0;
                int selectedSlot = m - 1;

                for (int s = 0; s < m; s++)
                {
                    cumulative += probability[s];

                    if (pick <= cumulative)
                    {
                        selectedSlot = s;
                        break;
                    }
                }

                current.timetable[subject] = selectedSlot;

                // Update the conflict penalty of this timetable.
                for (int j = 0; j < n; j++)
                {
                    if (j != subject &&
                        current.timetable[j] == selectedSlot &&
                        common[subject][j] > 0)
                    {
                        current.penalty += common[subject][j];
                        current.conflictPairs++;
                    }
                }
            }

            // Store the ant's complete timetable.
            antResults.push_back(current);

            // Update the best timetable found so far.
            if (current.penalty < best.penalty ||
                (current.penalty == best.penalty &&
                 current.conflictPairs < best.conflictPairs))
            {
                best = current;
            }
        }

        // Evaporate pheromone.
        for (int i = 0; i < n; i++)
        {
            for (int s = 0; s < m; s++)
            {
                pheromone[i][s] *= (1.0 - RHO);
            }
        }

        // Deposit pheromone based on timetable quality.
        for (int ant = 0; ant < ANTS; ant++)
        {
            double deposit =
                Q / (1.0 + antResults[ant].penalty);

            for (int i = 0; i < n; i++)
            {
                int s = antResults[ant].timetable[i];
                pheromone[i][s] += deposit;
            }
        }

        // Give additional pheromone to the best timetable.
        double bestDeposit = Q / (1.0 + best.penalty);

        for (int i = 0; i < n; i++)
        {
            int s = best.timetable[i];
            pheromone[i][s] += bestDeposit;

            if (pheromone[i][s] > 100.0)
                pheromone[i][s] = 100.0;
        }
    }

    // Display the optimized timetable.
    cout << "\n========== OPTIMIZED EXAMINATION TIMETABLE ==========\n";

    for (int s = 0; s < m; s++)
    {
        cout << "\n" << slots[s] << ":\n";

        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (best.timetable[i] == s)
            {
                cout << "  - " << subjects[i] << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "  No examination scheduled\n";
    }

    cout << "\n========== RESULT ==========\n";
    cout << "Total subjects       : " << n << "\n";
    cout << "Available time slots : " << m << "\n";
    cout << "Conflicting pairs    : " << best.conflictPairs << "\n";
    cout << "Conflict penalty     : " << best.penalty << "\n";

    if (best.penalty == 0)
    {
        cout << "Status               : No examination conflicts\n";
    }
    else
    {
        cout << "Status               : Minimum conflicts found by ACO\n";
    }

    return 0;
}