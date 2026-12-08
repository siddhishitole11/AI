#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
#include <map>
using namespace std;

const int POP_SIZE = 10;
const int GENERATIONS = 8;
const int EPOCHS = 120;

struct Data
{
    vector<double> x;
    int y;
};

struct Chromosome
{
    int lrIndex;
    int hiddenLayers;
    int neurons;
    int batchIndex;
    double fitness;
};

vector<double> learningRates = {0.01, 0.03, 0.05, 0.1};
vector<int> batchSizes = {4, 8, 16};

mt19937 rng(42);

int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

double randomDouble(double low, double high)
{
    uniform_real_distribution<double> dist(low, high);
    return dist(rng);
}

double sigmoid(double x)
{
    if (x < -40) x = -40;
    if (x > 40) x = 40;

    return 1.0 / (1.0 + exp(-x));
}

// Neural network class
class NeuralNetwork
{
    vector<int> sizes;

    vector<vector<vector<double>>> weights;
    vector<vector<double>> biases;

    double learningRate;
    int batchSize;

public:

    NeuralNetwork(int inputSize, int outputSize,
                  int hiddenLayers, int neurons,
                  double lr, int batch)
    {
        learningRate = lr;
        batchSize = batch;

        sizes.push_back(inputSize);

        for (int i = 0; i < hiddenLayers; i++)
        {
            sizes.push_back(neurons);
        }

        sizes.push_back(outputSize);

        for (int l = 0; l < (int)sizes.size() - 1; l++)
        {
            vector<vector<double>> w(
                sizes[l + 1],
                vector<double>(sizes[l])
            );

            vector<double> b(sizes[l + 1], 0.0);

            double limit = sqrt(6.0 / (sizes[l] + sizes[l + 1]));

            for (int i = 0; i < sizes[l + 1]; i++)
            {
                for (int j = 0; j < sizes[l]; j++)
                {
                    w[i][j] = randomDouble(-limit, limit);
                }
            }

            weights.push_back(w);
            biases.push_back(b);
        }
    }

    // Forward propagation
    vector<double> predictProbability(vector<double> input)
    {
        vector<double> a = input;

        for (int l = 0; l < (int)weights.size(); l++)
        {
            vector<double> z(sizes[l + 1]);

            for (int i = 0; i < sizes[l + 1]; i++)
            {
                z[i] = biases[l][i];

                for (int j = 0; j < sizes[l]; j++)
                {
                    z[i] += weights[l][i][j] * a[j];
                }
            }

            if (l == (int)weights.size() - 1)
            {
                // Softmax for output layer
                double maximum = *max_element(z.begin(), z.end());
                double sum = 0;

                for (int i = 0; i < (int)z.size(); i++)
                {
                    z[i] = exp(z[i] - maximum);
                    sum += z[i];
                }

                for (int i = 0; i < (int)z.size(); i++)
                {
                    z[i] /= sum;
                }
            }
            else
            {
                for (int i = 0; i < (int)z.size(); i++)
                {
                    z[i] = sigmoid(z[i]);
                }
            }

            a = z;
        }

        return a;
    }

    int predict(vector<double> input)
    {
        vector<double> output = predictProbability(input);

        return max_element(output.begin(), output.end())
               - output.begin();
    }

