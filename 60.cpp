#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
using namespace std;

const int N = 6;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

struct Node
{
    int x, y;
    int h;
    int order;
};

// Priority queue selects the node with the smallest heuristic.
struct Compare
{
    bool operator()(Node a, Node b)
    {
        if (a.h == b.h)
            return a.order > b.order;

        return a.h > b.h;
    }
};

// Manhattan distance heuristic
int heuristic(int x, int y, int gx, int gy)
{
    return abs(x - gx) + abs(y - gy);
}

// Check whether a cell is valid and free
bool isValid(int x, int y, int grid[N][N])
{
    return x >= 0 && x < N &&
           y >= 0 && y < N &&
           grid[x][y] == 0;
}

int main()
{
    int grid[N][N];

    int sx, sy, gx, gy;

    cout << "===== ROBOT NAVIGATION USING BEST FIRST SEARCH =====\n";

    cout << "\nEnter the 6 x 6 warehouse grid:\n";
    cout << "0 = Free cell, 1 = Obstacle\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> grid[i][j];

            if (grid[i][j] != 0 && grid[i][j] != 1)
            {
                cout << "Invalid grid value. Use only 0 or 1.\n";
                return 0;
            }
        }
    }

    cout << "\nEnter start row and column (1 to 6): ";
    cin >> sx >> sy;

    cout << "Enter goal row and column (1 to 6): ";
    cin >> gx >> gy;

    // Convert to 0-based indexing
    sx--;
    sy--;
    gx--;
    gy--;

    if (sx < 0 || sx >= N || sy < 0 || sy >= N ||
        gx < 0 || gx >= N || gy < 0 || gy >= N)
    {
        cout << "Invalid start or goal position.\n";
        return 0;
    }

    if (grid[sx][sy] == 1 || grid[gx][gy] == 1)
    {
        cout << "Start or goal cannot be an obstacle.\n";
        return 0;
    }

    priority_queue<Node, vector<Node>, Compare> openList;

    bool visited[N][N] = {};

    int parentX[N][N];
    int parentY[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            parentX[i][j] = -1;
            parentY[i][j] = -1;
        }
    }

    int order = 0;

    // Insert the starting position
    Node start;
    start.x = sx;
    start.y = sy;
    start.h = heuristic(sx, sy, gx, gy);
    start.order = order++;

    openList.push(start);
    visited[sx][sy] = true;

    bool found = false;

    // Best First Search
    while (!openList.empty())
    {
        Node current = openList.top();
        openList.pop();

        int x = current.x;
        int y = current.y;

        // Check whether goal is reached
        if (x == gx && y == gy)
        {
            found = true;
            break;
        }

        // Explore four possible directions
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny, grid) && !visited[nx][ny])
            {
                visited[nx][ny] = true;

                parentX[nx][ny] = x;
                parentY[nx][ny] = y;

                Node next;
                next.x = nx;
                next.y = ny;
                next.h = heuristic(nx, ny, gx, gy);
                next.order = order++;

                openList.push(next);
            }
        }
    }

    if (!found)
    {
        cout << "\nNo path exists from start to goal.\n";
        return 0;
    }

    // Reconstruct the path using parent positions
    vector<pair<int, int>> path;

    int x = gx;
    int y = gy;

    while (x != sx || y != sy)
    {
        path.push_back({x, y});

        int px = parentX[x][y];
        int py = parentY[x][y];

        x = px;
        y = py;
    }

    path.push_back({sx, sy});

    reverse(path.begin(), path.end());

    // Display the path
    cout << "\n========== PATH FOUND ==========\n";

    for (int i = 0; i < (int)path.size(); i++)
    {
        cout << "(" << path[i].first + 1
             << "," << path[i].second + 1 << ")";

        if (i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << "\n\nTotal steps: " << path.size() - 1 << "\n";

    // Display robot movements
    cout << "\nRobot movements: ";

    for (int i = 1; i < (int)path.size(); i++)
    {
        int rowDiff = path[i].first - path[i - 1].first;
        int colDiff = path[i].second - path[i - 1].second;

        if (rowDiff == -1)
            cout << "UP ";
        else if (rowDiff == 1)
            cout << "DOWN ";
        else if (colDiff == -1)
            cout << "LEFT ";
        else if (colDiff == 1)
            cout << "RIGHT ";
    }

    // Prepare final grid representation
    char result[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            result[i][j] = (grid[i][j] == 1) ? '#' : '.';
        }
    }

    for (auto p : path)
    {
        result[p.first][p.second] = '*';
    }

    result[sx][sy] = 'S';
    result[gx][gy] = 'G';

    cout << "\n\n========== FINAL WAREHOUSE GRID ==========\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cout << result[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}