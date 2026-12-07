#include "game.h"
#include "graphics.h"
#include <cctype>
#include <fstream>

//Data Abstraction
Game::Game() {
    SDL_SetMainReady();
    score = 0;
    highScore = 0;
    newHighScore = false;
    lives = START_LIVES;
    level = 1;
    frame = 0;
    stateTimer = 0;
    catchChain = 0;
    state = TITLE;
    startLevel(1);
}

//Input
void Game::handleKey(char key) {
    char upperKey = static_cast<char>(toupper(static_cast<unsigned char>(key)));

    if (upperKey == 'W') key = UP_ARROW;
    if (upperKey == 'S') key = DOWN_ARROW;
    if (upperKey == 'A') key = LEFT_ARROW;
    if (upperKey == 'D') key = RIGHT_ARROW;

    bool isArrow = key == UP_ARROW || key == DOWN_ARROW ||
                   key == LEFT_ARROW || key == RIGHT_ARROW;

    if (state == TITLE || state == GAME_OVER || state == VICTORY) {
        if (key == ' ') {
            startGame();
        }
        else if (upperKey == 'R') {
            changeState(TITLE, 0);
        }
    }
    else if (state == PAUSED) {
        if (upperKey == 'P') {
            changeState(PLAYING, 0);
        }
        else if (upperKey == 'R') {
            saveHighScore();
            changeState(TITLE, 0);
        }
    }
    else {
        if (isArrow) {
            wantedDirection = key;
        }
        else if (upperKey == 'P' && state == PLAYING) {
            changeState(PAUSED, 0);
        }
        else if (upperKey == 'R') {
            saveHighScore();
            changeState(TITLE, 0);
        }
    }
}

void Game::loadHighScore() {
    ifstream inFile;
    int value = 0;

    inFile.open(HIGH_SCORE_FILE.c_str());
    if (inFile >> value && value > 0) {
        highScore = value;
    }
    inFile.close();
}

//Process
void Game::update() {
    frame++;

    if (state == READY) {
        stateTimer--;
        if (stateTimer <= 0) {
            changeState(PLAYING, 0);
        }
    }
    else if (state == PLAYING) {
        if (douseTimer > 0) {
            douseTimer--;
            if (douseTimer == 0) {
                for (size_t i = 0; i < soldiers.size(); ++i) {
                    soldiers[i].setDoused(false);
                }
            }
        }

        playerTimer--;
        if (playerTimer <= 0) {
            stepPlayer();
            playerTimer = PLAYER_MOVE_DELAY;
            playerStepLength = playerTimer;
        }

        if (state == PLAYING) {
            stepSoldiers();
            checkCaught();
        }

        if (state == PLAYING && countCollectibles(maze) == 0) {
            addPoints(LEVEL_BONUS);
            changeState(LEVEL_CLEAR, 2);
        }
    }
    else if (state == CAUGHT) {
        stateTimer--;
        if (stateTimer <= 0) {
            if (lives <= 0) {
                saveHighScore();
                changeState(GAME_OVER, 0);
            }
            else {
                resetPositions();
                changeState(READY, 2);
            }
        }
    }
    else if (state == LEVEL_CLEAR) {
        stateTimer--;
        if (stateTimer <= 0) {
            if (level >= NUM_LEVELS) {
                saveHighScore();
                changeState(VICTORY, 0);
            }
            else {
                startLevel(level + 1);
                changeState(READY, 2);
            }
        }
    }
}

void Game::stepPlayer() {
    if (canPlayerMove(wantedDirection)) {
        currentDirection = wantedDirection;
    }

    if (currentDirection != NO_DIRECTION) {
        movePlayerStep(currentDirection);
        collectItem();
    }
}

void Game::stepSoldiers() {
    for (size_t i = 0; i < soldiers.size(); ++i) {
        if (soldiers[i].isWaiting()) {
            soldiers[i].countDownWait();
        }
        else {
            if (soldiers[i].readyToStep(stepDelayFor(i))) {
                soldiers[i].moveSoldier(maze, player.getRow(), player.getCol(),
                                      currentDirection);
            }
        }
    }
}