    // Train the neural network using mini-batch gradient descent
    void train(vector<Data> trainingData, int epochs)
    {
        int L = weights.size();

        for (int epoch = 0; epoch < epochs; epoch++)
        {
            shuffle(trainingData.begin(), trainingData.end(), rng);

            for (int start = 0; start < (int)trainingData.size();
                 start += batchSize)
            {
                int end = min(start + batchSize,
                              (int)trainingData.size());

                vector<vector<vector<double>>> gradW = weights;
                vector<vector<double>> gradB = biases;

                for (int l = 0; l < L; l++)
                {
                    for (int i = 0; i < sizes[l + 1]; i++)
                    {
                        fill(gradW[l][i].begin(),
                             gradW[l][i].end(), 0.0);

                        gradB[l][i] = 0.0;
                    }
                }

                // Calculate gradients for each sample in the batch
                for (int s = start; s < end; s++)
                {
                    vector<vector<double>> activation(L + 1);

                    activation[0] = trainingData[s].x;

                    // Forward pass
                    for (int l = 0; l < L; l++)
                    {
                        vector<double> z(sizes[l + 1], 0.0);

                        for (int i = 0; i < sizes[l + 1]; i++)
                        {
                            z[i] = biases[l][i];

                            for (int j = 0; j < sizes[l]; j++)
                            {
                                z[i] += weights[l][i][j]
                                        * activation[l][j];
                            }
                        }

                        if (l == L - 1)
                        {
                            double maximum =
                                *max_element(z.begin(), z.end());

                            double sum = 0;

                            for (int i = 0; i < (int)z.size(); i++)
                            {
                                z[i] = exp(z[i] - maximum);
                                sum += z[i];
                            }

                            for (int i = 0; i < (int)z.size(); i++)
                            {
                                z[i] /= sum;
                            }
                        }
                        else
                        {
                            for (int i = 0; i < (int)z.size(); i++)
                            {
                                z[i] = sigmoid(z[i]);
                            }
                        }

                        activation[l + 1] = z;
                    }

                    // Backpropagation
                    vector<vector<double>> delta(L + 1);

                    delta[L].resize(sizes[L]);

                    for (int i = 0; i < sizes[L]; i++)
                    {
                        delta[L][i] = activation[L][i];

                        if (i == trainingData[s].y)
                        {
                            delta[L][i] -= 1.0;
                        }
                    }

                    for (int l = L - 1; l >= 1; l--)
                    {
                        delta[l].resize(sizes[l]);

                        for (int i = 0; i < sizes[l]; i++)
                        {
                            double error = 0;

                            for (int j = 0; j < sizes[l + 1]; j++)
                            {
                                error += weights[l][j][i]
                                         * delta[l + 1][j];
                            }

                            delta[l][i] = error
                                * activation[l][i]
                                * (1.0 - activation[l][i]);
                        }
                    }

                    // Accumulate gradients
                    for (int l = 0; l < L; l++)
                    {
                        for (int i = 0; i < sizes[l + 1]; i++)
                        {
                            gradB[l][i] += delta[l + 1][i];

                            for (int j = 0; j < sizes[l]; j++)
                            {
                                gradW[l][i][j] +=
                                    delta[l + 1][i] * activation[l][j];
                            }
                        }
                    }
                }

                // Update weights and biases
                int actualBatchSize = end - start;

                for (int l = 0; l < L; l++)
                {
                    for (int i = 0; i < sizes[l + 1]; i++)
                    {
                        biases[l][i] -=
                            learningRate * gradB[l][i] / actualBatchSize;

                        for (int j = 0; j < sizes[l]; j++)
                        {
                            weights[l][i][j] -=
                                learningRate * gradW[l][i][j]
                                / actualBatchSize;
                        }
                    }
                }
            }
        }
    }
};

// Calculate validation accuracy
double calculateAccuracy(NeuralNetwork &model,
                         vector<Data> validationData)
{
    int correct = 0;

    for (int i = 0; i < (int)validationData.size(); i++)
    {
        if (model.predict(validationData[i].x)
            == validationData[i].y)
        {
            correct++;
        }
    }

    return (double)correct / validationData.size() * 100.0;
}

// Evaluate one chromosome
double evaluate(Chromosome &c,
                vector<Data> trainData,
                vector<Data> validationData,
                int inputSize, int outputSize)
{
    NeuralNetwork model(
        inputSize,
        outputSize,
        c.hiddenLayers,
        c.neurons,
        learningRates[c.lrIndex],
        batchSizes[c.batchIndex]
    );

    model.train(trainData, EPOCHS);

    return calculateAccuracy(model, validationData);
}

// Generate a random chromosome
Chromosome createChromosome()
{
    Chromosome c;

    c.lrIndex = randomInt(0, learningRates.size() - 1);
    c.hiddenLayers = randomInt(1, 3);
    c.neurons = randomInt(4, 16);
    c.batchIndex = randomInt(0, batchSizes.size() - 1);
    c.fitness = 0;

    return c;
}

// Tournament selection
Chromosome selection(vector<Chromosome> population)
{
    int best = randomInt(0, POP_SIZE - 1);

    for (int i = 0; i < 3; i++)
    {
        int r = randomInt(0, POP_SIZE - 1);

        if (population[r].fitness > population[best].fitness)
        {
            best = r;
        }
    }

    return population[best];
}

// Uniform crossover
Chromosome crossover(Chromosome p1, Chromosome p2)
{
    Chromosome child;

    child.lrIndex = randomInt(0, 1) ? p1.lrIndex : p2.lrIndex;
    child.hiddenLayers = randomInt(0, 1) ?
                         p1.hiddenLayers : p2.hiddenLayers;
    child.neurons = randomInt(0, 1) ? p1.neurons : p2.neurons;
    child.batchIndex = randomInt(0, 1) ?
                       p1.batchIndex : p2.batchIndex;

    child.fitness = 0;

    return child;
}

// Mutation
void mutation(Chromosome &c)
{
    if (randomDouble(0, 1) < 0.15)
        c.lrIndex = randomInt(0, learningRates.size() - 1);

    if (randomDouble(0, 1) < 0.15)
        c.hiddenLayers = randomInt(1, 3);

    if (randomDouble(0, 1) < 0.15)
        c.neurons = randomInt(4, 16);

    if (randomDouble(0, 1) < 0.15)
        c.batchIndex = randomInt(0, batchSizes.size() - 1);
}

