#include <iostream>
#include <cstdlib>
#include <ctime>
#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
#include "game.h"

using namespace std;

int main() {
    //Data Abstraction
    Game game;
    SDL_Plotter g(SCREEN_HEIGHT, WINDOW_WIDTH, false);
    char key;
    Uint32 frameStart;
    Uint32 frameTime;

    //Input
    game.loadHighScore();

    //Process
    srand(static_cast<unsigned int>(time(0)));
    while (!g.getQuit()) {
        frameStart = SDL_GetTicks();

        while (g.kbhit()) {
            key = g.getKey();
            game.handleKey(key);
        }

        game.update();
        game.draw(g);
        g.update();

        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < static_cast<Uint32>(FRAME_DELAY)) {
            g.Sleep(FRAME_DELAY - frameTime);
        }
    }

    //Output
    game.saveHighScore();

    //Assumptions

    return 0;
}
