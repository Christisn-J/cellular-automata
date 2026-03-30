//
// Created by Christian Jetter on 14.11.24.
//
#include "main.h"

void determineNearestNeighbors(int** ptr, int** arr, int row, int column, int numNN,  int method){
	int lenArr = 4;
	if (numNN != lenArr) return;
  	switch(method){
	case 0:
		arr[0]=&ptr[row-1][column];
		arr[1]=&ptr[row][column-1];
		arr[2]=&ptr[row+1][column];
		arr[3]=&ptr[row][column+1];
		break;
	default:
        for (int i=0; i<lenArr; i++){
        	arr[i]=&ptr[row][column];
        }
	}
}

void allocate(int*** ptr, int rows, int columns){
	printf(">m : (%dx%d)\n", rows, columns);

    int** matrix = (int**) malloc(sizeof(int*) * rows);
    for (int i=0; i<rows; i++){
		matrix[i] = (int*)malloc(columns * sizeof(int));
    }
    *ptr = matrix;
}

void initialize(int** ptr, int rows, int columns){
  	printf(">m : (%dx%d)\n", rows, columns);
  	int value = 0;
    for (int i=0; i<rows; i++){
      for (int j=0; j<columns; j++){
        ptr[i][j] = value;
        value++;
      }
    }
}

void printValueOf(int** ptr, int rows, int columns){
	printf(">pv: %p -> %p:\n\r\t", (void*)&ptr, (void*)ptr);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns; j++) {
		    printf("%02d ", ptr[i][j]);
		}
        printf("\n\r\t");
    }
    printf("\r");
}

void printPointerOf(int** ptr, int rows, int columns){
  	printf(">pp: %p -> %p:\n\r\t", (void*)&ptr, (void*)ptr);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns; j++) {
            printf("%p ", (void*)&ptr[i][j]);
		}
        printf("\n\r\t");
    }
    printf("\r");
}

void destroy(int** ptr, int rows){
  	printf(">f : %p -> %p\n\r\t", (void*)&ptr, (void*)ptr);
    for (int i=0; i<rows; i++){
      	printf("%p ", (void*)ptr[i]);
		free(ptr[i]);
    }
    free(ptr);
    printf("\n");
}


//void setUp(int **ptr) {
////    for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
////        for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
////            // see https://stackoverflow.com/a/21579744/6208997
////            //		    currentBoard[i][j] = rand() & 3;
////            if (i == j){
////                board[i][j] = 1;
////            }
////            if(i == GHOST_CELL_FRAME){
////                board[i][j] = 2;
////            }
////            if(j == GHOST_CELL_FRAME){
////                board[i][j] = 3;
////            }
////        }
////    }
////    board[GHOST_CELL_FRAME][GHOST_CELL_FRAME] = 4;
////    board[GHOST_CELL_FRAME][MAXCOLUMNS-1+GHOST_CELL_FRAME] = 4;
////    board[MAXROWS-1+GHOST_CELL_FRAME][GHOST_CELL_FRAME] = 4;
////    board[MAXROWS-1+GHOST_CELL_FRAME][MAXCOLUMNS-1+GHOST_CELL_FRAME] = 4;
////
////    board[TOTALROWS/2][TOTALCOLUMNS/2] = 8;//4*4;
//}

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

    printf(">Allocate Matrix:\n");
    printf(">mb: %p -> %p\n", (void*)&matrix, (void*)matrix);
    allocate(&matrix, TOTALROWS, TOTALCOLUMNS);
    printf(">ma: %p -> %p\n", (void*)&matrix, (void*)matrix);
    printPointerOf(matrix, TOTALROWS, TOTALCOLUMNS);

    printf(">Inizialize Matrix:\n");
    printf(">mb: %p -> %d\n", (void*)&matrix[point[0]][point[1]], matrix[point[0]][point[1]]);
    initialize(matrix, TOTALROWS, TOTALCOLUMNS);
    printf(">ma: %p -> %d\n", (void*)&matrix[point[0]][point[1]], matrix[point[0]][point[1]]);

    printf(">Show Matrix:\n");
	printValueOf(matrix, TOTALROWS, TOTALCOLUMNS);

#if SIM == 1
    printf(">Allocate Nearest Neighbors:\n");
    printf(">nb: %p -> %p\n", (void*)&nn, (void*)nn);
    allocate(&nn, numNearestNeighbors, 0);
    printf(">na: %p -> %p\n", (void*)&nn, (void*)nn);

    printf(">Inizialize Nearest Neighbors:\n");
    printPointerOf(nn, numNearestNeighbors, 1);

    printf(">Determine Nearest Neighbors:\n");
    determineNearestNeighbors(matrix, nn, point[0], point[1], numNearestNeighbors, methode);
    printPointerOf(nn, numNearestNeighbors, 1);

    printf(">Show Nearest Neighbors:\n");
    printValueOf(nn, numNearestNeighbors, 1);
#endif //SIM

	int t=t_0;
	while(t<t_end) {
		printf(">Show Matrix: %d\n", t);
		printValueOf(matrix, TOTALROWS, TOTALCOLUMNS);
        t++;
//TODO: Sell Courser reset
    }

	printf(">Free Matrix:\n");
	destroy(matrix, TOTALROWS);
#if SIM == 1
	printf(">Free Nearest Neighbors:\n");
	destroy(nn, 0);
#endif //SIM

    printf("\rAssertion passed!\n");
    return 0;
}
