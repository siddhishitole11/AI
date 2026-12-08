#include <iostream>
#include <limits>
using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char human;
char ai;

// Display the Tic-Tac-Toe board
void displayBoard()
{
    cout << "\n";
    for (int i = 0; i < 3; i++)
    {
        cout << " ";
        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "---+---+---\n";
    }
    cout << "\n";
}

// Check whether a player has won
bool checkWin(char player)
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

// Check whether the board is full
bool isDraw()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

// Minimax algorithm
int minimax(bool isMaximizing)
{
    if (checkWin(ai))
        return 10;

    if (checkWin(human))
        return -10;

    if (isDraw())
        return 0;

    if (isMaximizing)
    {
        int bestScore = numeric_limits<int>::min();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] != 'X' && board[i][j] != 'O')
                {
                    char temp = board[i][j];
                    board[i][j] = ai;

                    int score = minimax(false);

                    board[i][j] = temp;

                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
    else
    {
        int bestScore = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] != 'X' && board[i][j] != 'O')
                {
                    char temp = board[i][j];
                    board[i][j] = human;

                    int score = minimax(true);

                    board[i][j] = temp;

                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
}

// Find the best move for AI
void findBestMove()
{
    int bestScore = numeric_limits<int>::min();
    int bestRow = -1, bestCol = -1;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' && board[i][j] != 'O')
            {
                char temp = board[i][j];
                board[i][j] = ai;

                int score = minimax(false);

                board[i][j] = temp;

                if (score > bestScore)
                {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    if (bestRow != -1)
    {
        board[bestRow][bestCol] = ai;
        cout << "AI chooses position: "
             << bestRow * 3 + bestCol + 1 << "\n";
    }
}

int main()
{
    int choice;
    char symbol;

    cout << "===== TIC-TAC-TOE GAME =====\n";

    // User selects a symbol
    while (true)
    {
        cout << "Choose your symbol (X/O): ";
        cin >> symbol;

        if (symbol == 'x' || symbol == 'X')
        {
            human = 'X';
            ai = 'O';
            break;
        }
        else if (symbol == 'o' || symbol == 'O')
        {
            human = 'O';
            ai = 'X';
            break;
        }
        else
        {
            cout << "Invalid symbol! Please choose X or O.\n";
        }
    }

    cout << "Human Player: " << human << "\n";
    cout << "AI Player: " << ai << " (Minimax Algorithm)\n";

    displayBoard();

    while (true)
    {
        // AI plays first if the human chooses O
        if (human == 'O')
        {
            cout << "AI is thinking...\n";
            findBestMove();
            displayBoard();

            if (checkWin(ai))
            {
                cout << "AI wins! Better luck next time.\n";
                break;
            }

            if (isDraw())
            {
                cout << "The game is a draw!\n";
                break;
            }

            human = 'O';
        }

        // Human player's turn
        cout << "Enter your position (1-9): ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input! Enter a number from 1 to 9.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice < 1 || choice > 9)
        {
            cout << "Invalid position! Choose between 1 and 9.\n";
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O')
        {
            cout << "Position already occupied! Try again.\n";
            continue;
        }

        board[row][col] = human;

        displayBoard();

        if (checkWin(human))
        {
            cout << "Congratulations! You win!\n";
            break;
        }

        if (isDraw())
        {
            cout << "The game is a draw!\n";
            break;
        }

        // AI player's turn
        cout << "AI is thinking...\n";
        findBestMove();

        displayBoard();

        if (checkWin(ai))
        {
            cout << "AI wins! Better luck next time.\n";
            break;
        }

        if (isDraw())
        {
            cout << "The game is a draw!\n";
            break;
        }
    }

    return 0;
}