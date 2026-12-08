#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

struct Operation
{
    int job;
    int opNo;
    int machine;
    int time;
    int start;
    int previous;
};

vector<Operation> operations;

int jobs, machines;
int totalOperations = 0;
int horizon = 0;

// Check whether two operations overlap on the same machine
bool isSafe(int id, int start)
{
    int end = start + operations[id].time;

    // Check previous operation of the same job
    int prev = operations[id].previous;

    if (prev != -1)
    {
        int prevEnd = operations[prev].start +
                      operations[prev].time;

        if (start < prevEnd)
        {
            return false;
        }
    }

    // Check machine availability
    for (int i = 0; i < totalOperations; i++)
    {
        if (operations[i].start != -1 &&
            operations[i].machine == operations[id].machine)
        {
            int otherStart = operations[i].start;
            int otherEnd = otherStart + operations[i].time;

            if (start < otherEnd && otherStart < end)
            {
                return false;
            }
        }
    }

    return true;
}

// Select an unassigned operation using MRV
int selectOperation()
{
    int selected = -1;
    int minDomain = INT_MAX;

    for (int i = 0; i < totalOperations; i++)
    {
        if (operations[i].start == -1)
        {
            int earliest = 0;

            // Check precedence constraint
            int prev = operations[i].previous;

            if (prev != -1)
            {
                if (operations[prev].start == -1)
                {
                    continue;
                }

                earliest = operations[prev].start +
                           operations[prev].time;
            }

            int count = 0;

            // Count currently valid starting times
            for (int t = earliest;
                 t <= horizon - operations[i].time; t++)
            {
                if (isSafe(i, t))
                {
                    count++;
                }
            }

            if (count < minDomain)
            {
                minDomain = count;
                selected = i;
            }
        }
    }

    return selected;
}

// CSP using Backtracking
bool solveCSP(int assigned)
{
    if (assigned == totalOperations)
    {
        return true;
    }

    int id = selectOperation();

    if (id == -1)
    {
        return false;
    }

    int earliest = 0;
    int prev = operations[id].previous;

    if (prev != -1)
    {
        earliest = operations[prev].start +
                   operations[prev].time;
    }

    // Try all possible starting times
    for (int t = earliest;
         t <= horizon - operations[id].time; t++)
    {
        if (isSafe(id, t))
        {
            operations[id].start = t;

            if (solveCSP(assigned + 1))
            {
                return true;
            }

            // Backtracking
            operations[id].start = -1;
        }
    }

    return false;
}

// Display the constraints used in the problem
void displayConstraints()
{
    cout << "\n===== CONSTRAINTS USED =====" << endl;

    cout << "\n1. Machine Constraint:";
    cout << "\n   Two operations cannot use the same machine at the same time.";

    cout << "\n\n2. Precedence Constraint:";
    cout << "\n   An operation can start only after its previous";
    cout << "\n   operation in the same job is completed.";

    cout << "\n\n3. Processing Time Constraint:";
    cout << "\n   Every operation must occupy its machine for";
    cout << "\n   its complete processing time.";

    cout << "\n\n4. Starting Time Domain:";
    cout << "\n   Each operation must start within its possible";
    cout << "\n   starting time domain.";

    cout << "\n\n5. Job Completion Constraint:";
    cout << "\n   Every operation of every job must be scheduled.";

    cout << "\n\n===== VARIABLES AND DOMAINS =====" << endl;

    for (int i = 0; i < totalOperations; i++)
    {
        cout << "J" << operations[i].job
             << "O" << operations[i].opNo
             << " -> Machine " << operations[i].machine
             << ", Processing Time: " << operations[i].time
             << ", Domain: [0, "
             << horizon - operations[i].time << "]"
             << endl;
    }
}

// Display final schedule in starting-time order
void displaySchedule()
{
    vector<int> order;

    for (int i = 0; i < totalOperations; i++)
    {
        order.push_back(i);
    }

    sort(order.begin(), order.end(),
         [](int a, int b)
         {
             return operations[a].start <
                    operations[b].start;
         });

    cout << "\n===== FINAL JOB SCHEDULE =====" << endl;

    cout << "\nJob\tOperation\tMachine\tStart\tEnd" << endl;

    for (int i = 0; i < order.size(); i++)
    {
        int id = order[i];

        cout << "J" << operations[id].job
             << "\tO" << operations[id].opNo
             << "\t\tM" << operations[id].machine
             << "\t" << operations[id].start
             << "\t"
             << operations[id].start + operations[id].time
             << endl;
    }

    cout << "\n===== MACHINE-WISE SCHEDULE =====" << endl;

    for (int m = 1; m <= machines; m++)
    {
        cout << "\nMachine " << m << ":" << endl;

        for (int i = 0; i < order.size(); i++)
        {
            int id = order[i];

            if (operations[id].machine == m)
            {
                cout << "J" << operations[id].job
                     << "O" << operations[id].opNo
                     << " : " << operations[id].start
                     << " - "
                     << operations[id].start +
                        operations[id].time
                     << endl;
            }
        }
    }
}

int main()
{
    cout << "===== CSP: JOB SCHEDULING SYSTEM =====" << endl;

    cout << "\nEnter number of jobs: ";
    cin >> jobs;

    cout << "Enter number of machines: ";
    cin >> machines;

    if (jobs <= 0 || machines <= 0)
    {
        cout << "Invalid number of jobs or machines!" << endl;
        return 0;
    }

    for (int i = 0; i < jobs; i++)
    {
        int count;

        cout << "\nEnter number of operations for Job "
             << i + 1 << ": ";
        cin >> count;

        if (count <= 0)
        {
            cout << "Invalid number of operations!" << endl;
            return 0;
        }

        int previous = -1;

        for (int j = 0; j < count; j++)
        {
            Operation op;

            op.job = i + 1;
            op.opNo = j + 1;
            op.start = -1;
            op.previous = previous;

            cout << "\nJob " << i + 1
                 << " Operation " << j + 1 << endl;

            cout << "Enter machine number (1 to "
                 << machines << "): ";
            cin >> op.machine;

            cout << "Enter processing time: ";
            cin >> op.time;

            if (op.machine < 1 || op.machine > machines ||
                op.time <= 0)
            {
                cout << "Invalid machine number or processing time!"
                     << endl;
                return 0;
            }

            operations.push_back(op);

            previous = totalOperations;
            totalOperations++;

            horizon += op.time;
        }
    }

    displayConstraints();

    cout << "\nSearching for a valid schedule..." << endl;

    if (solveCSP(0))
    {
        cout << "\nValid schedule found!" << endl;
        displaySchedule();
    }
    else
    {
        cout << "\nNo valid schedule is possible!" << endl;
    }

    return 0;
}