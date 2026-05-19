#include <iostream>
#include <limits>

using namespace std;

const int BOARD_SIZE = 3;

void resetBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    char value = '1';

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = value++;
        }
    }
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    cout << "\n";
    cout << "     |     |     \n";
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "\n";
    cout << "     |     |     \n\n";
}

bool isWinningMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }

        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }

    bool mainDiagonal = board[0][0] == player && board[1][1] == player && board[2][2] == player;
    bool otherDiagonal = board[0][2] == player && board[1][1] == player && board[2][0] == player;

    return mainDiagonal || otherDiagonal;
}

bool isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                return false;
            }
        }
    }

    return true;
}

int getPlayerChoice(char currentPlayer) {
    int choice;

    while (true) {
        cout << "Player " << currentPlayer << ", enter a position (1-9): ";

        if (cin >> choice && choice >= 1 && choice <= 9) {
            return choice;
        }

        cout << "Invalid input. Please enter a number from 1 to 9.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool placeMove(char board[BOARD_SIZE][BOARD_SIZE], int choice, char currentPlayer) {
    int row = (choice - 1) / BOARD_SIZE;
    int col = (choice - 1) % BOARD_SIZE;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return false;
    }

    board[row][col] = currentPlayer;
    return true;
}

bool askToPlayAgain() {
    char answer;

    while (true) {
        cout << "Do you want to play again? (y/n): ";
        cin >> answer;

        if (answer == 'y' || answer == 'Y') {
            return true;
        }

        if (answer == 'n' || answer == 'N') {
            return false;
        }

        cout << "Please enter y or n.\n";
    }
}

void playGame() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = 'X';
    bool gameOver = false;

    resetBoard(board);

    cout << "\nTic Tac Toe\n";
    cout << "Player X and Player O take turns choosing positions 1-9.\n";

    while (!gameOver) {
        displayBoard(board);

        int choice = getPlayerChoice(currentPlayer);

        if (!placeMove(board, choice, currentPlayer)) {
            cout << "That position is already taken. Try another one.\n";
            continue;
        }

        if (isWinningMove(board, currentPlayer)) {
            displayBoard(board);
            cout << "Player " << currentPlayer << " wins!\n";
            gameOver = true;
        } else if (isBoardFull(board)) {
            displayBoard(board);
            cout << "It's a draw!\n";
            gameOver = true;
        } else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    do {
        playGame();
    } while (askToPlayAgain());

    cout << "Thanks for playing!\n";
    return 0;
}
