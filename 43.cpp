
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iomanip>
using namespace std;

const int PARTICLES = 20;
const int ITERATIONS = 100;
const int DIM = 4;

// PSO parameters
const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

// Hyperparameter limits
double lower[DIM] = {0.001, 16, 16, 1};
double upper[DIM] = {0.100, 128, 128, 4};

// Ideal values used by the simulated fitness function
double target[DIM] = {0.010, 64, 32, 2};

// Structure for hyperparameters
struct HyperParameters {
    double learningRate;
    int neurons;
    int batchSize;
    int hiddenLayers;
};

// Structure for each particle
struct Particle {
    double position[DIM];
    double velocity[DIM];

    double pBest[DIM];
    double pBestFitness;
};

// Convert particle position into hyperparameters
HyperParameters decode(double position[]) {
    HyperParameters hp;

    hp.learningRate = position[0];
    hp.neurons = round(position[1]);
    hp.batchSize = round(position[2]);
    hp.hiddenLayers = round(position[3]);

    return hp;
}

// Simulated validation accuracy
double calculateFitness(double position[]) {
    HyperParameters hp = decode(position);

    double error = 0;

    error += 8.0 * pow(
        (hp.learningRate - target[0]) / 0.099, 2);

    error += 6.0 * pow(
        (hp.neurons - target[1]) / 112.0, 2);

    error += 5.0 * pow(
        (hp.batchSize - target[2]) / 112.0, 2);

    error += 6.0 * pow(
        (hp.hiddenLayers - target[3]) / 3.0, 2);

    double accuracy = 95.0 - error;

    // Keep accuracy within a reasonable range
    if (accuracy < 0)
        accuracy = 0;

    return accuracy;
}

// Keep particle position within limits
void checkBounds(Particle &p) {
    for (int j = 0; j < DIM; j++) {
        if (p.position[j] < lower[j])
            p.position[j] = lower[j];

        if (p.position[j] > upper[j])
            p.position[j] = upper[j];
    }
}

// Initialize particles

void initializeParticles(vector<Particle> &swarm) {
    for (int i = 0; i < PARTICLES; i++) {
        for (int j = 0; j < DIM; j++) {
            double range = upper[j] - lower[j];

            swarm[i].position[j] = lower[j] +
                (double)rand() / RAND_MAX * range;

            swarm[i].velocity[j] =
                ((double)rand() / RAND_MAX - 0.5)
                * 0.2 * range;

            swarm[i].pBest[j] = swarm[i].position[j];
        }

        swarm[i].pBestFitness =
            calculateFitness(swarm[i].position);
    }
}


// Display hyperparameters
void displayParameters(HyperParameters hp) {
    cout << fixed << setprecision(4);

    cout << "Learning Rate       : "
         << hp.learningRate << endl;

    cout << "Hidden Neurons      : "
         << hp.neurons << endl;

    cout << "Batch Size          : "
         << hp.batchSize << endl;

    cout << "Hidden Layers       : "
         << hp.hiddenLayers << endl;
}

int main() {
    srand(42);

    vector<Particle> swarm(PARTICLES);

    double gBest[DIM];
    double gBestFitness = -1;

    cout << "===== PSO: NEURAL NETWORK HYPERPARAMETER OPTIMIZATION =====\n\n";

    // Baseline hyperparameters
    HyperParameters baseline;

    baseline.learningRate = 0.080;
    baseline.neurons = 32;
    baseline.batchSize = 64;
    baseline.hiddenLayers = 1;

    double baselinePosition[DIM] = {
        baseline.learningRate,
        (double)baseline.neurons,
        (double)baseline.batchSize,
        (double)baseline.hiddenLayers
    };

    double baselineAccuracy =
        calculateFitness(baselinePosition);

    cout << "----- BEFORE OPTIMIZATION -----\n";
    displayParameters(baseline);

    cout << "Validation Accuracy : "
         << baselineAccuracy << "%\n\n";

    // Step 1: Initialize particles
    initializeParticles(swarm);

    // Find initial global best
    for (int i = 0; i < PARTICLES; i++) {
        if (swarm[i].pBestFitness > gBestFitness) {
            gBestFitness = swarm[i].pBestFitness;

            for (int j = 0; j < DIM; j++)
                gBest[j] = swarm[i].position[j];
        }
    }

    cout << "----- PSO OPTIMIZATION STARTED -----\n";

    // Step 2: PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++) {

        for (int i = 0; i < PARTICLES; i++) {

            // Evaluate current particle
            double fitness =
                calculateFitness(swarm[i].position);

            // Update personal best
            if (fitness > swarm[i].pBestFitness) {
                swarm[i].pBestFitness = fitness;

                for (int j = 0; j < DIM; j++)
                    swarm[i].pBest[j] =
                        swarm[i].position[j];
            }

            // Update global best
            if (fitness > gBestFitness) {
                gBestFitness = fitness;

                for (int j = 0; j < DIM; j++)
                    gBest[j] = swarm[i].position[j];
            }
        }

        // Update velocity and position
        for (int i = 0; i < PARTICLES; i++) {

            for (int j = 0; j < DIM; j++) {

                double velocity =
                    w * swarm[i].velocity[j]
                    + c1 * r1 *
                    (swarm[i].pBest[j] -
                     swarm[i].position[j])
                    + c2 * r2 *
                    (gBest[j] -
                     swarm[i].position[j]);

                // Limit velocity
                double maxVelocity =
                    0.2 * (upper[j] - lower[j]);

                if (velocity > maxVelocity)
                    velocity = maxVelocity;

                if (velocity < -maxVelocity)
                    velocity = -maxVelocity;

                swarm[i].velocity[j] = velocity;

                // Update position
                swarm[i].position[j] += velocity;
            }

            checkBounds(swarm[i]);
        }

        if ((iter + 1) % 10 == 0) {
            cout << "Iteration " << iter + 1
                 << " | Best Accuracy: "
                 << fixed << setprecision(2)
                 << gBestFitness << "%\n";
        }
    }

    // Step 3: Display optimized result
    HyperParameters optimized = decode(gBest);

    cout << "\n----- AFTER OPTIMIZATION -----\n";

    displayParameters(optimized);

    cout << "Validation Accuracy : "
         << fixed << setprecision(2)
         << gBestFitness << "%\n";

    cout << "\n----- PERFORMANCE COMPARISON -----\n";

    cout << "Before Optimization : "
         << baselineAccuracy << "%\n";

    cout << "After Optimization  : "
         << gBestFitness << "%\n";

    cout << "Accuracy Improvement: "
         << gBestFitness - baselineAccuracy << "%\n";

    cout << "\n===== OPTIMIZATION COMPLETED =====\n";

    return 0;
}
