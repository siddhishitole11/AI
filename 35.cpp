#include <iostream>
#include <vector>
#include <array>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <random>
using namespace std;

const int SIGNALS = 4;
const int PARTICLES = 3;
const int ITERATIONS = 2;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

mt19937 rng(42);

double randomDouble(double low, double high)
{
    uniform_real_distribution<double> dist(low, high);
    return dist(rng);
}

struct Particle
{
    array<double, SIGNALS> position;
    array<double, SIGNALS> velocity;

    array<double, SIGNALS> pBest;

    double fitness;
    double pBestFitness;
};

// Calculate weighted average waiting time
double calculateWaitingTime(array<double, SIGNALS> green,
                             array<double, SIGNALS> traffic,
                             double cycleTime)
{
    double totalTraffic = 0;
    double totalWaiting = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        double redTime = cycleTime - green[i];

        // Average waiting time for uniform vehicle arrivals
        double waitingTime =
            (redTime * redTime) / (2.0 * cycleTime);

        totalWaiting += traffic[i] * waitingTime;
        totalTraffic += traffic[i];
    }

    return totalWaiting / totalTraffic;
}

// Fitness is higher when waiting time is lower
double calculateFitness(array<double, SIGNALS> green,
                        array<double, SIGNALS> traffic,
                        double cycleTime)
{
    double waitingTime =
        calculateWaitingTime(green, traffic, cycleTime);

    return 1.0 / (1.0 + waitingTime);
}

// Keep every green duration within limits
// and make the sum equal to the total cycle time
void repairPosition(array<double, SIGNALS> &position,
                    double minGreen,
                    double maxGreen,
                    double cycleTime)
{
    for (int i = 0; i < SIGNALS; i++)
    {
        position[i] = max(minGreen,
                          min(maxGreen, position[i]));
    }

    for (int step = 0; step < 1000; step++)
    {
        double total = 0;

        for (int i = 0; i < SIGNALS; i++)
        {
            total += position[i];
        }

        double difference = cycleTime - total;

        if (fabs(difference) < 0.000001)
            break;

        int available = 0;

        for (int i = 0; i < SIGNALS; i++)
        {
            if (difference > 0 && position[i] < maxGreen)
                available++;
            else if (difference < 0 && position[i] > minGreen)
                available++;
        }

        if (available == 0)
            break;

        double change = difference / available;

        for (int i = 0; i < SIGNALS; i++)
        {
            if (difference > 0 && position[i] < maxGreen)
            {
                position[i] = min(maxGreen,
                                  position[i] + change);
            }
            else if (difference < 0 && position[i] > minGreen)
            {
                position[i] = max(minGreen,
                                  position[i] + change);
            }
        }
    }
}

// Initialize particles
void initializeParticles(vector<Particle> &particles,
                         double minGreen,
                         double maxGreen,
                         double cycleTime,
                         array<double, SIGNALS> traffic)
{
    for (int i = 0; i < PARTICLES; i++)
    {
        Particle p;

        for (int j = 0; j < SIGNALS; j++)
        {
            p.position[j] =
                randomDouble(minGreen, maxGreen);

            p.velocity[j] =
                randomDouble(-5.0, 5.0);
        }

        repairPosition(p.position, minGreen,
                       maxGreen, cycleTime);

        p.fitness = calculateFitness(
            p.position, traffic, cycleTime
        );

        p.pBest = p.position;
        p.pBestFitness = p.fitness;

        particles.push_back(p);
    }
}

// Update velocity and position of each particle
void updateParticles(vector<Particle> &particles,
                     array<double, SIGNALS> gBest,
                     double minGreen,
                     double maxGreen,
                     double cycleTime,
                     array<double, SIGNALS> traffic)
{
    for (int i = 0; i < PARTICLES; i++)
    {
        array<double, SIGNALS> oldPosition =
            particles[i].position;

        for (int j = 0; j < SIGNALS; j++)
        {
            // PSO velocity equation
            particles[i].velocity[j] =
                w * particles[i].velocity[j]
                + c1 * r1 *
                (particles[i].pBest[j] -
                 particles[i].position[j])
                + c2 * r2 *
                (gBest[j] -
                 particles[i].position[j]);

            // Limit velocity
            double maxVelocity = maxGreen - minGreen;

            particles[i].velocity[j] =
                max(-maxVelocity,
                    min(maxVelocity,
                        particles[i].velocity[j]));

            // Update position
            particles[i].position[j] +=
                particles[i].velocity[j];
        }

        // Apply minimum, maximum and cycle constraints
        repairPosition(particles[i].position,
                       minGreen, maxGreen, cycleTime);

        // Update velocity according to corrected position
        for (int j = 0; j < SIGNALS; j++)
        {
            particles[i].velocity[j] =
                particles[i].position[j] - oldPosition[j];
        }

        // Calculate new fitness
        particles[i].fitness = calculateFitness(
            particles[i].position, traffic, cycleTime
        );
    }
}

