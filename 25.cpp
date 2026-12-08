#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;

const int SUBJECTS = 10;
const int DAYS = 5;
const int SLOTS = 3;
const int TOTAL_SLOTS = DAYS * SLOTS;

const int POP_SIZE = 100;
const int GENERATIONS = 500;
const double CROSSOVER_RATE = 0.9;
const double MUTATION_RATE = 0.2;

int conflict[SUBJECTS][SUBJECTS];

mt19937 rng(random_device{}());

// Calculate number of examination conflicts
int calculateConflicts(vector<int> chromosome)
{
    int total = 0;

    for(int i = 0; i < SUBJECTS; i++)
    {
        for(int j = i + 1; j < SUBJECTS; j++)
        {
            if(conflict[i][j] == 1 &&
               chromosome[i] == chromosome[j])
            {
                total++;
            }
        }
    }

    return total;
}

// Fitness function
// Higher fitness means fewer conflicts
int calculateFitness(vector<int> chromosome)
{
    return 1000 - calculateConflicts(chromosome);
}

// Generate initial random population
vector<vector<int>> createPopulation()
{
    vector<vector<int>> population;

    uniform_int_distribution<int> dist(0, TOTAL_SLOTS - 1);

    for(int i = 0; i < POP_SIZE; i++)
    {
        vector<int> chromosome(SUBJECTS);

        for(int j = 0; j < SUBJECTS; j++)
        {
            chromosome[j] = dist(rng);
        }

        population.push_back(chromosome);
    }

    return population;
}

