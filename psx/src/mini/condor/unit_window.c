/* The window of the chosen unit and the menu of the orders it can get. */
#include "condor.h"
#include "picture_inline.h"
#include "fort_panels.h"

/*
 * @routine condor 800B7EC0 DrawFortUnitWindow
 * WHAT IT DOES: Draws the window of the chosen unit: name, health and three small pictures over a frame.
 * HOW: Three bits of the unit's actionFlags choose between two palettes for the three small pictures. The frame gets
 *      the palette of the unit's side, chosen_fort_side.
 * Entry: the place, relative to fort_window_place. Exit: nothing.
 */
void DrawFortUnitWindow(s16 x, s16 y)
{
    u16 idle;

    idle = 0xFFFF - fort_units[chosen_fort_unit].actionFlags;
    DrawFortPicture(2, x, y + 2);
    DrawFortPicture(3, x + 10, y + 21);
    SetFortPicturePalette(22, idle & 1);
    DrawFortPicture(22, x, y + 32);
    idle = idle >> 1;
    SetFortPicturePalette(23, idle & 1);
    DrawFortPicture(23, x + 16, y + 32);
    idle = idle >> 1;
    SetFortPicturePalette(24, idle & 1);
    DrawFortPicture(24, x + 32, y + 32);
    SetFortPicturePalette(4, chosen_fort_side + 2);
    DrawFortPicture(4, x, y);
}

/*
 * @routine condor 800B8954 DrawFortOrderMenu
 * WHAT IT DOES: Draws the menu of orders beside the window of the chosen unit.
 * HOW: fort_order_count tells how many lines there are, up to three; with none only the window is drawn. Each line is the
 *      picture of its order over a bar in the palette of the unit's side. A hand stands beside the chosen line.
 * Entry: nothing. Exit: always 0.
 */
s32 DrawFortOrderMenu(void)
{
    if (!fort_order_count) {
        DrawFortUnitWindow(-40, 16);
        return 0;
    }
    DrawFortPicture(6, fort_order_hand_x + 56, fort_answer_y + 16);
    DrawFortUnitWindow(-40, 16);
    SetFortPictureSource(11, 192, fort_order_first * 16);
    DrawFortPicture(11, 64, 16);
    SetFortPicturePalette(14, chosen_fort_side + 2);
    DrawFortPicture(14, 56, 16);
    if (fort_order_count == 1) {
        return 0;
    }
    SetFortPictureSource(12, 192, fort_order_second * 16);
    DrawFortPicture(12, 64, 32);
    SetFortPicturePalette(15, chosen_fort_side + 2);
    DrawFortPicture(15, 56, 32);
    if (fort_order_count == 2) {
        return 0;
    }
    SetFortPictureSource(13, 192, fort_order_third * 16);
    DrawFortPicture(13, 64, 48);
    SetFortPicturePalette(16, chosen_fort_side + 2);
    DrawFortPicture(16, 56, 48);
    return 0;
}
