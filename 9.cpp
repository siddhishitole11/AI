#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;

stack<string> goalStack;
vector<string> actions;

// Current state of the warehouse
bool robotAtA = true;
bool robotAtLoading = false;
bool robotAtVehicle = false;

bool packageAtA = true;
bool packageAtLoading = false;
bool packageOnVehicle = false;
bool packagePicked = false;

// Function to display all actions with preconditions and postconditions
void displayActions()
{
    cout << "\n\n========== ACTIONS WITH PRECONDITIONS AND POSTCONDITIONS ==========";

    cout << "\n\n1. PickPackage";
    cout << "\n   Preconditions: RobotAtA, PackageAtA";
    cout << "\n   Postconditions: PackagePicked, NOT PackageAtA";

    cout << "\n\n2. MoveToLoading";
    cout << "\n   Preconditions: RobotAtA";
    cout << "\n   Postconditions: RobotAtLoading, NOT RobotAtA";

    cout << "\n\n3. MoveToVehicle";
    cout << "\n   Preconditions: RobotAtLoading";
    cout << "\n   Postconditions: RobotAtVehicle, NOT RobotAtLoading";

    cout << "\n\n4. PlacePackage";
    cout << "\n   Preconditions: RobotAtVehicle, PackagePicked";
    cout << "\n   Postconditions: PackageOnVehicle, NOT PackagePicked";

    cout << "\n\n==============================================================\n";
}

// Function to display current warehouse state
void displayState()
{
    cout << "\nCurrent Warehouse State:";
    cout << "\nRobot at Storage Area A: " << (robotAtA ? "Yes" : "No");
    cout << "\nRobot at Loading Area: " << (robotAtLoading ? "Yes" : "No");
    cout << "\nRobot at Delivery Vehicle: " << (robotAtVehicle ? "Yes" : "No");

    cout << "\nPackage at Storage Area A: " << (packageAtA ? "Yes" : "No");
    cout << "\nPackage Picked: " << (packagePicked ? "Yes" : "No");
    cout << "\nPackage on Delivery Vehicle: " << (packageOnVehicle ? "Yes" : "No");
}

// Function to display Goal Stack
void displayStack()
{
    stack<string> temp = goalStack;

    cout << "\nGoal Stack (Top to Bottom): ";

    if(temp.empty())
    {
        cout << "Empty";
        return;
    }

    while(!temp.empty())
    {
        cout << temp.top() << " ";
        temp.pop();
    }
}

// Function to check whether a condition is true
bool isTrue(string condition)
{
    if(condition == "RobotAtA")
        return robotAtA;

    if(condition == "RobotAtLoading")
        return robotAtLoading;

    if(condition == "RobotAtVehicle")
        return robotAtVehicle;

    if(condition == "PackageAtA")
        return packageAtA;

    if(condition == "PackageAtLoading")
        return packageAtLoading;

    if(condition == "PackageOnVehicle")
        return packageOnVehicle;

    if(condition == "PackagePicked")
        return packagePicked;

    return false;
}

// Function to execute an action
void executeAction(string action)
{
    cout << "\n\n----------------------------------------";
    cout << "\nExecuting Action: " << action;

    if(action == "PickPackage")
    {
        packageAtA = false;
        packagePicked = true;
    }
    else if(action == "MoveToLoading")
    {
        robotAtA = false;
        robotAtLoading = true;
    }
    else if(action == "MoveToVehicle")
    {
        robotAtLoading = false;
        robotAtVehicle = true;
    }
    else if(action == "PlacePackage")
    {
        packagePicked = false;
        packageOnVehicle = true;
    }

    actions.push_back(action);

    cout << "\nAction executed successfully.";

    displayState();

    cout << "\n----------------------------------------";
}

// Goal Stack Planning function
void goalStackPlanning()
{
    // Final goal
    goalStack.push("PackageOnVehicle");

    int step = 1;

    while(!goalStack.empty())
    {
        string current = goalStack.top();
        goalStack.pop();

        cout << "\n\n========== PLANNING STEP " << step++ << " ==========";

        cout << "\nCurrent Goal: " << current;

        // If goal is already achieved, continue
        if(isTrue(current))
        {
            cout << "\nGoal already achieved.";

            displayStack();
            continue;
        }

        // Expand goals into required subgoals and actions
        if(current == "PackageOnVehicle")
        {
            cout << "\nExpanding goal into subgoals:";
            cout << "\n1. PackagePicked";
            cout << "\n2. RobotAtVehicle";
            cout << "\n3. PlacePackage";

            goalStack.push("PlacePackage");
            goalStack.push("RobotAtVehicle");
            goalStack.push("PackagePicked");
        }
        else if(current == "PackagePicked")
        {
            cout << "\nExpanding goal into subgoals:";
            cout << "\n1. PackageAtA";
            cout << "\n2. RobotAtA";
            cout << "\n3. PickPackage";

            goalStack.push("PickPackage");
            goalStack.push("RobotAtA");
            goalStack.push("PackageAtA");
        }
        else if(current == "RobotAtVehicle")
        {
            cout << "\nExpanding goal into subgoals:";
            cout << "\n1. RobotAtLoading";
            cout << "\n2. MoveToVehicle";

            goalStack.push("MoveToVehicle");
            goalStack.push("RobotAtLoading");
        }
        else if(current == "RobotAtLoading")
        {
            cout << "\nExpanding goal into subgoals:";
            cout << "\n1. RobotAtA";
            cout << "\n2. MoveToLoading";

            goalStack.push("MoveToLoading");
            goalStack.push("RobotAtA");
        }
        else if(current == "PickPackage")
        {
            cout << "\nPreconditions satisfied:";
            cout << "\nRobotAtA = Yes";
            cout << "\nPackageAtA = Yes";

            executeAction("PickPackage");
        }
        else if(current == "MoveToLoading")
        {
            cout << "\nPrecondition satisfied:";
            cout << "\nRobotAtA = Yes";

            executeAction("MoveToLoading");
        }
        else if(current == "MoveToVehicle")
        {
            cout << "\nPrecondition satisfied:";
            cout << "\nRobotAtLoading = Yes";

            executeAction("MoveToVehicle");
        }
        else if(current == "PlacePackage")
        {
            cout << "\nPreconditions satisfied:";
            cout << "\nRobotAtVehicle = Yes";
            cout << "\nPackagePicked = Yes";

            executeAction("PlacePackage");
        }

        displayStack();
    }
}

int main()
{
    cout << "====================================";
    cout << "\n AUTOMATED WAREHOUSE ROBOT";
    cout << "\n GOAL STACK PLANNING";
    cout << "\n====================================";

    cout << "\n\nInitial State:";
    displayState();

    // Display all actions before planning
    displayActions();

    cout << "\n\n========== PLANNING STARTED ==========\n";

    goalStackPlanning();

    cout << "\n\n====================================";
    cout << "\n FINAL PLAN";
    cout << "\n====================================";

    for(int i = 0; i < actions.size(); i++)
    {
        cout << "\n" << i + 1 << ". " << actions[i];
    }

    cout << "\n\nFinal State:";
    displayState();

    if(packageOnVehicle)
        cout << "\n\nGoal Achieved Successfully!";
    else
        cout << "\n\nGoal Not Achieved!";

    return 0;
}