
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <map>
#include <iomanip>
using namespace std;

const int FEATURES = 20;
const int PARTICLES = 20;
const int ITERATIONS = 100;

// BPSO parameters
const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

// Fitness weights
const double ACCURACY_WEIGHT = 0.9;
const double FEATURE_WEIGHT = 0.1;

// Particle structure
struct Particle {
    vector<int> position;
    vector<int> pBest;

    vector<double> velocity;

    double pBestFitness;
};

// Dataset
struct Data {
    vector<vector<double>> X;
    vector<int> y;
};

// Split dataset into training and validation sets
void splitData(Data &data, Data &train, Data &valid,
               mt19937 &rng) {

    map<int, vector<int>> classIndices;

    for (int i = 0; i < (int)data.y.size(); i++) {
        classIndices[data.y[i]].push_back(i);
    }

    for (auto &entry : classIndices) {

        vector<int> indices = entry.second;
        shuffle(indices.begin(), indices.end(), rng);

        int n = indices.size();

        int validCount = max(1, (int)round(0.3 * n));

        if (validCount >= n)
            validCount = n - 1;

        for (int i = 0; i < n; i++) {

            int index = indices[i];

            if (i < validCount) {
                valid.X.push_back(data.X[index]);
                valid.y.push_back(data.y[index]);
            }
            else {
                train.X.push_back(data.X[index]);
                train.y.push_back(data.y[index]);
            }
        }
    }
}

// Normalize features using training data only
void normalizeData(Data &train, Data &valid) {

    for (int j = 0; j < FEATURES; j++) {

        double minValue = train.X[0][j];
        double maxValue = train.X[0][j];

        for (int i = 1; i < (int)train.X.size(); i++) {
            minValue = min(minValue, train.X[i][j]);
            maxValue = max(maxValue, train.X[i][j]);
        }

        double range = maxValue - minValue;

        for (int i = 0; i < (int)train.X.size(); i++) {
            if (range != 0)
                train.X[i][j] =
                    (train.X[i][j] - minValue) / range;
            else
                train.X[i][j] = 0;
        }

        for (int i = 0; i < (int)valid.X.size(); i++) {
            if (range != 0)
                valid.X[i][j] =
                    (valid.X[i][j] - minValue) / range;
            else
                valid.X[i][j] = 0;
        }
    }
}

// Predict class using KNN
int predictClass(const vector<double> &sample,
                 const Data &train,
                 const vector<int> &selected) {

    vector<pair<double, int>> distances;

    // Calculate distance using selected features
    for (int i = 0; i < (int)train.X.size(); i++) {

        double distance = 0;

        for (int j = 0; j < FEATURES; j++) {

            if (selected[j] == 1) {

                double diff = sample[j] - train.X[i][j];

                distance += diff * diff;
            }
        }

        distances.push_back({
            sqrt(distance), train.y[i]
        });
    }

    sort(distances.begin(), distances.end());

    int k = min(3, (int)distances.size());

    map<int, int> votes;
    map<int, double> nearestDistance;

    for (int i = 0; i < k; i++) {

        int label = distances[i].second;

        votes[label]++;

        if (nearestDistance.find(label) == nearestDistance.end())
            nearestDistance[label] = distances[i].first;
    }

    int predicted = distances[0].second;
    int maxVotes = -1;
    double bestDistance = 1e18;

    for (auto &entry : votes) {

        int label = entry.first;
        int count = entry.second;

        if (count > maxVotes ||
            (count == maxVotes &&
             nearestDistance[label] < bestDistance)) {

            maxVotes = count;
            bestDistance = nearestDistance[label];
            predicted = label;
        }
    }

    return predicted;
}

// Calculate classification accuracy
double calculateAccuracy(const Data &train,
                         const Data &valid,
                         const vector<int> &selected) {

    int selectedCount = 0;

    for (int i = 0; i < FEATURES; i++)
        selectedCount += selected[i];

    if (selectedCount == 0)
        return 0;

    int correct = 0;

    for (int i = 0; i < (int)valid.X.size(); i++) {

        int prediction =
            predictClass(valid.X[i], train, selected);

        if (prediction == valid.y[i])
            correct++;
    }

    return (double)correct / valid.y.size();
}

