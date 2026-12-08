#include <iostream>
#include <vector>
#include <stack>
#include <string>
using namespace std;

stack<string> goalStack;
vector<string> actions;

// Initial state of the hospital
bool registrationDone = false;
bool examinationDone = false;
bool bedAllocated = false;
bool admissionConfirmed = false;

// Function to display all actions with preconditions and postconditions
void displayActions()
{
    cout << "\n\n===== ACTIONS WITH PRECONDITIONS AND POSTCONDITIONS =====";

    cout << "\n\n1. RegisterPatient";
    cout << "\n   Preconditions: PatientArrived";
    cout << "\n   Postconditions: RegistrationDone";

    cout << "\n\n2. MedicalExamination";
    cout << "\n   Preconditions: RegistrationDone";
    cout << "\n   Postconditions: ExaminationDone";

    cout << "\n\n3. AllocateBed";
    cout << "\n   Preconditions: RegistrationDone, ExaminationDone, BedAvailable";
    cout << "\n   Postconditions: BedAllocated, NOT BedAvailable";

    cout << "\n\n4. ConfirmAdmission";
    cout << "\n   Preconditions: RegistrationDone, ExaminationDone, BedAllocated";
    cout << "\n   Postconditions: AdmissionConfirmed";

    cout << "\n\n========================================================";
}

// Function to check whether a condition is true
bool isTrue(string condition)
{
    if(condition == "PatientArrived")
        return true;

    if(condition == "RegistrationDone")
        return registrationDone;

    if(condition == "ExaminationDone")
        return examinationDone;

    if(condition == "BedAvailable")
        return !bedAllocated;

    if(condition == "BedAllocated")
        return bedAllocated;

    if(condition == "AdmissionConfirmed")
        return admissionConfirmed;

    return false;
}

// Function to display current hospital state
void displayState()
{
    cout << "\n\nCurrent Hospital State:";
    cout << "\nPatient Arrived: Yes";
    cout << "\nRegistration: " << (registrationDone ? "Completed" : "Pending");
    cout << "\nMedical Examination: " << (examinationDone ? "Completed" : "Pending");
    cout << "\nBed Allocation: " << (bedAllocated ? "Completed" : "Pending");
    cout << "\nBed Available: " << (!bedAllocated ? "Yes" : "No");
    cout << "\nAdmission Confirmation: "
         << (admissionConfirmed ? "Completed" : "Pending");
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

// Function to execute an action
void executeAction(string action)
{
    cout << "\n\n----------------------------------------";
    cout << "\nExecuting Action: " << action;

    if(action == "RegisterPatient")
    {
        registrationDone = true;
    }
    else if(action == "MedicalExamination")
    {
        examinationDone = true;
    }
    else if(action == "AllocateBed")
    {
        bedAllocated = true;
    }
    else if(action == "ConfirmAdmission")
    {
        admissionConfirmed = true;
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
    goalStack.push("AdmissionConfirmed");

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

        // Expand final goal into subgoals
        if(current == "AdmissionConfirmed")
        {
            cout << "\nExpanding final goal into subgoals:";
            cout << "\n1. RegistrationDone";
            cout << "\n2. ExaminationDone";
            cout << "\n3. BedAllocated";
            cout << "\n4. ConfirmAdmission";

            goalStack.push("ConfirmAdmission");
            goalStack.push("BedAllocated");
            goalStack.push("ExaminationDone");
            goalStack.push("RegistrationDone");
        }

        // Expand RegistrationDone
        else if(current == "RegistrationDone")
        {
            cout << "\nRequired Action: RegisterPatient";
            cout << "\nPrecondition: PatientArrived";

            goalStack.push("RegisterPatient");
            goalStack.push("PatientArrived");
        }

        // Expand ExaminationDone
        else if(current == "ExaminationDone")
        {
            cout << "\nRequired Action: MedicalExamination";
            cout << "\nPrecondition: RegistrationDone";

            goalStack.push("MedicalExamination");
            goalStack.push("RegistrationDone");
        }

        // Expand BedAllocated
        else if(current == "BedAllocated")
        {
            cout << "\nRequired Action: AllocateBed";
            cout << "\nPreconditions: RegistrationDone, ExaminationDone, BedAvailable";

            goalStack.push("AllocateBed");
            goalStack.push("BedAvailable");
            goalStack.push("ExaminationDone");
            goalStack.push("RegistrationDone");
        }

        // Execute RegisterPatient
        else if(current == "RegisterPatient")
        {
            if(isTrue("PatientArrived"))
            {
                cout << "\nPrecondition satisfied: PatientArrived";
                executeAction("RegisterPatient");
            }
        }

        // Execute MedicalExamination
        else if(current == "MedicalExamination")
        {
            if(isTrue("RegistrationDone"))
            {
                cout << "\nPrecondition satisfied: RegistrationDone";
                executeAction("MedicalExamination");
            }
        }

        // Execute AllocateBed
        else if(current == "AllocateBed")
        {
            if(isTrue("RegistrationDone") &&
               isTrue("ExaminationDone") &&
               isTrue("BedAvailable"))
            {
                cout << "\nPreconditions satisfied:";
                cout << "\nRegistrationDone = Yes";
                cout << "\nExaminationDone = Yes";
                cout << "\nBedAvailable = Yes";

                executeAction("AllocateBed");
            }
        }

        // Execute ConfirmAdmission
        else if(current == "ConfirmAdmission")
        {
            if(isTrue("RegistrationDone") &&
               isTrue("ExaminationDone") &&
               isTrue("BedAllocated"))
            {
                cout << "\nPreconditions satisfied:";
                cout << "\nRegistrationDone = Yes";
                cout << "\nExaminationDone = Yes";
                cout << "\nBedAllocated = Yes";

                executeAction("ConfirmAdmission");
            }
        }

        displayStack();
    }
}

int main()
{
    cout << "========================================";
    cout << "\n    HOSPITAL PATIENT ADMISSION SYSTEM";
    cout << "\n         GOAL STACK PLANNING";
    cout << "\n========================================";

    cout << "\n\nInitial Hospital State:";
    displayState();

    // Display all actions before planning
    displayActions();

    cout << "\n\n========== PLANNING STARTED ==========\n";

    goalStackPlanning();

    cout << "\n\n========================================";
    cout << "\n              FINAL PLAN";
    cout << "\n========================================";

    for(int i = 0; i < actions.size(); i++)
    {
        cout << "\n" << i + 1 << ". " << actions[i];
    }

    cout << "\n\nFinal Hospital State:";
    displayState();

    if(admissionConfirmed)
        cout << "\n\nPatient Admission Completed Successfully!";
    else
        cout << "\n\nPatient Admission Failed!";

    return 0;
}