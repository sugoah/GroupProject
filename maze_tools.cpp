#include "maze_tools.h"
#include "graphics.h"
#include <fstream>
#include <iostream>

//Data Abstraction

//Input
bool loadLevel(const string& filename, int maze[ROWS][COLS],
               int& playerRow, int& playerCol,
               vector<int>& enemyRows, vector<int>& enemyCols) {
    ifstream inFile;
    int fileMaze[ROWS][COLS];
    int enemyCount;
    int r, c;
    bool valid = true;

    inFile.open(filename.c_str());
    if (!inFile) {
        cout << "Could not open " << filename << endl;
        return false;
    }

    for (int i = 0; i < ROWS && valid; ++i) {
        for (int j = 0; j < COLS && valid; ++j) {
            if (!(inFile >> fileMaze[i][j]) ||
                fileMaze[i][j] < PATH || fileMaze[i][j] > EMPTY_PATH) {
                cout << filename << ": bad value at row " << i
                     << ", column " << j << endl;
                valid = false;
            }
        }
    }

    if (valid && !(inFile >> playerRow >> playerCol)) {
        cout << filename << ": missing player start" << endl;
        valid = false;
    }

    if (valid && !(inFile >> enemyCount)) {
        cout << filename << ": missing number of fire soldiers" << endl;
        valid = false;
    }
    if (valid) {
        enemyRows.clear();
        enemyCols.clear();
        for (int i = 0; i < enemyCount && valid; ++i) {
            if (inFile >> r >> c) {
                enemyRows.push_back(r);
                enemyCols.push_back(c);
            }
            else {
                cout << filename << ": missing fire soldier start" << endl;
                valid = false;
            }
        }
    }
    inFile.close();

    if (valid) {
        copyMaze(fileMaze, maze);
    }
    return valid;
}

//Process
bool isWallValue(int value) {
    return value == G_WALL || value == B_WALL ||
           value == Y_WALL || value == R_WALL;
}

bool isWall(const int maze[ROWS][COLS], int r, int c) {
    return isWallValue(maze[wrapAround(r, ROWS)][wrapAround(c, COLS)]);
}

int wrapAround(int value, int size) {
    return (value % size + size) % size;
}

int nextRow(int r, char direction) {
    if (direction == UP_ARROW) {
        r = r - 1;
    }
    else if (direction == DOWN_ARROW) {
        r = r + 1;
    }
    return wrapAround(r, ROWS);
}

int nextCol(int c, char direction) {
    if (direction == LEFT_ARROW) {
        c = c - 1;
    }
    else if (direction == RIGHT_ARROW) {
        c = c + 1;
    }
    return wrapAround(c, COLS);
}

int smoothPixel(int prevIndex, int curIndex, double progress) {
    int difference = curIndex - prevIndex;
    int pixel = curIndex * CELL_SIZE;

    double distance;

    if (difference == 1 || difference == -1) {
        distance = difference * CELL_SIZE * progress;

        if (distance >= 0) {
            distance = distance + 0.5;
        }
        else {
            distance = distance - 0.5;
        }
        pixel = prevIndex * CELL_SIZE + static_cast<int>(distance);
    }
    return pixel;
}

char oppositeDirection(char direction) {
    char opposite = NO_DIRECTION;

    if (direction == UP_ARROW) {
        opposite = DOWN_ARROW;
    }
    else if (direction == DOWN_ARROW) {
        opposite = UP_ARROW;
    }
    else if (direction == LEFT_ARROW) {
        opposite = RIGHT_ARROW;
    }
    else if (direction == RIGHT_ARROW) {
        opposite = LEFT_ARROW;
    }
    return opposite;
}

void copyMaze(const int source[ROWS][COLS], int destination[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            destination[i][j] = source[i][j];
        }
    }
}

int countCollectibles(const int maze[ROWS][COLS]) {
    int count = 0;

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (maze[i][j] == PATH || maze[i][j] == WATER_TOKEN ||
                maze[i][j] == EARTH_TOKEN || maze[i][j] == FIRE_TOKEN ||
                maze[i][j] == AIR_TOKEN) {
                count++;
            }
        }
    }
    return count;
}

//Output
void drawItem(int value, int centerX, int centerY, SDL_Plotter& g) {
    if (value == PATH) {
        drawCircle(centerX, centerY, PELLET_RADIUS, PELLET_COLOR, g);
    }
    else if (value == WATER_TOKEN) {
        drawToken(centerX, centerY, BLUE_TOKEN, g);
    }
    else if (value == EARTH_TOKEN) {
        drawToken(centerX, centerY, GREEN_TOKEN, g);
    }
    else if (value == FIRE_TOKEN) {
        drawToken(centerX, centerY, RED_TOKEN, g);
    }
    else if (value == AIR_TOKEN) {
        drawToken(centerX, centerY, GRAY_TOKEN, g);
    }
}

void drawItems(const int maze[ROWS][COLS], SDL_Plotter& g) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            drawItem(maze[i][j], j * CELL_SIZE + CELL_SIZE / 2,
                     i * CELL_SIZE + CELL_SIZE / 2, g);
        }
    }
}

//Assumptions
