#include <iostream>
#include <vector>
#include <string>
using namespace std;

int n = 7;
string colors[4] = {"Red", "Green", "Blue", "Yellow"};

vector<int> graph[7];
int color[7];

// Check whether a color can be assigned to a state
bool isSafe(int state, int c)
{
    for (int i = 0; i < graph[state].size(); i++)
    {
        int neighbour = graph[state][i];

        if (color[neighbour] == c)
        {
            return false;
        }
    }

    return true;
}

// CSP using Backtracking
bool solveMapColoring(int state)
{
    if (state == n)
    {
        return true;
    }

    for (int c = 0; c < 4; c++)
    {
        if (isSafe(state, c))
        {
            color[state] = c;

            if (solveMapColoring(state + 1))
            {
                return true;
            }

            color[state] = -1;
        }
    }

    return false;
}

int main()
{
    int edges;

    // Initially, no state has a color
    for (int i = 0; i < n; i++)
    {
        color[i] = -1;
    }

    cout << "===== CSP: MAP COLORING PROBLEM =====" << endl;

    cout << "\nEnter the number of adjacent state pairs: ";
    cin >> edges;

    cout << "\nEnter the adjacent state pairs (1 to 7):" << endl;

    for (int i = 0; i < edges; i++)
    {
        int u, v;
        cout << "Pair " << i + 1 << ": ";
        cin >> u >> v;

        if (u < 1 || u > 7 || v < 1 || v > 7 || u == v)
        {
            cout << "Invalid state pair!" << endl;
            return 0;
        }

        graph[u - 1].push_back(v - 1);
        graph[v - 1].push_back(u - 1);
    }

    if (solveMapColoring(0))
    {
        cout << "\nValid Map Coloring Found!" << endl;
        cout << "\nState\tColor" << endl;

        for (int i = 0; i < n; i++)
        {
            cout << "State " << i + 1 << "\t"
                 << colors[color[i]] << endl;
        }
    }
    else
    {
        cout << "\nNo valid coloring is possible using four colors!" << endl;
    }

    return 0;
}