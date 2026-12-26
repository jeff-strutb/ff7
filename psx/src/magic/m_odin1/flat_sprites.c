/* Drawing a frame of an animated sprite flat on the screen, at one point or stretched between two. Nothing is known to call either. */
#include "lance.h"

/* Each word of assembly of this library version's macros is a statement of its own. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorner(a) gte_Address12(a); GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StoreCue(a) gte_Address12(a); GTE("swc2 $8,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_StoreDepth(a) gte_Address12(a); GTE("mfc2 $13,$19"); GTE("nop"); GTE("sra $13,$13,2"); GTE("sw $13,0($12)")

/* One piece of a frame. Width and height are on the screen in the low byte, in the texture in the high one. */
typedef struct {
    u32 flags;                  /* 00 */
    s16 x, y;                   /* 04 */
    u8 u;                       /* 08 */
    u8 unk09;                   /* 09 */
    u8 v;                       /* 0A */
    u8 unk0B;                   /* 0B */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
    s16 width, height;          /* 10 */
} SpritePiece;

/* The head of a frame; its pieces follow. */
typedef struct {
    s16 unk0;                   /* 0 */
    s16 count;                  /* 2 */
} SpriteFrame;

typedef struct {
    u32 *animation;             /* 0: two words, then the frames, each behind the pieces of the one before */
    u32 colour;                 /* 4 */
    u16 frame;                  /* 8 */
} FlatSpriteRequest;

typedef struct {
    s16 x, y;                   /* 00 */
    s32 depth;                  /* 04 */
    s32 cue;                    /* 08 */
    s32 flag;                   /* 0C */
    s32 scale;                  /* 10 */
} FlatSpriteWork;

typedef struct {
    s16 x, y;                   /* 00 */
    s16 secondX, secondY;       /* 04 */
    s32 depth;                  /* 08 */
    s32 cue;                    /* 0C */
    s32 flag;                   /* 10 */
    s32 scale;                  /* 14 */
} StretchedSpriteWork;

extern FlatSpriteWork *odin_lance_flat_sprite_work;
extern StretchedSpriteWork *odin_lance_stretched_sprite_work;

/*
 * @routine m_odin1 801B0E60 DrawOdinLanceFlatSprite
 * WHAT IT DOES: Draws a frame of a sprite at a place, without a turn. Nothing is known to call it.
 * HOW: The place is brought to the screen once; all pieces lie at its depth. Their size there comes from the distance of the screen.
 * Entry: the place, the size (0x1000 is 1), the sprite, the order table, the shift that is taken from 14 to make a depth coarser, the place
 *        for the packets. Exit: the place behind the last packet.
 */
void *DrawOdinLanceFlatSprite(SVECTOR *place, s32 size, FlatSpriteRequest *request, u32 *order, s32 shift, void *packet)
{
    u8 *data;
    SpritePiece *piece;
    POLY_FT4 *quad;
    s32 count;
    s32 i;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 width;
    s16 height;
    u8 u;
    u8 v;
    VECTOR unused;              /* the original leaves room for it */

    gte_LoadCorner(place);
    gte_TransformOne();
    gte_StorePoint(odin_lance_flat_sprite_work);
    gte_StoreCue(&odin_lance_flat_sprite_work->cue);
    gte_StoreFlag(&odin_lance_flat_sprite_work->flag);
    gte_StoreDepth(&odin_lance_flat_sprite_work->depth);
    if (odin_lance_flat_sprite_work->flag & TOO_FAR_OUT) {
        return packet;
    }
    odin_lance_flat_sprite_work->scale = (ReadGeomScreen() << 10) / odin_lance_flat_sprite_work->depth;
    quad = packet;
    data = (u8 *)(request->animation + 2);
    for (i = 0; i < request->frame; i++) {
        data += ((SpriteFrame *)data)->count * sizeof(SpritePiece) + sizeof(SpriteFrame);
    }
    count = ((SpriteFrame *)data)->count;
    data += sizeof(SpriteFrame);
    for (i = 0; i < count; i++) {
        piece = (SpritePiece *)data;
        quad->tag = 0x09000000;
        setColour0(quad, request->colour);
        quad->clut = piece->palette;
        quad->tpage = piece->texturePage;
        width = piece->width;
        height = piece->height;
        left = odin_lance_flat_sprite_work->x + ((piece->x * odin_lance_flat_sprite_work->scale >> 9) * size >> 12);
        quad->x0 = quad->x2 = left;
        right = left + (((width & 0xFF) * odin_lance_flat_sprite_work->scale >> 9) * size >> 12);
        quad->x1 = quad->x3 = right;
        top = odin_lance_flat_sprite_work->y + ((piece->y * odin_lance_flat_sprite_work->scale >> 9) * size >> 12);
        quad->y0 = quad->y1 = top;
        bottom = top + (((height & 0xFF) * odin_lance_flat_sprite_work->scale >> 9) * size >> 12);
        quad->y2 = quad->y3 = bottom;
        u = piece->u;
        quad->u0 = quad->u2 = u;
        quad->u1 = quad->u3 = u + (width >> 8);
        v = piece->v;
        quad->v0 = quad->v1 = v;
        quad->v2 = quad->v3 = v + (height >> 8);
        addPrim(&order[odin_lance_flat_sprite_work->depth >> (14 - shift)], quad);
        quad++;
        data += sizeof(SpritePiece);
    }
    return quad;
}

