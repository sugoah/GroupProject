#ifndef SDL_PROJECT_GRAPHICS_H
#define SDL_PROJECT_GRAPHICS_H

#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
using namespace std;

// description: draws a filled rectangle
// return: void
// precondition: (x, y) is the top-left corner
// postcondition: a width x height rectangle is drawn
void drawRectangle(int x, int y, int width, int height, color c,
                   SDL_Plotter& g);

// description: draws a rectangle outline
// return: void
// precondition: (x, y) is the top-left corner and thickness is more than 0
// postcondition: the border of the rectangle is drawn
void drawFrame(int x, int y, int width, int height, int thickness,
               color c, SDL_Plotter& g);

// description: draws a filled circle
// return: void
// precondition: radius is 0 or more
// postcondition: a circle centered on (centerX, centerY) is drawn
void drawCircle(int centerX, int centerY, int radius, color c,
                SDL_Plotter& g);

// description: draws a filled triangle from its three corners
// return: void
// precondition: none
// postcondition: the triangle is drawn
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3,
                  color c, SDL_Plotter& g);

// description: draws an element token with a light ring and a small shine
// return: void
// precondition: (centerX, centerY) is the center of a path square
// postcondition: the token is drawn
void drawToken(int centerX, int centerY, color c, SDL_Plotter& g);

// description: draws text with a 3x5 pixel font that supports A-Z, 0-9, space and : ! - . /
// return: void
// precondition: (x, y) is the top-left corner of the text
// postcondition: the text is drawn
void drawText(const string& text, int x, int y, int scale, color c,
              SDL_Plotter& g);

// description: finds how wide some text will be when drawn
// return: int
// precondition: scale is more than 0
// postcondition: returns the width in pixels
int textWidth(const string& text, int scale);

// description: draws text centered left to right in the window
// return: void
// precondition: y is the top of the text
// postcondition: the text is drawn in the middle of the window
void drawCenteredText(const string& text, int y, int scale, color c,
                      SDL_Plotter& g);

// description: turns a whole number into text
// return: string
// precondition: none
// postcondition: returns the number as a string
string numberToText(int number);

#endif
