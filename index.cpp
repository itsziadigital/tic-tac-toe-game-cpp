#include <iostream>
using namespace std;
const char playerX = 'X';
const char playerO = 'O';
char currentPlayer = playerX;
bool checkWin(char board[][3]) {
    // Check 3 rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) {
            return true;
        }
    }

    // Check 3 columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == currentPlayer && board[1][j] == currentPlayer && board[2][j] == currentPlayer) {
            return true;
        }
    }

    // Check 2 diagonals
    if (board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) {
        return true;
    }
    if (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer) {
        return true;
    }

    return false;
}

void takingInput(char board[][3]) {
    int n;
    while (true) {
        cout << "Player " << currentPlayer << ", enter 1 - 9: ";
        cin >> n;

        if (n < 1 || n > 9) {
            cout << "Invalid Input. Try again." << endl;
            continue;
        }

        int row = (n - 1) / 3;
        int col = (n - 1) % 3;

        if (board[row][col] != playerO && board[row][col]!= playerX) {
            board[row][col] = currentPlayer;
            break; // Valid move made, exit loop
        } else {
            cout << "Already Filled. Choose another spot." << endl;
        }
    }
}

void displayBoard(char board[][3]) {
    cout << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) {
                cout << " | ";
            }
        }
        cout << endl;
        if (i < 2) {
            cout << "---------" << endl;
        }
    }
    cout << endl;
}

int main() {
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    int turns = 0;
    bool gameWon = false;

    while (turns < 9) {
        displayBoard(board);
        takingInput(board);
        turns++;

        if (checkWin(board)) {
            displayBoard(board);
            cout << "Player " << currentPlayer << " Wins!" << endl;
            gameWon = true;
            break;
        }

        // Switch player only after checking for a win
        currentPlayer = (currentPlayer == playerO) ? playerX : playerO;
    }

    if (!gameWon) {
        displayBoard(board);
        cout << "It's a Draw!" << endl;
    }

    return 0;
}