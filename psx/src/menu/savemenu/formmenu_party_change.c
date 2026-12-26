/* The same code as menu/formmenu/party_change.c, with the addresses of savemenu (tools/clone.py). */
#include "ff7.h"
extern void DrawModeAdd(s32 drawInDisplay, s32 dither, s32 texturePage, RECT *textureWindow);
typedef union {
    u8 *bytes;
    TILE *tile;
} PacketPointer;
#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)
extern PacketPointer next_packet;
extern u32 *menu_draw_list;
extern s32 fade_grey;
extern void SetSemiTrans(void *packet, s32 on);
extern void AddPrim(u32 *list, void *packet);
extern s32 load_fade_grey;

/*
 * @routine savemenu 801D0448 FadeTileStep
 * WHAT IT DOES: Fades the whole picture by one step.
 * HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
 * Entry: how much the grey changes. Exit: the grey now.
 */
s32 FadeTileStep(s32 change)
{
    RECT window;

    setTile(next_packet.tile);
    SetSemiTrans(next_packet.tile, 1);
    next_packet.tile->x0 = 0;
    next_packet.tile->y0 = 0;
    next_packet.tile->w = 384;
    next_packet.tile->h = 232;
    next_packet.tile->r0 = fade_grey;
    next_packet.tile->g0 = fade_grey;
    next_packet.tile->b0 = fade_grey;
    AddPrim(menu_draw_list, next_packet.tile++);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 95, &window);
    fade_grey += change;
    if (fade_grey < 0) {
        fade_grey = 0;
    }
    if (fade_grey >= 256) {
        fade_grey = 255;
    }
    return fade_grey;
}

/*
 * @routine savemenu 801D2B98 FadeLoadTileStep
 * WHAT IT DOES: Fades the whole picture by one step.
 * HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
 * Entry: how much the grey changes. Exit: the grey now.
 */
s32 FadeLoadTileStep(s32 change)
{
    RECT window;

    setTile(next_packet.tile);
    SetSemiTrans(next_packet.tile, 1);
    next_packet.tile->x0 = 0;
    next_packet.tile->y0 = 0;
    next_packet.tile->w = 384;
    next_packet.tile->h = 232;
    next_packet.tile->r0 = load_fade_grey;
    next_packet.tile->g0 = load_fade_grey;
    next_packet.tile->b0 = load_fade_grey;
    AddPrim(menu_draw_list, next_packet.tile++);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 95, &window);
    load_fade_grey += change;
    if (load_fade_grey < 0) {
        load_fade_grey = 0;
    }
    if (load_fade_grey >= 256) {
        load_fade_grey = 255;
    }
    return load_fade_grey;
}
