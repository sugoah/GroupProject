//
// Created by valen on 12/5/2026.
//

#ifndef SDL_PROJECT_PLAYER_H
#define SDL_PROJECT_PLAYER_H
#include "game_constants.h"
using namespace std;

class Aang {
private:
    int row;
    int col;
    int radius;
    color player_Color;


public:
    Aang();

    Aang(int r, int c);


    // description: returns the current row*
    // return: int
    // precondition:  there must be a valid row value*
    // postcondition: returns the row value *
   
    int getRow() const;


    // description: returns the current column*
    // return: int  *
    // precondition:  there must be a valid column value*
    // postcondition: returns the column value *
    int getCol() const;


    // description: sets the row value*
    // return: void
    // precondition:  there must be a valid r value
    // postcondition: sets the row variable with value r *

    void setRow(int r);


    // description: sets the column value *
    // return: void  *
    // precondition:  there must be a valid c value*
    // postcondition: sets the column variable with value c
    void setCol(int c);


    //  Description: draws the player inside the window
    //  Return: none
    // Precondition: player has a valid input variable and maze exists
    // Postcondition: returns a circle to represent the player

    void drawPlayer(SDL_Plotter& g) const;


    // description:  moves the player based on which arrow key is pressed*
    // return: void
    // precondition:  a key must be hit*
    // postcondition: moves the player across the maze
    void movePlayer(const int maze[ROWS][COLS], char key);

};
#endif //SDL_PROJECT_PLAYER_H
