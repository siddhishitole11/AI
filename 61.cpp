#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int COURSES = 5;
const int SLOTS = 4;
const int ROOMS = 3;

struct Course
{
    string name;
    string faculty;
    string group;
};

Course courses[COURSES] =
{
    {"AI", "Faculty A", "Group 1"},
    {"CN", "Faculty B", "Group 1"},
    {"DBMS", "Faculty A", "Group 2"},
    {"OS", "Faculty C", "Group 2"},
    {"ML", "Faculty B", "Group 3"}
};

int assignedSlot[COURSES];
int assignedRoom[COURSES];

// Check whether a course can be assigned to a slot and room
bool isSafe(int course, int slot, int room)
{
    for (int i = 0; i < course; i++)
    {
        if (assignedSlot[i] == slot)
        {
            // Same faculty cannot teach simultaneously
            if (courses[i].faculty == courses[course].faculty)
                return false;

            // Same student group cannot attend simultaneously
            if (courses[i].group == courses[course].group)
                return false;

            // Same classroom cannot be used simultaneously
            if (assignedRoom[i] == room)
                return false;
        }
    }

    return true;
}

// Backtracking function to generate the timetable
bool generateTimetable(int course)
{
    // All courses have been successfully scheduled
    if (course == COURSES)
        return true;

    // Try all available time slots
    for (int slot = 1; slot <= SLOTS; slot++)
    {
        // Try all available classrooms
        for (int room = 1; room <= ROOMS; room++)
        {
            if (isSafe(course, slot, room))
            {
                assignedSlot[course] = slot;
                assignedRoom[course] = room;

                // Schedule the next course
                if (generateTimetable(course + 1))
                    return true;

                // Backtrack if no valid assignment is found
                assignedSlot[course] = -1;
                assignedRoom[course] = -1;
            }
        }
    }

    return false;
}

int main()
{
    cout << "===== COLLEGE TIMETABLE GENERATION =====\n";

    // Initialize assignments
    for (int i = 0; i < COURSES; i++)
    {
        assignedSlot[i] = -1;
        assignedRoom[i] = -1;
    }

    cout << "\nCourses to be scheduled:\n";

    cout << "\nCourse\tFaculty\t\tStudent Group\n";

    for (int i = 0; i < COURSES; i++)
    {
        cout << courses[i].name << "\t"
             << courses[i].faculty << "\t"
             << courses[i].group << "\n";
    }

    // Generate timetable using backtracking
    if (generateTimetable(0))
    {
        cout << "\n========== VALID TIMETABLE ==========\n";

        for (int slot = 1; slot <= SLOTS; slot++)
        {
            cout << "\nTime Slot " << slot << ":\n";

            bool found = false;

            for (int i = 0; i < COURSES; i++)
            {
                if (assignedSlot[i] == slot)
                {
                    cout << "Room " << assignedRoom[i]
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
        cout << "Faculty conflicts : 0\n";
        cout << "Student group conflicts : 0\n";
        cout << "Classroom conflicts : 0\n";
    }
    else
    {
        cout << "\nNo valid timetable exists.\n";
    }

    return 0;
}