#ifndef SDL_PROJECT_GAME_SETTINGS_H
#define SDL_PROJECT_GAME_SETTINGS_H

#include "game_constants.h"
#include <string>
using namespace std;

const int EMPTY_PATH = 9;

const char NO_DIRECTION = 0;

const int HUD_HEIGHT = 60;
const int SCREEN_HEIGHT = WINDOW_HEIGHT + HUD_HEIGHT;

const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;

const int NUM_LEVELS = 3;
const int START_LIVES = 3;

const int PLAYER_MOVE_DELAY = 11;
const int ENEMY_MOVE_DELAY = 19;
const int ENEMY_DELAY_DECREASE = 2;
const int ENEMY_SLOW_DELAY = 26;

const int DOUSE_SECONDS = 9;
const int DOUSE_FRAMES = DOUSE_SECONDS * FPS;
const int BLINK_FRAMES = 2 * FPS;

const int CATCH_DISTANCE = 28;

const int RELEASE_DELAY = 3 * FPS;
const int RESPAWN_DELAY = 3 * FPS;

const int TITLE = 0;
const int READY = 1;
const int PLAYING = 2;
const int PAUSED = 3;
const int CAUGHT = 4;
const int LEVEL_CLEAR = 5;
const int GAME_OVER = 6;
const int VICTORY = 7;

const int CHASER = 0;
const int AMBUSHER = 1;
const int WANDERER = 2;

const int PELLET_POINTS = 10;
const int ENEMY_POINTS = 200;
const int LEVEL_BONUS = 500;

const int PELLET_RADIUS = CELL_SIZE / 12;
const int ENEMY_RADIUS = CELL_SIZE / 3;

const string HIGH_SCORE_FILE = "highscore.txt";
const string LEVEL_FILE_START = "levels/level";
const string LEVEL_FILE_END = ".txt";

const color PELLET_COLOR(255, 255, 255);
const color TEXT_COLOR(255, 255, 255);
const color EYE_WHITE(255, 255, 255);
const color EYE_BLACK(0, 0, 0);

#endif
