#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n, e;

    cout << "Enter number of tourist locations: ";
    cin >> n;

    if(n <= 0 || n > 100)
    {
        cout << "Invalid number of locations!";
        return 0;
    }

    vector<pair<int, int>> graph[100];
    int h[100];

    cout << "Enter number of roads: ";
    cin >> e;

    if(e < 0)
    {
        cout << "Invalid number of roads!";
        return 0;
    }

    cout << "\nEnter roads (location1 location2 distance):\n";

    for(int i = 0; i < e; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        if(u < 0 || u >= n || v < 0 || v >= n || w < 0)
        {
            cout << "Invalid road details!";
            return 0;
        }

        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    cout << "\nEnter heuristic value for each location:\n";

    for(int i = 0; i < n; i++)
    {
        cout << "h(" << i << "): ";
        cin >> h[i];

        if(h[i] < 0)
        {
            cout << "Invalid heuristic value!";
            return 0;
        }
    }

    int start, goal;

    cout << "\nEnter hotel location: ";
    cin >> start;

    cout << "Enter destination location: ";
    cin >> goal;

    if(start < 0 || start >= n || goal < 0 || goal >= n)
    {
        cout << "Invalid location!";
        return 0;
    }

    vector<int> visited(n, 0);
    vector<int> parent(n, -1);
    vector<int> openList;
    vector<int> closedList;

    openList.push_back(start);

    bool found = false;

    cout << "\n========== Greedy Best First Search ==========\n";

    while(!openList.empty())
    {
        // Find location having minimum heuristic value
        int best = 0;

        for(int i = 1; i < openList.size(); i++)
        {
            if(h[openList[i]] < h[openList[best]])
            {
                best = i;
            }
        }

        int current = openList[best];

        // Remove selected location from Open List
        openList.erase(openList.begin() + best);

        visited[current] = 1;
        closedList.push_back(current);

        cout << "\nSelected Location: " << current;

        if(current == goal)
        {
            found = true;
        }
        else
        {
            // Check neighbouring locations
            for(auto neighbour : graph[current])
            {
                int next = neighbour.first;

                if(!visited[next])
                {
                    visited[next] = 1;
                    parent[next] = current;
                    openList.push_back(next);
                }
            }
        }

        // Display Open List
        cout << "\nOpen List: ";

        if(openList.empty())
            cout << "Empty";

        for(int node : openList)
        {
            cout << node << "(h=" << h[node] << ") ";
        }

        // Display Closed List
        cout << "\nClosed List: ";

        for(int node : closedList)
        {
            cout << node << " ";
        }

        cout << "\n";

        if(found)
            break;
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

        int totalDistance = 0;

        cout << "\n========== FINAL RESULT ==========";

        cout << "\nVisited Locations: ";

        for(int i = 0; i < closedList.size(); i++)
        {
            cout << closedList[i];

            if(i != closedList.size() - 1)
                cout << " -> ";
        }

        cout << "\nRecommended Tourist Route: ";

        for(int i = 0; i < path.size(); i++)
        {
            cout << path[i];

            if(i != path.size() - 1)
                cout << " -> ";
        }

        // Calculate distance of the recommended route
        for(int i = 0; i < path.size() - 1; i++)
        {
            for(auto neighbour : graph[path[i]])
            {
                if(neighbour.first == path[i + 1])
                {
                    totalDistance += neighbour.second;
                    break;
                }
            }
        }

        cout << "\nTotal Distance: " << totalDistance;
    }
    else
    {
        cout << "\nNo route found between hotel and destination.";
    }

    return 0;
}