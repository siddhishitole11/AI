#include <iostream>
#include <vector>
#include <stack>
#include <string>
using namespace std;

stack<string> goalStack;
vector<string> actions;

// Initial state of the smart home
bool powerAvailable = true;
bool lockSystemAvailable = true;

bool lightsOn = false;
bool acOn = false;
bool doorUnlocked = false;
bool curtainsOpen = false;

// Function to display all actions with preconditions and postconditions
void displayActions()
{
    cout << "\n\n===== ACTIONS WITH PRECONDITIONS AND POSTCONDITIONS =====";

    cout << "\n\n1. SwitchOnLights";
    cout << "\n   Preconditions: PowerAvailable";
    cout << "\n   Postconditions: LightsOn";

    cout << "\n\n2. SwitchOnAC";
    cout << "\n   Preconditions: PowerAvailable";
    cout << "\n   Postconditions: ACOn";

    cout << "\n\n3. UnlockMainDoor";
    cout << "\n   Preconditions: LockSystemAvailable";
    cout << "\n   Postconditions: DoorUnlocked";

    cout << "\n\n4. OpenCurtains";
    cout << "\n   Preconditions: PowerAvailable";
    cout << "\n   Postconditions: CurtainsOpen";

    cout << "\n\n========================================================";
}

// Function to check whether a condition is true
bool isTrue(string condition)
{
    if(condition == "PowerAvailable")
        return powerAvailable;

    if(condition == "LockSystemAvailable")
        return lockSystemAvailable;

    if(condition == "LightsOn")
        return lightsOn;

    if(condition == "ACOn")
        return acOn;

    if(condition == "DoorUnlocked")
        return doorUnlocked;

    if(condition == "CurtainsOpen")
        return curtainsOpen;

    if(condition == "HouseReady")
        return lightsOn && acOn && doorUnlocked && curtainsOpen;

    return false;
}

// Function to display current house state
void displayState()
{
    cout << "\n\nCurrent House State:";
    cout << "\nLights: " << (lightsOn ? "ON" : "OFF");
    cout << "\nAir Conditioning: " << (acOn ? "ON" : "OFF");
    cout << "\nMain Door: " << (doorUnlocked ? "Unlocked" : "Locked");
    cout << "\nCurtains: " << (curtainsOpen ? "Open" : "Closed");
}

// Function to display the goal stack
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

// Function to execute an action
void executeAction(string action)
{
    cout << "\n\n----------------------------------------";
    cout << "\nExecuting Action: " << action;

    if(action == "SwitchOnLights")
    {
        lightsOn = true;
    }
    else if(action == "SwitchOnAC")
    {
        acOn = true;
    }
    else if(action == "UnlockMainDoor")
    {
        doorUnlocked = true;
    }
    else if(action == "OpenCurtains")
    {
        curtainsOpen = true;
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
    goalStack.push("HouseReady");

    int step = 1;

    while(!goalStack.empty())
    {
        string current = goalStack.top();
        goalStack.pop();

        cout << "\n\n========== PLANNING STEP " << step++ << " ==========";

        cout << "\nCurrent Goal: " << current;

        // If goal is already achieved
        if(isTrue(current))
        {
            cout << "\nGoal already achieved.";
            displayStack();
            continue;
        }

        // Expand final goal into smaller subgoals
        if(current == "HouseReady")
        {
            cout << "\nExpanding final goal into subgoals:";
            cout << "\n1. LightsOn";
            cout << "\n2. ACOn";
            cout << "\n3. DoorUnlocked";
            cout << "\n4. CurtainsOpen";

            // Push in reverse order because stack follows LIFO
            goalStack.push("CurtainsOpen");
            goalStack.push("DoorUnlocked");
            goalStack.push("ACOn");
            goalStack.push("LightsOn");
        }

        // Expand LightsOn goal
        else if(current == "LightsOn")
        {
            cout << "\nRequired Action: SwitchOnLights";
            cout << "\nPrecondition: PowerAvailable";

            goalStack.push("SwitchOnLights");
            goalStack.push("PowerAvailable");
        }

        // Expand ACOn goal
        else if(current == "ACOn")
        {
            cout << "\nRequired Action: SwitchOnAC";
            cout << "\nPrecondition: PowerAvailable";

            goalStack.push("SwitchOnAC");
            goalStack.push("PowerAvailable");
        }

        // Expand DoorUnlocked goal
        else if(current == "DoorUnlocked")
        {
            cout << "\nRequired Action: UnlockMainDoor";
            cout << "\nPrecondition: LockSystemAvailable";

            goalStack.push("UnlockMainDoor");
            goalStack.push("LockSystemAvailable");
        }

        // Expand CurtainsOpen goal
        else if(current == "CurtainsOpen")
        {
            cout << "\nRequired Action: OpenCurtains";
            cout << "\nPrecondition: PowerAvailable";

            goalStack.push("OpenCurtains");
            goalStack.push("PowerAvailable");
        }

        // Execute actions after their preconditions are achieved
        else if(current == "SwitchOnLights")
        {
            if(isTrue("PowerAvailable"))
            {
                cout << "\nPrecondition satisfied: PowerAvailable";
                executeAction("SwitchOnLights");
            }
        }
        else if(current == "SwitchOnAC")
        {
            if(isTrue("PowerAvailable"))
            {
                cout << "\nPrecondition satisfied: PowerAvailable";
                executeAction("SwitchOnAC");
            }
        }
        else if(current == "UnlockMainDoor")
        {
            if(isTrue("LockSystemAvailable"))
            {
                cout << "\nPrecondition satisfied: LockSystemAvailable";
                executeAction("UnlockMainDoor");
            }
        }
        else if(current == "OpenCurtains")
        {
            if(isTrue("PowerAvailable"))
            {
                cout << "\nPrecondition satisfied: PowerAvailable";
                executeAction("OpenCurtains");
            }
        }

        displayStack();
    }
}

int main()
{
    cout << "========================================";
    cout << "\n       SMART HOME ASSISTANT";
    cout << "\n        GOAL STACK PLANNING";
    cout << "\n========================================";

    cout << "\n\nInitial House State:";
    displayState();

    // Display all actions before planning
    displayActions();

    cout << "\n\n========== PLANNING STARTED ==========\n";

    goalStackPlanning();

    cout << "\n\n========================================";
    cout << "\n             FINAL PLAN";
    cout << "\n========================================";

    for(int i = 0; i < actions.size(); i++)
    {
        cout << "\n" << i + 1 << ". " << actions[i];
    }

    cout << "\n\nFinal House State:";
    displayState();

    if(isTrue("HouseReady"))
        cout << "\n\nHouse is ready for the resident!";
    else
        cout << "\n\nHouse preparation failed!";

    return 0;
}