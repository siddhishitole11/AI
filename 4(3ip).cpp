#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

vector<int> graph[100];
bool visited[100];
int parent[100];
int countDFS = 0;

// Display the route
void displayPath(vector<int> path)
{
    if (path.empty())
    {
        cout << "No route found";
        return;
    }

    for (int i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }
}

// BFS
int countBFS = 0;
void BFS(int source, int destination)
{
    queue<int> q;
    vector<int> path;
    vector<int> traversal;

    fill(visited, visited + 100, false);
    fill(parent, parent + 100, -1);

    q.push(source);
    visited[source] = true;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        traversal.push_back(current);
        countBFS++;

        if (current == destination)
            break;

        for (int i = 0; i < graph[current].size(); i++)
        {
            int next = graph[current][i];

            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                q.push(next);
            }
        }
    }

    cout << "\nBFS Traversal: ";
    displayPath(traversal);

    if (visited[destination])
    {
        int node = destination;

        while (node != -1)
        {
            path.push_back(node);
            node = parent[node];
        }

        reverse(path.begin(), path.end());

        cout << "\nBFS Route: ";
        displayPath(path);
        cout << "\nNumber of nodes explored: " << traversal.size();
        cout << "\nNumber of edges in route: " << path.size() - 1;
    }
    else
    {
        cout << "\nNo route found.";
        cout << "\nNumber of nodes explored: " << traversal.size();
    }
}

// DFS
bool DFS(int current, int destination, vector<int>& traversal)
{
    visited[current] = true;
    traversal.push_back(current);
    countDFS++;

    if (current == destination)
        return true;

    for (int i = 0; i < graph[current].size(); i++)
    {
        int next = graph[current][i];

        if (!visited[next])
        {
            parent[next] = current;

            if (DFS(next, destination, traversal))
                return true;
        }
    }

    return false;
}

void runDFS(int source, int destination)
{
    vector<int> traversal;
    vector<int> path;

    fill(visited, visited + 100, false);
    fill(parent, parent + 100, -1);

    countDFS = 0;

    bool found = DFS(source, destination, traversal);

    cout << "\n\nDFS Traversal: ";
    displayPath(traversal);

    if (found)
    {
        int node = destination;

        while (node != -1)
        {
            path.push_back(node);
            node = parent[node];
        }

        reverse(path.begin(), path.end());

        cout << "\nDFS Route: ";
        displayPath(path);
        cout << "\nNumber of nodes explored: " << countDFS;
        cout << "\nNumber of edges in route: " << path.size() - 1;
    }
    else
    {
        cout << "\nNo route found.";
        cout << "\nNumber of nodes explored: " << countDFS;
    }
}

int main()
{
    int n, e;
    int source, destination;

    cout << "===== HOSPITAL MEDICINE DELIVERY ROBOT =====\n";

    cout << "\nEnter number of hospital locations: ";
    cin >> n;

    if (n <= 0 || n > 100)
    {
        cout << "Invalid number of locations.";
        return 0;
    }

    cout << "Enter number of corridors: ";
    cin >> e;

    if (e < 0)
    {
        cout << "Invalid number of corridors.";
        return 0;
    }

    cout << "\nEnter connections (location1 location2):\n";

    for (int i = 0; i < e; i++)
    {
        int u, v;
        cin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n || u == v)
        {
            cout << "Invalid connection.";
            return 0;
        }

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // Sort locations for a consistent traversal order
    for (int i = 0; i < n; i++)
        sort(graph[i].begin(), graph[i].end());

    cout << "\nEnter pharmacy location: ";
    cin >> source;

    cout << "Enter patient's room location: ";
    cin >> destination;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        cout << "Invalid source or destination.";
        return 0;
    }

    cout << "\nPharmacy: " << source;
    cout << "\nPatient's Room: " << destination;

    cout << "\n\n----- BFS -----";
    BFS(source, destination);

    cout << "\n\n----- DFS -----";
    runDFS(source, destination);

    cout << "\n\n----- COMPARISON -----";

    if (countDFS == 0)
        cout << "\nDFS explored no locations.";
    
    cout << "\nBFS explores locations level by level.";
    cout << "\nDFS explores one branch deeply before backtracking.";
    cout << "\nBFS guarantees the shortest route in an unweighted graph.";
    cout << "\nDFS does not guarantee the shortest route.";

    cout << "\n\nBFS nodes explored: "<< countBFS;
    // BFS traversal count is not stored separately here.
    // It is displayed directly in the BFS output.

    cout << "\nDFS nodes explored: " << countDFS << endl;

    return 0;
}