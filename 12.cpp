#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

struct Action
{
    string name;
    vector<string> preconditions;
    vector<string> postconditions;
};

int main()
{
    // Define all actions
    vector<Action> actions =
    {
        {"BookVenue",
         {"BudgetApproved"},
         {"VenueBooked"}},

        {"ConfirmSpeaker",
         {"SpeakerListReady"},
         {"SpeakerConfirmed"}},

        {"DistributeInvitations",
         {"VenueBooked", "SpeakerConfirmed"},
         {"InvitationsSent"}},

        {"InstallEquipment",
         {"VenueBooked", "EquipmentAvailable"},
         {"EquipmentInstalled"}},

        {"PrepareEvent",
         {"VenueBooked", "SpeakerConfirmed",
          "InvitationsSent", "EquipmentInstalled"},
         {"EventReady"}}
    };

    // Initial conditions
    cout << "==========================================";
    cout << "\n   TECHNICAL SYMPOSIUM PLANNING";
    cout << "\n       PARTIAL ORDER PLANNING";
    cout << "\n==========================================";

    cout << "\n\nInitial Conditions:";
    cout << "\n1. BudgetApproved";
    cout << "\n2. SpeakerListReady";
    cout << "\n3. EquipmentAvailable";

    // Display all actions
    cout << "\n\n===== ACTIONS WITH PRECONDITIONS AND POSTCONDITIONS =====";

    for(int i = 0; i < actions.size(); i++)
    {
        cout << "\n\nAction " << i + 1 << ": " << actions[i].name;

        cout << "\nPreconditions: ";

        for(int j = 0; j < actions[i].preconditions.size(); j++)
        {
            cout << actions[i].preconditions[j];

            if(j != actions[i].preconditions.size() - 1)
                cout << ", ";
        }

        cout << "\nPostconditions: ";

        for(int j = 0; j < actions[i].postconditions.size(); j++)
        {
            cout << actions[i].postconditions[j];

            if(j != actions[i].postconditions.size() - 1)
                cout << ", ";
        }
    }

    cout << "\n\n====================================================";

    // Create partial order dependencies
    // Action numbers:
    // 0 - BookVenue
    // 1 - ConfirmSpeaker
    // 2 - DistributeInvitations
    // 3 - InstallEquipment
    // 4 - PrepareEvent

    vector<pair<int, int>> dependencies =
    {
        {0, 2},   // BookVenue before DistributeInvitations
        {1, 2},   // ConfirmSpeaker before DistributeInvitations
        {0, 3},   // BookVenue before InstallEquipment
        {0, 4},   // BookVenue before PrepareEvent
        {1, 4},   // ConfirmSpeaker before PrepareEvent
        {2, 4},   // DistributeInvitations before PrepareEvent
        {3, 4}    // InstallEquipment before PrepareEvent
    };

    cout << "\n\n========== PARTIAL ORDER PLAN GENERATION ==========";

    cout << "\n\nStep 1: Start with the initial conditions.";
    cout << "\nBudgetApproved, SpeakerListReady and EquipmentAvailable are true.";

    cout << "\n\nStep 2: Add all required actions to the plan.";

    for(int i = 0; i < actions.size(); i++)
    {
        cout << "\nAdded: " << actions[i].name;
    }

    cout << "\n\nStep 3: Establish ordering constraints.";

    cout << "\nBookVenue < DistributeInvitations";
    cout << "\nConfirmSpeaker < DistributeInvitations";
    cout << "\nBookVenue < InstallEquipment";
    cout << "\nBookVenue < PrepareEvent";
    cout << "\nConfirmSpeaker < PrepareEvent";
    cout << "\nDistributeInvitations < PrepareEvent";
    cout << "\nInstallEquipment < PrepareEvent";

    cout << "\n\nStep 4: Identify independent actions.";

    cout << "\nBookVenue and ConfirmSpeaker can happen independently.";
    cout << "\nDistributeInvitations and InstallEquipment can happen independently after their preconditions are satisfied.";

    // Display causal links
    cout << "\n\n========== CAUSAL LINKS ==========";

    cout << "\nBookVenue --VenueBooked--> DistributeInvitations";
    cout << "\nConfirmSpeaker --SpeakerConfirmed--> DistributeInvitations";
    cout << "\nBookVenue --VenueBooked--> InstallEquipment";
    cout << "\nBookVenue --VenueBooked--> PrepareEvent";
    cout << "\nConfirmSpeaker --SpeakerConfirmed--> PrepareEvent";
    cout << "\nDistributeInvitations --InvitationsSent--> PrepareEvent";
    cout << "\nInstallEquipment --EquipmentInstalled--> PrepareEvent";

    // Generate one valid execution order using topological sorting
    vector<int> graph[5];
    int indegree[5] = {0};

    for(auto edge : dependencies)
    {
        int u = edge.first;
        int v = edge.second;

        graph[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;

    for(int i = 0; i < 5; i++)
    {
        if(indegree[i] == 0)
            q.push(i);
    }

    vector<int> plan;

    while(!q.empty())
    {
        int current = q.front();
        q.pop();

        plan.push_back(current);

        for(int next : graph[current])
        {
            indegree[next]--;

            if(indegree[next] == 0)
                q.push(next);
        }
    }

    // Display final execution plan
    cout << "\n\n========== FINAL EXECUTION PLAN ==========";

    if(plan.size() == actions.size())
    {
        for(int i = 0; i < plan.size(); i++)
        {
            cout << "\nStep " << i + 1 << ": "
                 << actions[plan[i]].name;

            cout << "\nAction completed successfully.";
        }

        cout << "\n\nFinal Goal: EventReady";
        cout << "\nTechnical Symposium is ready successfully!";
    }
    else
    {
        cout << "\nNo valid plan found.";
    }

    cout << "\n\n==========================================";

    return 0;
}