// Display optimized traffic signal timings
void displayResult(array<double, SIGNALS> gBest,
                   array<double, SIGNALS> traffic,
                   double cycleTime)
{
    double waitingTime =
        calculateWaitingTime(gBest, traffic, cycleTime);

    cout << "\n===== OPTIMIZED TRAFFIC SIGNAL TIMINGS =====\n";

    double totalGreen = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        cout << "Signal " << i + 1
             << " Green Time: "
             << gBest[i] << " seconds\n";

        totalGreen += gBest[i];
    }

    cout << "\n===== PERFORMANCE =====\n";

    cout << "Total Green Time       : "
         << totalGreen << " seconds\n";

    cout << "Total Cycle Time       : "
         << cycleTime << " seconds\n";

    cout << "Minimum Average Waiting: "
         << waitingTime << " seconds\n";

    cout << "Best Fitness           : "
         << calculateFitness(gBest, traffic, cycleTime)
         << endl;
}

// Display fitness improvement graph
void displayGraph(vector<double> history)
{
    cout << "\n===== FITNESS IMPROVEMENT GRAPH =====\n";

    double minFitness =
        *min_element(history.begin(), history.end());

    double maxFitness =
        *max_element(history.begin(), history.end());

    for (int i = 0; i < (int)history.size(); i++)
    {
        int bars = 1;

        if (maxFitness - minFitness > 0.0000001)
        {
            bars = 1 + (int)(
                (history[i] - minFitness) /
                (maxFitness - minFitness) * 40
            );
        }

        cout << "Iteration " << setw(3) << i + 1
             << " | ";

        for (int j = 0; j < bars; j++)
        {
            cout << "*";
        }

        cout << " " << fixed << setprecision(6)
             << history[i] << endl;
    }
}

int main()
{
    double cycleTime;
    double minGreen, maxGreen;

    array<double, SIGNALS> traffic;

    cout << "===== PSO TRAFFIC SIGNAL OPTIMIZATION =====\n";

    cout << "\nEnter total cycle time (seconds): ";
    cin >> cycleTime;

    cout << "Enter minimum green time (seconds): ";
    cin >> minGreen;

    cout << "Enter maximum green time (seconds): ";
    cin >> maxGreen;

    if (!cin || cycleTime <= 0 || minGreen <= 0 ||
        maxGreen < minGreen ||
        SIGNALS * minGreen > cycleTime ||
        SIGNALS * maxGreen < cycleTime)
    {
        cout << "\nInvalid input or infeasible green-time limits.\n";
        return 0;
    }

    cout << "\nEnter traffic volume for each signal "
         << "(vehicles per hour):\n";

    double totalTraffic = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        cout << "Signal " << i + 1 << ": ";
        cin >> traffic[i];

        if (!cin || traffic[i] < 0)
        {
            cout << "Invalid traffic volume.\n";
            return 0;
        }

        totalTraffic += traffic[i];
    }

    if (totalTraffic <= 0)
    {
        cout << "Total traffic volume must be greater than zero.\n";
        return 0;
    }

    cout << "\n===== PSO PARAMETERS =====\n";
    cout << "Inertia Weight (w) : " << w << endl;
    cout << "Cognitive Factor (c1): " << c1 << endl;
    cout << "Social Factor (c2)   : " << c2 << endl;
    cout << "Random Value (r1)    : " << r1 << endl;
    cout << "Random Value (r2)    : " << r2 << endl;

    // Create particle population
    vector<Particle> particles;

    initializeParticles(particles, minGreen,
                        maxGreen, cycleTime, traffic);

    // Find initial global best
    array<double, SIGNALS> gBest;
    double gBestFitness = -1;

    for (int i = 0; i < PARTICLES; i++)
    {
        if (particles[i].fitness > gBestFitness)
        {
            gBestFitness = particles[i].fitness;
            gBest = particles[i].position;
        }
    }

    vector<double> history;

    cout << "\n===== PSO ITERATIONS =====\n";

    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        updateParticles(particles, gBest,
                        minGreen, maxGreen,
                        cycleTime, traffic);

        // Update pBest and gBest
        for (int i = 0; i < PARTICLES; i++)
        {
            if (particles[i].fitness >
                particles[i].pBestFitness)
            {
                particles[i].pBestFitness =
                    particles[i].fitness;

                particles[i].pBest =
                    particles[i].position;
            }

            if (particles[i].pBestFitness >
                gBestFitness)
            {
                gBestFitness =
                    particles[i].pBestFitness;

                gBest = particles[i].pBest;
            }
        }

        history.push_back(gBestFitness);

        cout << "Iteration " << iter + 1
             << " | Best Waiting Time: "
             << fixed << setprecision(4)
             << calculateWaitingTime(
                    gBest, traffic, cycleTime
                )
             << " seconds\n";
    }

    displayResult(gBest, traffic, cycleTime);

    displayGraph(history);

    cout << "\nOptimization Completed Successfully!\n";

    return 0;
}