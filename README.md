# Four Nations

A maze-chase game in **C++11** and **SDL2**, made as a group project for our C++ programming course. It's inspired by the Google PAC-MAN Doodle and set in a maze divided into four colored nations.



## The game

Move through the maze collecting every orb and all four element tokens, and stay away from the fire soldiers.

- Clear all **3 levels** to win.
- You have **3 lives**. Lose them all and the game is over.

### Features
- Three levels loaded from text files. The soldiers get faster each level.
- Four element tokens: any of them douses the soldiers for 9 seconds so you can catch them
- Fire soldiers with three chase styles: chaser, ambusher and wanderer
- Smooth movement that glides between squares
- Fair catches: a soldier only gets you when the circles actually touch
- A side tunnel that wraps to the other side of the maze
- Score, lives and a high score that is saved between games
- Title, pause, game-over and victory screens

## Controls

| Key | Action |
|---|---|
| Arrow keys / W A S D | Move (you keep going until you hit a wall) |
| Space | Start / play again |
| P | Pause / resume |
| R | Back to the menu |
| Esc | Quit |

## Scoring and tokens

| Item | Points | Effect |
|---|---|---|
| Orb | 10 | none |
| Token (🔵 water, 🟢 earth, 🔴 fire or ⚪ air) | 50 | Soldiers are doused for 9 s |
| Doused soldier caught | 200, 400, 800 | Doubles for each soldier caught during one douse |
| Clear a level | 500 | Bonus |

While doused, soldiers turn blue, slow down and wander. They blink white for the last 2 seconds before they're dangerous again.

## Building and running (CLion on Windows)

1. Clone the repository and open the folder in CLion.
2. Put the 64-bit MinGW development files for **SDL2** and **SDL2_mixer** (from the `x86_64-w64-mingw32` folders of the downloads) in a folder called **`SDL2.0`** inside the project. It should contain `bin`, `include` and `lib`.
3. Add the course's unchanged **`SDL_Plotter.h`** and **`SDL_Plotter.cpp`** to the project folder.
4. Go to **File → Reload CMake Project**.
5. Choose the **GroupProjectDueTDY** configuration and click **Run**.

After each build, CMake copies the SDL DLLs and the `levels` folder next to the `.exe`.

`CMakeLists.txt` builds two programs:

| Program | Starts in | What it is |
|---|---|---|
| **GroupProjectDueTDY** | `game_main.cpp` | The full game |
| **TeamMainTest** | `main.cpp` | Our first test program, which draws the maze and prints key codes |

Both use a plain `int main()`. CMake turns on `SDL_MAIN_HANDLED`, so SDL doesn't need its own `main` on Windows.

## Project structure

| File | Purpose |
|---|---|
| `game_main.cpp` | Starts the game and runs the main loop (about 60 frames per second) |
| `game.h` / `game.cpp` | `Game` class: input, rules, scoring, lives, levels, the douse effect, screens, high score |
| `player.h` / `player.cpp` | Player class: position, movement and drawing |
| `enemy.h` / `enemy.cpp` | `FireSoldier` class: chase AI, doused state, drawing |
| `maze.h` / `maze.cpp` | Draws the maze walls and paths |
| `maze_tools.h` / `maze_tools.cpp` | Wall checks, tunnel wraparound, level loading, drawing orbs and tokens, gliding positions |
| `graphics.h` / `graphics.cpp` | Rectangles, circles, triangles and a 3x5 pixel font |
| `game_constants.h` | Maze size, the starting maze, nation colors, token values |
| `game_settings.h` | Speeds, timers, points, screen numbers, file names |
| `levels/level1.txt` - `level3.txt` | Level layouts |
| `main.cpp` | Early test program |
| `SDL_Plotter.h` / `SDL_Plotter.cpp` | Provided by the course and used **unchanged** |

## Level file format

Each level file has three parts.

**1. The grid:** 12 lines of 12 numbers, using these codes:

| Code | Meaning |
|---|---|
| 0 | Path with an orb |
| 1-4 | Walls (green, blue, gray, red) |
| 5-8 | Water, earth, fire and air tokens |
| 9 | Empty path |

**2. The player's start:** one line with `row col`.

**3. The soldiers:** one line with the number of soldiers, then one `row col` line for each soldier.

If a level file can't be opened, the game falls back to the starting maze in `game_constants.h`.

## Adjusting the difficulty

These values are in `game_settings.h`:

| Setting | Default | Effect |
|---|---|---|
| `CATCH_DISTANCE` | 28 | How close the circles must get to count as a catch. Smaller is easier. |
| `ENEMY_MOVE_DELAY` | 19 | Frames between soldier steps on level 1. Bigger means slower soldiers. |
| `PLAYER_MOVE_DELAY` | 11 | Frames between player steps. Smaller means a faster player. |
| `START_LIVES` | 3 | Lives at the start of a game. |
| `DOUSE_SECONDS` | 9 | How long a token keeps the soldiers doused. |

## How it works

- **Game loop:** each frame, the game reads keys, updates the rules, draws, then waits out the rest of the frame.
- **Screens:** the current screen is stored as a number (`TITLE`, `READY`, `PLAYING`, `PAUSED`, `CAUGHT`, `LEVEL_CLEAR`, `GAME_OVER`, `VICTORY`), and branches decide what each screen does.
- **Movement:** the rules work one square at a time. The drawing glides each character from its previous square to its current one, based on how far it is through its step.
- **Soldier AI:** at each square, a soldier picks the open direction closest to its target. It never turns straight back unless it's stuck.
- **Catching:** the game measures the distance between where the player and each soldier are drawn, so a catch only happens when the circles touch.

## C++ concepts used

- Variables and expressions
- Branches
- Loops
- Arrays (the maze grid and the font)
- Vectors (the soldiers and the level starts)
- Functions
- Classes and objects
- File streams (the levels and the high score)

## Credits

- **Team:** Eric Lopez, Gabriel Ramirez, Katerina Stathatos, Laura Stathatos, Caitlin Valencia
- **SDL_Plotter:** provided by Professor John.
- Built with [SDL2](https://www.libsdl.org/) and SDL2_mixer