/*
 * @routine m_odin1 801B11C8 DrawOdinLanceStretchedSprite
 * WHAT IT DOES: Draws a frame of a sprite whose left edge lies at one place and whose right edge at another. Nothing is known to call it.
 * HOW: As DrawOdinLanceFlatSprite, with both places brought to the screen. The depth is that of the second one.
 * Entry: the two places, the size (0x1000 is 1), the sprite, the order table, the shift that is taken from 14 to make a depth coarser, the
 *        place for the packets. Exit: the place behind the last packet.
 */
void *DrawOdinLanceStretchedSprite(SVECTOR *place, SVECTOR *second, s32 size, FlatSpriteRequest *request, u32 *order, s32 shift, void *packet)
{
    u8 *data;
    SpritePiece *piece;
    POLY_FT4 *quad;
    s32 count;
    s32 i;
    s16 left;
    s16 right;
    s16 y;
    s16 width;
    s16 height;
    u8 u;
    u8 v;
    VECTOR unused;              /* the original leaves room for it */

    gte_LoadCorner(place);
    gte_TransformOne();
    gte_StorePoint(odin_lance_stretched_sprite_work);
    gte_StoreCue(&odin_lance_stretched_sprite_work->cue);
    gte_StoreFlag(&odin_lance_stretched_sprite_work->flag);
    gte_StoreDepth(&odin_lance_stretched_sprite_work->depth);
    if (odin_lance_stretched_sprite_work->flag & TOO_FAR_OUT) {
        return packet;
    }
    gte_LoadCorner(second);
    gte_TransformOne();
    gte_StorePoint(&odin_lance_stretched_sprite_work->secondX);
    gte_StoreCue(&odin_lance_stretched_sprite_work->cue);
    gte_StoreFlag(&odin_lance_stretched_sprite_work->flag);
    gte_StoreDepth(&odin_lance_stretched_sprite_work->depth);
    if (odin_lance_stretched_sprite_work->flag & TOO_FAR_OUT) {
        return packet;
    }
    odin_lance_stretched_sprite_work->scale = (ReadGeomScreen() << 10) / odin_lance_stretched_sprite_work->depth;
    quad = packet;
    data = (u8 *)(request->animation + 2);
    for (i = 0; i < request->frame; i++) {
        data += ((SpriteFrame *)data)->count * sizeof(SpritePiece) + sizeof(SpriteFrame);
    }
    count = ((SpriteFrame *)data)->count;
    data += sizeof(SpriteFrame);
    for (i = 0; i < count; i++) {
        piece = (SpritePiece *)data;
        quad->tag = 0x09000000;
        setColour0(quad, request->colour);
        quad->clut = piece->palette;
        quad->tpage = piece->texturePage;
        width = piece->width;
        height = piece->height;
        left = odin_lance_stretched_sprite_work->x + ((piece->x * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12);
        quad->x0 = quad->x2 = left;
        right = odin_lance_stretched_sprite_work->secondX + (((piece->x + (width & 0xFF)) * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12);
        quad->x1 = quad->x3 = right;
        y = odin_lance_stretched_sprite_work->y + ((piece->y * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12);
        quad->y0 = y;
        y += ((height & 0xFF) * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12;
        quad->y2 = y;
        y = odin_lance_stretched_sprite_work->secondY + ((piece->y * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12);
        quad->y1 = y;
        y += ((height & 0xFF) * odin_lance_stretched_sprite_work->scale >> 9) * size >> 12;
        quad->y3 = y;
        u = piece->u;
        quad->u0 = quad->u2 = u;
        quad->u1 = quad->u3 = u + (width >> 8);
        v = piece->v;
        quad->v0 = quad->v1 = v;
        quad->v2 = quad->v3 = v + (height >> 8);
        addPrim(&order[odin_lance_stretched_sprite_work->depth >> (14 - shift)], quad);
        quad++;
        data += sizeof(SpritePiece);
    }
    return quad;
}