void Game::collectItem() {
    int r = player.getRow();
    int c = player.getCol();
    int value = maze[r][c];

    if (value == PATH) {
        addPoints(PELLET_POINTS);
    }
    else if (value == WATER_TOKEN || value == EARTH_TOKEN ||
             value == FIRE_TOKEN || value == AIR_TOKEN) {
        addPoints(TOKEN_POINTS);
        douseTimer = DOUSE_FRAMES;
        catchChain = 0;
        for (size_t i = 0; i < soldiers.size(); ++i) {
            if (!soldiers[i].isWaiting()) {
                soldiers[i].setDoused(true);
            }
        }
    }

    if (value == PATH || value == WATER_TOKEN || value == EARTH_TOKEN ||
        value == AIR_TOKEN || value == FIRE_TOKEN) {
        maze[r][c] = EMPTY_PATH;
        lastItem = value;
        lastItemRow = r;
        lastItemCol = c;
    }
}

void Game::checkCaught() {
    double playerStep = playerProgress();
    int playerX = smoothPixel(playerPrevCol, player.getCol(), playerStep);
    int playerY = smoothPixel(playerPrevRow, player.getRow(), playerStep);
    int soldierX, soldierY, dx, dy;
    double soldierStep;

    for (size_t i = 0; i < soldiers.size(); ++i) {
        if (soldiers[i].isWaiting()) {
            continue;
        }

        soldierStep = soldierProgress(i);
        soldierX = smoothPixel(soldiers[i].getPrevCol(), soldiers[i].getCol(), soldierStep);
        soldierY = smoothPixel(soldiers[i].getPrevRow(), soldiers[i].getRow(), soldierStep);

        dx = soldierX - playerX;
        dy = soldierY - playerY;
        if (dx * dx + dy * dy < CATCH_DISTANCE * CATCH_DISTANCE) {
            if (soldiers[i].isDoused()) {
                catchChain++;
                int points = ENEMY_POINTS;
                for (int k = 1; k < catchChain; ++k) {
                    points = points * 2;
                }
                addPoints(points);
                soldiers[i].reset(RESPAWN_DELAY);
            }
            else {
                lives--;
                changeState(CAUGHT, 2);
                return;
            }
        }
    }
}

void Game::addPoints(int points) {
    score += points;
    if (score > highScore) {
        highScore = score;
        newHighScore = true;
    }
}

bool Game::canPlayerMove(char direction) const {
    return direction != NO_DIRECTION &&
           !isWall(maze, nextRow(player.getRow(), direction),
                   nextCol(player.getCol(), direction));
}

void Game::movePlayerStep(char direction) {
    int r = player.getRow();
    int c = player.getCol();
    int newRow = nextRow(r, direction);
    int newCol = nextCol(c, direction);

    playerPrevRow = r;
    playerPrevCol = c;

    if (isWall(maze, newRow, newCol)) {
        return;
    }

    if (newRow - r > 1 || r - newRow > 1 || newCol - c > 1 || c - newCol > 1) {
        player.setRow(newRow);
        player.setCol(newCol);
    }
    else {
        player.movePlayer(maze, direction);
    }
}

void Game::placePlayer(int r, int c) {
    player.setRow(r);
    player.setCol(c);
    playerPrevRow = r;
    playerPrevCol = c;
}

int Game::stepDelayFor(size_t index) const {
    int delay = soldierDelay();

    if (soldiers[index].isDoused()) {
        delay = ENEMY_SLOW_DELAY;
    }
    return delay;
}

bool Game::isGliding() const {
    return state == PLAYING || state == PAUSED || state == CAUGHT;
}

