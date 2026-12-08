#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int MAX = 100;

vector<int> graph[MAX];

// Add an undirected edge
void addEdge(int u, int v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
}

// Display path
void displayPath(vector<int> path) {

    if (path.empty()) {
        cout << "No path found";
        return;
    }

    for (int i = 0; i < path.size(); i++) {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }
}

// BFS traversal and shortest path
void BFS(int start, int goal, int n) {

    bool visited[MAX] = {false};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    queue<int> q;
    vector<int> traversal;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        traversal.push_back(u);

        if (u == goal)
            break;

        for (int v : graph[u]) {

            if (!visited[v]) {

                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    cout << "\n----- BFS -----\n";

    cout << "Traversal Sequence: ";
    displayPath(traversal);

    cout << endl;

    if (!visited[goal]) {
        cout << "Evacuation Path: No path found\n";
        return;
    }

    vector<int> path;

    int temp = goal;

    while (temp != -1) {
        path.push_back(temp);
        temp = parent[temp];
    }

    reverse(path.begin(), path.end());

    cout << "Evacuation Path: ";
    displayPath(path);

    cout << "\nNumber of Edges: " << path.size() - 1 << endl;
}

// DFS traversal and path
bool DFSUtil(int u, int goal, bool visited[],
             int parent[], vector<int> &traversal) {

    visited[u] = true;
    traversal.push_back(u);

    if (u == goal)
        return true;

    for (int v : graph[u]) {

        if (!visited[v]) {

            parent[v] = u;

            if (DFSUtil(v, goal, visited, parent, traversal))
                return true;
        }
    }

    return false;
}

void DFS(int start, int goal, int n) {

    bool visited[MAX] = {false};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    vector<int> traversal;

    bool found = DFSUtil(start, goal, visited,
                         parent, traversal);

    cout << "\n----- DFS -----\n";

    cout << "Traversal Sequence: ";
    displayPath(traversal);

    cout << endl;

    if (!found) {
        cout << "Evacuation Path: No path found\n";
        return;
    }

    vector<int> path;

    int temp = goal;

    while (temp != -1) {
        path.push_back(temp);
        temp = parent[temp];
    }

    reverse(path.begin(), path.end());

    cout << "Evacuation Path: ";
    displayPath(path);

    cout << "\nNumber of Edges: " << path.size() - 1 << endl;
}

int main() {

    int n, e;

    cout << "===== CAMPUS EVACUATION ROUTE FINDER =====\n";

    cout << "\nEnter number of buildings: ";
    cin >> n;

    if (n <= 0 || n >= MAX) {
        cout << "Invalid number of buildings!\n";
        return 0;
    }

    cout << "Enter number of corridors: ";
    cin >> e;

    if (e < 0) {
        cout << "Invalid number of corridors!\n";
        return 0;
    }

    cout << "\nEnter corridors (building1 building2):\n";

    for (int i = 0; i < e; i++) {

        int u, v;
        cin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            cout << "Invalid corridor details!\n";
            return 0;
        }

        addEdge(u, v);
    }

    // Sort neighbours for consistent traversal
    for (int i = 0; i < n; i++) {
        sort(graph[i].begin(), graph[i].end());
    }

    int start, goal;

    cout << "\nEnter source building: ";
    cin >> start;

    cout << "Enter destination building: ";
    cin >> goal;

    if (start < 0 || start >= n ||
        goal < 0 || goal >= n) {
        cout << "Invalid source or destination!\n";
        return 0;
    }

    cout << "\nSource Building: " << start;
    cout << "\nSafe Assembly Point: " << goal << endl;

    // Run BFS and DFS
    BFS(start, goal, n);

    DFS(start, goal, n);

    cout << "\n----- COMPARISON -----\n";

    cout << "BFS finds the shortest path in terms of number of edges.\n";
    cout << "DFS finds a path, but it does not guarantee the shortest path.\n";

    return 0;
}