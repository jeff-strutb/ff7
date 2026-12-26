/* The same code as menu/eqipmenu/equipment_menu.c, with the addresses of shopmenu (tools/clone.py). */
#include "ff7.h"
#define EQUIPMENT_SLOTS 8
extern void DrawModeAdd(s32 drawInDisplay, s32 dither, s32 texturePage, RECT *textureWindow);
extern void DrawRectFrameLow(RECT *frame);
extern void DrawMenuSpriteLow(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 colour, s32 semiTrans);

/*
 * @routine shopmenu 801D0E00 DrawShopMateriaSlotsLow
 * WHAT IT DOES: Draws the materia slots of a weapon or an armor.
 * HOW: The links lie over the slots, so they are drawn first. Slots 3 and 7 are the right ends of a
 *      pair. Slots from 5 up have the look of equipment that lets materia grow.
 * Entry: the place and the eight slots. Exit: nothing.
 */
void DrawShopMateriaSlotsLow(s32 x, s32 y, u8 *slots)
{
    RECT frame;
    s32 i;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0) {
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                DrawMenuSpriteLow(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    frame.x = x - 2;
    frame.y = y;
    frame.w = 128;
    frame.h = 11;
    DrawRectFrameLow(&frame);
    DrawModeAdd(0, 1, 31, NULL);
}
