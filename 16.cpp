#include <iostream>
#include <vector>
#include <string>
using namespace std;

string shifts[3] = {
    "Morning",
    "Afternoon",
    "Night"
};

vector<vector<bool>> availability;
vector<int> schedule;
int minStaff[3];
int shiftCount[3] = {0, 0, 0};
int n;

// Display available shifts
void displayShifts()
{
    cout << "\nAvailable Shifts:\n";

    for (int i = 0; i < 3; i++)
    {
        cout << i + 1 << ". " << shifts[i] << "\n";
    }
}

// Check whether minimum staffing can still be achieved
bool canComplete()
{
    for (int s = 0; s < 3; s++)
    {
        int possible = shiftCount[s];

        for (int i = 0; i < n; i++)
        {
            if (schedule[i] == -1 && availability[i][s])
            {
                possible++;
            }
        }

        if (possible < minStaff[s])
            return false;
    }

    return true;
}

// Select employee having minimum available shifts (MRV)
int selectEmployee()
{
    int selected = -1;
    int minValues = 4;

    for (int i = 0; i < n; i++)
    {
        if (schedule[i] == -1)
        {
            int count = 0;

            for (int j = 0; j < 3; j++)
            {
                if (availability[i][j])
                    count++;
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

// CSP Backtracking algorithm
bool solveCSP(int assigned)
{
    if (assigned == n)
    {
        for (int i = 0; i < 3; i++)
        {
            if (shiftCount[i] < minStaff[i])
                return false;
        }

        return true;
    }

    int employee = selectEmployee();

    if (employee == -1)
        return false;

    // Try shifts with higher staffing requirements first
    int order[3] = {0, 1, 2};

    for (int i = 0; i < 3; i++)
    {
        for (int j = i + 1; j < 3; j++)
        {
            int need1 = minStaff[order[i]] - shiftCount[order[i]];
            int need2 = minStaff[order[j]] - shiftCount[order[j]];

            if (need2 > need1)
            {
                swap(order[i], order[j]);
            }
        }
    }

    for (int i = 0; i < 3; i++)
    {
        int shift = order[i];

        if (availability[employee][shift])
        {
            schedule[employee] = shift;
            shiftCount[shift]++;

            if (canComplete() && solveCSP(assigned + 1))
                return true;

            // Backtracking
            schedule[employee] = -1;
            shiftCount[shift]--;
        }
    }

    return false;
}

// Display final employee schedule
void displaySchedule()
{
    cout << "\n========== FINAL SHIFT SCHEDULE ==========\n";

    for (int s = 0; s < 3; s++)
    {
        cout << "\n" << shifts[s] << " Shift:\n";

        for (int i = 0; i < n; i++)
        {
            if (schedule[i] == s)
            {
                cout << "Employee " << i + 1 << "\n";
            }
        }

        cout << "Total Employees: " << shiftCount[s] << "\n";
        cout << "Minimum Required: " << minStaff[s] << "\n";
    }
}

int main()
{
    cout << "===== CSP: EMPLOYEE SHIFT SCHEDULING SYSTEM =====\n";

    displayShifts();

    cout << "\nEnter number of employees: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of employees!\n";
        return 0;
    }

    availability.resize(n, vector<bool>(3, false));
    schedule.resize(n, -1);

    // Read employee availability
    cout << "\nEnter employee availability (Y/N):\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nEmployee " << i + 1 << ":\n";

        for (int j = 0; j < 3; j++)
        {
            char choice;

            cout << shifts[j] << ": ";
            cin >> choice;

            while (choice != 'Y' && choice != 'y' &&
                   choice != 'N' && choice != 'n')
            {
                cout << "Enter Y or N: ";
                cin >> choice;
            }

            if (choice == 'Y' || choice == 'y')
                availability[i][j] = true;
        }
    }

    // Read minimum staff required
    cout << "\nEnter minimum staff required for each shift:\n";

    for (int i = 0; i < 3; i++)
    {
        cout << shifts[i] << ": ";
        cin >> minStaff[i];

        if (minStaff[i] < 0 || minStaff[i] > n)
        {
            cout << "Invalid minimum staff requirement!\n";
            return 0;
        }
    }

    cout << "\nStarting CSP Backtracking Search...\n";

    if (solveCSP(0))
    {
        cout << "\nEmployee shift schedule generated successfully!\n";
        displaySchedule();
    }
    else
    {
        cout << "\nNo valid employee shift schedule is possible!\n";
    }

    return 0;
}