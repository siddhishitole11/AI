#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

struct Flight
{
    string name;
    int start, end;
};

struct Crew
{
    string name;
    char type;
    int maxDuty;
    vector<bool> qualified;
    vector<bool> available;
};

struct Assignment
{
    int pilot;
    int cabin1;
    int cabin2;
};

int n, m;

vector<Flight> flights;
vector<Crew> crew;

vector<vector<Assignment>> domains;

vector<int> schedule;
vector<int> dutyUsed;
vector<bool> assigned;

// Check whether two flights overlap
bool overlap(int f1, int f2)
{
    return flights[f1].start < flights[f2].end &&
           flights[f2].start < flights[f1].end;
}

// Create eligible crew combinations for every flight
void createDomains()
{
    domains.resize(n);

    for (int f = 0; f < n; f++)
    {
        for (int p = 0; p < m; p++)
        {
            if (crew[p].type != 'P' ||
                !crew[p].qualified[f] ||
                !crew[p].available[f] ||
                flights[f].end - flights[f].start > crew[p].maxDuty)
            {
                continue;
            }

            for (int c1 = 0; c1 < m; c1++)
            {
                if (crew[c1].type != 'C' ||
                    !crew[c1].qualified[f] ||
                    !crew[c1].available[f] ||
                    flights[f].end - flights[f].start > crew[c1].maxDuty)
                {
                    continue;
                }

                for (int c2 = c1 + 1; c2 < m; c2++)
                {
                    if (crew[c2].type == 'C' &&
                        crew[c2].qualified[f] &&
                        crew[c2].available[f] &&
                        flights[f].end - flights[f].start <= crew[c2].maxDuty)
                    {
                        Assignment a;
                        a.pilot = p;
                        a.cabin1 = c1;
                        a.cabin2 = c2;

                        domains[f].push_back(a);
                    }
                }
            }
        }
    }
}

