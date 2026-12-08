#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <random>
#include <map>
#include <cmath>
#include <iomanip>
using namespace std;

const int FEATURES = 20;
const int POP_SIZE = 80;
const int GENERATIONS = 150;
const int K = 3;
const double CROSSOVER_RATE = 0.8;
const double MUTATION_RATE = 0.03;

using Chromosome = array<int, FEATURES>;

struct Sample
{
    array<double, FEATURES> x;
    int label;
};

mt19937 rng(42);

vector<Sample> trainData, testData;
array<double, FEATURES> minValue, maxValue;

// Random integer
int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

// Random probability
double randomDouble()
{
    uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng);
}

// Normalize a feature using training data
double normalize(double value, int feature)
{
    double range = maxValue[feature] - minValue[feature];

    if (range == 0)
        return 0;

    return (value - minValue[feature]) / range;
}

// Predict class using KNN
int predict(const Sample &test, const Chromosome &ch)
{
    vector<pair<double, int>> distances;

    int selected = 0;

    for (int i = 0; i < FEATURES; i++)
    {
        if (ch[i] == 1)
            selected++;
    }

    // Calculate distance from test sample to training samples
    for (const Sample &sample : trainData)
    {
        double distance = 0;

        for (int j = 0; j < FEATURES; j++)
        {
            if (ch[j] == 1)
            {
                double x1 = normalize(test.x[j], j);
                double x2 = normalize(sample.x[j], j);

                distance += (x1 - x2) * (x1 - x2);
            }
        }

        distances.push_back({distance, sample.label});
    }

    sort(distances.begin(), distances.end());

    map<int, int> votes;

    int neighbours = min(K, (int)distances.size());

    for (int i = 0; i < neighbours; i++)
    {
        votes[distances[i].second]++;
    }

    int predicted = votes.begin()->first;
    int maximumVotes = 0;

    for (auto p : votes)
    {
        if (p.second > maximumVotes)
        {
            maximumVotes = p.second;
            predicted = p.first;
        }
    }

    return predicted;
}

// Calculate classification accuracy
double calculateAccuracy(const Chromosome &ch)
{
    int correct = 0;

    for (const Sample &sample : testData)
    {
        if (predict(sample, ch) == sample.label)
            correct++;
    }

    return (double)correct / testData.size() * 100.0;
}

// Fitness: accuracy with a penalty for selecting more features
double fitness(const Chromosome &ch)
{
    int count = 0;

    for (int i = 0; i < FEATURES; i++)
        count += ch[i];

    if (count == 0)
        return -1;

    double accuracy = calculateAccuracy(ch);

    double penalty = 2.0 * count / FEATURES;

    return accuracy - penalty;
}

// Make sure at least one feature is selected
void repair(Chromosome &ch)
{
    int count = 0;

    for (int i = 0; i < FEATURES; i++)
        count += ch[i];

    if (count == 0)
    {
        int position = randomInt(0, FEATURES - 1);
        ch[position] = 1;
    }
}

// Generate a random chromosome
Chromosome createChromosome()
{
    Chromosome ch;

    for (int i = 0; i < FEATURES; i++)
        ch[i] = randomInt(0, 1);

    repair(ch);

    return ch;
}

