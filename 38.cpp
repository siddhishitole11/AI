#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <cmath>
using namespace std;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double PI = 3.141592653589793;

mt19937 rng(42);

double width, height;
double radius, stepSize;
int sensors;

double maxVelocity;

uniform_real_distribution<double> randomValue(0.0, 1.0);

struct Particle
{
    vector<double> position;
    vector<double> velocity;

    vector<double> pBest;

    double fitness;
    double pBestFitness;
};

// Calculate covered area using grid points
double calculateCoverage(vector<double> position)
{
    int coveredPoints = 0;

    int rows = (int)round(height / stepSize);
    int cols = (int)round(width / stepSize);

    // Check every grid cell
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            double x = (j + 0.5) * stepSize;
            double y = (i + 0.5) * stepSize;

            bool covered = false;

            // Check whether any sensor covers this point
            for (int k = 0; k < sensors; k++)
            {
                double sx = position[2 * k];
                double sy = position[2 * k + 1];

                double dx = x - sx;
                double dy = y - sy;

                double distance = sqrt(dx * dx + dy * dy);

                if (distance <= radius)
                {
                    covered = true;
                    break;
                }
            }

            if (covered)
                coveredPoints++;
        }
    }

    double totalPoints = rows * cols;

    double coveredArea = coveredPoints * stepSize * stepSize;

    return (coveredArea / (width * height)) * 100.0;
}

// Initialize a particle randomly
void initializeParticle(Particle &p)
{
    p.position.resize(2 * sensors);
    p.velocity.resize(2 * sensors);
    p.pBest.resize(2 * sensors);

    for (int i = 0; i < 2 * sensors; i += 2)
    {
        p.position[i] = randomValue(rng) * width;
        p.position[i + 1] = randomValue(rng) * height;

        p.velocity[i] = (randomValue(rng) * 2 - 1) * maxVelocity;
        p.velocity[i + 1] = (randomValue(rng) * 2 - 1) * maxVelocity;
    }

    p.fitness = calculateCoverage(p.position);

    p.pBest = p.position;
    p.pBestFitness = p.fitness;
}

// Keep sensors inside the monitoring area
void applyBoundary(Particle &p)
{
    for (int i = 0; i < 2 * sensors; i += 2)
    {
        if (p.position[i] < 0)
        {
            p.position[i] = 0;
            p.velocity[i] = 0;
        }

        if (p.position[i] > width)
        {
            p.position[i] = width;
            p.velocity[i] = 0;
        }

        if (p.position[i + 1] < 0)
        {
            p.position[i + 1] = 0;
            p.velocity[i + 1] = 0;
        }

        if (p.position[i + 1] > height)
        {
            p.position[i + 1] = height;
            p.velocity[i + 1] = 0;
        }
    }
}

// Display sensor positions
void displaySolution(vector<double> position)
{
    cout << fixed << setprecision(2);

    cout << "\nOptimized Sensor Positions:\n";

    for (int i = 0; i < sensors; i++)
    {
        cout << "Sensor " << i + 1
             << " : ("
             << position[2 * i] << ", "
             << position[2 * i + 1] << ")\n";
    }
}

int main()
{
    cout << "===== WIRELESS SENSOR PLACEMENT USING PSO =====\n";

    cout << "\nEnter geographical area width: ";
    cin >> width;

    cout << "Enter geographical area height: ";
    cin >> height;

    cout << "Enter number of sensors: ";
    cin >> sensors;

    cout << "Enter sensing radius of each sensor: ";
    cin >> radius;

    cout << "Enter grid step size: ";
    cin >> stepSize;

    if (width <= 0 || height <= 0 ||
        sensors <= 0 || radius <= 0 || stepSize <= 0)
    {
        cout << "\nInvalid input values!\n";
        return 0;
    }

    // Grid step must divide both dimensions
    double rowsValue = height / stepSize;
    double colsValue = width / stepSize;

    if (abs(rowsValue - round(rowsValue)) > 1e-9 ||
        abs(colsValue - round(colsValue)) > 1e-9)
    {
        cout << "\nGrid step size must divide both area dimensions exactly!\n";
        return 0;
    }

    maxVelocity = max(width, height) * 0.2;

    // Initialize swarm
    Particle particles[PARTICLES];

    vector<double> globalBest;
    double globalBestFitness = -1;

    for (int i = 0; i < PARTICLES; i++)
    {
        initializeParticle(particles[i]);

        if (particles[i].pBestFitness > globalBestFitness)
        {
            globalBestFitness = particles[i].pBestFitness;
            globalBest = particles[i].position;
        }
    }

    double initialCoverage = globalBestFitness;

    cout << "\nInitial Best Coverage: "
         << fixed << setprecision(2)
         << initialCoverage << "%\n";

    cout << "\n========== PSO OPTIMIZATION ==========\n";

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            for (int j = 0; j < 2 * sensors; j++)
            {
                // Update velocity
                particles[i].velocity[j] =
                    w * particles[i].velocity[j]
                    + c1 * r1 * (particles[i].pBest[j]
                    - particles[i].position[j])
                    + c2 * r2 * (globalBest[j]
                    - particles[i].position[j]);

                // Limit velocity
                if (particles[i].velocity[j] > maxVelocity)
                    particles[i].velocity[j] = maxVelocity;

                if (particles[i].velocity[j] < -maxVelocity)
                    particles[i].velocity[j] = -maxVelocity;

                // Update position
                particles[i].position[j] += particles[i].velocity[j];
            }

            // Apply geographical boundary constraints
            applyBoundary(particles[i]);

            // Calculate new coverage
            particles[i].fitness =
                calculateCoverage(particles[i].position);

            // Update personal best
            if (particles[i].fitness > particles[i].pBestFitness)
            {
                particles[i].pBestFitness = particles[i].fitness;
                particles[i].pBest = particles[i].position;
            }

            // Update global best
            if (particles[i].pBestFitness > globalBestFitness)
            {
                globalBestFitness = particles[i].pBestFitness;
                globalBest = particles[i].pBest;
            }
        }

        cout << "Iteration " << iter + 1
             << " | Best Coverage: "
             << fixed << setprecision(2)
             << globalBestFitness << "%\n";
    }

    // Final optimized solution
    cout << "\n========== OPTIMIZED SENSOR PLACEMENT ==========\n";

    displaySolution(globalBest);

    double coveredArea =
        (globalBestFitness / 100.0) * width * height;

    cout << "\nTotal Geographical Area: "
         << width * height << " square units";

    cout << "\nCovered Area: "
         << coveredArea << " square units";

    cout << "\nMaximum Coverage Percentage: "
         << fixed << setprecision(2)
         << globalBestFitness << "%";

    cout << "\nUncovered Area: "
         << (width * height - coveredArea)
         << " square units";

    cout << "\n\nCoverage Improvement: "
         << globalBestFitness - initialCoverage
         << "%";

    cout << "\n\n===== PSO OPTIMIZATION COMPLETED =====\n";

    return 0;
}