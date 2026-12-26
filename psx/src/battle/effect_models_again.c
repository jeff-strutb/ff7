/* The same code as battle/effect_models.c, with the addresses of battle (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 166               /* the battle's picture ends above the menu */
s32 ScatteredTriangleIsOffScreen(s32 a, s32 b, s32 c);
s32 ScatteredQuadIsOffScreen(s32 a, s32 b, s32 c, s32 d);

/*
 * @behaves battle 800D8304 ScatteredTriangleIsOffScreen
 * WHAT IT DOES: Tells whether a triangle lies outside the battle's picture.
 * HOW: It does when all corners are past the same edge. A corner has x in its lower half and y in the upper one. The
 *      original is written in assembly: it goes back to its caller, or straight on to the next face.
 * Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
 */
s32 ScatteredTriangleIsOffScreen(s32 a, s32 b, s32 c)
{
    if ((s16)a >= 0) {
        if ((s16)a >= SCREEN_WIDTH && (s16)b >= SCREEN_WIDTH && (s16)c >= SCREEN_WIDTH) {
            return 1;
        }
    } else if ((s16)b < 0 && (s16)c < 0) {
        return 1;
    }
    if (a >= 0) {
        if (a >= SCREEN_HEIGHT << 16 && b >= SCREEN_HEIGHT << 16 && c >= SCREEN_HEIGHT << 16) {
            return 1;
        }
    } else if (b < 0 && c < 0) {
        return 1;
    }
    return 0;
}

/*
 * @behaves battle 800D83A4 ScatteredQuadIsOffScreen
 * WHAT IT DOES: Tells whether a quad lies outside the battle's picture.
 * HOW: As TriangleIsOffScreen, with a fourth corner. The original is written in assembly.
 * Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
 */
s32 ScatteredQuadIsOffScreen(s32 a, s32 b, s32 c, s32 d)
{
    if ((s16)a >= 0) {
        if ((s16)a >= SCREEN_WIDTH && (s16)b >= SCREEN_WIDTH && (s16)c >= SCREEN_WIDTH && (s16)d >= SCREEN_WIDTH) {
            return 1;
        }
    } else if ((s16)b < 0 && (s16)c < 0 && (s16)d < 0) {
        return 1;
    }
    if (a >= 0) {
        if (a >= SCREEN_HEIGHT << 16 && b >= SCREEN_HEIGHT << 16 && c >= SCREEN_HEIGHT << 16
            && d >= SCREEN_HEIGHT << 16) {
            return 1;
        }
    } else if (b < 0 && c < 0 && d < 0) {
        return 1;
    }
    return 0;
}
