#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Node
{
    int id;
    double g, h, f;
};

int main()
{
    int n, e;

    cout << "Enter number of tourist locations: ";
    cin >> n;

    vector<pair<int, double>> graph[100];
    double h[100];

    cout << "Enter number of roads: ";
    cin >> e;

    cout << "\nEnter roads (location1 location2 distance):\n";

    for(int i = 0; i < e; i++)
    {
        int u, v;
        double w;

        cin >> u >> v >> w;

        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    cout << "\nEnter heuristic value for each location:\n";

    for(int i = 0; i < n; i++)
    {
        cout << "h(" << i << "): ";
        cin >> h[i];
    }

    int start, goal;

    cout << "\nEnter hotel location: ";
    cin >> start;

    cout << "Enter destination location: ";
    cin >> goal;

    if(start < 0 || start >= n || goal < 0 || goal >= n)
    {
        cout << "\nInvalid location!";
        return 0;
    }

    if(h[goal] != 0)
    {
        cout << "\nHeuristic value of destination must be 0.";
        return 0;
    }

    vector<Node> openList, closedList;

    double g[100];
    int parent[100];

    for(int i = 0; i < n; i++)
    {
        g[i] = 1e9;
        parent[i] = -1;
    }

    g[start] = 0;

    openList.push_back({start, 0, h[start], h[start]});

    int iteration = 1;
    bool found = false;

    while(!openList.empty())
    {
        // Find node having minimum f value
        int best = 0;

        for(int i = 1; i < openList.size(); i++)
        {
            if(openList[i].f < openList[best].f)
                best = i;
        }

        Node current = openList[best];

        // Remove selected node from Open List
        openList.erase(openList.begin() + best);

        // Add selected node to Closed List
        closedList.push_back(current);

        cout << "\n========== Iteration " << iteration++ << " ==========";

        cout << "\nSelected Location: " << current.id;

        if(current.id == goal)
        {
            found = true;
            break;
        }

        // Check all neighbouring locations
        for(auto neighbour : graph[current.id])
        {
            int next = neighbour.first;
            double cost = neighbour.second;

            double newG = g[current.id] + cost;

            if(newG < g[next])
            {
                g[next] = newG;
                parent[next] = current.id;

                // Remove old entry from Open List if present
                for(int i = 0; i < openList.size(); i++)
                {
                    if(openList[i].id == next)
                    {
                        openList.erase(openList.begin() + i);
                        break;
                    }
                }

                // Add updated node to Open List
                openList.push_back({next, newG, h[next], newG + h[next]});

                // If node was already in Closed List, reopen it
                for(int i = 0; i < closedList.size(); i++)
                {
                    if(closedList[i].id == next)
                    {
                        closedList.erase(closedList.begin() + i);
                        break;
                    }
                }
            }
        }

        // Display Open List
        cout << "\nOpen List:";
        if(openList.empty())
            cout << " Empty";

        for(auto node : openList)
        {
            cout << "\nLocation " << node.id
                 << " [g=" << node.g
                 << ", h=" << node.h
                 << ", f=" << node.f << "]";
        }

        // Display Closed List
        cout << "\nClosed List:";
        for(auto node : closedList)
        {
            cout << " " << node.id;
        }

        cout << "\n";
    }

    if(found)
    {
        vector<int> path;
        int current = goal;

        while(current != -1)
        {
            path.push_back(current);
            current = parent[current];
        }

        reverse(path.begin(), path.end());

        cout << "\n\n========== FINAL RESULT ==========";

        cout << "\nRecommended Tourist Route: ";

        for(int i = 0; i < path.size(); i++)
        {
            cout << path[i];

            if(i != path.size() - 1)
                cout << " -> ";
        }

        cout << "\nTotal Distance: " << g[goal];

    }
    else
    {
        cout << "\n\nNo route found between hotel and destination.";
    }

    return 0;
}