#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

const int V = 5;
const int L = 10;

string vehicleName[V] = {
    "Vehicle 1", "Vehicle 2", "Vehicle 3",
    "Vehicle 4", "Vehicle 5"
};

int capacity[V];
int loadUsed[V] = {0};

int weight[L];
int earliest[L], latest[L];

int arrival[V][L];

vector<int> domains[L];

int assignment[L];
bool assigned[L] = {false};

// Create domains for each delivery location
void createDomains()
{
    for (int i = 0; i < L; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (arrival[j][i] >= earliest[i] &&
                arrival[j][i] <= latest[i])
            {
                domains[i].push_back(j);
            }
        }
    }
}

// Check whether a vehicle can be assigned to a location
bool isSafe(int location, int vehicle)
{
    // Check vehicle capacity
    if (loadUsed[vehicle] + weight[location] >
        capacity[vehicle])
    {
        return false;
    }

    // Check delivery time restriction
    if (arrival[vehicle][location] < earliest[location] ||
        arrival[vehicle][location] > latest[location])
    {
        return false;
    }

    return true;
}

// Select location having minimum valid vehicle choices
int selectLocation()
{
    int selected = -1;
    int minValues = INT_MAX;

    for (int i = 0; i < L; i++)
    {
        if (!assigned[i])
        {
            int count = 0;

            for (int j = 0; j < domains[i].size(); j++)
            {
                int v = domains[i][j];

                if (isSafe(i, v))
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
    if (count == L)
    {
        return true;
    }

    int location = selectLocation();

    if (location == -1)
    {
        return false;
    }

    for (int i = 0; i < domains[location].size(); i++)
    {
        int vehicle = domains[location][i];

        if (isSafe(location, vehicle))
        {
            assignment[location] = vehicle;
            assigned[location] = true;

            loadUsed[vehicle] += weight[location];

            if (solveCSP(count + 1))
            {
                return true;
            }

            // Backtracking
            loadUsed[vehicle] -= weight[location];

            assigned[location] = false;
            assignment[location] = -1;
        }
    }

    return false;
}

// Display constraints and domains
void displayConstraints()
{
    cout << "\n===== CONSTRAINTS USED =====" << endl;

    cout << "\n1. Vehicle Capacity Constraint:";
    cout << "\n   Total delivery weight must not exceed";
    cout << "\n   the vehicle's maximum capacity.";

    cout << "\n\n2. Delivery Time Constraint:";
    cout << "\n   Vehicle arrival time must be within";
    cout << "\n   the allowed time window of the location.";

    cout << "\n\n3. Assignment Constraint:";
    cout << "\n   Every delivery location must be assigned";
    cout << "\n   to exactly one vehicle.";

    cout << "\n\n4. Domain Constraint:";
    cout << "\n   A location can only be assigned to a";
    cout << "\n   vehicle that satisfies its time restriction.";

    cout << "\n\n===== VARIABLES AND DOMAINS =====" << endl;

    for (int i = 0; i < L; i++)
    {
        cout << "\nLocation " << i + 1
             << " (Weight: " << weight[i]
             << ", Time: " << earliest[i]
             << "-" << latest[i] << ")" << endl;

        cout << "Possible Vehicles: ";

        if (domains[i].empty())
        {
            cout << "None";
        }

        for (int j = 0; j < domains[i].size(); j++)
        {
            int v = domains[i][j];

            cout << vehicleName[v]
                 << " (Arrival: " << arrival[v][i] << ") ";

        }

        cout << endl;
    }
}

// Display final delivery assignment
void displaySchedule()
{
    cout << "\n===== FINAL DELIVERY ASSIGNMENT =====" << endl;

    cout << "\nLocation\tVehicle\t\tWeight\tArrival Time" << endl;

    for (int i = 0; i < L; i++)
    {
        int v = assignment[i];

        cout << "L" << i + 1 << "\t\t"
             << vehicleName[v] << "\t"
             << weight[i] << "\t"
             << arrival[v][i] << ":00" << endl;
    }

    cout << "\n===== VEHICLE CAPACITY DETAILS =====" << endl;

    for (int i = 0; i < V; i++)
    {
        cout << vehicleName[i] << " : "
             << loadUsed[i] << " / "
             << capacity[i] << " kg used" << endl;
    }
}

int main()
{
    cout << "===== CSP: DELIVERY ASSIGNMENT SYSTEM =====" << endl;

    // Input vehicle capacities
    cout << "\nEnter capacity of 5 vehicles (in kg):" << endl;

    for (int i = 0; i < V; i++)
    {
        cout << vehicleName[i] << ": ";
        cin >> capacity[i];

        if (capacity[i] <= 0)
        {
            cout << "Invalid vehicle capacity!" << endl;
            return 0;
        }
    }

    // Input delivery location details
    cout << "\nEnter details of 10 delivery locations:" << endl;

    for (int i = 0; i < L; i++)
    {
        cout << "\nLocation " << i + 1 << endl;

        cout << "Enter delivery weight (kg): ";
        cin >> weight[i];

        cout << "Enter earliest delivery time (0-23): ";
        cin >> earliest[i];

        cout << "Enter latest delivery time (0-23): ";
        cin >> latest[i];

        if (weight[i] <= 0 ||
            earliest[i] < 0 || earliest[i] > 23 ||
            latest[i] < 0 || latest[i] > 23 ||
            earliest[i] > latest[i])
        {
            cout << "Invalid delivery details!" << endl;
            return 0;
        }
    }

    // Input estimated arrival times
    cout << "\nEnter arrival time of each vehicle";
    cout << "\nfor every delivery location (0-23):" << endl;

    for (int i = 0; i < V; i++)
    {
        cout << "\n" << vehicleName[i] << ":" << endl;

        for (int j = 0; j < L; j++)
        {
            cout << "Location " << j + 1 << ": ";
            cin >> arrival[i][j];

            if (arrival[i][j] < 0 || arrival[i][j] > 23)
            {
                cout << "Invalid arrival time!" << endl;
                return 0;
            }
        }
    }

    // Initially, no location is assigned
    for (int i = 0; i < L; i++)
    {
        assignment[i] = -1;
    }

    createDomains();

    displayConstraints();

    cout << "\nSearching for valid delivery assignments..." << endl;

    if (solveCSP(0))
    {
        cout << "\nValid delivery assignment found!" << endl;

        displaySchedule();
    }
    else
    {
        cout << "\nNo valid delivery assignment is possible!" << endl;

        cout << "Vehicle capacity or delivery time constraints";
        cout << " cannot be satisfied." << endl;
    }

    return 0;
}