double Game::playerProgress() const {
    double progress = 1.0;

    if (isGliding()) {
        progress = 1.0 - static_cast<double>(playerTimer) / playerStepLength;
        if (progress < 0.0) {
            progress = 0.0;
        }
        if (progress > 1.0) {
            progress = 1.0;
        }
    }
    return progress;
}

double Game::soldierProgress(size_t index) const {
    double progress = 1.0;

    if (isGliding()) {
        progress = soldiers[index].getProgress(stepDelayFor(index));
    }
    return progress;
}

int Game::soldierDelay() const {
    return ENEMY_MOVE_DELAY - ENEMY_DELAY_DECREASE * (level - 1);
}

void Game::startGame() {
    score = 0;
    lives = START_LIVES;
    newHighScore = false;
    startLevel(1);
    changeState(READY, 2);
}

void Game::startLevel(int levelNumber) {
    vector<int> soldierRows;
    vector<int> soldierCols;
    string filename = LEVEL_FILE_START + numberToText(levelNumber) + LEVEL_FILE_END;

    level = levelNumber;

    if (!loadLevel(filename, maze, playerStartRow, playerStartCol,
                   soldierRows, soldierCols)) {
        copyMaze(INITIAL_MAZE, maze);
        playerStartRow = 1;
        playerStartCol = 1;
        soldierRows.clear();
        soldierCols.clear();
        soldierRows.push_back(5);  soldierCols.push_back(5);
        soldierRows.push_back(5);  soldierCols.push_back(6);
        soldierRows.push_back(6);  soldierCols.push_back(6);
    }

    soldiers.clear();
    for (size_t i = 0; i < soldierRows.size(); ++i) {
        int type = static_cast<int>(i) % 3;
        soldiers.push_back(FireSoldier(soldierRows[i], soldierCols[i], type,
                                       fireNationRed));
    }
    resetPositions();
}

void Game::resetPositions() {
    placePlayer(playerStartRow, playerStartCol);
    currentDirection = NO_DIRECTION;
    wantedDirection = NO_DIRECTION;
    playerTimer = 0;
    playerStepLength = PLAYER_MOVE_DELAY;
    lastItem = EMPTY_PATH;
    douseTimer = 0;
    catchChain = 0;

    for (size_t i = 0; i < soldiers.size(); ++i) {
        soldiers[i].reset(static_cast<int>(i) * RELEASE_DELAY);
    }

    collectItem();
}

void Game::changeState(int newState, int seconds) {
    state = newState;
    stateTimer = seconds * FPS;
}

//Output
void Game::saveHighScore() const {
    ofstream outFile;

    outFile.open(HIGH_SCORE_FILE.c_str());
    if (outFile) {
        outFile << highScore << endl;
    }
    outFile.close();
}

