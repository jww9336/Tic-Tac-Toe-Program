#include <iostream>
#include <limits>
using namespace std;

// Game state results
const int PLAY = 0;
const int TIE = 1;
const int X_WIN = 2;
const int O_WIN = 3;

// Board check results
const int SPACE_LEFT = 0;
const int NO_SPACE = 1;
const int WINNER = 2;

const int SIZE = 3;

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(const char board[SIZE][SIZE]);
void placeToken(char board[SIZE][SIZE], char token);
void getLocation(const char board[SIZE][SIZE], int& row, int& col);
int  getBoardState(const char board[SIZE][SIZE], char token);
int  checkForWinner(const char board[SIZE][SIZE], char token);

int main()
{
    char board[SIZE][SIZE];
    int boardState = PLAY;

    const char player1_token = 'X';
    const char player2_token = 'O';

    initializeBoard(board);
    displayBoard(board);

    while (boardState == PLAY)
    {
        // Player 1
        placeToken(board, player1_token);
        displayBoard(board);
        boardState = getBoardState(board, player1_token);
        if (boardState != PLAY) break;

        // Player 2
        placeToken(board, player2_token);
        displayBoard(board);
        boardState = getBoardState(board, player2_token);
    }

    if (boardState == X_WIN)
        cout << "\n********** Player 1 wins **********\n";
    else if (boardState == O_WIN)
        cout << "\n********** Player 2 wins **********\n";
    else
        cout << "\n********** Tie game **********\n";

    return 0;
}

// Initializes every board cell to '*'
void initializeBoard(char board[SIZE][SIZE])
{
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            board[r][c] = '*';
}

// Displays board with row/column numbers
void displayBoard(const char board[SIZE][SIZE])
{
    cout << "\n    1   2   3\n";
    cout << "  -------------\n";
    for (int r = 0; r < SIZE; r++)
    {
        cout << (r + 1) << " | ";
        for (int c = 0; c < SIZE; c++)
        {
            cout << board[r][c] << " | ";
        }
        cout << "\n  -------------\n";
    }
}

// Places token after getting a valid location
void placeToken(char board[SIZE][SIZE], char token)
{
    int row, col;

    if (token == 'X') cout << "\nPlayer 1's turn (X)\n";
    else              cout << "\nPlayer 2's turn (O)\n";

    getLocation(board, row, col);
    board[row][col] = token;
}

// Gets row/col from user, validates 1-3, and checks empty cell '*'
void getLocation(const char board[SIZE][SIZE], int& row, int& col)
{
    while (true)
    {
        cout << "Enter row number (must be 1, 2, or 3): ";
        if (!(cin >> row))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        cout << "Enter column number (must be 1, 2, or 3): ";
        if (!(cin >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        // Convert to 0-based
        row -= 1;
        col -= 1;

        // Range check
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        {
            cout << "Out of range. Row/column must be between 1 and 3.\n";
            continue;
        }

        // Availability check
        if (board[row][col] != '*')
        {
            cout << "That spot is already taken. Choose another.\n";
            continue;
        }

        return; // valid
    }
}

// Returns PLAY, TIE, X_WIN, or O_WIN
int getBoardState(const char board[SIZE][SIZE], char token)
{
    int state = checkForWinner(board, token);

    if (state == WINNER)
    {
        if (token == 'X') return X_WIN;
        else return O_WIN;
    }
    else if (state == SPACE_LEFT)
    {
        return PLAY;
    }
    else
    {
        return TIE;
    }
}

// Checks for win; otherwise checks if any '*' spaces remain
int checkForWinner(const char board[SIZE][SIZE], char token)
{
    // Rows
    for (int r = 0; r < SIZE; r++)
    {
        if (board[r][0] == token && board[r][1] == token && board[r][2] == token)
            return WINNER;
    }

    // Columns
    for (int c = 0; c < SIZE; c++)
    {
        if (board[0][c] == token && board[1][c] == token && board[2][c] == token)
            return WINNER;
    }

    // Diagonals
    if (board[0][0] == token && board[1][1] == token && board[2][2] == token)
        return WINNER;

    if (board[0][2] == token && board[1][1] == token && board[2][0] == token)
        return WINNER;

    // Space left?
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board[r][c] == '*')
                return SPACE_LEFT;

    return NO_SPACE;
}
