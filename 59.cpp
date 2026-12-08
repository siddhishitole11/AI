#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
using namespace std;

const int N = 6;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

char direction[] = {'U', 'D', 'L', 'R'};

struct Node
{
    int x, y;
    int g, h, f;
};

struct Compare
{
    bool operator()(Node a, Node b)
    {
        return a.f > b.f;
    }
};

// Manhattan distance heuristic
int heuristic(int x, int y, int gx, int gy)
{
    return abs(x - gx) + abs(y - gy);
}

bool isValid(int x, int y, int grid[N][N])
{
    return x >= 0 && x < N &&
           y >= 0 && y < N &&
           grid[x][y] == 0;
}

int main()
{
    int grid[N][N];

    int sx = -1, sy = -1;
    int gx = -1, gy = -1;

    cout << "===== ROBOT NAVIGATION USING A* SEARCH =====\n";

    cout << "\nEnter the 6 x 6 warehouse grid:\n";
    cout << "Enter 0 for free cell and 1 for obstacle.\n";

    cout << "Enter starting position (row and column, 1-based).\n";
    cout << "Enter -1 -1 for the start position in the grid instead.\n";

    // Read grid
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> grid[i][j];

            if (grid[i][j] != 0 && grid[i][j] != 1)
            {
                cout << "Invalid grid value. Use only 0 and 1.\n";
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
        cout << "Start or goal position cannot be an obstacle.\n";
        return 0;
    }

    // A* data structures
    priority_queue<Node, vector<Node>, Compare> openList;

    int gCost[N][N];
    bool closed[N][N] = {};

    int parentX[N][N];
    int parentY[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            gCost[i][j] = 1000000;
            parentX[i][j] = -1;
            parentY[i][j] = -1;
        }
    }

    // Insert start node
    gCost[sx][sy] = 0;

    Node start;
    start.x = sx;
    start.y = sy;
    start.g = 0;
    start.h = heuristic(sx, sy, gx, gy);
    start.f = start.g + start.h;

    openList.push(start);

    bool found = false;

    // A* Search
    while (!openList.empty())
    {
        Node current = openList.top();
        openList.pop();

        int x = current.x;
        int y = current.y;

        if (closed[x][y])
            continue;

        closed[x][y] = true;

        // Goal reached
        if (x == gx && y == gy)
        {
            found = true;
            break;
        }

        // Check four possible movements
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (!isValid(nx, ny, grid) || closed[nx][ny])
                continue;

            int newG = gCost[x][y] + 1;

            if (newG < gCost[nx][ny])
            {
                gCost[nx][ny] = newG;

                parentX[nx][ny] = x;
                parentY[nx][ny] = y;

                Node next;
                next.x = nx;
                next.y = ny;
                next.g = newG;
                next.h = heuristic(nx, ny, gx, gy);
                next.f = next.g + next.h;

                openList.push(next);
            }
        }
    }

    if (!found)
    {
        cout << "\nNo path exists from start to goal.\n";
        return 0;
    }

    // Reconstruct the path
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

    // Display path
    cout << "\n========== PATH FOUND ==========\n";

    for (int i = 0; i < (int)path.size(); i++)
    {
        cout << "(" << path[i].first + 1
             << "," << path[i].second + 1 << ")";

        if (i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << "\n\nTotal steps: " << path.size() - 1 << "\n";

    // Display movement directions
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

    // Display final warehouse grid
    char result[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            result[i][j] = grid[i][j] == 1 ? '#' : '.';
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