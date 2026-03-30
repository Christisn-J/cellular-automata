#ifndef GOL_CELL_H
#define GOL_CELL_H

#include <stdlib.h>

#include "global.h"
#include "parameter.h"

#if SIM == 0
int aliveNeighbors(int** board, int row, int column);
int aliveNeighborsInRow(int** board, int testRow, int row, int column);
#endif //SIM

#if SIM == 1
// to be allocated depending on methode
int** NN;

// to be allocated depending on
//int** currentFlames;

void initializeNearestNeighbors(int** nn, int numNN);
void determineNearestNeighbors(int** board, int** nn, int row, int column, int numNN,  int method);
#endif //SIM

#endif // GOL_CELL_H
