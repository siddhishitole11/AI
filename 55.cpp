#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <cmath>
#include <map>
#include <iomanip>
using namespace std;

const int FEATURES = 20;

struct Sample {
    vector<double> x;
    int label;
};

// Calculate accuracy using KNN.
double knnAccuracy(const vector<Sample>& train,
                   const vector<Sample>& test,
                   const vector<int>& selected) {

    if (selected.empty() || train.empty() || test.empty())
        return 0.0;

    int k = 3;
    double correct = 0;

    for (const Sample& sample : test) {

        vector<pair<double, int>> distances;

        for (const Sample& t : train) {

            double distance = 0;

            for (int f : selected) {
                double diff = sample.x[f] - t.x[f];
                distance += diff * diff;
            }

            distances.push_back({distance, t.label});
        }

        sort(distances.begin(), distances.end());

        map<int, int> votes;

        for (int i = 0; i < k; i++)
            votes[distances[i].second]++;

        int predicted = votes.begin()->first;
        int maxVotes = 0;

        for (auto p : votes) {
            if (p.second > maxVotes) {
                maxVotes = p.second;
                predicted = p.first;
            }
        }

        if (predicted == sample.label)
            correct++;
    }

    return (correct / test.size()) * 100.0;
}

// Calculate Fisher score for every feature.
vector<double> calculateHeuristic(const vector<Sample>& train) {

    map<int, vector<int>> classSamples;

    for (int i = 0; i < (int)train.size(); i++)
        classSamples[train[i].label].push_back(i);

    vector<double> score(FEATURES, 0.0);

    for (int f = 0; f < FEATURES; f++) {

        double overallMean = 0;

        for (const Sample& s : train)
            overallMean += s.x[f];

        overallMean /= train.size();

        double between = 0;
        double within = 0;

        for (auto group : classSamples) {

            double classMean = 0;

            for (int index : group.second)
                classMean += train[index].x[f];

            classMean /= group.second.size();

            double difference = classMean - overallMean;

            between += group.second.size() *
                       difference * difference;

            for (int index : group.second) {
                double d = train[index].x[f] - classMean;
                within += d * d;
            }
        }

        score[f] = between / (within + 0.000001);
    }

    double maximum = *max_element(score.begin(), score.end());

    // Convert scores into heuristic values between 0.1 and 1.
    for (int f = 0; f < FEATURES; f++) {
        if (maximum > 0)
            score[f] = 0.1 + 0.9 * score[f] / maximum;
        else
            score[f] = 0.1;
    }

    return score;
}

// Standardize features using training data only.
void normalizeData(vector<Sample>& data, int trainSize) {

    vector<double> mean(FEATURES, 0);
    vector<double> sd(FEATURES, 0);

    for (int i = 0; i < trainSize; i++) {
        for (int f = 0; f < FEATURES; f++)
            mean[f] += data[i].x[f];
    }

    for (int f = 0; f < FEATURES; f++)
        mean[f] /= trainSize;

    for (int i = 0; i < trainSize; i++) {
        for (int f = 0; f < FEATURES; f++) {
            double d = data[i].x[f] - mean[f];
            sd[f] += d * d;
        }
    }

    for (int f = 0; f < FEATURES; f++) {
        sd[f] = sqrt(sd[f] / trainSize);

        if (sd[f] == 0)
            sd[f] = 1;
    }

    for (Sample& s : data) {
        for (int f = 0; f < FEATURES; f++)
            s.x[f] = (s.x[f] - mean[f]) / sd[f];
    }
}

