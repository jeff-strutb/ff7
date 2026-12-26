/* The clock that some battles show. */
#include "command_windows.h"

#define MOST_SECONDS 5999               /* 99:59 */
#define DIGIT_WIDTH 16
#define COLON_WIDTH 8

/* A picture of the clock from the menus' page: its place in the page, its size, and the colours of the clock. */
#define SET_CLOCK_PICTURE(sprt, left, top, u, v, width) \
    setSprt(sprt); \
    SetShadeTex(sprt, 1); \
    (sprt)->x0 = (left); \
    (sprt)->y0 = (top); \
    (sprt)->u0 = (u); \
    (sprt)->v0 = (v); \
    (sprt)->w = (width); \
    (sprt)->h = 21; \
    (sprt)->clut = GetClut(256, 492)

/*
 * @routine battle 800E16B8 DrawBattleTimer
 * WHAT IT DOES: Draws a time in seconds as minutes and seconds, in the battle.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks. Then takes the four
 *      digits with the divisors 600, 60, 10 and 1. The time stops at 99:59.
 * Entry: the drawing list, the place on the screen, the time in seconds. Exit: nothing; battle_packet_pointer is behind the new
 *      packets.
 */
void DrawBattleTimer(u32 *places, s32 x, s32 y, s32 seconds)
{
    SPRT *sprt;
    s32 i;
    s32 digit;
    RECT area;
    DR_MODE *mode;

    sprt = battle_packet_pointer;
    SET_CLOCK_PICTURE(sprt, x + 2 * DIGIT_WIDTH, y, seconds & 1 ? 168 : 160, 80, COLON_WIDTH);
    AddPrim(places, sprt++);
    if (seconds > MOST_SECONDS) {
        seconds = MOST_SECONDS;
    }
    for (i = 0; i < 4; i++) {
        digit = seconds / battleTimerDivisors[i];
        SET_CLOCK_PICTURE(sprt, x, y, digit % 5 * DIGIT_WIDTH + 176, digit > 4 ? 104 : 80, DIGIT_WIDTH);
        AddPrim(places, sprt++);
        if (i == 1) {
            x += COLON_WIDTH;
        }
        seconds %= battleTimerDivisors[i];
        x += DIGIT_WIDTH;
    }
    SET_RECT(area, 0, 0, 256, 256);
    SetDrawMode((DR_MODE *)sprt, 0, 1, PAGE(1, 960), &area);
    mode = (DR_MODE *)sprt;
    sprt = (SPRT *)(mode + 1);
    AddPrim(places, mode);
    battle_packet_pointer = sprt;
}
