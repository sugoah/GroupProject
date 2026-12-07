
#include "maze.h"
//Draw Square Function
void drawSquare(int startX, int startY, int size, color c, SDL_Plotter&g) {
    int x, y;

    for (y = startY; y < startY + size; ++y) {
        for (x = startX; x < startX + size; ++x) {
            g.plotPixel(x, y, c);
        }
    }
}

void drawMaze(const int maze[ROWS][COLS], SDL_Plotter& g) {
    int currentRow;
    int currentCol;
    int x;
    int y;
    for (currentRow =0; currentRow< ROWS; ++currentRow) {
        for (currentCol=0; currentCol < COLS; ++currentCol) {
            x = currentCol * CELL_SIZE;
            y= currentRow * CELL_SIZE;

            if (maze[currentRow][currentCol] == G_WALL) {
                drawSquare(x, y, CELL_SIZE, earthKingdomGreen, g);

            }
            else if  (maze[currentRow][currentCol] == B_WALL) {
                drawSquare(x,y,CELL_SIZE, waterTribeBlue, g);
            }
            else if ( maze[currentRow][currentCol] == Y_WALL) {
                drawSquare(x,y,CELL_SIZE, airGray, g);
                }
            else if (maze[currentRow][currentCol] == R_WALL) {
                drawSquare(x,y,CELL_SIZE, fireNationRed, g);
            }
            else {
                drawSquare(x,y, CELL_SIZE, path, g);
            }

        }
    }

}



