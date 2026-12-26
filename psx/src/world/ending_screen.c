/* The same code as field/ending/ending_screen.c, with the addresses of world (tools/clone.py). */
#include "ff7.h"
s32 VSync(s32 mode);
s32 BreakDraw(void);
s32 IsIdleGPU(s32 tries);
void DrawingStop(void);

/*
 * @routine world 800A3908 DrawingStop
 * WHAT IT DOES: Stops what the graphics processor is drawing and waits until it is still.
 * HOW: Tries once a screen time until the library can break the list. The map calls it when it
 *      ends and before the main menu opens.
 * Entry: nothing. Exit: nothing.
 */
void DrawingStop(void)
{
    s32 left;

    while ((left = BreakDraw()) == -1) {
        VSync(0);
    }
    if (left != 0) {
        while (IsIdleGPU(1) != 0) {
        }
    }
}