int main() {

    cout << "===== FEATURE SELECTION USING ACO =====\n\n";

    int n;

    cout << "Enter number of dataset records: ";
    cin >> n;

    if (!cin || n < 15 || n > 10000) {
        cout << "Enter at least 15 records.\n";
        return 0;
    }

    vector<Sample> data(n);

    cout << "\nEnter 20 feature values followed by class label "
         << "for each record:\n";

    for (int i = 0; i < n; i++) {

        data[i].x.resize(FEATURES);

        cout << "Record " << i + 1 << ": ";

        for (int j = 0; j < FEATURES; j++) {
            cin >> data[i].x[j];

            if (!cin || !isfinite(data[i].x[j])) {
                cout << "Invalid feature value.\n";
                return 0;
            }
        }

        cin >> data[i].label;

        if (!cin) {
            cout << "Invalid class label.\n";
            return 0;
        }
    }

    // Shuffle dataset before splitting.
    mt19937 rng(42);
    shuffle(data.begin(), data.end(), rng);

    int trainSize = (int)(n * 0.60);
    int validationSize = (int)(n * 0.20);

    if (trainSize < 3 || validationSize < 1 ||
        trainSize + validationSize >= n) {
        cout << "Not enough records for dataset splitting.\n";
        return 0;
    }

    normalizeData(data, trainSize);

    vector<Sample> train, validation, test;

    for (int i = 0; i < n; i++) {

        if (i < trainSize)
            train.push_back(data[i]);

        else if (i < trainSize + validationSize)
            validation.push_back(data[i]);

        else
            test.push_back(data[i]);
    }

    // Calculate heuristic information.
    vector<double> heuristic = calculateHeuristic(train);

    // ACO parameters.
    const int ANTS = 30;
    const int ITERATIONS = 100;

    const double ALPHA = 1.0;
    const double BETA = 2.0;
    const double RHO = 0.20;
    const double Q = 0.05;

    vector<double> pheromone(FEATURES, 0.5);

    vector<int> bestFeatures;
    double bestFitness = -1;
    double bestAccuracy = 0;

    uniform_real_distribution<double> randomValue(0.0, 1.0);

    // Main ACO process.
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> antSolutions;
        vector<double> antFitness;

        for (int ant = 0; ant < ANTS; ant++) {

            vector<int> selected;

            // Each ant constructs a feature subset.
            for (int f = 0; f < FEATURES; f++) {

                double selectedWeight =
                    pow(pheromone[f], ALPHA) *
                    pow(heuristic[f], BETA);

                double rejectedWeight =
                    pow(1.0 - pheromone[f], ALPHA);

                double probability = selectedWeight /
                    (selectedWeight + rejectedWeight);

                if (randomValue(rng) < probability)
                    selected.push_back(f);
            }

            // At least one feature must be selected.
            if (selected.empty()) {
                int best = 0;

                for (int f = 1; f < FEATURES; f++) {
                    if (heuristic[f] > heuristic[best])
                        best = f;
                }

                selected.push_back(best);
            }

            // Evaluate candidate subset on validation data.
            double accuracy =
                knnAccuracy(train, validation, selected);

            // Reward accuracy and penalize too many features.
            double fitness = accuracy / 100.0 -
                0.10 * ((double)selected.size() / FEATURES);

            antSolutions.push_back(selected);
            antFitness.push_back(fitness);

            if (fitness > bestFitness) {
                bestFitness = fitness;
                bestAccuracy = accuracy;
                bestFeatures = selected;
            }
        }

        // Pheromone evaporation.
        for (int f = 0; f < FEATURES; f++)
            pheromone[f] *= (1.0 - RHO);

        // Pheromone deposition based on solution quality.
        for (int ant = 0; ant < ANTS; ant++) {

            double deposit = Q * antFitness[ant] / ANTS;

            for (int f : antSolutions[ant])
                pheromone[f] += deposit;
        }

        // Extra reinforcement for the best subset.
        double bestDeposit = Q * bestFitness;

        for (int f : bestFeatures)
            pheromone[f] += bestDeposit;

        // Keep pheromone values within a fixed range.
        for (int f = 0; f < FEATURES; f++) {
            pheromone[f] = max(0.05, min(0.95, pheromone[f]));
        }
    }

    // Compare classification accuracy on unseen test data.
    vector<int> allFeatures;

    for (int f = 0; f < FEATURES; f++)
        allFeatures.push_back(f);

    double allAccuracy =
        knnAccuracy(train, test, allFeatures);

    double selectedAccuracy =
        knnAccuracy(train, test, bestFeatures);

    cout << fixed << setprecision(2);

    cout << "\n===== ACO FEATURE SELECTION RESULT =====\n";

    cout << "Total available features: " << FEATURES << "\n";

    cout << "Selected feature numbers: ";

    for (int f : bestFeatures)
        cout << f + 1 << " ";

    cout << "\nNumber of selected features: "
         << bestFeatures.size() << "\n";

    cout << "Validation accuracy of best subset: "
         << bestAccuracy << "%\n";

    cout << "\n===== CLASSIFICATION COMPARISON =====\n";

    cout << "Accuracy using all 20 features: "
         << allAccuracy << "%\n";

    cout << "Accuracy using selected features: "
         << selectedAccuracy << "%\n";

    cout << "\nFeatures reduced: "
         << FEATURES - bestFeatures.size() << "\n";

    cout << "Feature reduction: "
         << (FEATURES - bestFeatures.size()) * 100.0 /
            FEATURES << "%\n";

    cout << "\nFeature selection completed successfully.\n";

    return 0;
}