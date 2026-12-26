/* The same code as battle/shown_values.c, with the addresses of shopmenu (tools/clone.py). */
#include "ff7.h"
extern void DrawMenuSpriteLow(s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s16 colour, s16 seeThrough);
extern void DrawShopItemIconLow(s32 x, s32 y, s32 item, s32 unused);
#define FIRST_WEAPON 128
#define FIRST_ARMOR 256
#define FIRST_ACCESSORY 288

/*
 * @routine shopmenu 801D00C4 DrawShopItemIconLow
 * WHAT IT DOES: Draws the small picture for the kind of an item.
 * HOW: Below 128 it is an item to use. Weapons get one of nine pictures by the character they are made for; then
 *      come armour and accessories. The pictures stand two to a row in the window pictures.
 * Entry: the place on the screen, the item, a value that is not used. Exit: nothing.
 */
void DrawShopItemIconLow(s32 x, s32 y, s32 item, s32 unused)
{
    u32 icon;
    s32 u;
    s32 v;

    if (item < FIRST_WEAPON) {
        icon = 0;
    } else if (item < FIRST_ARMOR) {
        item -= FIRST_WEAPON;
        if (item < 16) {
            icon = 1;
        } else if (item < 32) {
            icon = 3;
        } else if (item < 48) {
            icon = 2;
        } else if (item < 62) {
            icon = 5;
        } else if (item < 73) {
            icon = 4;
        } else if (item < 87) {
            icon = 9;
        } else if (item < 101) {
            icon = 6;
        } else if (item < 114) {
            icon = 7;
        } else {
            icon = 8;
        }
    } else if (item < FIRST_ACCESSORY) {
        icon = 10;
    } else {
        icon = 11;
    }
    u = (icon & 1) * 16 + 96;
    v = icon / 2 * 16 + 112;
    DrawMenuSpriteLow(x, y, u, v, 16, 16, 1, 0);
}
