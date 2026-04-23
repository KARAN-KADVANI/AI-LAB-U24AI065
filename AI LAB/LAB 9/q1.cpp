#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Performance tracking
int nodesExpanded = 0;

// Function prototypes following your handwritten pseudocode
int max_value(char board[3][3]);
int min_value(char board[3][3]);

// Utility: Check if game is over and return score
// +10 for Win (X), -10 for Loss (O), 0 for Draw
int utility(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == 'X') return 10;
            if (board[i][0] == 'O') return -10;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == 'X') return 10;
            if (board[0][i] == 'O') return -10;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == 'X') return 10;
        if (board[0][0] == 'O') return -10;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == 'X') return 10;
        if (board[0][2] == 'O') return -10;
    }
    return 0;
}

bool isFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '_') return false;
    return true;
}

// MAX-VALUE function
int max_value(char board[3][3]) {
    nodesExpanded++;
    int score = utility(board);
    if (score == 10 || score == -10 || isFull(board)) return score;

    int v = -1000; // Represents -infinity
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = 'X'; // Action 'a' leading to state 's'
                v = max(v, min_value(board));
                board[i][j] = '_'; // Backtrack
            }
        }
    }
    return v;
}

// MIN-VALUE function
int min_value(char board[3][3]) {
    nodesExpanded++;
    int score = utility(board);
    if (score == 10 || score == -10 || isFull(board)) return score;

    int v = 1000; // Represents +infinity
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = 'O';
                v = min(v, max_value(board));
                board[i][j] = '_';
            }
        }
    }
    return v;
}

// MINIMAX-DECISION function
void findBestMove(char board[3][3]) {
    int bestVal = -1000;
    int row = -1, col = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = 'X';
                int moveVal = min_value(board);
                board[i][j] = '_';
                if (moveVal > bestVal) {
                    row = i; col = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    cout << "Best Move: (" << row << "," << col << ") with Utility: " << bestVal << endl;
}

int main() {
    char board[3][3] = {
        {'X', 'O', 'X'},
        {'_', 'O', '_'},
        {'_', '_', '_'}
    };

    cout << "Current State Expansion Analysis:" << endl;
    findBestMove(board);
    cout << "Total Nodes Evaluated (Performance): " << nodesExpanded << endl;

    return 0;
}