// Fitness considers accuracy and selected features
double calculateFitness(const Data &train,
                        const Data &valid,
                        const vector<int> &position) {

    int selectedCount = 0;

    for (int i = 0; i < FEATURES; i++)
        selectedCount += position[i];

    if (selectedCount == 0)
        return 0;

    double accuracy =
        calculateAccuracy(train, valid, position);

    double featureRatio =
        (double)selectedCount / FEATURES;

    double fitness =
        ACCURACY_WEIGHT * accuracy +
        FEATURE_WEIGHT * (1.0 - featureRatio);

    return fitness;
}

// Initialize particles
void initializeParticles(vector<Particle> &swarm,
                         mt19937 &rng) {

    uniform_int_distribution<int> bit(0, 1);
    uniform_real_distribution<double> velocity(-1.0, 1.0);

    for (int i = 0; i < PARTICLES; i++) {

        swarm[i].position.resize(FEATURES);
        swarm[i].pBest.resize(FEATURES);
        swarm[i].velocity.resize(FEATURES);

        int selectedCount = 0;

        for (int j = 0; j < FEATURES; j++) {

            swarm[i].position[j] = bit(rng);

            swarm[i].velocity[j] = velocity(rng);

            selectedCount += swarm[i].position[j];
        }

        // Ensure at least one feature is selected
        if (selectedCount == 0) {
            int index = i % FEATURES;
            swarm[i].position[index] = 1;
        }

        swarm[i].pBest = swarm[i].position;
        swarm[i].pBestFitness = -1;
    }
}

// Update particle velocity and binary position
void updateParticles(vector<Particle> &swarm,
                     const vector<int> &gBest,
                     mt19937 &rng) {

    uniform_real_distribution<double> probability(0.0, 1.0);

    for (int i = 0; i < PARTICLES; i++) {

        for (int j = 0; j < FEATURES; j++) {

            double velocity =
                w * swarm[i].velocity[j]
                + c1 * r1 *
                (swarm[i].pBest[j] - swarm[i].position[j])
                + c2 * r2 *
                (gBest[j] - swarm[i].position[j]);

            // Limit velocity
            velocity = max(-6.0, min(6.0, velocity));

            swarm[i].velocity[j] = velocity;

            // Convert velocity into probability
            double sigmoid =
                1.0 / (1.0 + exp(-velocity));

            // Binary position update
            if (probability(rng) < sigmoid)
                swarm[i].position[j] = 1;
            else
                swarm[i].position[j] = 0;
        }

        // Ensure at least one feature is selected
        int count = 0;

        for (int j = 0; j < FEATURES; j++)
            count += swarm[i].position[j];

        if (count == 0) {
            int index = rng() % FEATURES;
            swarm[i].position[index] = 1;
        }
    }
}

// Display selected features
void displayFeatures(const vector<int> &position) {

    cout << "Selected Features: ";

    bool first = true;

    for (int i = 0; i < FEATURES; i++) {

        if (position[i] == 1) {

            if (!first)
                cout << ", ";

            cout << "F" << i + 1;

            first = false;
        }
    }

    cout << endl;
}

