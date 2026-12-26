/* A flat piece of a texture at a place in the battle. */
#include "actor_effects.h"
#include "gte.h"

#define gte_LoadPoint0(xy) __asm__ volatile("mtc2 %0,$0;mtc2 $0,$1" : : "r"(xy))
#define gte_LoadPoint1(xy) __asm__ volatile("mtc2 %0,$2;mtc2 $0,$3" : : "r"(xy))
#define gte_LoadPoint2(xy) __asm__ volatile("mtc2 %0,$4;mtc2 $0,$5" : : "r"(xy))
#define gte_ReadAverageDepth(v) __asm__ volatile("cfc2 %0,$7" : "=r"(v))
#define gte_ReadScreen0(v) __asm__ volatile("mfc2 %0,$12" : "=r"(v))
#define gte_ReadScreen1(v) __asm__ volatile("mfc2 %0,$13" : "=r"(v))
#define gte_ReadScreen2(v) __asm__ volatile("mfc2 %0,$14" : "=r"(v))

/*
 * @behaves battle 800D6260 DrawEffectSprite
 * WHAT IT DOES: Draws a part of a texture at a place in the battle.
 * HOW: The original is written in assembly. The place lies in the plane of the matrix that is set; its unit is 8, and so
 *      is that of the size, which is the picture's own. Three corners are worked out together and the fourth
 *      after them. A corner that falls on the first one is moved by one dot, so that the piece never vanishes.
 *      Bug: the depth is read from the control register 7, the matrix's own z, and not from the corners' depth.
 * Entry: what to draw, the order table, the bits a depth keeps less 2, the place for the packet. Exit: the place behind the
 *        packet, or the same place when it lies behind the camera.
 */
void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, PsxTexturedQuad *quad)
{
    u32 picture;
    u32 corner0;
    u32 corner1;
    u32 corner2;
    u32 corner3;
    u32 tall;
    u32 size;
    s32 depth;

    picture = request->picture;
    corner0 = (request->place & 0x1FFF1FFF) << 3;
    corner1 = ((picture & 0xFF0000) >> 13) + corner0;
    tall = (picture & 0xFF000000) >> 5;
    corner3 = corner1 + tall;
    corner2 = tall + corner0;
    gte_LoadPoint0(corner0);
    gte_LoadPoint1(corner1);
    gte_LoadPoint2(corner2);
    gte_rtpt();
    gte_ReadAverageDepth(depth);
    if (depth > 0) {
        order += depth >> (16 - shift);
        quad->tag = (*order & 0xFFFFFF) | 0x9000000;
        *order = (u32)quad & 0xFFFFFF;
        gte_ReadScreen0(corner0);
        gte_ReadScreen1(corner1);
        gte_ReadScreen2(corner2);
        if (corner0 == corner1) {
            corner1++;
        }
        if (corner0 == corner2) {
            corner2 += 0x10000;
        }
        quad->point0 = corner0;
        quad->point1 = corner1;
        quad->point2 = corner2;
        gte_LoadPoint0(corner3);
        gte_rtps();
        gte_stsxy(&quad->point3);
        size = picture >> 16;
        quad->uv0 = picture;
        quad->uv1 = picture + (size & 0xFF);
        quad->uv2 = picture + (size & 0xFF00);
        quad->uv3 = picture + size;
        quad->colour = request->colour;
        quad->texturePage = request->page;
        quad->palette = request->page >> 16;
        quad++;
    }
    return quad;
}