int main()
{
    int n, features, classes;

    cout << "===== NEURAL NETWORK HYPERPARAMETER OPTIMIZATION =====\n";

    cout << "\nEnter number of samples: ";
    cin >> n;

    cout << "Enter number of features: ";
    cin >> features;

    cout << "Enter number of classes: ";
    cin >> classes;

    if (n < 8 || features < 1 || classes < 2)
    {
        cout << "Invalid dataset size or dimensions.\n";
        return 0;
    }

    vector<Data> data(n);
    map<int, int> labelMap;
    map<int, int> labelCount;

    cout << "\nEnter features followed by class label:\n";

    for (int i = 0; i < n; i++)
    {
        data[i].x.resize(features);

        for (int j = 0; j < features; j++)
        {
            cin >> data[i].x[j];

            if (!isfinite(data[i].x[j]))
            {
                cout << "Invalid feature value.\n";
                return 0;
            }
        }

        int label;
        cin >> label;

        labelCount[label]++;

        if (labelMap.find(label) == labelMap.end())
        {
            int newLabel = labelMap.size();
            labelMap[label] = newLabel;
        }

        data[i].y = labelMap[label];
    }

    if ((int)labelMap.size() != classes)
    {
        cout << "Number of different labels does not match classes.\n";
        return 0;
    }

    for (auto p : labelCount)
    {
        if (p.second < 2)
        {
            cout << "Each class must have at least 2 samples.\n";
            return 0;
        }
    }

    // Divide data into training and validation sets
    vector<vector<Data>> classData(classes);

    for (int i = 0; i < n; i++)
    {
        classData[data[i].y].push_back(data[i]);
    }

    vector<Data> trainData, validationData;

    for (int i = 0; i < classes; i++)
    {
        shuffle(classData[i].begin(), classData[i].end(), rng);

        int validationCount = max(
            1, (int)(classData[i].size() * 0.25)
        );

        validationCount = min(
            validationCount, (int)classData[i].size() - 1
        );

        for (int j = 0; j < (int)classData[i].size(); j++)
        {
            if (j < validationCount)
                validationData.push_back(classData[i][j]);
            else
                trainData.push_back(classData[i][j]);
        }
    }

    // Normalize features using training data only
    for (int j = 0; j < features; j++)
    {
        double minimum = trainData[0].x[j];
        double maximum = trainData[0].x[j];

        for (int i = 0; i < (int)trainData.size(); i++)
        {
            minimum = min(minimum, trainData[i].x[j]);
            maximum = max(maximum, trainData[i].x[j]);
        }

        double range = maximum - minimum;

        if (range == 0)
            range = 1;

        for (int i = 0; i < (int)trainData.size(); i++)
        {
            trainData[i].x[j] =
                (trainData[i].x[j] - minimum) / range;
        }

        for (int i = 0; i < (int)validationData.size(); i++)
        {
            validationData[i].x[j] =
                (validationData[i].x[j] - minimum) / range;
        }
    }

    cout << "\nTraining samples: " << trainData.size();
    cout << "\nValidation samples: " << validationData.size();

    // Create initial population
    vector<Chromosome> population;

    for (int i = 0; i < POP_SIZE; i++)
    {
        population.push_back(createChromosome());
    }

    Chromosome best;
    best.fitness = -1;

    cout << "\n\n===== GENETIC ALGORITHM =====\n";

    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        // Evaluate population
        for (int i = 0; i < POP_SIZE; i++)
        {
            population[i].fitness = evaluate(
                population[i], trainData, validationData,
                features, classes
            );

            if (population[i].fitness > best.fitness)
            {
                best = population[i];
            }
        }

        cout << "Generation " << gen + 1
             << " | Best Validation Accuracy: "
             << fixed << setprecision(2)
             << best.fitness << "%\n";

        // Elitism: preserve best chromosome
        vector<Chromosome> newPopulation;
        newPopulation.push_back(best);

        while ((int)newPopulation.size() < POP_SIZE)
        {
            Chromosome p1 = selection(population);
            Chromosome p2 = selection(population);

            Chromosome child = crossover(p1, p2);

            mutation(child);

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    // Train final model using the best hyperparameters
    NeuralNetwork finalModel(
        features,
        classes,
        best.hiddenLayers,
        best.neurons,
        learningRates[best.lrIndex],
        batchSizes[best.batchIndex]
    );

    finalModel.train(trainData, EPOCHS);

    double finalAccuracy =
        calculateAccuracy(finalModel, validationData);

    cout << "\n===== OPTIMIZED HYPERPARAMETERS =====\n";

    cout << "Learning Rate       : "
         << learningRates[best.lrIndex] << endl;

    cout << "Hidden Layers       : "
         << best.hiddenLayers << endl;

    cout << "Neurons per Layer   : "
         << best.neurons << endl;

    cout << "Batch Size          : "
         << batchSizes[best.batchIndex] << endl;

    cout << "\n===== MODEL PERFORMANCE =====\n";

    cout << "Best GA Validation Accuracy : "
         << best.fitness << "%\n";

    cout << "Final Model Validation Accuracy : "
         << finalAccuracy << "%\n";

    cout << "\nOptimization Completed Successfully!\n";

    return 0;
}