// Tournament selection
int selection(vector<vector<int>>& population)
{
    uniform_int_distribution<int> dist(0, POP_SIZE - 1);

    int best = dist(rng);

    for(int i = 1; i < 5; i++)
    {
        int candidate = dist(rng);

        if(calculateFitness(population[candidate]) >
           calculateFitness(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Uniform crossover
vector<int> crossover(vector<int> parent1,
                       vector<int> parent2)
{
    vector<int> child(SUBJECTS);

    uniform_int_distribution<int> dist(0, 1);

    for(int i = 0; i < SUBJECTS; i++)
    {
        if(dist(rng) == 0)
            child[i] = parent1[i];
        else
            child[i] = parent2[i];
    }

    return child;
}

// Mutation: Change the time slot of a random subject
void mutation(vector<int>& chromosome)
{
    uniform_real_distribution<double> prob(0.0, 1.0);

    if(prob(rng) < MUTATION_RATE)
    {
        uniform_int_distribution<int> subjectDist(0, SUBJECTS - 1);
        uniform_int_distribution<int> slotDist(0, TOTAL_SLOTS - 1);

        int subject = subjectDist(rng);
        int newSlot = slotDist(rng);

        chromosome[subject] = newSlot;
    }
}

// Find the best chromosome
int findBest(vector<vector<int>>& population)
{
    int best = 0;

    for(int i = 1; i < POP_SIZE; i++)
    {
        if(calculateFitness(population[i]) >
           calculateFitness(population[best]))
        {
            best = i;
        }
    }

    return best;
}

// Display timetable
void displayTimetable(vector<int> chromosome)
{
    string slotNames[SLOTS] = {
        "Morning",
        "Afternoon",
        "Evening"
    };

    cout << "\n===== OPTIMIZED EXAMINATION TIMETABLE =====\n";

    for(int day = 0; day < DAYS; day++)
    {
        cout << "\nDay " << day + 1 << ":\n";

        for(int slot = 0; slot < SLOTS; slot++)
        {
            cout << slotNames[slot] << " : ";

            bool found = false;

            for(int sub = 0; sub < SUBJECTS; sub++)
            {
                if(chromosome[sub] == day * SLOTS + slot)
                {
                    cout << "Subject " << sub + 1 << " ";
                    found = true;
                }
            }

            if(!found)
                cout << "No Examination";

            cout << endl;
        }
    }
}

// Find a conflict-free timetable using backtracking
// This verifies the result when one exists.
bool solveCSP(int subject, vector<int>& timetable)
{
    if(subject == SUBJECTS)
        return true;

    for(int slot = 0; slot < TOTAL_SLOTS; slot++)
    {
        bool safe = true;

        for(int i = 0; i < subject; i++)
        {
            if(conflict[subject][i] == 1 &&
               timetable[i] == slot)
            {
                safe = false;
                break;
            }
        }

        if(safe)
        {
            timetable[subject] = slot;

            if(solveCSP(subject + 1, timetable))
                return true;

            timetable[subject] = -1;
        }
    }

    return false;
}

int main()
{
    cout << "===== EXAMINATION TIMETABLE USING GENETIC ALGORITHM =====\n";

    cout << "\nSubjects: 10";
    cout << "\nDays: 5";
    cout << "\nTime Slots per Day: 3";
    cout << "\nTotal Available Slots: 15\n";

    cout << "\nEnter the conflict matrix (10 x 10):\n";
    cout << "Enter 1 if two subjects have common students, otherwise 0.\n\n";

    for(int i = 0; i < SUBJECTS; i++)
    {
        for(int j = 0; j < SUBJECTS; j++)
        {
            cin >> conflict[i][j];

            if(conflict[i][j] != 0 && conflict[i][j] != 1)
            {
                cout << "Invalid input! Enter only 0 or 1.\n";
                return 0;
            }
        }
    }

    // Validate conflict matrix
    for(int i = 0; i < SUBJECTS; i++)
    {
        if(conflict[i][i] != 0)
        {
            cout << "Invalid matrix! Diagonal values must be zero.\n";
            return 0;
        }

        for(int j = i + 1; j < SUBJECTS; j++)
        {
            if(conflict[i][j] != conflict[j][i])
            {
                cout << "Invalid matrix! It must be symmetric.\n";
                return 0;
            }
        }
    }

    cout << "\n===== GENETIC ALGORITHM PARAMETERS =====\n";
    cout << "Population Size: " << POP_SIZE << endl;
    cout << "Generations: " << GENERATIONS << endl;
    cout << "Crossover Rate: " << CROSSOVER_RATE << endl;
    cout << "Mutation Rate: " << MUTATION_RATE << endl;

    cout << "\n===== GENETIC ALGORITHM OPERATORS =====\n";
    cout << "1. Chromosome: Timetable of 10 subjects\n";
    cout << "2. Initial Population: Random timetables\n";
    cout << "3. Fitness: 1000 - Number of Conflicts\n";
    cout << "4. Selection: Tournament Selection\n";
    cout << "5. Crossover: Uniform Crossover\n";
    cout << "6. Mutation: Random Slot Change\n";
    cout << "7. Elitism: Best timetable is preserved\n";

    // Create initial population
    vector<vector<int>> population = createPopulation();

    vector<int> bestTimetable;
    int bestFitness = -1;

    // Run genetic algorithm
    for(int gen = 0; gen < GENERATIONS; gen++)
    {
        vector<vector<int>> newPopulation;

        // Preserve the best chromosome
        int bestIndex = findBest(population);
        newPopulation.push_back(population[bestIndex]);

        while(newPopulation.size() < POP_SIZE)
        {
            int p1 = selection(population);
            int p2 = selection(population);

            vector<int> child1 = population[p1];
            vector<int> child2 = population[p2];

            uniform_real_distribution<double> prob(0.0, 1.0);

            if(prob(rng) < CROSSOVER_RATE)
            {
                child1 = crossover(population[p1], population[p2]);
                child2 = crossover(population[p2], population[p1]);
            }

            mutation(child1);
            mutation(child2);

            newPopulation.push_back(child1);

            if(newPopulation.size() < POP_SIZE)
                newPopulation.push_back(child2);
        }

        population = newPopulation;

        int currentBest = findBest(population);

        if(calculateFitness(population[currentBest]) > bestFitness)
        {
            bestFitness = calculateFitness(population[currentBest]);
            bestTimetable = population[currentBest];
        }

        if(bestFitness == 1000)
            break;
    }

    cout << "\n===== BEST RESULT FROM GENETIC ALGORITHM =====\n";

    cout << "Fitness Score: " << bestFitness << endl;
    cout << "Number of Conflicts: "
         << calculateConflicts(bestTimetable) << endl;

    displayTimetable(bestTimetable);

    // Verify whether a conflict-free timetable exists
    vector<int> exactTimetable(SUBJECTS, -1);

    cout << "\n===== CONFLICT-FREE TIMETABLE VERIFICATION =====\n";

    if(solveCSP(0, exactTimetable))
    {
        cout << "A conflict-free timetable exists.\n";
        cout << "Number of Conflicts: 0\n";
        cout << "Fitness Score: 1000\n";

        cout << "\n===== VERIFIED CONFLICT-FREE TIMETABLE =====\n";
        displayTimetable(exactTimetable);
    }
    else
    {
        cout << "No conflict-free timetable exists "
             << "with the given constraints.\n";

        cout << "The Genetic Algorithm result is displayed above.\n";
    }

    return 0;
}