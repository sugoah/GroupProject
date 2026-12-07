#ifndef SDL_PROJECT_ENEMY_H
#define SDL_PROJECT_ENEMY_H

#include "game_constants.h"
#include "game_settings.h"
#include "maze_tools.h"
using namespace std;

class FireSoldier {
private:
    int row;
    int col;
    int prevRow;
    int prevCol;
    int startRow;
    int startCol;
    char direction;
    int personality;
    color bodyColor;
    bool doused;
    int waitTimer;
    int stepTimer;

public:
    FireSoldier();

    FireSoldier(int r, int c, int type, color body);

    int getRow() const;
    int getCol() const;

    int getPrevRow() const;
    int getPrevCol() const;

    bool isDoused() const;

    void setDoused(bool value);

    bool isWaiting() const;

    void reset(int waitFrames);

    void countDownWait();

    void moveSoldier(const int maze[ROWS][COLS], int playerRow,
                    int playerCol, char playerDirection);

    void drawSoldier(SDL_Plotter& g, bool blinking,
                     double progress) const;

    bool readyToStep(int delay);

    double getProgress(int delay) const;

};

// description: draws a fire soldier anywhere on the screen
// return: void
// precondition: (centerX, centerY) is the center of the soldier
// postcondition: the soldier is drawn
void drawSoldierLook(int centerX, int centerY, color body,
                     bool isDoused, bool isBlinking, bool isWaiting,
                     char lookDirection, SDL_Plotter& g);

#endif
