#include <QList>

void outputUniverse();
void changeUniverse(int row, int col, char new_state);
bool isLife(int row, int col);
QList<QList<char>> getUniverseState();
void nextGeneration();
