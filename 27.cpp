#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

const int PRODUCTS = 5;
const int MACHINES = 3;
const int OPERATIONS = 15;

const int POP_SIZE = 100;
const int GENERATIONS = 500;

const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;

struct Operation
{
    int machine;
    int time;
};

struct ScheduledOperation
{
    int operation;
    int start;
    int finish;
};

Operation jobs[PRODUCTS][MACHINES];

struct Result
{
    int makespan;
    vector<ScheduledOperation> schedule;
};

// Calculate the earliest possible starting time
// considering machine availability and dependencies
int findStartTime(int machine, int readyTime, int duration,
                  vector<ScheduledOperation> machineSchedule)
{
    int start = readyTime;

    sort(machineSchedule.begin(), machineSchedule.end(),
         [](ScheduledOperation a, ScheduledOperation b)
         {
             return a.start < b.start;
         });

    for (int i = 0; i < machineSchedule.size(); i++)
    {
        if (start + duration <= machineSchedule[i].start)
        {
            break;
        }

        if (start < machineSchedule[i].finish)
        {
            start = machineSchedule[i].finish;
        }
    }

    return start;
}

// Decode a chromosome into a valid production schedule
Result calculateSchedule(vector<int> chromosome)
{
    Result result;
    result.makespan = 0;

    vector<ScheduledOperation> machineSchedule[MACHINES];

    bool scheduled[OPERATIONS] = {false};
    int completion[PRODUCTS][MACHINES] = {0};

    int count = 0;

    while (count < OPERATIONS)
    {
        bool progress = false;

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = chromosome[i];

            if (scheduled[id])
            {
                continue;
            }

            int product = id / MACHINES;
            int step = id % MACHINES;

            // Check operation dependency
            if (step > 0 && !scheduled[id - 1])
            {
                continue;
            }

            int machine = jobs[product][step].machine;
            int duration = jobs[product][step].time;

            int readyTime = 0;

            if (step > 0)
            {
                readyTime = completion[product][step - 1];
            }

            int start = findStartTime(
                machine, readyTime, duration, machineSchedule[machine]
            );

            int finish = start + duration;

            ScheduledOperation temp;
            temp.operation = id;
            temp.start = start;
            temp.finish = finish;

            machineSchedule[machine].push_back(temp);
            result.schedule.push_back(temp);

            completion[product][step] = finish;
            scheduled[id] = true;

            if (finish > result.makespan)
            {
                result.makespan = finish;
            }

            count++;
            progress = true;
        }

        if (!progress)
        {
            break;
        }
    }

    return result;
}

// Fitness function: smaller makespan means better fitness
double calculateFitness(vector<int> chromosome)
{
    Result result = calculateSchedule(chromosome);

    return 1.0 / (1.0 + result.makespan);
}

// Tournament selection
int selection(vector<vector<int>> population)
{
    int best = rand() % POP_SIZE;

    for (int i = 1; i < 5; i++)
    {
        int current = rand() % POP_SIZE;

        if (calculateFitness(population[current]) >
            calculateFitness(population[best]))
        {
            best = current;
        }
    }

    return best;
}

// Order Crossover (OX)
vector<int> crossover(vector<int> p1, vector<int> p2)
{
    vector<int> child(OPERATIONS, -1);

    int left = rand() % OPERATIONS;
    int right = rand() % OPERATIONS;

    if (left > right)
    {
        swap(left, right);
    }

    for (int i = left; i <= right; i++)
    {
        child[i] = p1[i];
    }

    int pos = (right + 1) % OPERATIONS;

    for (int i = 0; i < OPERATIONS; i++)
    {
        int gene = p2[(right + 1 + i) % OPERATIONS];

        if (find(child.begin(), child.end(), gene) == child.end())
        {
            child[pos] = gene;
            pos = (pos + 1) % OPERATIONS;
        }
    }

    return child;
}

// Swap mutation
void mutation(vector<int> &chromosome)
{
    int a = rand() % OPERATIONS;
    int b = rand() % OPERATIONS;

    swap(chromosome[a], chromosome[b]);
}

