
#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

const int SIZE = 4;
const int DEPTH = 8;

char board[SIZE][SIZE];

// Display the game board
void displayBoard() {
    cout << "\n";

    for (int i = 0; i < SIZE; i++) {
        cout << "| ";

        for (int j = 0; j < SIZE; j++) {
            cout << board[i][j] << " | ";
        }

        cout << "\n";
    }

    cout << "-------------------\n";
    cout << "  1   2   3   4\n\n";
}

// Check whether a player has won
bool checkWin(char player) {

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (board[i][j] != player)
                continue;

            for (int k = 0; k < 4; k++) {

                int count = 1;

                for (int l = 1; l < 3; l++) {

                    int r = i + dx[k] * l;
                    int c = j + dy[k] * l;

                    if (r >= 0 && r < SIZE &&
                        c >= 0 && c < SIZE &&
                        board[r][c] == player) {
                        count++;
                    }
                    else {
                        break;
                    }
                }

                if (count == 3)
                    return true;
            }
        }
    }

    return false;
}

// Check whether the board is full
bool isDraw() {

    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == ' ')
            return false;
    }

    return true;
}

// Insert a piece into the selected column
int makeMove(int col, char player) {

    for (int i = SIZE - 1; i >= 0; i--) {

        if (board[i][col] == ' ') {
            board[i][col] = player;
            return i;
        }
    }

    return -1;
}

// Remove a piece during Minimax backtracking
void undoMove(int row, int col) {
    board[row][col] = ' ';
}

// Evaluate the board for Minimax
int evaluate() {

    int score = 0;

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            for (int k = 0; k < 4; k++) {

                int x = 0, o = 0;

                for (int l = 0; l < 3; l++) {

                    int r = i + dx[k] * l;
                    int c = j + dy[k] * l;

                    if (r < 0 || r >= SIZE ||
                        c < 0 || c >= SIZE) {
                        break;
                    }

                    if (board[r][c] == 'X')
                        x++;

                    else if (board[r][c] == 'O')
                        o++;
                }

                // Consider only complete groups of 3 cells
                int r = i + dx[k] * 2;
                int c = j + dy[k] * 2;

                if (r < 0 || r >= SIZE ||
                    c < 0 || c >= SIZE) {
                    continue;
                }

                if (x > 0 && o == 0) {
                    if (x == 1) score += 1;
                    if (x == 2) score += 10;
                }

                else if (o > 0 && x == 0) {
                    if (o == 1) score -= 1;
                    if (o == 2) score -= 10;
                }
            }
        }
    }

    return score;
}

// Minimax with Alpha-Beta Pruning
// X is MAX and O is MIN
int minimax(int depth, bool isMax, int alpha, int beta) {

    if (checkWin('X'))
        return 100000 + depth;

    if (checkWin('O'))
        return -100000 - depth;

    if (isDraw())
        return 0;

    if (depth == 0)
        return evaluate();

    // Center columns are checked first
    int order[] = {1, 2, 0, 3};

    if (isMax) {

        int best = -1000000;

        for (int i = 0; i < SIZE; i++) {

            int col = order[i];
            int row = makeMove(col, 'X');

            if (row == -1)
                continue;

            int value = minimax(depth - 1, false, alpha, beta);

            undoMove(row, col);

            best = max(best, value);
            alpha = max(alpha, best);

            if (beta <= alpha)
                break;
        }

        return best;
    }

    else {

        int best = 1000000;

        for (int i = 0; i < SIZE; i++) {

            int col = order[i];
            int row = makeMove(col, 'O');

            if (row == -1)
                continue;

            int value = minimax(depth - 1, true, alpha, beta);

            undoMove(row, col);

            best = min(best, value);
            beta = min(beta, best);

            if (beta <= alpha)
                break;
        }

        return best;
    }
}

// Find the best move for computer
int findBestMove(char computer) {

    int bestCol = -1;
    int order[] = {1, 2, 0, 3};

    // Computer plays X (MAX)
    if (computer == 'X') {

        int bestValue = -1000000;

        for (int i = 0; i < SIZE; i++) {

            int col = order[i];
            int row = makeMove(col, 'X');

            if (row == -1)
                continue;

            int moveValue = minimax(DEPTH - 1, false,
                                    -1000000, 1000000);

            undoMove(row, col);

            if (moveValue > bestValue) {
                bestValue = moveValue;
                bestCol = col;
            }
        }
    }

    // Computer plays O (MIN)
    else {

        int bestValue = 1000000;

        for (int i = 0; i < SIZE; i++) {

            int col = order[i];
            int row = makeMove(col, 'O');

            if (row == -1)
                continue;

            int moveValue = minimax(DEPTH - 1, true,
                                    -1000000, 1000000);

            undoMove(row, col);

            if (moveValue < bestValue) {
                bestValue = moveValue;
                bestCol = col;
            }
        }
    }

    return bestCol;
}

int main() {

    // Initialize empty board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    char user, computer;

    cout << "===== CONNECT-3 GAME =====\n";

    // User selects X or O
    cout << "Choose your symbol (X/O): ";
    cin >> user;

    user = toupper(user);

    if (user != 'X' && user != 'O') {
        cout << "Invalid choice! Please select X or O.\n";
        return 0;
    }

    computer = (user == 'X') ? 'O' : 'X';

    cout << "\nYou are Player " << user << endl;
    cout << "Computer is Player " << computer << endl;

    displayBoard();

    // X always plays first
    char current = 'X';

    while (true) {

        // Human player's turn
        if (current == user) {

            int col;

            cout << "Player " << user << ", enter column (1-4): ";
            cin >> col;

            if (cin.fail()) {
                cout << "Invalid input!\n";
                return 0;
            }

            if (col < 1 || col > 4 ||
                board[0][col - 1] != ' ') {
                cout << "Invalid column! Try again.\n";
                continue;
            }

            makeMove(col - 1, user);

        }

        // Computer's turn
        else {

            cout << "Computer is thinking...\n";

            int bestCol = findBestMove(computer);

            if (bestCol == -1)
                break;

            makeMove(bestCol, computer);

            cout << "Computer selected column: "
                 << bestCol + 1 << endl;
        }

        displayBoard();

        if (checkWin(current)) {

            if (current == user)
                cout << "Player " << user << " Wins!\n";

            else
                cout << "Computer (" << computer << ") Wins!\n";

            break;
        }

        if (isDraw()) {
            cout << "Game Draw!\n";
            break;
        }

        // Switch player
        current = (current == 'X') ? 'O' : 'X';
    }

    return 0;
}
