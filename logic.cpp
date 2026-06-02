#include <iostream>
#include <QList>

using namespace std;

const int UNIVERSE_ROWS = 30, UNIVERSE_COLS = 30;

QList<QList<char>> universe = QList<QList<char>>(30, QList<char> (30, ' '));
auto nextUniverse = universe;

void outputUniverse() {
    for (int r = 0; r < UNIVERSE_ROWS; ++r)
        {
            for (int c = 0; c < UNIVERSE_COLS; ++c)
            {
                cout << universe[r][c];
            }
            cout << endl;
        }
}

bool isLife(int row, int col)
{
    int countOfNearLife = 0;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;

            int newRow = row + i;
            int newCol = col + j;

            if (newRow >= 0 && newRow < UNIVERSE_ROWS && newCol >= 0 && newCol < UNIVERSE_COLS) {
                            if (universe[newRow][newCol] == '*') {
                                countOfNearLife++;
                            }
                        }
        }
    }
    if (universe[row][col] == ' ') {
        if (countOfNearLife == 3) return true;
        return false;
    }
    else {
        if (countOfNearLife == 3 || countOfNearLife == 2) return true;
        return false;
    }
}

void changeUniverse(int row, int col, char new_state) {
    universe[row][col] = new_state;
    nextUniverse[row][col] = new_state;
}

QList<QList<char>> getUniverseState() {
    return universe;
}

void nextGeneration() {
    for (int row = 0; row < UNIVERSE_ROWS; ++row) {
            for (int col = 0; col < UNIVERSE_COLS; ++col) {
                if (isLife(row, col) == true) {
                    nextUniverse[row][col] = '*';
                }
                else {
                    nextUniverse[row][col] = ' ';
                }
            }

    }
    universe = nextUniverse;
}