void Game::draw(SDL_Plotter& g) const {
    vector<string> lines;
    bool blinking = douseTimer > 0 && douseTimer < BLINK_FRAMES &&
                    (frame / 8) % 2 == 0;

    if (state == TITLE) {
        drawTitleScreen(g);
        return;
    }

    drawMaze(maze, g);
    drawItems(maze, g);
    for (size_t i = 0; i < soldiers.size(); ++i) {
        soldiers[i].drawSoldier(g, blinking, soldierProgress(i));
    }

    if (state != CAUGHT || (frame / 6) % 2 == 0) {
        double playerStep = playerProgress();
        if (playerStep < 0.6 && lastItem != EMPTY_PATH &&
            lastItemRow == player.getRow() && lastItemCol == player.getCol()) {
            drawItem(lastItem, lastItemCol * CELL_SIZE + CELL_SIZE / 2,
                     lastItemRow * CELL_SIZE + CELL_SIZE / 2, g);
        }
        if (playerStep >= 1.0) {
            player.drawPlayer(g);
        }
        else {
            drawCircle(smoothPixel(playerPrevCol, player.getCol(), playerStep) + CELL_SIZE / 2,
                       smoothPixel(playerPrevRow, player.getRow(), playerStep) + CELL_SIZE / 2,
                       PLAYER_RADIUS, aangColor, g);
        }
    }

    drawScoreBar(g);

    if (state == READY) {
        lines.push_back("LEVEL " + numberToText(level));
        lines.push_back("READY!");
        drawMessage(lines, aangColor, g);
    }
    else if (state == PAUSED) {
        lines.push_back("PAUSED");
        lines.push_back("P - RESUME");
        lines.push_back("R - MENU");
        drawMessage(lines, aangColor, g);
    }
    else if (state == LEVEL_CLEAR) {
        lines.push_back("LEVEL CLEAR!");
        lines.push_back("BONUS " + numberToText(LEVEL_BONUS));
        drawMessage(lines, aangColor, g);
    }
    else if (state == GAME_OVER || state == VICTORY) {
        if (state == GAME_OVER) {
            lines.push_back("GAME OVER");
        }
        else {
            lines.push_back("YOU WIN!");
        }
        lines.push_back("SCORE " + numberToText(score));
        if (newHighScore) {
            lines.push_back("NEW HIGH SCORE!");
        }
        lines.push_back("SPACE - PLAY AGAIN");
        lines.push_back("R - MENU");
        if (state == GAME_OVER) {
            drawMessage(lines, fireNationRed, g);
        }
        else {
            drawMessage(lines, aangColor, g);
        }
    }
}

void Game::drawScoreBar(SDL_Plotter& g) const {
    const int TOP = WINDOW_HEIGHT;
    const int SCALE = 3;
    int quarter = WINDOW_WIDTH / 4;
    string highText = "HIGH " + numberToText(highScore);
    string effects = "";

    drawRectangle(0, TOP, WINDOW_WIDTH, HUD_HEIGHT, airGray, g);

    drawRectangle(0, TOP, quarter, 4, earthKingdomGreen, g);
    drawRectangle(quarter, TOP, quarter, 4, waterTribeBlue, g);
    drawRectangle(2 * quarter, TOP, quarter, 4, aangColor, g);
    drawRectangle(3 * quarter, TOP, quarter, 4, fireNationRed, g);

    drawText("SCORE " + numberToText(score), 12, TOP + 12, SCALE, TEXT_COLOR, g);
    drawText(highText, WINDOW_WIDTH - 12 - textWidth(highText, SCALE),
             TOP + 12, SCALE, aangColor, g);
    drawText("LEVEL " + numberToText(level) + "/" + numberToText(NUM_LEVELS),
             12, TOP + 36, SCALE, TEXT_COLOR, g);

    if (douseTimer > 0) {
        effects = "DOUSED " + numberToText(douseTimer / FPS + 1);
    }
    drawCenteredText(effects, TOP + 38, 2, aangColor, g);

    for (int i = 0; i < lives; ++i) {
        drawCircle(WINDOW_WIDTH - 20 - i * 24, TOP + 42, 8, aangColor, g);
    }
}

