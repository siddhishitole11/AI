#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

struct Project
{
    string name;
    vector<int> requiredSkills;
};

struct Student
{
    string name;
    vector<int> skills;
};

int n, p, s, maxGroupSize;

vector<Student> students;
vector<Project> projects;

// Domains contain eligible student groups for each project
vector<vector<vector<int>>> domains;

vector<int> assignment;
vector<bool> assigned;
vector<bool> used;

// Check whether a group has all the required skills
bool hasRequiredSkills(int project, vector<int> group)
{
    for (int i = 0; i < projects[project].requiredSkills.size(); i++)
    {
        int skill = projects[project].requiredSkills[i];
        bool found = false;

        for (int j = 0; j < group.size(); j++)
        {
            int student = group[j];

            for (int k = 0; k < students[student].skills.size(); k++)
            {
                if (students[student].skills[k] == skill)
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                break;
            }
        }

        if (!found)
        {
            return false;
        }
    }

    return true;
}

// Generate eligible groups for a project
void generateGroups(int project, int start, vector<int>& group)
{
    if (!group.empty() && hasRequiredSkills(project, group))
    {
        domains[project].push_back(group);
        return;
    }

    if (group.size() == maxGroupSize)
    {
        return;
    }

    for (int i = start; i < n; i++)
    {
        group.push_back(i);

        generateGroups(project, i + 1, group);

        group.pop_back();
    }
}

// Create domains for all projects
void createDomains()
{
    domains.resize(p);

    for (int i = 0; i < p; i++)
    {
        vector<int> group;
        generateGroups(i, 0, group);
    }
}

// Check whether a student group can be assigned
bool isSafe(vector<int> group)
{
    for (int i = 0; i < group.size(); i++)
    {
        if (used[group[i]])
        {
            return false;
        }
    }

    return true;
}

// Select project with minimum available groups (MRV)
int selectProject()
{
    int selected = -1;
    int minValues = INT_MAX;

    for (int i = 0; i < p; i++)
    {
        if (!assigned[i])
        {
            int count = 0;

            for (int j = 0; j < domains[i].size(); j++)
            {
                if (isSafe(domains[i][j]))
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
    if (count == p)
    {
        return true;
    }

    int project = selectProject();

    if (project == -1)
    {
        return false;
    }

    for (int i = 0; i < domains[project].size(); i++)
    {
        vector<int> group = domains[project][i];

        if (isSafe(group))
        {
            assignment[project] = i;
            assigned[project] = true;

            for (int j = 0; j < group.size(); j++)
            {
                used[group[j]] = true;
            }

            if (solveCSP(count + 1))
            {
                return true;
            }

            // Backtracking
            for (int j = 0; j < group.size(); j++)
            {
                used[group[j]] = false;
            }

            assigned[project] = false;
            assignment[project] = -1;
        }
    }

    return false;
}

// Display constraints and eligible domains
void displayConstraints()
{
    cout << "\n===== CONSTRAINTS USED =====" << endl;

    cout << "\n1. Skill Constraint:";
    cout << "\n   Every project group must have all the required skills.";

    cout << "\n\n2. Student Uniqueness Constraint:";
    cout << "\n   A student cannot be assigned to multiple projects.";

    cout << "\n\n3. Group Size Constraint:";
    cout << "\n   Each project group can contain at most "
         << maxGroupSize << " students.";

    cout << "\n\n4. Assignment Constraint:";
    cout << "\n   Every project must receive one eligible student group.";

    cout << "\n\n===== PROJECT VARIABLES AND DOMAINS =====" << endl;

    for (int i = 0; i < p; i++)
    {
        cout << "\n" << projects[i].name
             << " : " << domains[i].size()
             << " eligible groups" << endl;

        for (int j = 0; j < domains[i].size(); j++)
        {
            cout << "  Group " << j + 1 << ": ";

            for (int k = 0; k < domains[i][j].size(); k++)
            {
                cout << students[domains[i][j][k]].name << " ";
            }

            cout << endl;
        }
    }
}

// Display final project allocation
void displayAllocation()
{
    cout << "\n===== FINAL PROJECT ALLOCATION =====" << endl;

    for (int i = 0; i < p; i++)
    {
        cout << "\nProject: " << projects[i].name << endl;
        cout << "Assigned Students: ";

        vector<int> group = domains[i][assignment[i]];

        for (int j = 0; j < group.size(); j++)
        {
            cout << students[group[j]].name << " ";
        }

        cout << endl;
    }
}

int main()
{
    cout << "===== CSP: STUDENT PROJECT ALLOCATION =====" << endl;

    cout << "\nEnter number of available skills: ";
    cin >> s;

    cout << "Enter number of students: ";
    cin >> n;

    cout << "Enter number of projects: ";
    cin >> p;

    if (s <= 0 || n <= 0 || p <= 0)
    {
        cout << "Invalid input!" << endl;
        return 0;
    }

    vector<string> skillNames(s);

    cout << "\nEnter skill names:" << endl;

    for (int i = 0; i < s; i++)
    {
        cout << "Skill " << i + 1 << ": ";
        cin >> skillNames[i];
    }

    students.resize(n);

    cout << "\nEnter student details:" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent " << i + 1 << " name: ";
        cin >> students[i].name;

        int count;
        cout << "Number of skills: ";
        cin >> count;

        if (count < 0 || count > s)
        {
            cout << "Invalid number of skills!" << endl;
            return 0;
        }

        cout << "Enter skill numbers: ";

        vector<bool> seen(s, false);

        for (int j = 0; j < count; j++)
        {
            int skill;
            cin >> skill;

            if (skill < 1 || skill > s || seen[skill - 1])
            {
                cout << "Invalid or duplicate skill!" << endl;
                return 0;
            }

            students[i].skills.push_back(skill - 1);
            seen[skill - 1] = true;
        }
    }

    projects.resize(p);

    cout << "\nEnter project details:" << endl;

    for (int i = 0; i < p; i++)
    {
        cout << "\nProject " << i + 1 << " name: ";
        cin >> projects[i].name;

        int count;
        cout << "Number of required skills: ";
        cin >> count;

        if (count <= 0 || count > s)
        {
            cout << "Invalid number of required skills!" << endl;
            return 0;
        }

        cout << "Enter required skill numbers: ";

        vector<bool> seen(s, false);

        for (int j = 0; j < count; j++)
        {
            int skill;
            cin >> skill;

            if (skill < 1 || skill > s || seen[skill - 1])
            {
                cout << "Invalid or duplicate skill!" << endl;
                return 0;
            }

            projects[i].requiredSkills.push_back(skill - 1);
            seen[skill - 1] = true;
        }
    }

    cout << "\nEnter maximum group size: ";
    cin >> maxGroupSize;

    if (maxGroupSize <= 0 || maxGroupSize > n)
    {
        cout << "Invalid group size!" << endl;
        return 0;
    }

    // Generate eligible groups for every project
    createDomains();

    displayConstraints();

    assignment.resize(p, -1);
    assigned.resize(p, false);
    used.resize(n, false);

    cout << "\nSearching for valid project allocation..." << endl;

    if (solveCSP(0))
    {
        cout << "\nValid project allocation found!" << endl;
        displayAllocation();
    }
    else
    {
        cout << "\nNo valid project allocation is possible!" << endl;
        cout << "All project and student constraints cannot be satisfied."
             << endl;
    }

    return 0;
}