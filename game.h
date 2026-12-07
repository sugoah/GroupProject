#ifndef SDL_PROJECT_GAME_H
#define SDL_PROJECT_GAME_H

#include "game_constants.h"
#include "maze.h"
#include "game_settings.h"
#include "maze_tools.h"
#include "player.h"
#include "enemy.h"
using namespace std;

class Game {
private:
    int maze[ROWS][COLS];
    Aang player;
    int playerPrevRow;
    int playerPrevCol;
    vector<FireSoldier> soldiers;
    int playerStartRow;
    int playerStartCol;

    int state;
    int score;
    int highScore;
    bool newHighScore;
    int lives;
    int level;
    int frame;
    int stateTimer;

    char currentDirection;
    char wantedDirection;
    int playerTimer;
    int playerStepLength;
    int lastItem;
    int lastItemRow;
    int lastItemCol;

    int douseTimer;
    int catchChain;

    void startGame();

    void startLevel(int levelNumber);

    void resetPositions();

    void changeState(int newState, int seconds);

    void stepPlayer();

    void stepSoldiers();

    void collectItem();

    void checkCaught();

    void addPoints(int points);

    int soldierDelay() const;

    int stepDelayFor(size_t index) const;

    bool isGliding() const;

    double playerProgress() const;
    double soldierProgress(size_t index) const;

    bool canPlayerMove(char direction) const;

    void movePlayerStep(char direction);

    void placePlayer(int r, int c);

    void drawScoreBar(SDL_Plotter& g) const;
    void drawTitleScreen(SDL_Plotter& g) const;
    void drawMessage(const vector<string>& lines, color headingColor,
                     SDL_Plotter& g) const;

public:
    Game();

    void handleKey(char key);

    void update();

    void draw(SDL_Plotter& g) const;

    void loadHighScore();
    void saveHighScore() const;
};

#endif
