#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int N = 5;
const int SLOTS = 4;
const int ROOMS = 3;

struct Course
{
    string name;
    string faculty;
    string group;
};

Course courses[N] =
{
    {"AI", "Faculty A", "Group 1"},
    {"CN", "Faculty B", "Group 1"},
    {"DBMS", "Faculty A", "Group 2"},
    {"OS", "Faculty C", "Group 2"},
    {"ML", "Faculty B", "Group 3"}
};

int timeSlot[N];
int classroom[N];

// Check whether an assignment satisfies all constraints
bool isSafe(int course, int slot, int room)
{
    for (int i = 0; i < N; i++)
    {
        if (timeSlot[i] == slot)
        {
            // Faculty conflict
            if (courses[i].faculty == courses[course].faculty)
                return false;

            // Student group conflict
            if (courses[i].group == courses[course].group)
                return false;

            // Classroom conflict
            if (classroom[i] == room)
                return false;
        }
    }

    return true;
}

// Forward checking: verify that every remaining course
// has at least one possible slot and classroom.
bool forwardChecking(int nextCourse)
{
    for (int i = nextCourse; i < N; i++)
    {
        bool possible = false;

        for (int slot = 1; slot <= SLOTS; slot++)
        {
            for (int room = 1; room <= ROOMS; room++)
            {
                if (isSafe(i, slot, room))
                {
                    possible = true;
                    break;
                }
            }

            if (possible)
                break;
        }

        if (!possible)
            return false;
    }

    return true;
}

// CSP using backtracking
bool solveCSP(int course)
{
    // All courses have been assigned
    if (course == N)
        return true;

    // Try every possible time slot and classroom
    for (int slot = 1; slot <= SLOTS; slot++)
    {
        for (int room = 1; room <= ROOMS; room++)
        {
            if (isSafe(course, slot, room))
            {
                // Assign values to the variables
                timeSlot[course] = slot;
                classroom[course] = room;

                // Apply forward checking
                if (forwardChecking(course + 1))
                {
                    if (solveCSP(course + 1))
                        return true;
                }

                // Backtrack
                timeSlot[course] = -1;
                classroom[course] = -1;
            }
        }
    }

    return false;
}

int main()
{
    cout << "===== COLLEGE TIMETABLE USING CSP =====\n";

    // Initially, no course is assigned
    for (int i = 0; i < N; i++)
    {
        timeSlot[i] = -1;
        classroom[i] = -1;
    }

    cout << "\nCourse Details:\n";
    cout << "Course\tFaculty\t\tStudent Group\n";

    for (int i = 0; i < N; i++)
    {
        cout << courses[i].name << "\t"
             << courses[i].faculty << "\t"
             << courses[i].group << "\n";
    }

    // Generate timetable
    if (solveCSP(0))
    {
        cout << "\n========== VALID TIMETABLE ==========\n";

        for (int slot = 1; slot <= SLOTS; slot++)
        {
            cout << "\nTime Slot " << slot << ":\n";

            bool found = false;

            for (int i = 0; i < N; i++)
            {
                if (timeSlot[i] == slot)
                {
                    cout << "Room " << classroom[i]
                         << " : " << courses[i].name
                         << " | " << courses[i].faculty
                         << " | " << courses[i].group << "\n";

                    found = true;
                }
            }

            if (!found)
                cout << "No course scheduled\n";
        }

        cout << "\nAll courses scheduled successfully!\n";
        cout << "Faculty conflicts      : 0\n";
        cout << "Student group conflicts: 0\n";
        cout << "Classroom conflicts    : 0\n";
    }
    else
    {
        cout << "\nNo valid timetable exists.\n";
    }

    return 0;
}