#include "../include/cell.h"

#if SIM == 0
int aliveNeighbors(int **board, int row, int column) {
    int aliveNeighbors = 0;
    int testRow = 0;

    if (row == 0) {
	testRow = MAXROWS - 1;
    } else {
	testRow = row - 1;
    }

    aliveNeighbors += aliveNeighborsInRow(board, testRow, row, column);

    testRow = row;

    aliveNeighbors += aliveNeighborsInRow(board, testRow, row, column);

    if (row == MAXROWS - 1) {
	testRow = 0;
    } else {
	testRow = row + 1;
    }

    aliveNeighbors += aliveNeighborsInRow(board, testRow, row, column);

    return aliveNeighbors;
}

int aliveNeighborsInRow(int **board, int testRow, int row, int column) {
    int aliveNeighbors = 0;
    int testColumn = 0;

    if (column  == 0) {
	testColumn = MAXCOLUMNS - 1;
    } else {
	testColumn = column - 1;
    }

    aliveNeighbors += board[testRow][testColumn];

    testColumn = column;

    if (testRow != row) {
	aliveNeighbors += board[testRow][testColumn];
    }

    if (column == MAXCOLUMNS - 1) {
	testColumn = 0;
    } else {
	testColumn = column + 1;
    }

    aliveNeighbors += board[testRow][testColumn];

    return aliveNeighbors;
}
#endif //SIM

#if SIM == 1
void initializeNearestNeighbors(int** nn, int numNeighbors){
	// allocate memory for nearestNeighbors (arry of pointer)
	NN = (int**)malloc(numNeighbors * sizeof(int*));
}

void determineNearestNeighbors(int** board, int** nn, int i, int j, int numNN,  int method){

	switch(method){
	case 0:
		if (numNN != 4) return;
		nn[0]=&board[i-1][j];
		nn[1]=&board[i][j-1];
		nn[2]=&board[i+1][j];
		nn[3]=&board[i][j+1];
		break;
	case 1:
		if (numNN != 4) return;
		nn[0]=&board[i][j];
		nn[1]=&board[i][j];
		nn[2]=&board[i][j];
		nn[3]=&board[i][j];
		break;
    }
}
#endif //SIM
