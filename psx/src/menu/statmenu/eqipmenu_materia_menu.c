/* The same code as menu/eqipmenu/materia_menu.c, with the addresses of statmenu (tools/clone.py). */
#include "ff7.h"
#define NOTHING 255                     /* no accessory, or the number of an empty materia slot */
#define EQUIPMENT_SLOTS 8
extern s32 GetMateriaColour(s32 materia);
extern void DrawModeAdd(s32 drawInDisplay, s32 dither, s32 texturePage, RECT *textureWindow);
extern void DrawRectFrameLow(RECT *frame);
extern void DrawMenuSpriteLow(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 colour, s32 semiTrans);
extern void DrawStatusMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia);

/*
 * @routine statmenu 801D0964 DrawStatusMateriaSlotsLow
 * WHAT IT DOES: Draws the slots of a weapon or an armor with the materia in them.
 * HOW: Links first, then each materia as a half clear ball in its colour, with the slot under it.
 * Entry: the place, the eight slots, the eight materia. Exit: nothing.
 */
void DrawStatusMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia)
{
    RECT frame;
    s32 i;
    s32 colour;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0) {
            if ((materia[i] & 0xFF) != NOTHING) {
                colour = GetMateriaColour(materia[i] & 0xFF);
                DrawMenuSpriteLow(x + i * 16, y, 128, 32, 16, 16, colour, 1);
            }
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                DrawMenuSpriteLow(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    DrawModeAdd(0, 1, 63, NULL);
    frame.x = x - 2;
    frame.y = y;
    frame.w = 128;
    frame.h = 11;
    DrawRectFrameLow(&frame);
    DrawModeAdd(0, 1, 31, NULL);
}
