#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
#include <queue>
using namespace std;

const int ANTS = 30;
const int ITERATIONS = 100;

const double ALPHA = 1.0;
const double BETA = 3.0;
const double RHO = 0.5;
const double Q = 100.0;

const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

mt19937 rng(42);

int rows, cols;

// Check whether a cell is inside the grid
bool isValid(int r, int c) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

// Manhattan distance heuristic
int heuristic(int r, int c, int destR, int destC) {
    return abs(r - destR) + abs(c - destC);
}

// Check whether destination is reachable without using visited cells
bool canReach(int startR, int startC,
              int destR, int destC,
              const vector<vector<int>>& grid,
              const vector<vector<bool>>& visited) {
    vector<vector<bool>> seen(rows, vector<bool>(cols, false));
    queue<pair<int, int>> q;

    q.push({startR, startC});
    seen[startR][startC] = true;

    while (!q.empty()) {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        if (r == destR && c == destC)
            return true;

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (isValid(nr, nc) &&
                grid[nr][nc] == 0 &&
                !seen[nr][nc] &&
                (!visited[nr][nc] || (nr == destR && nc == destC))) {

                seen[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    return false;
}

// Select the next cell using pheromone and heuristic information
int selectNext(int r, int c,
               const vector<int>& directions,
               const vector<vector<vector<double>>>& pheromone,
               int destR, int destC) {
    vector<double> probability;
    double total = 0.0;

    for (int d : directions) {
        int nr = r + dr[d];
        int nc = c + dc[d];

        double visibility = 1.0 /
            (heuristic(nr, nc, destR, destC) + 1.0);

        double value = pow(pheromone[r][c][d], ALPHA) *
                       pow(visibility, BETA);

        probability.push_back(value);
        total += value;
    }

    uniform_real_distribution<double> dist(0.0, total);
    double randomValue = dist(rng);

    for (int i = 0; i < (int)directions.size(); i++) {
        randomValue -= probability[i];

        if (randomValue <= 0.0)
            return directions[i];
    }

    return directions.back();
}

// Construct one ant's path
vector<pair<int, int>> constructPath(
    int startR, int startC,
    int destR, int destC,
    const vector<vector<int>>& grid,
    const vector<vector<vector<double>>>& pheromone) {

    vector<pair<int, int>> path;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    int r = startR;
    int c = startC;

    path.push_back({r, c});
    visited[r][c] = true;

    while (r != destR || c != destC) {
        vector<int> directions;

        // Find possible next movements
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (isValid(nr, nc) &&
                grid[nr][nc] == 0 &&
                !visited[nr][nc] &&
                canReach(nr, nc, destR, destC, grid, visited)) {

                directions.push_back(d);
            }
        }

        if (directions.empty())
            return {};

        int direction = selectNext(
            r, c, directions, pheromone, destR, destC
        );

        r += dr[direction];
        c += dc[direction];

        path.push_back({r, c});
        visited[r][c] = true;
    }

    return path;
}

// Calculate path length
int calculateDistance(const vector<pair<int, int>>& path) {
    return (int)path.size() - 1;
}

int main() {
    cout << "===== ROBOT PATHFINDING USING ACO =====\n";

    cout << "\nEnter number of rows and columns: ";
    cin >> rows >> cols;

    if (!cin || rows < 1 || cols < 1 ||
        rows > 30 || cols > 30) {
        cout << "Invalid grid size. Enter dimensions from 1 to 30.\n";
        return 0;
    }

    vector<vector<int>> grid(rows, vector<int>(cols));

    cout << "\nEnter warehouse grid (0 = Free, 1 = Blocked):\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> grid[i][j];

            if (!cin || (grid[i][j] != 0 && grid[i][j] != 1)) {
                cout << "Invalid grid value. Enter only 0 or 1.\n";
                return 0;
            }
        }
    }

    int startR, startC, destR, destC;

    cout << "\nEnter robot starting position (row column): ";
    cin >> startR >> startC;

    cout << "Enter destination position (row column): ";
    cin >> destR >> destC;

    // Convert from 1-based to 0-based indexing
    startR--;
    startC--;
    destR--;
    destC--;

    if (!cin || !isValid(startR, startC) ||
        !isValid(destR, destC)) {
        cout << "Invalid starting or destination position.\n";
        return 0;
    }

    if (grid[startR][startC] == 1 ||
        grid[destR][destC] == 1) {
        cout << "Starting position and destination must be free cells.\n";
        return 0;
    }

    if (startR == destR && startC == destC) {
        cout << "Robot is already at the destination.\n";
        return 0;
    }

    // Check whether a feasible path exists
    vector<vector<bool>> noVisited(rows, vector<bool>(cols, false));

    if (!canReach(startR, startC, destR, destC, grid, noVisited)) {
        cout << "\nNo collision-free path exists.\n";
        return 0;
    }

    // Initialize pheromone on all possible movements
    vector<vector<vector<double>>> pheromone(
        rows, vector<vector<double>>(
            cols, vector<double>(4, 0.0)
        )
    );

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 0) {
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (isValid(nr, nc) && grid[nr][nc] == 0)
                        pheromone[r][c][d] = 1.0;
                }
            }
        }
    }

    vector<pair<int, int>> bestPath;
    int bestDistance = 1000000;

    // Main ACO iterations
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<pair<int, int>>> antPaths;
        vector<int> antDistances;

        // Each ant constructs a path
        for (int ant = 0; ant < ANTS; ant++) {

            vector<pair<int, int>> path = constructPath(
                startR, startC, destR, destC, grid, pheromone
            );

            if (!path.empty()) {
                int distance = calculateDistance(path);

                antPaths.push_back(path);
                antDistances.push_back(distance);

                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestPath = path;
                }
            }
        }

        // Pheromone evaporation
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                for (int d = 0; d < 4; d++) {
                    if (pheromone[r][c][d] > 0)
                        pheromone[r][c][d] *= (1.0 - RHO);
                }
            }
        }

        // Pheromone deposition on successful paths
        for (int a = 0; a < (int)antPaths.size(); a++) {
            double deposit = Q / antDistances[a];

            for (int k = 0; k + 1 < (int)antPaths[a].size(); k++) {
                int r = antPaths[a][k].first;
                int c = antPaths[a][k].second;

                int nr = antPaths[a][k + 1].first;
                int nc = antPaths[a][k + 1].second;

                for (int d = 0; d < 4; d++) {
                    if (r + dr[d] == nr && c + dc[d] == nc) {
                        pheromone[r][c][d] += deposit;

                        // Update reverse movement also
                        int reverse = (d == 0) ? 1 :
                                      (d == 1) ? 0 :
                                      (d == 2) ? 3 : 2;

                        pheromone[nr][nc][reverse] += deposit;
                        break;
                    }
                }
            }
        }
    }

    // Display ACO parameters
    cout << fixed << setprecision(2);

    cout << "\n========== ACO PARAMETERS ==========\n";
    cout << "Number of ants       : " << ANTS << "\n";
    cout << "Number of iterations : " << ITERATIONS << "\n";
    cout << "Alpha                : " << ALPHA << "\n";
    cout << "Beta                 : " << BETA << "\n";
    cout << "Evaporation rate     : " << RHO << "\n";
    cout << "Initial pheromone    : 1.0\n";

    // Mark the optimized path on the grid
    vector<vector<char>> display(rows, vector<char>(cols, '.'));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 1)
                display[r][c] = '#';
        }
    }

    for (auto cell : bestPath) {
        display[cell.first][cell.second] = '*';
    }

    display[startR][startC] = 'S';
    display[destR][destC] = 'D';

    cout << "\n========== OPTIMIZED ROBOT PATH ==========\n";

    cout << "S = Start, D = Destination, # = Obstacle\n";
    cout << "* = Robot Path, . = Free Cell\n\n";

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            cout << display[r][c] << " ";
        }
        cout << "\n";
    }

    cout << "\nOptimized path coordinates:\n";

    for (int i = 0; i < (int)bestPath.size(); i++) {
        cout << "(" << bestPath[i].first + 1
             << "," << bestPath[i].second + 1 << ")";

        if (i + 1 < (int)bestPath.size())
            cout << " -> ";
    }

    cout << "\n\nShortest path distance found: "
         << bestDistance << " moves\n";

    cout << "Collision-free path: YES\n";
    cout << "Destination reached: YES\n";

    cout << "\nRobot path found successfully using ACO.\n";

    return 0;
}