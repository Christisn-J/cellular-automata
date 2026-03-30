//
// Created by Christian Jetter on 09.01.25.
//
#ifndef UNIT_TESTS
#define UNIT_TESTS

#include <stdlib.h>

#include <assert.h>

#include "../include/global.h"
#include "../include/parameter.h"

int main(void) {
   	int MAXROWS = 3;
    int MAXCOLUMNS = 3;

	TOTALROWS = MAXROWS+GHOST_CELL_FRAME*2;
	TOTALCOLUMNS = MAXCOLUMNS+GHOST_CELL_FRAME*2;

	int t_0 = 0;
	int t_end = 1;

	int** matrix = NULL;
	int point [] = {1, 1};

#if SIM == 1
    int** nn = NULL;
    int methode = 0;
    int numNearestNeighbors = 4;
#endif //SIM

    return 0;
}
#endif //UNIT_TESTS


