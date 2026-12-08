#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

const int INF = 1000000000;

struct Node
{
    int r, c;
};

int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

// Calculate Manhattan distance
int heuristic(int r, int c, int tr, int tc)
{
    return abs(r - tr) + abs(c - tc);
}

// Check whether a position is inside the grid
bool isValid(int r, int c, int rows, int cols)
{
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

// Check whether a node is present in a list
bool contains(vector<Node>& list, int r, int c)
{
    for (int i = 0; i < list.size(); i++)
    {
        if (list[i].r == r && list[i].c == c)
            return true;
    }

    return false;
}

// Display Open and Closed Lists
void displayLists(vector<Node>& openList, vector<Node>& closedList,
                  vector<vector<int>>& g, int tr, int tc)
{
    cout << "\nOPEN LIST:\n";

    if (openList.empty())
        cout << "Empty\n";
    else
    {
        for (int i = 0; i < openList.size(); i++)
        {
            int r = openList[i].r;
            int c = openList[i].c;
            int h = heuristic(r, c, tr, tc);

            cout << "(" << r << "," << c << ")"
                 << "[g=" << g[r][c]
                 << ", h=" << h
                 << ", f=" << g[r][c] + h << "] ";
        }

        cout << endl;
    }

    cout << "\nCLOSED LIST:\n";

    if (closedList.empty())
        cout << "Empty\n";
    else
    {
        for (int i = 0; i < closedList.size(); i++)
        {
            int r = closedList[i].r;
            int c = closedList[i].c;
            int h = heuristic(r, c, tr, tc);

            cout << "(" << r << "," << c << ")"
                 << "[g=" << g[r][c]
                 << ", h=" << h
                 << ", f=" << g[r][c] + h << "] ";
        }

        cout << endl;
    }
}

// A* Search
bool AStar(vector<vector<int>>& grid, int sr, int sc, int tr, int tc)
{
    int rows = grid.size();
    int cols = grid[0].size();

    vector<vector<int>> g(rows, vector<int>(cols, INF));
    vector<vector<int>> parentR(rows, vector<int>(cols, -1));
    vector<vector<int>> parentC(rows, vector<int>(cols, -1));

    vector<Node> openList, closedList;

    g[sr][sc] = 0;
    openList.push_back({sr, sc});

    int iteration = 1;
    bool found = false;

    while (!openList.empty())
    {
        // Find the node with minimum f value
        int best = 0;

        for (int i = 1; i < openList.size(); i++)
        {
            int r1 = openList[i].r;
            int c1 = openList[i].c;

            int r2 = openList[best].r;
            int c2 = openList[best].c;

            int h1 = heuristic(r1, c1, tr, tc);
            int h2 = heuristic(r2, c2, tr, tc);

            int f1 = g[r1][c1] + h1;
            int f2 = g[r2][c2] + h2;

            if (f1 < f2 ||
                (f1 == f2 && h1 < h2) ||
                (f1 == f2 && h1 == h2 &&
                 (r1 < r2 || (r1 == r2 && c1 < c2))))
            {
                best = i;
            }
        }

        Node current = openList[best];

        // Remove from Open List
        openList.erase(openList.begin() + best);

        // Add to Closed List
        closedList.push_back(current);

        int r = current.r;
        int c = current.c;

        cout << "\n========== ITERATION " << iteration << " ==========\n";
        cout << "Selected Cell: (" << r << "," << c << ")\n";

        cout << "g = " << g[r][c];
        cout << "\nh = " << heuristic(r, c, tr, tc);
        cout << "\nf = " << g[r][c] + heuristic(r, c, tr, tc) << endl;

        // Check whether target is reached
        if (r == tr && c == tc)
        {
            found = true;
            displayLists(openList, closedList, g, tr, tc);
            break;
        }

        // Explore neighbouring cells
        for (int i = 0; i < 4; i++)
        {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (isValid(nr, nc, rows, cols) &&
                grid[nr][nc] == 0)
            {
                int newG = g[r][c] + 1;

                if (newG < g[nr][nc])
                {
                    g[nr][nc] = newG;

                    parentR[nr][nc] = r;
                    parentC[nr][nc] = c;

                    // Reopen the cell if a better path is found
                    for (int j = 0; j < closedList.size(); j++)
                    {
                        if (closedList[j].r == nr &&
                            closedList[j].c == nc)
                        {
                            closedList.erase(closedList.begin() + j);
                            break;
                        }
                    }

                    if (!contains(openList, nr, nc))
                        openList.push_back({nr, nc});
                }
            }
        }

        displayLists(openList, closedList, g, tr, tc);

        iteration++;
    }

    if (!found)
    {
        cout << "\nNo path found! Target is unreachable.\n";
        return false;
    }

    // Reconstruct the optimal path
    vector<Node> path;

    int r = tr;
    int c = tc;

    while (r != -1 && c != -1)
    {
        path.push_back({r, c});

        if (r == sr && c == sc)
            break;

        int pr = parentR[r][c];
        int pc = parentC[r][c];

        r = pr;
        c = pc;
    }

    reverse(path.begin(), path.end());

    // Display final path
    cout << "\n========== OPTIMAL PATH ==========\n";

    for (int i = 0; i < path.size(); i++)
    {
        cout << "(" << path[i].r << "," << path[i].c << ")";

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nTotal Steps: " << path.size() - 1 << endl;

    // Mark the path in the grid
    vector<vector<char>> result(rows, vector<char>(cols, '.'));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j] == 1)
                result[i][j] = '#';
        }
    }

    for (int i = 0; i < path.size(); i++)
    {
        int pr = path[i].r;
        int pc = path[i].c;

        result[pr][pc] = '*';
    }

    result[sr][sc] = 'S';
    result[tr][tc] = 'T';

    // Display final grid
    cout << "\n========== FINAL GRID ==========\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << result[i][j] << " ";
        }

        cout << endl;
    }

    cout << "\nS = Start";
    cout << "\nT = Target";
    cout << "\n# = Obstacle";
    cout << "\n* = Optimal Path\n";

    return true;
}

int main()
{
    int rows, cols;
    int sr, sc, tr, tc;

    cout << "===== WAREHOUSE ROBOT PATH FINDING USING A* =====\n";

    cout << "\nEnter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows <= 0 || cols <= 0 || rows > 50 || cols > 50)
    {
        cout << "Invalid grid size.";
        return 0;
    }

    vector<vector<int>> grid(rows, vector<int>(cols));

    cout << "\nEnter grid (0 = Empty, 1 = Obstacle):\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> grid[i][j];

            if (grid[i][j] != 0 && grid[i][j] != 1)
            {
                cout << "Invalid grid value.";
                return 0;
            }
        }
    }

    cout << "\nEnter starting position (row column): ";
    cin >> sr >> sc;

    cout << "Enter target position (row column): ";
    cin >> tr >> tc;

    if (!isValid(sr, sc, rows, cols) ||
        !isValid(tr, tc, rows, cols))
    {
        cout << "Invalid starting or target position.";
        return 0;
    }

    if (grid[sr][sc] == 1 || grid[tr][tc] == 1)
    {
        cout << "Start and target positions must be empty.";
        return 0;
    }

    cout << "\nInitial Grid:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == sr && j == sc)
                cout << "S ";
            else if (i == tr && j == tc)
                cout << "T ";
            else if (grid[i][j] == 1)
                cout << "# ";
            else
                cout << ". ";
        }

        cout << endl;
    }

    AStar(grid, sr, sc, tr, tc);

    return 0;
}