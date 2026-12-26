#include "game.h"

/* WHAT IT DOES: Draws the menu's black cover and changes its strength by a step.
 * HOW: Holds the strength between 0 and 255.
 * Entry: the step, below 0 to make the picture bright.
 * Exit: the strength that was drawn; a screen waits for 0 or 255. */
/* @implements 0x00718D70 ff7 StepScreenFade */
int StepScreenFade(int fadeStep)
{
    int drawnStrength;

    DrawMenuCover(screenFadeStrength, 0);
    drawnStrength = screenFadeStrength;
    screenFadeStrength += fadeStep;
    if (screenFadeStrength < 0) {
        screenFadeStrength = 0;
    }
    if (screenFadeStrength > 255) {
        screenFadeStrength = 255;
    }
    return drawnStrength;
}
