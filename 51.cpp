
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
using namespace std;

const int JOBS = 10;
const int MACHINES = 5;
const int START = JOBS;

const int ANTS = 30;
const int ITERATIONS = 2;

const double ALPHA = 1.0;
const double BETA = 2.0;
const double RHO = 0.5;
const double Q = 100.0;

mt19937 rng(42);

// Select the next job using pheromone and heuristic information
int selectNext(int current, const vector<int>& candidates,
               const vector<vector<double>>& pheromone,
               const vector<double>& totalTime) {
    vector<double> weights;
    double sum = 0.0;

    for (int job : candidates) {
        double heuristic = 1.0 / totalTime[job];

        double value = pow(pheromone[current][job], ALPHA) *
                       pow(heuristic, BETA);

        weights.push_back(value);
        sum += value;
    }

    uniform_real_distribution<double> dist(0.0, sum);
    double pick = dist(rng);

    for (int i = 0; i < (int)candidates.size(); i++) {
        pick -= weights[i];

        if (pick <= 0.0)
            return candidates[i];
    }

    return candidates.back();
}

// Construct a job sequence satisfying all dependencies
vector<int> constructSequence(
    const vector<vector<int>>& predecessors,
    const vector<vector<double>>& pheromone,
    const vector<double>& totalTime) {

    vector<int> sequence;
    vector<bool> visited(JOBS, false);

    int current = START;

    while ((int)sequence.size() < JOBS) {
        vector<int> candidates;

        for (int job = 0; job < JOBS; job++) {
            if (visited[job])
                continue;

            bool ready = true;

            for (int p : predecessors[job]) {
                if (!visited[p]) {
                    ready = false;
                    break;
                }
            }

            if (ready)
                candidates.push_back(job);
        }

        if (candidates.empty())
            return {};

        int next = selectNext(current, candidates, pheromone, totalTime);

        sequence.push_back(next);
        visited[next] = true;
        current = next;
    }

    return sequence;
}

// Calculate total production completion time (makespan)
double calculateMakespan(
    const vector<int>& sequence,
    const vector<vector<double>>& processing,
    const vector<vector<int>>& predecessors) {

    vector<double> machineAvailable(MACHINES, 0.0);
    vector<double> completion(JOBS, 0.0);

    for (int job : sequence) {
        double readyTime = 0.0;

        // Wait until all predecessor jobs are completed
        for (int p : predecessors[job]) {
            readyTime = max(readyTime, completion[p]);
        }

        // Process the job on its required machines
        for (int m = 0; m < MACHINES; m++) {
            if (processing[job][m] > 0.0) {
                double startTime = max(machineAvailable[m], readyTime);

                double finishTime = startTime + processing[job][m];

                machineAvailable[m] = finishTime;
                readyTime = finishTime;
            }
        }

        completion[job] = readyTime;
    }

    return *max_element(completion.begin(), completion.end());
}

// Check whether job dependencies contain a cycle
bool hasCycle(const vector<vector<int>>& predecessors) {
    vector<int> indegree(JOBS, 0);
    vector<vector<int>> nextJobs(JOBS);

    for (int job = 0; job < JOBS; job++) {
        indegree[job] = predecessors[job].size();

        for (int p : predecessors[job]) {
            nextJobs[p].push_back(job);
        }
    }

    vector<int> ready;

    for (int i = 0; i < JOBS; i++) {
        if (indegree[i] == 0)
            ready.push_back(i);
    }

    int count = 0;

    while (!ready.empty()) {
        int u = ready.back();
        ready.pop_back();
        count++;

        for (int v : nextJobs[u]) {
            indegree[v]--;

            if (indegree[v] == 0)
                ready.push_back(v);
        }
    }

    return count != JOBS;
}