// Display final production schedule
void displaySchedule(Result result)
{
    cout << "\n===== OPTIMIZED PRODUCTION SCHEDULE =====\n";

    for (int m = 0; m < MACHINES; m++)
    {
        vector<ScheduledOperation> temp;

        for (int i = 0; i < result.schedule.size(); i++)
        {
            int id = result.schedule[i].operation;
            int product = id / MACHINES;

            if (jobs[product][id % MACHINES].machine == m)
            {
                temp.push_back(result.schedule[i]);
            }
        }

        sort(temp.begin(), temp.end(),
             [](ScheduledOperation a, ScheduledOperation b)
             {
                 return a.start < b.start;
             });

        cout << "\nMachine " << m + 1 << ":\n";

        for (int i = 0; i < temp.size(); i++)
        {
            int id = temp[i].operation;
            int product = id / MACHINES;
            int step = id % MACHINES;

            cout << "Product " << product + 1
                 << " - Operation " << step + 1
                 << " | Start: " << temp[i].start
                 << " | Finish: " << temp[i].finish << endl;
        }
    }

    cout << "\nMinimum Makespan: " << result.makespan << endl;
}

int main()
{
    srand(time(0));

    cout << "===== PRODUCTION SCHEDULING USING GENETIC ALGORITHM =====\n";

    cout << "\nEnter machine sequence and processing time for each product.\n";
    cout << "Machine numbers: 1, 2, 3\n";

    for (int i = 0; i < PRODUCTS; i++)
    {
        cout << "\nProduct " << i + 1 << ":\n";

        cout << "Enter machine sequence (3 values): ";

        for (int j = 0; j < MACHINES; j++)
        {
            cin >> jobs[i][j].machine;
        }

        cout << "Enter processing times (3 values): ";

        for (int j = 0; j < MACHINES; j++)
        {
            cin >> jobs[i][j].time;
        }

        for (int j = 0; j < MACHINES; j++)
        {
            if (jobs[i][j].machine < 1 ||
                jobs[i][j].machine > MACHINES ||
                jobs[i][j].time <= 0)
            {
                cout << "Invalid input!\n";
                return 0;
            }

            jobs[i][j].machine--;
        }
    }

    // Create initial population
    vector<vector<int>> population(POP_SIZE);

    for (int i = 0; i < POP_SIZE; i++)
    {
        for (int j = 0; j < OPERATIONS; j++)
        {
            population[i].push_back(j);
        }

        random_shuffle(population[i].begin(), population[i].end());
    }

    vector<int> bestChromosome;
    double bestFitness = -1;

    cout << "\n===== GENETIC ALGORITHM PARAMETERS =====\n";
    cout << "Population Size: " << POP_SIZE << endl;
    cout << "Generations: " << GENERATIONS << endl;
    cout << "Crossover Rate: " << CROSSOVER_RATE << endl;
    cout << "Mutation Rate: " << MUTATION_RATE << endl;

    // Genetic Algorithm
    for (int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Find best chromosome
        int bestIndex = 0;

        for (int i = 1; i < POP_SIZE; i++)
        {
            if (calculateFitness(population[i]) >
                calculateFitness(population[bestIndex]))
            {
                bestIndex = i;
            }
        }

        double currentFitness = calculateFitness(population[bestIndex]);

        if (currentFitness > bestFitness)
        {
            bestFitness = currentFitness;
            bestChromosome = population[bestIndex];
        }

        // Elitism
        newPopulation.push_back(population[bestIndex]);

        while (newPopulation.size() < POP_SIZE)
        {
            int p1 = selection(population);
            int p2 = selection(population);

            vector<int> child;

            if ((double)rand() / RAND_MAX < CROSSOVER_RATE)
            {
                child = crossover(population[p1], population[p2]);
            }
            else
            {
                child = population[p1];
            }

            if ((double)rand() / RAND_MAX < MUTATION_RATE)
            {
                mutation(child);
            }

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    // Check final population also
    for (int i = 0; i < POP_SIZE; i++)
    {
        double currentFitness = calculateFitness(population[i]);

        if (currentFitness > bestFitness)
        {
            bestFitness = currentFitness;
            bestChromosome = population[i];
        }
    }

    Result finalResult = calculateSchedule(bestChromosome);

    displaySchedule(finalResult);

    cout << "\n===== FINAL RESULT =====\n";
    cout << "Best Fitness: " << bestFitness << endl;
    cout << "Minimum Production Time (Makespan): "
         << finalResult.makespan << endl;

    return 0;
}