#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;

const int POP_SIZE = 40;
const int GENERATIONS = 100;

struct Point
{
    int x, y;
};

struct Chromosome
{
    vector<Point> sensor;
    int count;
    double fitness;
    double coverage;
    double overlap;
    int disconnected;
};

int width, height, stepSize;
int sensingRange, communicationRange;
int maxSensors;
Point baseStation;

int gridX, gridY;
mt19937 rng(42);

// Calculate distance between two points
double distance(Point a, Point b)
{
    return sqrt(
        (a.x - b.x) * (a.x - b.x) +
        (a.y - b.y) * (a.y - b.y)
    );
}

int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

// Generate a random sensor position
Point randomPosition()
{
    Point p;

    p.x = randomInt(0, gridX) * stepSize;
    p.y = randomInt(0, gridY) * stepSize;

    return p;
}

// Create a random chromosome
Chromosome createChromosome()
{
    Chromosome c;

    c.count = randomInt(1, maxSensors);
    c.fitness = 0;
    c.coverage = 0;
    c.overlap = 0;
    c.disconnected = 0;

    for (int i = 0; i < maxSensors; i++)
    {
        c.sensor.push_back(randomPosition());
    }

    return c;
}

// Check network connectivity using BFS
int findDisconnected(Chromosome &c)
{
    int n = c.count;

    vector<int> visited(n + 1, 0);
    vector<int> q;

    // Node 0 represents the base station
    q.push_back(0);
    visited[0] = 1;

    int front = 0;

    while (front < (int)q.size())
    {
        int current = q[front++];

        for (int i = 1; i <= n; i++)
        {
            if (visited[i])
                continue;

            Point a, b;

            if (current == 0)
                a = baseStation;
            else
                a = c.sensor[current - 1];

            b = c.sensor[i - 1];

            if (distance(a, b) <= communicationRange)
            {
                visited[i] = 1;
                q.push_back(i);
            }
        }
    }

    int disconnected = 0;

    for (int i = 1; i <= n; i++)
    {
        if (!visited[i])
            disconnected++;
    }

    return disconnected;
}

// Calculate coverage, overlap and fitness
void calculateFitness(Chromosome &c)
{
    int totalPoints = (gridX + 1) * (gridY + 1);

    int coveredPoints = 0;
    int overlapPoints = 0;

    // Check every grid point
    for (int x = 0; x <= width; x += stepSize)
    {
        for (int y = 0; y <= height; y += stepSize)
        {
            Point p = {x, y};

            int coverageCount = 0;

            for (int i = 0; i < c.count; i++)
            {
                if (distance(p, c.sensor[i]) <= sensingRange)
                {
                    coverageCount++;
                }
            }

            if (coverageCount > 0)
                coveredPoints++;

            if (coverageCount > 1)
                overlapPoints += coverageCount - 1;
        }
    }

    c.coverage = (double)coveredPoints / totalPoints * 100.0;

    c.overlap = (double)overlapPoints / totalPoints;

    c.disconnected = findDisconnected(c);

    // Higher fitness means a better sensor placement
    c.fitness = c.coverage * 10000
                - c.overlap * 1000
                - c.count * 100
                - c.disconnected * 100000;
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

    child.count = randomInt(0, 1) ? p1.count : p2.count;

    child.fitness = 0;
    child.coverage = 0;
    child.overlap = 0;
    child.disconnected = 0;

    for (int i = 0; i < maxSensors; i++)
    {
        if (randomInt(0, 1))
            child.sensor.push_back(p1.sensor[i]);
        else
            child.sensor.push_back(p2.sensor[i]);
    }

    return child;
}

// Mutation
void mutation(Chromosome &c)
{
    // Change sensor positions
    for (int i = 0; i < c.count; i++)
    {
        if (randomInt(1, 100) <= 15)
        {
            c.sensor[i] = randomPosition();
        }
    }

    // Change the number of active sensors
    if (randomInt(1, 100) <= 10)
    {
        int change = randomInt(0, 1);

        if (change == 0 && c.count > 1)
            c.count--;
        else if (change == 1 && c.count < maxSensors)
            c.count++;
    }
}

// Display optimized sensor positions
void displayResult(Chromosome best)
{
    cout << "\n===== OPTIMIZED SENSOR PLACEMENT =====\n";

    cout << "Number of Sensors: " << best.count << endl;

    for (int i = 0; i < best.count; i++)
    {
        cout << "Sensor " << i + 1
             << " : (" << best.sensor[i].x
             << ", " << best.sensor[i].y << ")\n";
    }

    cout << "\n===== NETWORK PERFORMANCE =====\n";

    cout << fixed << setprecision(2);

    cout << "Area Coverage       : "
         << best.coverage << "%\n";

    cout << "Overlap Measure     : "
         << best.overlap * 100 << "%\n";

    cout << "Disconnected Sensors: "
         << best.disconnected << endl;

    if (best.disconnected == 0)
        cout << "Network Connectivity: Connected\n";
    else
        cout << "Network Connectivity: Not Fully Connected\n";

    cout << "Fitness Value       : "
         << best.fitness << endl;
}

int main()
{
    cout << "===== WIRELESS SENSOR NETWORK OPTIMIZATION =====\n";

    cout << "\nEnter area width and height: ";
    cin >> width >> height;

    cout << "Enter grid step size: ";
    cin >> stepSize;

    cout << "Enter sensing range: ";
    cin >> sensingRange;

    cout << "Enter communication range: ";
    cin >> communicationRange;

    cout << "Enter maximum number of sensors: ";
    cin >> maxSensors;

    cout << "Enter base station coordinates (x y): ";
    cin >> baseStation.x >> baseStation.y;

    if (width <= 0 || height <= 0 || stepSize <= 0 ||
        sensingRange <= 0 || communicationRange <= 0 ||
        maxSensors <= 0 ||
        width % stepSize != 0 || height % stepSize != 0 ||
        baseStation.x < 0 || baseStation.x > width ||
        baseStation.y < 0 || baseStation.y > height)
    {
        cout << "\nInvalid input. Check area, ranges, grid size "
             << "and base station coordinates.\n";
        return 0;
    }

    gridX = width / stepSize;
    gridY = height / stepSize;

    // Create initial population
    vector<Chromosome> population;

    for (int i = 0; i < POP_SIZE; i++)
    {
        population.push_back(createChromosome());
    }

    Chromosome best;
    best.fitness = -1e18;

    cout << "\n===== GENETIC ALGORITHM =====\n";

    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        // Evaluate all chromosomes
        for (int i = 0; i < POP_SIZE; i++)
        {
            calculateFitness(population[i]);

            if (population[i].fitness > best.fitness)
            {
                best = population[i];
            }
        }

        cout << "Generation " << gen + 1
             << " | Coverage: "
             << fixed << setprecision(2)
             << best.coverage << "%"
             << " | Sensors: " << best.count
             << " | Fitness: " << best.fitness << endl;

        // Elitism
        vector<Chromosome> newPopulation;
        newPopulation.push_back(best);

        // Generate remaining chromosomes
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

    // Evaluate the final generation
    for (int i = 0; i < POP_SIZE; i++)
    {
        calculateFitness(population[i]);

        if (population[i].fitness > best.fitness)
        {
            best = population[i];
        }
    }

    displayResult(best);

    cout << "\nOptimization Completed Successfully!\n";

    return 0;
}