int main() {
    vector<vector<double>> processing(
        JOBS, vector<double>(MACHINES)
    );

    vector<double> totalTime(JOBS, 0.0);

    vector<vector<int>> predecessors(JOBS);

    // Extra row represents the starting point of an ant
    vector<vector<double>> pheromone(
        JOBS + 1, vector<double>(JOBS, 1.0)
    );

    cout << "===== JOB SCHEDULING USING ANT COLONY OPTIMIZATION =====\n";

    cout << "\nEnter processing times for 10 jobs on 5 machines:\n";
    cout << "(Enter 0 if a job does not require that machine)\n";

    // Read processing times
    for (int i = 0; i < JOBS; i++) {
        for (int j = 0; j < MACHINES; j++) {
            cin >> processing[i][j];

            if (!cin || !isfinite(processing[i][j]) ||
                processing[i][j] < 0.0) {
                cout << "Invalid processing time.\n";
                return 0;
            }

            totalTime[i] += processing[i][j];
        }

        if (totalTime[i] <= 0.0) {
            cout << "Each job must require at least one machine.\n";
            return 0;
        }
    }

    // Read job dependencies
    int dependencyCount;

    cout << "\nEnter number of job dependencies: ";
    cin >> dependencyCount;

    if (!cin || dependencyCount < 0 ||
        dependencyCount > JOBS * (JOBS - 1)) {
        cout << "Invalid number of dependencies.\n";
        return 0;
    }

    vector<vector<bool>> added(
        JOBS, vector<bool>(JOBS, false)
    );

    cout << "Enter each dependency as: predecessorJob dependentJob\n";

    for (int i = 0; i < dependencyCount; i++) {
        int before, after;
        cin >> before >> after;

        if (!cin || before < 1 || before > JOBS ||
            after < 1 || after > JOBS || before == after) {
            cout << "Invalid job dependency.\n";
            return 0;
        }

        before--;
        after--;

        if (!added[before][after]) {
            predecessors[after].push_back(before);
            added[before][after] = true;
        }
    }

    // Check for circular dependencies
    if (hasCycle(predecessors)) {
        cout << "\nInvalid dependencies: cycle detected between jobs.\n";
        return 0;
    }

    vector<int> bestSequence;
    double bestMakespan = 1e18;

    // Main ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        vector<vector<int>> antSequences;
        vector<double> antMakespans;

        // Each ant constructs a job sequence
        for (int ant = 0; ant < ANTS; ant++) {
            vector<int> sequence = constructSequence(
                predecessors, pheromone, totalTime
            );

            if (!sequence.empty()) {
                double makespan = calculateMakespan(
                    sequence, processing, predecessors
                );

                antSequences.push_back(sequence);
                antMakespans.push_back(makespan);

                if (makespan < bestMakespan) {
                    bestMakespan = makespan;
                    bestSequence = sequence;
                }
            }
        }

        // Pheromone evaporation
        for (int i = 0; i <= JOBS; i++) {
            for (int j = 0; j < JOBS; j++) {
                if (i != j)
                    pheromone[i][j] *= (1.0 - RHO);
            }
        }

        // Pheromone deposition on successful sequences
        for (int a = 0; a < (int)antSequences.size(); a++) {
            double deposit = Q / antMakespans[a];

            int previous = START;

            for (int job : antSequences[a]) {
                pheromone[previous][job] += deposit;
                previous = job;
            }
        }
    }

    // Display optimized schedule
    cout << fixed << setprecision(2);

    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of jobs        : " << JOBS << "\n";
    cout << "Number of machines    : " << MACHINES << "\n";
    cout << "Number of ants        : " << ANTS << "\n";
    cout << "Number of iterations  : " << ITERATIONS << "\n";
    cout << "Initial pheromone     : 1.0\n";
    cout << "Alpha                 : " << ALPHA << "\n";
    cout << "Beta                  : " << BETA << "\n";
    cout << "Evaporation rate      : " << RHO << "\n";

    cout << "\n========== OPTIMIZED JOB SCHEDULE ==========\n";

    cout << "Job sequence: ";

    for (int i = 0; i < (int)bestSequence.size(); i++) {
        cout << "J" << bestSequence[i] + 1;

        if (i + 1 < (int)bestSequence.size())
            cout << " -> ";
    }

    cout << "\nMinimum production completion time: "
         << bestMakespan << " time units\n";

    cout << "All jobs scheduled: YES\n";
    cout << "All job dependencies satisfied: YES\n";

    cout << "\nBest schedule found using ACO.\n";

    return 0;
}