void Game::drawTitleScreen(SDL_Plotter& g) const {
    const int ICON_X = 120;
    const int TEXT_X = 160;
    const int GAP = 40;
    int quarter = WINDOW_WIDTH / 4;
    int y = 200;

    drawRectangle(0, 0, WINDOW_WIDTH, SCREEN_HEIGHT, path, g);

    drawRectangle(0, 0, quarter, 12, earthKingdomGreen, g);
    drawRectangle(quarter, 0, quarter, 12, waterTribeBlue, g);
    drawRectangle(2 * quarter, 0, quarter, 12, airGray, g);
    drawRectangle(3 * quarter, 0, quarter, 12, fireNationRed, g);
    drawRectangle(0, SCREEN_HEIGHT - 12, quarter, 12, earthKingdomGreen, g);
    drawRectangle(quarter, SCREEN_HEIGHT - 12, quarter, 12, waterTribeBlue, g);
    drawRectangle(2 * quarter, SCREEN_HEIGHT - 12, quarter, 12, airGray, g);
    drawRectangle(3 * quarter, SCREEN_HEIGHT - 12, quarter, 12, fireNationRed, g);

    drawCenteredText("FOUR", 34, 7, aangColor, g);
    drawCenteredText("NATIONS", 78, 7, aangColor, g);

    drawCenteredText("THE MAZE CROSSES ALL FOUR NATIONS.", 130, 2, TEXT_COLOR, g);
    drawCenteredText("COLLECT EVERY ORB AND ALL FOUR ELEMENT", 147, 2, TEXT_COLOR, g);
    drawCenteredText("TOKENS WHILE ESCAPING THE FIRE SOLDIERS.", 164, 2, TEXT_COLOR, g);

    drawCircle(ICON_X, y, PLAYER_RADIUS, aangColor, g);
    drawText("YOU", TEXT_X, y - 7, 3, aangColor, g);
    y += GAP;
    drawCircle(ICON_X, y, PELLET_RADIUS, PELLET_COLOR, g);
    drawText("ORB  10", TEXT_X, y - 7, 3, PELLET_COLOR, g);
    y += GAP;
    drawToken(ICON_X - 45, y, BLUE_TOKEN, g);
    drawToken(ICON_X - 15, y, GREEN_TOKEN, g);
    drawToken(ICON_X + 15, y, RED_TOKEN, g);
    drawToken(ICON_X + 45, y, GRAY_TOKEN, g);
    drawText("TOKENS 50", TEXT_X + 45, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawText("ANY TOKEN DOUSES THE SOLDIERS", 60, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawText("FOR " + numberToText(DOUSE_SECONDS) + " SECONDS", 60, y - 7, 3, TEXT_COLOR, g);
    y += GAP + 10;
    drawSoldierLook(ICON_X, y, fireNationRed, false, false, false,
                    LEFT_ARROW, g);
    drawText("FIRE SOLDIER - AVOID!", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawSoldierLook(ICON_X, y, fireNationRed, true, false, false,
                    NO_DIRECTION, g);
    drawText("DOUSED - 200 400 800", TEXT_X, y - 7, 3, TEXT_COLOR, g);

    drawCenteredText("ARROWS OR WASD - MOVE", 530, 2, TEXT_COLOR, g);
    drawCenteredText("P - PAUSE   R - MENU   ESC - QUIT", 548, 2, TEXT_COLOR, g);
    drawCenteredText("HIGH SCORE " + numberToText(highScore), 574, 3, aangColor, g);
    if ((frame / 30) % 2 == 0) {
        drawCenteredText("PRESS SPACE TO START", 610, 3, TEXT_COLOR, g);
    }
}

void Game::drawMessage(const vector<string>& lines, color headingColor,
                       SDL_Plotter& g) const {
    const int HEADING_SCALE = 5;
    const int LINE_SCALE = 3;
    const int LINE_GAP = 26;
    const int PADDING = 22;
    int width = textWidth(lines[0], HEADING_SCALE);
    int height, x, y, textY;

    for (size_t i = 1; i < lines.size(); ++i) {
        width = max(width, textWidth(lines[i], LINE_SCALE));
    }
    width += 2 * PADDING;
    height = 2 * PADDING + 5 * HEADING_SCALE + 6 +
             static_cast<int>(lines.size() - 1) * LINE_GAP;
    x = (WINDOW_WIDTH - width) / 2;
    y = (WINDOW_HEIGHT - height) / 2;

    drawRectangle(x, y, width, height, path, g);
    drawFrame(x, y, width, height, 4, aangColor, g);

    textY = y + PADDING;
    drawCenteredText(lines[0], textY, HEADING_SCALE, headingColor, g);
    textY += 5 * HEADING_SCALE + 16;
    for (size_t i = 1; i < lines.size(); ++i) {
        drawCenteredText(lines[i], textY, LINE_SCALE, TEXT_COLOR, g);
        textY += LINE_GAP;
    }
}

//Assumptions
