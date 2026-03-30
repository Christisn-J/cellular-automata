#ifndef GOL_GLOBAL_H
#define GOL_GLOBAL_H

//TODO: These should not be global!
//      Leave it like this for now as dynamically set screen size is a new feature
extern int MAXROWS;
extern int MAXCOLUMNS;

int TOTALROWS;
int TOTALCOLUMNS;

#define SS_ROWS 9
#define SS_COLS 73
#define MAX_RGB 1000
#define NUMBER_OF_NEIGHBORS 4


#endif // GOL_GLOBAL_H

