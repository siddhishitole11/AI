#include <iostream>
#include <string>
using namespace std;

string courses[6] = {
    "Artificial Intelligence",
    "Computer Networks",
    "DBMS",
    "Operating Systems",
    "Machine Learning",
    "Data Structures"
};

int capacity[5];
int strength[6];
int allocation[6];

bool used[5] = {false};

// Display available courses
void displayCourses()
{
    cout << "\nAvailable Courses:\n";

    for (int i = 0; i < 6; i++)
    {
        cout << i + 1 << ". " << courses[i] << "\n";
    }
}

// Select the course having minimum available classrooms (MRV)
int selectCourse()
{
    int selected = -1;
    int minValues = 6;

    for (int i = 0; i < 6; i++)
    {
        if (allocation[i] == -1)
        {
            int count = 0;

            for (int j = 0; j < 5; j++)
            {
                if (!used[j] && capacity[j] >= strength[i])
                {
                    count++;
                }
            }

            if (count < minValues)
            {
                minValues = count;
                selected = i;
            }
        }
    }

    return selected;
}

// Check whether a classroom can be assigned
bool isSafe(int course, int room)
{
    if (used[room])
        return false;

    if (capacity[room] < strength[course])
        return false;

    return true;
}

// CSP Backtracking algorithm
bool solveCSP(int assigned)
{
    if (assigned == 6)
        return true;

    int course = selectCourse();

    if (course == -1)
        return false;

    for (int room = 0; room < 5; room++)
    {
        if (isSafe(course, room))
        {
            allocation[course] = room;
            used[room] = true;

            if (solveCSP(assigned + 1))
                return true;

            // Backtracking
            allocation[course] = -1;
            used[room] = false;
        }
    }

    return false;
}

// Display final classroom allocation
void displayAllocation()
{
    cout << "\n========== CLASSROOM ALLOCATION ==========\n";

    for (int i = 0; i < 6; i++)
    {
        cout << courses[i] << " -> Classroom "
             << allocation[i] + 1
             << " (Capacity: " << capacity[allocation[i]] << ")\n";
    }
}

int main()
{
    cout << "===== CSP: CLASSROOM ALLOCATION SYSTEM =====\n";

    displayCourses();

    // Read classroom capacities
    cout << "\nEnter capacity of 5 classrooms:\n";

    for (int i = 0; i < 5; i++)
    {
        cout << "Classroom " << i + 1 << ": ";
        cin >> capacity[i];
    }

    // Read student strength of each course
    cout << "\nEnter student strength for each course:\n";

    for (int i = 0; i < 6; i++)
    {
        cout << courses[i] << ": ";
        cin >> strength[i];
    }

    // Initially, all courses are unassigned
    for (int i = 0; i < 6; i++)
    {
        allocation[i] = -1;
    }

    cout << "\nStarting CSP Backtracking Search...\n";

    if (solveCSP(0))
    {
        cout << "\nClassroom allocation generated successfully!\n";
        displayAllocation();
    }
    else
    {
        cout << "\nNo valid classroom allocation is possible!\n";
    }

    return 0;
}