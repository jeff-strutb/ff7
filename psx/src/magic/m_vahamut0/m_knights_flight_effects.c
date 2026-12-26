/* The same code as magic/m_knights/flight_effects.c, with the addresses of m_vahamut0 (tools/clone.py). */
#include "ff7.h"
extern void AddPrim(u32 *order, void *packet);
typedef struct {
    s16 x, y;                   /* 00 */
    s16 u, v;                   /* 04 */
    s16 w, h;                   /* 08 */
    u8 r, g, b, code;           /* 0C */
    u16 texturePage;            /* 10 */
    u16 palette;                /* 12 */
} BackdropPicture;
extern void SetDrawMode(DR_MODE *packet, s32 onScreen, s32 dither, s32 texturePage, RECT *window);

/*
 * @routine m_vahamut0 801B2BDC DrawBahamutZeroBackdropSprite
 * WHAT IT DOES: Puts a picture on the screen.
 * HOW: Writes a sprite and the command that sets its texture page. The page is put into the list last, so it is run first.
 * Entry: the picture, the order table, the place for the packets. Exit: the place behind the packets.
 */
void *DrawBahamutZeroBackdropSprite(BackdropPicture *picture, u32 *order, void *packet)
{
    SPRT *sprite;
    DR_MODE *mode;

    sprite = packet;
    sprite->tag = 0x04000000;
    *(u32 *)&sprite->r0 = *(u32 *)&picture->r;
    *(u32 *)&sprite->x0 = *(u32 *)&picture->x;
    sprite->u0 = picture->u;
    sprite->v0 = picture->v;
    sprite->clut = picture->palette;
    *(u32 *)&sprite->w = *(u32 *)&picture->w;
    AddPrim(order, sprite);
    mode = (DR_MODE *)(sprite + 1);
    SetDrawMode(mode, 0, 1, picture->texturePage, 0);
    AddPrim(order, mode);
    return mode + 1;
}
