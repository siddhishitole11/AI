#include <iostream>
#include <vector>
#include <string>
using namespace std;

string subjects[5] = {
    "Artificial Intelligence",
    "Computer Networks",
    "DBMS",
    "Operating Systems",
    "Machine Learning"
};

int totalSlots = 12;
int timetable[5];
bool conflict[5][5] = {false};

// Display all subjects
void displaySubjects()
{
    cout << "\nAvailable Subjects:\n";

    for (int i = 0; i < 5; i++)
    {
        cout << i + 1 << ". " << subjects[i] << "\n";
    }
}

// Create conflicts based on student enrollment
void createConflicts()
{
    int students;

    cout << "\nEnter number of students: ";
    cin >> students;

    for (int i = 0; i < students; i++)
    {
        int count;

        cout << "\nEnter number of subjects selected by Student "
             << i + 1 << ": ";
        cin >> count;

        if (count < 1 || count > 5)
        {
            cout << "Invalid number of subjects!\n";
            i--;
            continue;
        }

        int selected[5];

        cout << "Enter subject numbers (1-5):\n";

        for (int j = 0; j < count; j++)
        {
            cin >> selected[j];

            while (selected[j] < 1 || selected[j] > 5)
            {
                cout << "Invalid subject number! Enter again: ";
                cin >> selected[j];
            }
        }

        // Subjects selected by the same student cannot
        // have examinations in the same time slot.
        for (int j = 0; j < count; j++)
        {
            for (int k = j + 1; k < count; k++)
            {
                if (selected[j] != selected[k])
                {
                    conflict[selected[j] - 1][selected[k] - 1] = true;
                    conflict[selected[k] - 1][selected[j] - 1] = true;
                }
            }
        }
    }
}

// Check whether a slot can be assigned to a subject
bool isSafe(int subject, int slot)
{
    for (int i = 0; i < 5; i++)
    {
        if (conflict[subject][i] && timetable[i] == slot)
        {
            return false;
        }
    }

    return true;
}

// Select the unassigned subject with minimum legal slots
int selectSubject()
{
    int selected = -1;
    int minValues = totalSlots + 1;
    int maxDegree = -1;

    for (int i = 0; i < 5; i++)
    {
        if (timetable[i] == -1)
        {
            int count = 0;
            int degree = 0;

            for (int slot = 0; slot < totalSlots; slot++)
            {
                if (isSafe(i, slot))
                    count++;
            }

            if (count == 0)
                return i;

            for (int j = 0; j < 5; j++)
            {
                if (conflict[i][j] && timetable[j] == -1)
                    degree++;
            }

            if (count < minValues ||
                (count == minValues && degree > maxDegree))
            {
                minValues = count;
                maxDegree = degree;
                selected = i;
            }
        }
    }

    return selected;
}

// Backtracking algorithm to solve CSP
bool solveCSP(int assigned)
{
    if (assigned == 5)
        return true;

    int subject = selectSubject();

    if (subject == -1)
        return false;

    for (int slot = 0; slot < totalSlots; slot++)
    {
        if (isSafe(subject, slot))
        {
            timetable[subject] = slot;

            if (solveCSP(assigned + 1))
                return true;

            // Backtrack if the assignment fails
            timetable[subject] = -1;
        }
    }

    return false;
}

// Display the final examination timetable

void displayTimetable()
{
    cout << "\n========== EXAMINATION TIMETABLE ==========\n";

    for (int day = 0; day < 3; day++)
    {
        cout << "\nDay " << day + 1 << ":\n";

        for (int slot = 0; slot < 4; slot++)
        {
            cout << "Slot " << slot + 1 << ": ";

            bool found = false;

            for (int i = 0; i < 5; i++)
            {
                if (timetable[i] == day * 4 + slot)
                {
                    if (found)
                        cout << ", ";

                    cout << subjects[i];
                    found = true;
                }
            }

            if (!found)
                cout << "No Examination";

            cout << "\n";
        }
    }
}


int main()
{
    cout << "===== CSP: EXAMINATION TIMETABLE SCHEDULING =====\n";

    displaySubjects();

    // Initially, all subjects are unassigned
    for (int i = 0; i < 5; i++)
    {
        timetable[i] = -1;
    }

    // Read student enrollment details
    createConflicts();

    cout << "\nStarting CSP Backtracking Search...\n";

    if (solveCSP(0))
    {
        cout << "\nTimetable generated successfully!\n";
        displayTimetable();
    }
    else
    {
        cout << "\nNo valid timetable is possible!\n";
    }

    return 0;
}