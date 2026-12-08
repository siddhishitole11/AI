#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

vector<int> graph[100];
bool visited[100];
int parent[100];

// Display path
void displayPath(vector<int> path)
{
    if (path.empty())
    {
        cout << "No path exists";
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
bool BFS(int source, int destination)
{
    queue<int> q;
    vector<int> traversal;
    vector<int> path;

    fill(visited, visited + 100, false);
    fill(parent, parent + 100, -1);

    q.push(source);
    visited[source] = true;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        traversal.push_back(current);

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

    cout << "\nBFS Visited Junctions: ";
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

        cout << "\nBFS Water Supply Path: ";
        displayPath(path);

        return true;
    }

    cout << "\nBFS: Water cannot reach the target junction.";
    return false;
}

// DFS
bool DFS(int current, int destination, vector<int>& traversal)
{
    visited[current] = true;
    traversal.push_back(current);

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

bool runDFS(int source, int destination)
{
    vector<int> traversal;
    vector<int> path;

    fill(visited, visited + 100, false);
    fill(parent, parent + 100, -1);

    bool found = DFS(source, destination, traversal);

    cout << "\n\nDFS Visited Junctions: ";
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

        cout << "\nDFS Water Supply Path: ";
        displayPath(path);

        return true;
    }

    cout << "\nDFS: Water cannot reach the target junction.";
    return false;
}

// Display unreachable junctions from reservoir
void findUnreachable(int n, int source)
{
    fill(visited, visited + 100, false);

    queue<int> q;
    q.push(source);
    visited[source] = true;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        for (int i = 0; i < graph[current].size(); i++)
        {
            int next = graph[current][i];

            if (!visited[next])
            {
                visited[next] = true;
                q.push(next);
            }
        }
    }

    cout << "\n\nUnreachable Junctions: ";

    bool found = false;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            cout << i << " ";
            found = true;
        }
    }

    if (!found)
        cout << "None";
}

int main()
{
    int n, e;
    int source, destination;

    cout << "===== MUNICIPAL WATER SUPPLY NETWORK =====\n";

    cout << "\nEnter number of junctions: ";
    cin >> n;

    if (n <= 0 || n > 100)
    {
        cout << "Invalid number of junctions.";
        return 0;
    }

    cout << "Enter number of pipelines: ";
    cin >> e;

    if (e < 0)
    {
        cout << "Invalid number of pipelines.";
        return 0;
    }

    cout << "\nEnter pipeline connections (junction1 junction2):\n";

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

    // Sort junctions for consistent traversal
    for (int i = 0; i < n; i++)
        sort(graph[i].begin(), graph[i].end());

    cout << "\nEnter main reservoir junction: ";
    cin >> source;

    cout << "Enter target residential junction: ";
    cin >> destination;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        cout << "Invalid source or destination.";
        return 0;
    }

    cout << "\nMain Reservoir: " << source;
    cout << "\nTarget Junction: " << destination;

    cout << "\n\n----- BFS CONNECTIVITY -----";

    bool bfsResult = BFS(source, destination);

    cout << "\n\n----- DFS CONNECTIVITY -----";

    bool dfsResult = runDFS(source, destination);

    cout << "\n\n----- CONNECTIVITY RESULT -----";

    if (bfsResult && dfsResult)
        cout << "\nWater can reach the target junction.";
    else
        cout << "\nWater cannot reach the target junction.";

    findUnreachable(n, source);

    cout << "\n";

    return 0;
}