int main() {

    mt19937 rng(42);

    Data data, train, valid;

    int n;

    cout << "===== BPSO FEATURE SELECTION =====\n\n";

    cout << "Enter number of dataset records: ";
    cin >> n;

    if (n < 4) {
        cout << "At least 4 records are required.\n";
        return 0;
    }

    cout << "\nEnter values of 20 features and class label "
         << "for each record:\n";

    for (int i = 0; i < n; i++) {

        vector<double> row(FEATURES);

        cout << "\nRecord " << i + 1 << ":\n";

        for (int j = 0; j < FEATURES; j++) {
            cout << "Feature " << j + 1 << ": ";
            cin >> row[j];
        }

        int label;

        cout << "Class Label: ";
        cin >> label;

        data.X.push_back(row);
        data.y.push_back(label);
    }

    // Check that each class has at least two records
    map<int, int> classCount;

    for (int label : data.y)
        classCount[label]++;

    for (auto &entry : classCount) {

        if (entry.second < 2) {
            cout << "\nEach class must contain at least "
                 << "2 records.\n";
            return 0;
        }
    }

    // Split data into training and validation sets
    splitData(data, train, valid, rng);

    if (train.X.empty() || valid.X.empty()) {
        cout << "\nUnable to split the dataset.\n";
        return 0;
    }

    normalizeData(train, valid);

    cout << "\nTraining Records   : " << train.X.size();
    cout << "\nValidation Records : " << valid.X.size() << endl;

    // Evaluate using all 20 features
    vector<int> allFeatures(FEATURES, 1);

    double beforeAccuracy =
        calculateAccuracy(train, valid, allFeatures);

    cout << "\n----- BEFORE FEATURE SELECTION -----\n";

    cout << "Number of Features : " << FEATURES << endl;

    cout << fixed << setprecision(2);

    cout << "Classification Accuracy : "
         << beforeAccuracy * 100 << "%\n";

    // Initialize swarm
    vector<Particle> swarm(PARTICLES);

    initializeParticles(swarm, rng);

    vector<int> gBest(FEATURES, 0);
    double gBestFitness = -1;

    // Find initial global best
    for (int i = 0; i < PARTICLES; i++) {

        double fitness =
            calculateFitness(train, valid,
                             swarm[i].position);

        swarm[i].pBestFitness = fitness;

        if (fitness > gBestFitness) {

            gBestFitness = fitness;
            gBest = swarm[i].position;
        }
    }

    cout << "\n----- BPSO OPTIMIZATION STARTED -----\n";

    // BPSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++) {

        for (int i = 0; i < PARTICLES; i++) {

            double fitness =
                calculateFitness(train, valid,
                                 swarm[i].position);

            // Update personal best
            if (fitness > swarm[i].pBestFitness) {

                swarm[i].pBestFitness = fitness;
                swarm[i].pBest = swarm[i].position;
            }

            // Update global best
            if (fitness > gBestFitness) {

                gBestFitness = fitness;
                gBest = swarm[i].position;
            }
        }

        if ((iter + 1) % 10 == 0) {

            cout << "Iteration " << iter + 1
                 << " | Best Fitness: "
                 << gBestFitness << endl;
        }

        updateParticles(swarm, gBest, rng);
    }

    // Evaluate final particle positions
    for (int i = 0; i < PARTICLES; i++) {

        double fitness =
            calculateFitness(train, valid,
                             swarm[i].position);

        if (fitness > gBestFitness) {

            gBestFitness = fitness;
            gBest = swarm[i].position;
        }
    }

    // Final selected feature performance
    int selectedCount = 0;

    for (int i = 0; i < FEATURES; i++)
        selectedCount += gBest[i];

    double afterAccuracy =
        calculateAccuracy(train, valid, gBest);

    cout << "\n----- AFTER FEATURE SELECTION -----\n";

    displayFeatures(gBest);

    cout << "Number of Selected Features : "
         << selectedCount << endl;

    cout << "Classification Accuracy : "
         << afterAccuracy * 100 << "%\n";

    cout << "Best Fitness : "
         << gBestFitness << endl;

    // Performance comparison
    cout << "\n----- PERFORMANCE COMPARISON -----\n";

    cout << "All Features Accuracy      : "
         << beforeAccuracy * 100 << "%\n";

    cout << "Selected Features Accuracy : "
         << afterAccuracy * 100 << "%\n";

    cout << "Features Before Selection  : "
         << FEATURES << endl;

    cout << "Features After Selection   : "
         << selectedCount << endl;

    cout << "Features Removed           : "
         << FEATURES - selectedCount << endl;

    cout << "\n===== FEATURE SELECTION COMPLETED =====\n";

    return 0;
}