// Check whether a crew combination can be assigned to a flight
bool isSafe(int f, Assignment a)
{
    int members[3] = {a.pilot, a.cabin1, a.cabin2};
    int duration = flights[f].end - flights[f].start;

    for (int i = 0; i < 3; i++)
    {
        if (dutyUsed[members[i]] + duration > crew[members[i]].maxDuty)
        {
            return false;
        }
    }

    // Check overlapping flights
    for (int i = 0; i < n; i++)
    {
        if (assigned[i] && overlap(f, i))
        {
            Assignment old = domains[i][schedule[i]];

            int oldMembers[3] = {
                old.pilot, old.cabin1, old.cabin2
            };

            for (int j = 0; j < 3; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    if (members[j] == oldMembers[k])
                    {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// Select the unassigned flight with the smallest valid domain
int selectFlight()
{
    int selected = -1;
    int minValues = INT_MAX;

    for (int i = 0; i < n; i++)
    {
        if (!assigned[i])
        {
            int count = 0;

            for (int j = 0; j < domains[i].size(); j++)
            {
                if (isSafe(i, domains[i][j]))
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

// CSP using Backtracking
bool solveCSP(int count)
{
    if (count == n)
    {
        return true;
    }

    int f = selectFlight();

    if (f == -1)
    {
        return false;
    }

    for (int i = 0; i < domains[f].size(); i++)
    {
        Assignment a = domains[f][i];

        if (isSafe(f, a))
        {
            int members[3] = {a.pilot, a.cabin1, a.cabin2};
            int duration = flights[f].end - flights[f].start;

            assigned[f] = true;
            schedule[f] = i;

            for (int j = 0; j < 3; j++)
            {
                dutyUsed[members[j]] += duration;
            }

            if (solveCSP(count + 1))
            {
                return true;
            }

            // Backtracking
            for (int j = 0; j < 3; j++)
            {
                dutyUsed[members[j]] -= duration;
            }

            assigned[f] = false;
            schedule[f] = -1;
        }
    }

    return false;
}

// Display all constraints and domains
void displayConstraints()
{
    cout << "\n===== CONSTRAINTS USED =====" << endl;

    cout << "\n1. Qualification Constraint:";
    cout << "\n   Pilot and cabin crew must be qualified for the flight.";

    cout << "\n\n2. Availability Constraint:";
    cout << "\n   Crew members must be available for the assigned flight.";

    cout << "\n\n3. Overlapping Flight Constraint:";
    cout << "\n   A crew member cannot work on two overlapping flights.";

    cout << "\n\n4. Duty Hour Constraint:";
    cout << "\n   Total assigned duty hours must not exceed maximum duty hours.";

    cout << "\n\n5. Crew Requirement Constraint:";
    cout << "\n   Each flight requires 1 pilot and 2 cabin crew members.";

    cout << "\n\n===== ELIGIBLE CREW DOMAINS =====" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "\n" << flights[i].name
             << " : " << domains[i].size()
             << " eligible combinations" << endl;

        for (int j = 0; j < domains[i].size(); j++)
        {
            Assignment a = domains[i][j];

            cout << "  " << crew[a.pilot].name << " + "
                 << crew[a.cabin1].name << " + "
                 << crew[a.cabin2].name << endl;
        }
    }
}

// Display final crew assignment
void displaySchedule()
{
    cout << "\n===== FINAL AIRLINE CREW SCHEDULE =====" << endl;

    for (int i = 0; i < n; i++)
    {
        Assignment a = domains[i][schedule[i]];

        cout << "\nFlight: " << flights[i].name << endl;

        cout << "Time: " << flights[i].start
             << ":00 - " << flights[i].end << ":00" << endl;

        cout << "Pilot: " << crew[a.pilot].name << endl;

        cout << "Cabin Crew: "
             << crew[a.cabin1].name << ", "
             << crew[a.cabin2].name << endl;
    }

    cout << "\n===== TOTAL DUTY HOURS =====" << endl;

    for (int i = 0; i < m; i++)
    {
        if (dutyUsed[i] > 0)
        {
            cout << crew[i].name << " : "
                 << dutyUsed[i] << " / "
                 << crew[i].maxDuty << " hours" << endl;
        }
    }
}

int main()
{
    cout << "===== CSP: AIRLINE CREW ASSIGNMENT =====" << endl;

    cout << "\nEnter number of flights: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of flights!" << endl;
        return 0;
    }

    flights.resize(n);

    cout << "\nEnter flight details:" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "\nFlight " << i + 1 << " name: ";
        cin >> flights[i].name;

        cout << "Start hour (0-23): ";
        cin >> flights[i].start;

        cout << "End hour (1-24): ";
        cin >> flights[i].end;

        if (flights[i].start < 0 || flights[i].start >= 24 ||
            flights[i].end <= flights[i].start ||
            flights[i].end > 24)
        {
            cout << "Invalid flight timing!" << endl;
            return 0;
        }
    }

    cout << "\nEnter total number of crew members: ";
    cin >> m;

    if (m < 3)
    {
        cout << "At least 3 crew members are required!" << endl;
        return 0;
    }

    crew.resize(m);

    cout << "\nEnter crew details:" << endl;

    for (int i = 0; i < m; i++)
    {
        cout << "\nCrew " << i + 1 << " name: ";
        cin >> crew[i].name;

        cout << "Crew type (P = Pilot, C = Cabin): ";
        cin >> crew[i].type;

        if (crew[i].type != 'P' && crew[i].type != 'C')
        {
            cout << "Invalid crew type!" << endl;
            return 0;
        }

        cout << "Maximum duty hours: ";
        cin >> crew[i].maxDuty;

        if (crew[i].maxDuty < 0 || crew[i].maxDuty > 24)
        {
            cout << "Invalid maximum duty hours!" << endl;
            return 0;
        }

        crew[i].qualified.resize(n);
        crew[i].available.resize(n);

        for (int j = 0; j < n; j++)
        {
            char q, a;

            cout << "Qualified for " << flights[j].name
                 << " (Y/N): ";
            cin >> q;

            cout << "Available for " << flights[j].name
                 << " (Y/N): ";
            cin >> a;

            if ((q != 'Y' && q != 'y' && q != 'N' && q != 'n') ||
                (a != 'Y' && a != 'y' && a != 'N' && a != 'n'))
            {
                cout << "Invalid input! Enter Y or N." << endl;
                return 0;
            }

            crew[i].qualified[j] = (q == 'Y' || q == 'y');
            crew[i].available[j] = (a == 'Y' || a == 'y');
        }
    }

    domains.resize(n);

    createDomains();

    displayConstraints();

    schedule.resize(n, -1);
    assigned.resize(n, false);
    dutyUsed.resize(m, 0);

    bool result = solveCSP(0);

    if (result)
    {
        cout << "\nValid crew assignment found!" << endl;
        displaySchedule();
    }
    else
    {
        cout << "\nNo valid crew assignment is possible!" << endl;
        cout << "All flight and crew constraints cannot be satisfied." << endl;
    }

    return 0;
}