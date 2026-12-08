#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cmath>
using namespace std;

const double INF = 1e9;
const double EPS = 1e-9;

vector<pair<int, double>> graph[100];
double h[100], g[100];
int parent[100];

// Check whether a node is present in a list
bool contains(vector<int>& list, int node)
{
    return find(list.begin(), list.end(), node) != list.end();
}

// Display Open and Closed lists
void displayLists(vector<int> openList, vector<int> closedList, int n)
{
    sort(openList.begin(), openList.end(), [](int a, int b)
    {
        double f1 = g[a] + h[a];
        double f2 = g[b] + h[b];

        if (fabs(f1 - f2) > EPS)
            return f1 < f2;

        return a < b;
    });

    cout << "\nOPEN LIST:\n";

    if (openList.empty())
        cout << "Empty\n";
    else
    {
        for (int node : openList)
        {
            cout << node << "(g=" << g[node]
                 << ", h=" << h[node]
                 << ", f=" << g[node] + h[node] << ") ";
        }
        cout << endl;
    }

    cout << "\nCLOSED LIST:\n";

    if (closedList.empty())
        cout << "Empty\n";
    else
    {
        for (int node : closedList)
        {
            cout << node << "(g=" << g[node]
                 << ", h=" << h[node]
                 << ", f=" << g[node] + h[node] << ") ";
        }
        cout << endl;
    }
}

// A* Search Algorithm
bool AStar(int source, int destination, int n)
{
    vector<int> openList, closedList;

    fill(g, g + n, INF);
    fill(parent, parent + n, -1);

    g[source] = 0;
    openList.push_back(source);

    int iteration = 1;

    while (!openList.empty())
    {
        // Find node having minimum f(n)
        int best = 0;

        for (int i = 1; i < openList.size(); i++)
        {
            int a = openList[i];
            int b = openList[best];

            if (g[a] + h[a] < g[b] + h[b] - EPS ||
                (fabs((g[a] + h[a]) - (g[b] + h[b])) <= EPS && a < b))
            {
                best = i;
            }
        }

        int current = openList[best];

        // Remove selected node from Open List
        openList.erase(openList.begin() + best);

        // Add selected node to Closed List
        closedList.push_back(current);

        cout << "\n========== ITERATION " << iteration << " ==========\n";
        cout << "Selected Location: " << current;
        cout << "\ng = " << g[current];
        cout << "\nh = " << h[current];
        cout << "\nf = " << g[current] + h[current] << endl;

        // Destination reached
        if (current == destination)
        {
            displayLists(openList, closedList, n);
            break;
        }

        // Explore neighbouring locations
        for (int i = 0; i < graph[current].size(); i++)
        {
            int next = graph[current][i].first;
            double cost = graph[current][i].second;

            double newG = g[current] + cost;

            if (newG < g[next] - EPS)
            {
                g[next] = newG;
                parent[next] = current;

                // If a better path is found, reopen the node
                if (contains(closedList, next))
                {
                    closedList.erase(
                        find(closedList.begin(), closedList.end(), next)
                    );
                }

                if (!contains(openList, next))
                    openList.push_back(next);
            }
        }

        displayLists(openList, closedList, n);

        iteration++;
    }

    // Check whether destination was reached
    if (g[destination] == INF)
    {
        cout << "\nNo route found!";
        return false;
    }

    // Construct final path
    vector<int> path;
    int node = destination;

    while (node != -1)
    {
        path.push_back(node);
        node = parent[node];
    }

    reverse(path.begin(), path.end());

    cout << "\n\n========== FINAL RESULT ==========\n";

    cout << "Optimal Route: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nTotal Travel Distance: " << g[destination] << endl;

    return true;
}

int main()
{
    int n, e;
    int source, destination;

    cout << "===== SMART CITY NAVIGATION USING A* =====\n";

    cout << "\nEnter number of locations: ";
    cin >> n;

    if (n <= 0 || n > 100)
    {
        cout << "Invalid number of locations.";
        return 0;
    }

    cout << "Enter number of roads: ";
    cin >> e;

    if (e < 0)
    {
        cout << "Invalid number of roads.";
        return 0;
    }

    cout << "\nEnter roads (location1 location2 distance):\n";

    for (int i = 0; i < e; i++)
    {
        int u, v;
        double w;

        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n ||
            u == v || w < 0)
        {
            cout << "Invalid road details.";
            return 0;
        }

        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    cout << "\nEnter source location: ";
    cin >> source;

    cout << "Enter destination location: ";
    cin >> destination;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        cout << "Invalid source or destination.";
        return 0;
    }

    cout << "\nEnter heuristic distances (h) for each location:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "h(" << i << "): ";
        cin >> h[i];

        if (h[i] < 0)
        {
            cout << "Invalid heuristic value.";
            return 0;
        }
    }

    if (fabs(h[destination]) > EPS)
    {
        cout << "\nHeuristic value of destination must be 0.";
        return 0;
    }

    cout << "\nSource: " << source;
    cout << "\nDestination: " << destination << endl;

    cout << fixed << setprecision(2);

    AStar(source, destination, n);

    return 0;
}