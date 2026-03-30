#include "../include/board.h"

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

void initializeBoard(int** board) {
    // get max rows and collumns from ncurses
    MAXROWS = LINES-1;
    MAXCOLUMNS = COLS;

	TOTALROWS = MAXROWS+GHOST_CELL_FRAME*2;
	TOTALCOLUMNS = MAXCOLUMNS+GHOST_CELL_FRAME*2;

    // allocate memory for board
    currentBoard = (int**)malloc(TOTALROWS * sizeof(int*));
    for (int i=0; i<TOTALROWS; i++){
		currentBoard[i] = (int*)malloc(TOTALCOLUMNS * sizeof(int));
    }
}

void printBoardCurrentState(void) {
    clear(); // clear screen

    for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
		for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
#if SIM == 0
			if(currentBoard[i][j]<4){
					attron(COLOR_PAIR(currentBoard[i][j]));
					mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, ' ');
					attroff(COLOR_PAIR(currentBoard[i][j]));
			} else {
					attron(COLOR_PAIR(1));
					mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, ' ');
					attroff(COLOR_PAIR(1));
		    }
#elif SIM == 1
			switch (currentBoard[i][j]) {
            	case 0:
                  	attron(COLOR_PAIR(currentBoard[i][j]));
				 	mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, ' ');
				  	attroff(COLOR_PAIR(currentBoard[i][j]));
                    break;
                case 1:
                  	attron(COLOR_PAIR(currentBoard[i][j]));
				 	mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, '.');
				  	attroff(COLOR_PAIR(currentBoard[i][j]));
                    break;
                case 2:
                  	attron(COLOR_PAIR(currentBoard[i][j]));
				 	mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, '@');
				  	attroff(COLOR_PAIR(currentBoard[i][j]));
                    break;
                case 3:
                  	attron(COLOR_PAIR(currentBoard[i][j]));
				 	mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, '*');
				  	attroff(COLOR_PAIR(currentBoard[i][j]));
                    break;
				default:
                    attron(COLOR_PAIR(0));
					mvaddch(i-GHOST_CELL_FRAME, j-GHOST_CELL_FRAME, '!');
					attroff(COLOR_PAIR(0));
			}
#endif //SIM

		}
    }
	attron(COLOR_PAIR(0));
    mvaddstr(MAXROWS, MAXCOLUMNS/2-11, "PRESS ANY KEY TO QUIT");
    refresh();
	attroff(COLOR_PAIR(0));
}

void sweepBoard(void) {
    int nextBoard[TOTALROWS][TOTALCOLUMNS];

	// initialize next Board
    for (int i = 0; i < TOTALROWS; i++) {
		for (int j = 0; j < TOTALCOLUMNS; j++) {
		    nextBoard[i][j] = currentBoard[i][j];
		}
    }
	for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
		for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
#if SIM == 0
			if (currentBoard[i][j] >= 4) {
				nextBoard[i][j] -= 4;
				nextBoard[i-1][j] += 1;
				nextBoard[i][j-1] +=1;
				nextBoard[i+1][j] += 1;
				nextBoard[i][j+1] += 1;
			}
#elif SIM == 1
        	switch (currentBoard[i][j]) {
                case 1:
                  	nextBoard[i][j] += 1;
                    break;
                case 2:
                	determineNearestNeighbors(currentBoard, NN, i, j, 4, 0);
					for (int k=0; k < 4; k++) {
                        switch(*NN[k]){
                        	case 0:
                        		*NN[k]=1;
                        }
					}
                	break;
        		case 3:
        			break;
            }
#endif //SIM
        }
    }

#if SIM == 1
    for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
		for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
			switch (currentBoard[i][j]) {
				case 3:
					determineNearestNeighbors(currentBoard, NN, i, j, 4, 0);
					for (int k=0; k < 4; k++) {
						switch(*NN[k]){
							case 1:
								*NN[k]=0;
								break;
							case 2:
								*NN[k]=3;
                                break;
							default:
								*NN[k]=9;
						}
					}
					break;
            }
		}
	}
#endif //SIM

    for (int i = 0; i < TOTALROWS; i++) {
		for (int j = 0; j < TOTALCOLUMNS; j++) {
		    currentBoard[i][j] = nextBoard[i][j];
		}
    }
}

#if SIM == 0
void setUpPile(void) {
	currentBoard[TOTALROWS/2][TOTALCOLUMNS/2] = 10000000;
}
#elif SIM == 1
void setUpForest(void) {
	for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
		for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
					    currentBoard[i][j] = 2;
        }
    }
    currentBoard[GHOST_CELL_FRAME][GHOST_CELL_FRAME] = 3;
}
#endif //SIM

void setUpRandom(void) {
	for (int i = GHOST_CELL_FRAME; i < MAXROWS+GHOST_CELL_FRAME; i++) {
		for (int j = GHOST_CELL_FRAME; j < MAXCOLUMNS+GHOST_CELL_FRAME; j++) {
			// see https://stackoverflow.com/a/21579744/6208997
			currentBoard[i][j] = rand() & MAX_STATES;
        }
    }
}

void destroyBoard(void){
    for (int i=0; i<TOTALROWS; i++){
		free(currentBoard[i]);
    }
    free(currentBoard);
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
