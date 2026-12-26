/* Drawing one frame of an animated picture that is put together from pieces. */
#include "battle_actions.h"
#include "gte.h"
#include "gte_registers.h"

/* SpritePiece.flags */
#define PIECE_FLIP_X 0x001
#define PIECE_FLIP_Y 0x002
#define PIECE_HALF_CLEAR 0x100
#define PIECE_OWN_TEXTURE_SIZE 0x200    /* the size in the page is another than on the screen */

#define USE_PALETTE 0x8000

typedef struct {
    u32 flags;                          /* 0x00 */
    u32 corner;                         /* 0x04  x in the lower half, y in the upper one */
    u32 texture;                        /* 0x08  the place in the page, in the same way */
    u32 look;                           /* 0x0C  the page, and in the upper half the palette */
    u32 size;                           /* 0x10  low byte of each half on the screen, high byte in the page */
} SpritePiece;                          /* 0x14 bytes */

typedef struct {
    s16 unk0;                           /* 0x0 */
    s16 count;                          /* 0x2 */
    SpritePiece pieces[1];              /* 0x4 */
} SpriteFrame;

typedef struct {
    s32 unk0;                           /* 0x0 */
    s32 frames;                         /* 0x4 */
    SpriteFrame first[1];               /* 0x8  the others follow, each behind the pieces of the one before */
} SpriteAnimation;

typedef struct {
    SpriteAnimation *animation;         /* 0x0 */
    u32 colour;                         /* 0x4 */
    u16 frame;                          /* 0x8  USE_PALETTE: the next value is added to the palettes */
    u16 palette;                        /* 0xA */
} SpriteFrameRequest;

/*
 * @behaves battle 800D4D90 DrawEffectSpriteFrame
 * WHAT IT DOES: Draws one frame of an animated picture.
 * HOW: Walks over the frames before it. Each piece becomes a textured quad; all lie at one depth, that of the matrix
 *      the caller has set, and nothing is drawn when it is behind the camera. The original is written in assembly.
 * Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
 * Exit: the memory behind the packets it made.
 */
void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 number;
    s32 palette;
    s32 count;
    s32 depth;
    SpriteFrame *frame;
    SpritePiece *piece;
    POLY_FT4 *quad;
    u32 corner;
    u32 width;
    u32 height;
    u32 left;
    u32 right;
    u32 top;
    u32 bottom;
    u32 size;
    u32 kept;
    u32 colour;

    quad = packet;
    number = request->frame;
    palette = 0;
    if (number & USE_PALETTE) {
        number &= ~USE_PALETTE;
        palette = request->palette;
    }
    frame = request->animation->first;
    while (--number >= 0) {
        frame = (SpriteFrame *)(frame->pieces + frame->count);
    }
    count = frame->count;
    piece = frame->pieces;
    if (count <= 0) {
        return quad;
    }
    gte_cfc2(depth, 7);
    if (depth <= 0) {
        return quad;
    }
    order += depth >> (16 - shift);
    for (; count > 0; count--) {
        corner = (piece->corner & 0x1FFF1FFF) << 3;
        width = (piece->size & 0xFF) << 3;
        height = (piece->size & 0xFF0000) << 3;
        gte_mtc2(corner, 0);
        gte_mtc2(0, 1);
        gte_mtc2((width + corner) & 0xFFF8FFF8, 2);
        gte_mtc2(0, 3);
        gte_mtc2((height + corner) & 0xFFF8FFF8, 4);
        gte_mtc2(0, 5);
        gte_rtpt();
        quad->tag = (*order & 0xFFFFFF) | 0x9000000;
        *order = (u32)quad & 0xFFFFFF;
        gte_swc2(12, &quad->x0);
        gte_swc2(13, &quad->x1);
        gte_swc2(14, &quad->x2);
        gte_mtc2((width + corner + height) & 0xFFF8FFF8, 0);
        gte_mtc2(0, 1);
        gte_rtps();
        gte_stsxy(&quad->x3);
        size = piece->size;
        if (piece->flags & PIECE_OWN_TEXTURE_SIZE) {
            size >>= 8;
        }
        left = piece->texture;
        right = left + (size & 0xFF00FF);
        top = left >> 16;
        bottom = right >> 16;
        if (piece->flags & PIECE_FLIP_X) {
            kept = left;
            left = right - 1;
            right = kept;
        }
        if (piece->flags & PIECE_FLIP_Y) {
            kept = top;
            top = bottom - 1;
            bottom = kept;
        }
        quad->u0 = left;
        quad->u2 = left;
        quad->v0 = top;
        quad->v1 = top;
        quad->u1 = right;
        quad->u3 = right;
        quad->v2 = bottom;
        quad->v3 = bottom;
        colour = request->colour;
        if (piece->flags & PIECE_HALF_CLEAR) {
            colour |= 0x2000000;
        }
        *(u32 *)&quad->r0 = colour;
        quad->tpage = piece->look;
        quad->clut = (piece->look >> 16) + palette;
        piece++;
        quad++;
    }
    return quad;
}
