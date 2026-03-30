#ifndef GOL_BOARD_H
#define GOL_BOARD_H

#include <curses.h>
#include <stdlib.h>

#include "global.h"
#include "parameter.h"
#include "cell.h"


// to be allocated depending on screen size
int** currentBoard;

void allocate(int*** ptr, int rows, int columns);
void initialize(int** ptr, int rows, int columns);

void initializeBoard(int** board);

void sweepBoard(void);
void printBoardCurrentState(void);

void setUpRandom(void);
#if SIM == 0
void setUpPile(void);
#elif SIM == 1
void setUpForest(void);
#endif //SIM

void destroyBoard(void);

void destroy(int** ptr, int rows);

#endif // GOL_BOARD_H
