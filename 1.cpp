#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Node {
    int id;
    double x, y;
};

struct Edge {
    int to;
    double weight;
};

struct State {
    int node;
    double g, h, f;
};

double heuristic(Node a, Node b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;

    return sqrt(dx * dx + dy * dy);
}

void displayList(vector<State> list, vector<Node> nodes) {
    if (list.empty()) {
        cout << "Empty";
        return;
    }

    for (int i = 0; i < list.size(); i++) {
        cout << nodes[list[i].node].id
             << "(g=" << list[i].g
             << ", h=" << list[i].h
             << ", f=" << list[i].f << ") ";

    }
}

void aStar(vector<Node> nodes, vector<vector<Edge>> graph,
           int start, int goal) {

    int n = nodes.size();

    vector<double> g(n, 1e9);
    vector<int> parent(n, -1);
    vector<bool> closed(n, false);

    vector<State> open;

    g[start] = 0;

    double h = heuristic(nodes[start], nodes[goal]);

    open.push_back({start, 0, h, h});

    int iteration = 1;

    cout << fixed << setprecision(2);

    while (!open.empty()) {

        // Select node having minimum f value
        int best = 0;

        for (int i = 1; i < open.size(); i++) {
            if (open[i].f < open[best].f) {
                best = i;
            }
        }

        State current = open[best];

        open.erase(open.begin() + best);

        int u = current.node;

        if (closed[u])
            continue;

        closed[u] = true;

        cout << "\nIteration " << iteration++ << endl;

        cout << "Selected Node: " << nodes[u].id << endl;

        // Check whether destination is reached
        if (u == goal) {
            cout << "\nGoal Reached!" << endl;
            cout << "Minimum Travel Time: " << g[goal]
                 << " minutes" << endl;

            vector<int> path;
            int temp = goal;

            while (temp != -1) {
                path.push_back(nodes[temp].id);
                temp = parent[temp];
            }

            reverse(path.begin(), path.end());

            cout << "Shortest Path: ";

            for (int i = 0; i < path.size(); i++) {
                cout << path[i];

                if (i != path.size() - 1)
                    cout << " -> ";
            }

            cout << endl;

            cout << "Open List: ";
            displayList(open, nodes);

            cout << "\nClosed List: ";

            for (int i = 0; i < n; i++) {
                if (closed[i])
                    cout << nodes[i].id << " ";
            }

            cout << endl;
            return;
        }

        // Explore neighbouring nodes
        for (int i = 0; i < graph[u].size(); i++) {

            int v = graph[u][i].to;

            if (closed[v])
                continue;

            double newG = g[u] + graph[u][i].weight;

            if (newG < g[v]) {

                g[v] = newG;
                parent[v] = u;

                double newH = heuristic(nodes[v], nodes[goal]);
                double newF = newG + newH;

                // Update node if already present in Open List
                bool found = false;

                for (int j = 0; j < open.size(); j++) {
                    if (open[j].node == v) {
                        open[j] = {v, newG, newH, newF};
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    open.push_back({v, newG, newH, newF});
                }
            }
        }

        // Display Open and Closed Lists
        cout << "Open List: ";
        displayList(open, nodes);

        cout << "\nClosed List: ";

        for (int i = 0; i < n; i++) {
            if (closed[i])
                cout << nodes[i].id << " ";
        }

        cout << "\n";
    }

    cout << "\nNo path found between source and destination." << endl;
}

int main() {

    int n, m;

    cout << "Enter number of intersections: ";
    cin >> n;

    vector<Node> nodes(n);

    cout << "\nEnter node ID and GPS coordinates (x y):\n";

    for (int i = 0; i < n; i++) {
        cin >> nodes[i].id >> nodes[i].x >> nodes[i].y;
    }

    vector<vector<Edge>> graph(n);

    cout << "\nEnter number of roads: ";
    cin >> m;

    cout << "Enter roads (node1 node2 travel_time):\n";

    for (int i = 0; i < m; i++) {

        int u, v;
        double w;

        cin >> u >> v >> w;

        // Find the index of the given node IDs
        int a = -1, b = -1;

        for (int j = 0; j < n; j++) {
            if (nodes[j].id == u)
                a = j;

            if (nodes[j].id == v)
                b = j;
        }

        if (a == -1 || b == -1 || w < 0) {
            cout << "Invalid road details!" << endl;
            return 0;
        }

        // Undirected graph
        graph[a].push_back({b, w});
        graph[b].push_back({a, w});
    }

    int startID, goalID;

    cout << "\nEnter ambulance starting node: ";
    cin >> startID;

    cout << "Enter accident location node: ";
    cin >> goalID;

    int start = -1, goal = -1;

    for (int i = 0; i < n; i++) {
        if (nodes[i].id == startID)
            start = i;

        if (nodes[i].id == goalID)
            goal = i;
    }

    if (start == -1 || goal == -1) {
        cout << "Invalid source or destination node!" << endl;
        return 0;
    }

    cout << "\n----- A* SEARCH -----\n";

    aStar(nodes, graph, start, goal);

    return 0;
}