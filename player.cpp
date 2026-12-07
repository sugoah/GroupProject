#include "player.h"

Aang::Aang() {
    row =1;
    col =1;
    radius = PLAYER_RADIUS;
   player_Color = aangColor;
}

Aang::Aang(int r, int c) {
    row= r;
    col= c;
    radius = PLAYER_RADIUS;
    player_Color = aangColor;
}

int Aang::getRow() const {
    return row;
}
int Aang::getCol() const {
    return col;
}

void Aang::setRow(int r) {
    row= r;
}
void Aang::setCol(int c) {
    col = c;
}

void Aang::drawPlayer(SDL_Plotter& g) const {

    int centerX;
    int centerY;
    int x, y;

    centerX = col * CELL_SIZE + CELL_SIZE / 2;
    centerY = row * CELL_SIZE + CELL_SIZE / 2;

    for (y = -radius; y <= radius; ++y) {

        for (x = -radius; x <= radius; ++x) {

            if (x*x + y*y <= radius*radius) {

                g.plotPixel(centerX + x,
                            centerY + y,
                            player_Color);
            }
        }
    }
    
}


void Aang::movePlayer(const int  maze[ROWS][COLS], char key) {
    int  newRow;
    int  newCol;
    newRow=row;
    newCol=col;

    if (key==UP_ARROW) {
        newRow = newRow -1;
    }
    else if (key == DOWN_ARROW) {
        newRow += 1;
    }
    else if (key == LEFT_ARROW) {
        newCol = newCol-1;
    }
    else if (key == RIGHT_ARROW) {
        newCol += 1;
    }
    if (newRow < ROWS && newRow >=0 && newCol < COLS && newCol >=0) {
        if (maze[newRow][newCol] != 1 && maze[newRow][newCol] != 2 &&
            maze[newRow][newCol] != 3 && maze[newRow][newCol] != 4 ) {
            row= newRow;
            col = newCol;
        }
    }
}
