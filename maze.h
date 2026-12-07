
#ifndef SDL_PROJECT_MAZE_H
#define SDL_PROJECT_MAZE_H

#include "SDL_Plotter.h"
#include "game_constants.h"
using namespace std;



// description:Uses the given inputs to draw 1 colored
// square in the graphics window
// return: void
// precondition:  there must be valid input values*
// postcondition:  displays a colored square in the graphics window*

void drawSquare(int startX, int startY, int size, color c, SDL_Plotter&g);


// description: draws maze based on array values*
// return: void
// precondition:  there must be a valid maze array*
// postcondition:  displays colored maze based on the given values

void drawMaze(const int maze[ROWS][COLS], SDL_Plotter& g);




#endif //SDL_PROJECT_MAZE_H
