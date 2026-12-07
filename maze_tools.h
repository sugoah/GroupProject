#ifndef SDL_PROJECT_MAZE_TOOLS_H
#define SDL_PROJECT_MAZE_TOOLS_H

#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
#include <string>
#include <vector>
using namespace std;

// description: draws the orb or token for a maze value; nothing for walls or empty paths
// return: void
// precondition: (centerX, centerY) is the center of a square
// postcondition: the item is drawn
void drawItem(int value, int centerX, int centerY, SDL_Plotter& g);

// description: draws every orb and token in the maze, on top of drawMaze()
// return: void
// precondition: there is a valid maze array
// postcondition: all orbs and tokens are drawn on their squares
void drawItems(const int maze[ROWS][COLS], SDL_Plotter& g);

// description: checks if a maze value is one of the four walls
// return: bool
// precondition: value is a maze array value
// postcondition: returns true for G_WALL, B_WALL, Y_WALL or R_WALL
bool isWallValue(int value);

// description: checks if the square at (r, c) is a wall; rows and columns outside the maze wrap around
// return: bool
// precondition: there is a valid maze array
// postcondition: returns true if the square is a wall
bool isWall(const int maze[ROWS][COLS], int r, int c);

// description: keeps a row or column inside the maze by wrapping it to the other side
// return: int
// precondition: size is ROWS or COLS
// postcondition: returns a value from 0 to size - 1
int wrapAround(int value, int size);

// description: finds the row one step away in a direction
// return: int
// precondition: direction is an arrow key value or NO_DIRECTION
// postcondition: returns the new row, wrapped around
int nextRow(int r, char direction);

// description: finds the column one step away in a direction
// return: int
// precondition: direction is an arrow key value or NO_DIRECTION
// postcondition: returns the new column, wrapped around
int nextCol(int c, char direction);

// description: finds the pixel position of a character gliding from one square to the next
// return: int
// precondition: the two indexes are next to each other and progress is from 0.0 to 1.0
// postcondition: returns a pixel position between the two squares
int smoothPixel(int prevIndex, int curIndex, double progress);

// description: gives the direction that points the other way
// return: char
// precondition: direction is an arrow key value or NO_DIRECTION
// postcondition: returns the opposite arrow key value
char oppositeDirection(char direction);

// description: copies one maze array into another
// return: void
// precondition: both arrays are ROWS x COLS
// postcondition: destination holds the same values as source
void copyMaze(const int source[ROWS][COLS], int destination[ROWS][COLS]);

// description: reads a level file: the maze values, the player start, and the soldier starts
// return: bool
// precondition: filename is the path of a level file
// postcondition: the maze and starts are filled in; returns false if the file is missing or bad
bool loadLevel(const string& filename, int maze[ROWS][COLS],
               int& playerRow, int& playerCol,
               vector<int>& enemyRows, vector<int>& enemyCols);

// description: counts the orbs and tokens still in the maze
// return: int
// precondition: there is a valid maze array
// postcondition: returns how many collectibles are left
int countCollectibles(const int maze[ROWS][COLS]);

#endif
