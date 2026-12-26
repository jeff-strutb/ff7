/* The same code as mini/snobo/race_figures.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
extern void SetDrawMode(DR_MODE *packet, s32 dfe, s32 dtd, s32 page, RECT *window);
extern s32 InitFigurePage(void);
extern DR_MODE saucer_panel_draw_mode;
extern u16 GetTPage(s32 kind, s32 blend, s32 x, s32 y);
extern u16 ConvertToDecimal(u16 value);
extern u16 decimal_powers[16];
u16 AddDecimals(u16 first, u16 second);

/*
 * @routine snobo2 800AB494 InitFigurePage
 * WHAT IT DOES: Makes the packet that sets the texture page with the figures.
 * HOW: The page lies at 384, 256 in the video memory and has 16 colours. Drawing on the picture that is shown is
 *      allowed. What draws figures copies this packet behind its own ones.
 * Entry: nothing. Exit: saucer_panel_draw_mode.
 */
s32 InitFigurePage(void)
{
    SetDrawMode(&saucer_panel_draw_mode, 1, 0, GetTPage(0, 0, 384, 256), NULL);
}

/*
 * @routine snobo2 800ACA34 ConvertToDecimal
 * WHAT IT DOES: Turns a number into one with a decimal digit in four bits, for the screen.
 * HOW: Adds the entries of decimal_powers, the powers of two in that form, for the bits that are set.
 * Entry: the number. Exit: its digits.
 */
u16 ConvertToDecimal(u16 value)
{
    u16 *power;
    u16 sum;

    sum = 0;
    power = decimal_powers;
    while (value != 0) {
        if (value & 1) {
            sum = AddDecimals(sum, *power);
        }
        power++;
        value >>= 1;
    }
    return sum;
}

/*
 * @routine snobo2 800ACAA4 AddDecimals
 * WHAT IT DOES: Adds two numbers that have a decimal digit in four bits.
 * HOW: Goes through the four digits from the lowest up. A sum of ten or more loses ten and gives one to the next
 *      digit; what is left over after the fourth is lost.
 * Entry: the numbers. Exit: the sum.
 */
u16 AddDecimals(u16 first, u16 second)
{
    u16 sum;
    u16 rest;
    u16 digit;
    s16 shift;

    sum = 0;
    rest = 0;
    for (shift = 0; shift <= 12; shift += 4) {
        rest += (first >> shift & 15) + (second >> shift & 15);
        digit = rest;
        if (digit >= 10) {
            digit = rest - 10;
            rest = 1;
        } else {
            rest = 0;
        }
        sum |= digit << shift;
    }
    return sum;
}
