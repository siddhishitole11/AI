#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int n;
vector<int> queen;
vector<int> colUsed, diag1, diag2;

// Display the CSP variables, domains and constraints
void displayConstraints()
{
    cout << "\n===== CSP DETAILS =====\n";

    cout << "\n1. Variables:\n";
    for(int i = 0; i < n; i++)
    {
        cout << "Q" << i + 1 << " ";
    }

    cout << "\n\n2. Domains:\n";
    for(int i = 0; i < n; i++)
    {
        cout << "Q" << i + 1 << " = {";
        for(int j = 1; j <= n; j++)
        {
            cout << j;
            if(j != n)
                cout << ", ";
        }
        cout << "}\n";
    }

    cout << "\n3. Constraints:\n";
    cout << "C1: Exactly one queen is placed in each row.\n";
    cout << "C2: No two queens can be in the same column.\n";
    cout << "C3: No two queens can be on the same diagonal.\n";

    cout << "\n4. Constraints used while checking:\n";
    cout << "Same column: Q[i] != Q[j]\n";
    cout << "Diagonal: |Q[i] - Q[j]| != |i - j|\n";
}

// Check whether a queen can be placed at the given position
bool isSafe(int row, int col)
{
    if(colUsed[col] == 1)
        return false;

    if(diag1[row - col + n - 1] == 1)
        return false;

    if(diag2[row + col] == 1)
        return false;

    return true;
}

// Solve N-Queens using backtracking
bool solveNQueens(int row)
{
    if(row == n)
        return true;

    for(int col = 0; col < n; col++)
    {
        if(isSafe(row, col))
        {
            queen[row] = col;

            colUsed[col] = 1;
            diag1[row - col + n - 1] = 1;
            diag2[row + col] = 1;

            if(solveNQueens(row + 1))
                return true;

            // Backtracking: remove the queen
            queen[row] = -1;

            colUsed[col] = 0;
            diag1[row - col + n - 1] = 0;
            diag2[row + col] = 0;
        }
    }

    return false;
}

// Display the final chessboard
void displayBoard()
{
    cout << "\n===== SOLUTION =====\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(queen[i] == j)
                cout << " Q ";
            else
                cout << " . ";
        }
        cout << endl;
    }

    cout << "\nQueen Positions:\n";
    for(int i = 0; i < n; i++)
    {
        cout << "Queen " << i + 1
             << " -> Row " << i + 1
             << ", Column " << queen[i] + 1 << endl;
    }
}

int main()
{
    cout << "===== N-QUEENS PROBLEM USING CSP =====\n";

    cout << "\nEnter the value of N: ";
    cin >> n;

    if(n <= 0)
    {
        cout << "\nInvalid value of N!\n";
        return 0;
    }

    queen.assign(n, -1);

    colUsed.assign(n, 0);
    diag1.assign(2 * n - 1, 0);
    diag2.assign(2 * n - 1, 0);

    displayConstraints();

    cout << "\n===== CSP SOLVING =====\n";
    cout << "Placing one queen in each row...\n";
    cout << "Checking column and diagonal constraints...\n";

    if(solveNQueens(0))
    {
        cout << "\nSolution found successfully!\n";
        displayBoard();
    }
    else
    {
        cout << "\nNo solution exists for N = " << n << endl;
    }

    return 0;
}