// Tournament selection
int selectParent(const vector<Chromosome> &population)
{
    int best = randomInt(0, POP_SIZE - 1);

    for (int i = 1; i < 5; i++)
    {
        int candidate = randomInt(0, POP_SIZE - 1);

        if (fitness(population[candidate]) >
            fitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// One-point crossover
void crossover(const Chromosome &p1,
               const Chromosome &p2,
               Chromosome &c1,
               Chromosome &c2)
{
    c1 = p1;
    c2 = p2;

    if (randomDouble() < CROSSOVER_RATE)
    {
        int point = randomInt(1, FEATURES - 1);

        for (int i = point; i < FEATURES; i++)
        {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }
    }

    repair(c1);
    repair(c2);
}

// Bit-flip mutation
void mutate(Chromosome &ch)
{
    for (int i = 0; i < FEATURES; i++)
    {
        if (randomDouble() < MUTATION_RATE)
            ch[i] = 1 - ch[i];
    }

    repair(ch);
}

// Prepare training and testing data using stratified split
bool splitData(const vector<Sample> &data)
{
    map<int, vector<Sample>> groups;

    for (const Sample &sample : data)
        groups[sample.label].push_back(sample);

    for (auto &group : groups)
    {
        vector<Sample> samples = group.second;

        if (samples.size() < 2)
            return false;

        shuffle(samples.begin(), samples.end(), rng);

        int testCount = max(1, (int)(samples.size() * 0.3));

        if (testCount >= (int)samples.size())
            testCount = (int)samples.size() - 1;

        for (int i = 0; i < (int)samples.size(); i++)
        {
            if (i < testCount)
                testData.push_back(samples[i]);
            else
                trainData.push_back(samples[i]);
        }
    }

    return !trainData.empty() && !testData.empty();
}

// Find minimum and maximum values from training data
void calculateMinMax()
{
    for (int j = 0; j < FEATURES; j++)
    {
        minValue[j] = trainData[0].x[j];
        maxValue[j] = trainData[0].x[j];

        for (const Sample &sample : trainData)
        {
            minValue[j] = min(minValue[j], sample.x[j]);
            maxValue[j] = max(maxValue[j], sample.x[j]);
        }
    }
}

// Display selected features
void displayFeatures(const Chromosome &ch)
{
    int count = 0;

    cout << "Selected features: ";

    for (int i = 0; i < FEATURES; i++)
    {
        if (ch[i] == 1)
        {
            cout << "F" << i + 1 << " ";
            count++;
        }
    }

    cout << "\nNumber of selected features: "
         << count << " out of " << FEATURES << endl;
}

int main()
{
    cout << "===== FEATURE SELECTION USING GENETIC ALGORITHM =====\n";

    int n;

    cout << "\nEnter number of dataset samples: ";
    cin >> n;

    if (!cin || n < 4)
    {
        cout << "Enter at least 4 valid samples.\n";
        return 0;
    }

    vector<Sample> data(n);

    cout << "\nEnter 20 feature values followed by class label "
         << "for each sample:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Sample " << i + 1 << ": ";

        for (int j = 0; j < FEATURES; j++)
        {
            cin >> data[i].x[j];

            if (!cin || !isfinite(data[i].x[j]))
            {
                cout << "Invalid feature value.\n";
                return 0;
            }
        }

        cin >> data[i].label;

        if (!cin)
        {
            cout << "Invalid class label.\n";
            return 0;
        }
    }

    // Split dataset into training and testing data
    if (!splitData(data))
    {
        cout << "\nEach class must contain at least two samples.\n";
        return 0;
    }

    calculateMinMax();

    cout << "\nTraining samples: " << trainData.size() << endl;
    cout << "Testing samples: " << testData.size() << endl;

    // Chromosome containing all 20 features
    Chromosome allFeatures;

    allFeatures.fill(1);

    double initialAccuracy = calculateAccuracy(allFeatures);

    // Generate initial population
    vector<Chromosome> population(POP_SIZE);

    for (int i = 0; i < POP_SIZE; i++)
    {
        population[i] = createChromosome();
    }

    // Genetic Algorithm
    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        int best = 0;

        for (int i = 1; i < POP_SIZE; i++)
        {
            if (fitness(population[i]) >
                fitness(population[best]))
            {
                best = i;
            }
        }

        vector<Chromosome> nextPopulation;

        // Elitism
        nextPopulation.push_back(population[best]);

        while (nextPopulation.size() < POP_SIZE)
        {
            int p1 = selectParent(population);
            int p2 = selectParent(population);

            Chromosome child1, child2;

            crossover(population[p1], population[p2],
                      child1, child2);

            mutate(child1);
            mutate(child2);

            nextPopulation.push_back(child1);

            if (nextPopulation.size() < POP_SIZE)
                nextPopulation.push_back(child2);
        }

        population = nextPopulation;
    }

    // Find best chromosome
    int best = 0;

    for (int i = 1; i < POP_SIZE; i++)
    {
        if (fitness(population[i]) >
            fitness(population[best]))
        {
            best = i;
        }
    }

    Chromosome selectedFeatures = population[best];

    double selectedAccuracy = calculateAccuracy(selectedFeatures);

    // Display results
    cout << "\n========== ALL FEATURES ==========\n";

    cout << "Number of features: " << FEATURES << endl;

    cout << "Classification accuracy: "
         << fixed << setprecision(2)
         << initialAccuracy << "%\n";

    cout << "\n========== SELECTED FEATURES ==========\n";

    displayFeatures(selectedFeatures);

    cout << "Classification accuracy: "
         << selectedAccuracy << "%\n";

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";

    cout << "Accuracy using all features: "
         << initialAccuracy << "%\n";

    cout << "Accuracy using selected features: "
         << selectedAccuracy << "%\n";

    cout << "Features reduced: "
         << FEATURES -
            (int)count(selectedFeatures.begin(),
                       selectedFeatures.end(), 1)
         << endl;

    cout << "\nFitness function: Accuracy - Feature Penalty\n";
    cout << "Selection: Tournament Selection\n";
    cout << "Crossover: One-Point Crossover\n";
    cout << "Mutation: Bit-Flip Mutation\n";

    return 0;
}