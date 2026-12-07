#include "enemy.h"
#include "graphics.h"
#include <cstdlib>

//Data Abstraction
FireSoldier::FireSoldier() {
    startRow = 1;
    startCol = 1;
    personality = CHASER;
    bodyColor = fireNationRed;
    reset(0);
}

FireSoldier::FireSoldier(int r, int c, int type, color body) {
    startRow = r;
    startCol = c;
    personality = type;
    bodyColor = body;
    reset(0);
}

int FireSoldier::getRow() const {
    return row;
}

int FireSoldier::getCol() const {
    return col;
}

int FireSoldier::getPrevRow() const {
    return prevRow;
}

int FireSoldier::getPrevCol() const {
    return prevCol;
}

bool FireSoldier::isDoused() const {
    return doused;
}

void FireSoldier::setDoused(bool value) {
    if (value && !doused) {
        direction = oppositeDirection(direction);
    }
    doused = value;
}

bool FireSoldier::isWaiting() const {
    return waitTimer > 0;
}

//Input

//Process
void FireSoldier::reset(int waitFrames) {
    row = startRow;
    col = startCol;
    prevRow = row;
    prevCol = col;
    direction = NO_DIRECTION;
    doused = false;
    waitTimer = waitFrames;
    stepTimer = 0;
}

bool FireSoldier::readyToStep(int delay) {
    bool ready = false;

    stepTimer++;
    if (stepTimer >= delay) {
        stepTimer = 0;
        ready = true;
    }
    return ready;
}

double FireSoldier::getProgress(int delay) const {
    double progress = static_cast<double>(stepTimer) / delay;

    if (progress > 1.0) {
        progress = 1.0;
    }
    return progress;
}

void FireSoldier::countDownWait() {
    if (waitTimer > 0) {
        waitTimer--;
    }
}

void FireSoldier::moveSoldier(const int maze[ROWS][COLS], int playerRow,
                            int playerCol, char playerDirection) {
    const char ALL_DIRECTIONS[4] = {UP_ARROW, LEFT_ARROW, DOWN_ARROW, RIGHT_ARROW};
    vector<char> choices;
    char chosen = NO_DIRECTION;
    int targetRow = playerRow;
    int targetCol = playerCol;
    int bestDistance = -1;
    int distance, newRow, newCol, rowDiff, colDiff;

    for (int i = 0; i < 4; ++i) {
        if (ALL_DIRECTIONS[i] != oppositeDirection(direction) &&
            !isWall(maze, nextRow(row, ALL_DIRECTIONS[i]),
                    nextCol(col, ALL_DIRECTIONS[i]))) {
            choices.push_back(ALL_DIRECTIONS[i]);
        }
    }

    if (choices.empty()) {
        chosen = oppositeDirection(direction);
    }
    else if (doused || (personality == WANDERER && rand() % 2 == 0)) {
        chosen = choices[rand() % choices.size()];
    }
    else {
        if (personality == AMBUSHER) {
            for (int i = 0; i < 3; ++i) {
                targetRow = nextRow(targetRow, playerDirection);
                targetCol = nextCol(targetCol, playerDirection);
            }
        }

        for (size_t i = 0; i < choices.size(); ++i) {
            newRow = nextRow(row, choices[i]);
            newCol = nextCol(col, choices[i]);
            rowDiff = newRow - targetRow;
            colDiff = newCol - targetCol;
            distance = rowDiff * rowDiff + colDiff * colDiff;

            if (bestDistance < 0 || distance < bestDistance) {
                bestDistance = distance;
                chosen = choices[i];
            }
        }
    }

    prevRow = row;
    prevCol = col;
    if (chosen != NO_DIRECTION &&
        !isWall(maze, nextRow(row, chosen), nextCol(col, chosen))) {
        direction = chosen;
        row = nextRow(row, chosen);
        col = nextCol(col, chosen);
    }
}

//Output
void FireSoldier::drawSoldier(SDL_Plotter& g, bool blinking,
                              double progress) const {
    int centerX = smoothPixel(prevCol, col, progress) + CELL_SIZE / 2;
    int centerY = smoothPixel(prevRow, row, progress) + CELL_SIZE / 2;

    drawSoldierLook(centerX, centerY, bodyColor, doused, blinking && doused,
                    isWaiting(), direction, g);
}

void drawSoldierLook(int centerX, int centerY, color body,
                     bool isDoused, bool isBlinking, bool isWaiting,
                     char lookDirection, SDL_Plotter& g) {
    color bodyNow = body;
    int x, y;
    int lookX = 0;
    int lookY = 0;

    if (isDoused) {
        if (isBlinking) {
            bodyNow = EYE_WHITE;
        }
        else {
            bodyNow = waterTribeBlue;
        }
    }
    if (isWaiting) {
        bodyNow = color(bodyNow.R / 2, bodyNow.G / 2, bodyNow.B / 2);
    }

    for (y = -ENEMY_RADIUS; y <= ENEMY_RADIUS; ++y) {
        for (x = -ENEMY_RADIUS; x <= ENEMY_RADIUS; ++x) {
            if (x*x + y*y <= ENEMY_RADIUS*ENEMY_RADIUS) {
                g.plotPixel(centerX + x, centerY + y, bodyNow);
            }
        }
    }

    if (lookDirection == LEFT_ARROW)  lookX = -2;
    if (lookDirection == RIGHT_ARROW) lookX = 2;
    if (lookDirection == UP_ARROW)    lookY = -2;
    if (lookDirection == DOWN_ARROW)  lookY = 2;

    drawCircle(centerX - 6, centerY - 2, 4, EYE_WHITE, g);
    drawCircle(centerX + 6, centerY - 2, 4, EYE_WHITE, g);
    drawCircle(centerX - 6 + lookX, centerY - 2 + lookY, 2, EYE_BLACK, g);
    drawCircle(centerX + 6 + lookX, centerY - 2 + lookY, 2, EYE_BLACK, g);

    if (!isDoused) {
        drawTriangle(centerX - 11, centerY - 9, centerX - 2, centerY - 6,
                     centerX - 11, centerY - 6, EYE_BLACK, g);
        drawTriangle(centerX + 11, centerY - 9, centerX + 2, centerY - 6,
                     centerX + 11, centerY - 6, EYE_BLACK, g);
    }
}

//Assumptions
