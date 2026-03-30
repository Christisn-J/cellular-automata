#include <unistd.h>
#include <curses.h>

#include "global.h"
#include "parameter.h"
#include "board.h"
#include "cell.h"

int MAXROWS;
int MAXCOLUMNS;

const unsigned int MILLISEC_SLEEP = 150;

const char START_SCREEN[SS_ROWS][SS_COLS] = {
#if SIM == 0
	"SAND                                                                    ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"",
    "     Choose a seed: <[1] random> <[2] pile>"
#elif SIM == 1
	"FOREST                                                                  ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"                                                                        ",
	"",
	"     Choose a seed: <[1] random> <[2] forest>"
#endif //SIM
};

int main(void) {

    // initialize curses
    initscr();
    cbreak(); // disable line buffering and one character as input at a time
    noecho(); // do not write input back to the screen
    clear(); // probably unneccessary

	// Start color functionality
	if (has_colors() == FALSE) {
		endwin();
		printf("Your terminal does not support color\n");
		return 1;
	}

	start_color();

//	for (int cnt_state = 0; cnt_state < MAX_STATES; cnt_state++) {
//		init_color(cnt_state, MAX_RGB*cnt_state/MAX_STATES, MAX_RGB*cnt_state/MAX_STATES, MAX_RGB*cnt_state/MAX_STATES);
//		init_pair(cnt_state, COLOR_WHITE, cnt_state);
//    }

#if MAX_STATES == 4
#if SIM == 0
	int iColor []= {0, 3, 5, 6}; //{COLOR_BLACK, 3 ,COLOR_MAGENTA, COLOR_YELLOW}; // {0, 3, 5, 6}

    for (int cnt_state = 0; cnt_state < MAX_STATES; cnt_state++) {
		init_pair(cnt_state, COLOR_WHITE, iColor[cnt_state]);
	}
#elif SIM == 1
	int iColor []= {COLOR_BLACK, COLOR_GREEN, COLOR_GREEN, COLOR_RED}; // {0, ...}

	for (int cnt_state = 0; cnt_state < MAX_STATES; cnt_state++) {
		init_pair(cnt_state, iColor[cnt_state], COLOR_BLACK);
	}
#endif //SIM
#endif //MAX_STATES



    // initialize board and allocate a grid the size of the screen
    initializeBoard(currentBoard);
#if SIM == 1
	initializeNearestNeighbors(NN, 4);
#endif //SIM

    int validOption = false;
    do {
		// print statement from ncurses
		int ssi = MAXROWS/2-SS_ROWS/2; // vertical position of start screen
		int ssj = MAXCOLUMNS/2-SS_COLS/2; // horizontal position of start screen
		ssj = ssj < 0 ? 0 : ssj; // avoid error is screen is not wide enough to fit start screen
	    for(int i=ssi; i<ssi+SS_ROWS; i++){
		    mvaddstr(i, ssj, START_SCREEN[i-ssi]);
		}
		refresh();

		// get user input
		char usrInp = getch();

		switch(atoi(&usrInp)) {
		case 1:
		    setUpRandom();
		    validOption = true;
		    break;
		case 2:
#if SIM == 0
		    setUpPile();
#elif SIM == 1
		   	setUpForest();
#endif //SIM
		    validOption = true;
		    break;
		default:
		    mvaddstr(ssi+SS_ROWS+1, ssj+SS_COLS/2-15, "INVALID OPTION. CHOOSE AGAIN!");
		    validOption = false;
		}
    } while (!validOption);

    // dont't interrupt program when no user input is provided to getch()
    nodelay(stdscr, true);

	while(true) {
		printBoardCurrentState();
		sweepBoard();

		usleep(MILLISEC_SLEEP*1000);

		if (getch()!=ERR) break; // exit when a key is pressed
    }

    destroyBoard();
#if SIM == 1
	free(NN);
#endif //SIM
    endwin();
    return 0;
}
