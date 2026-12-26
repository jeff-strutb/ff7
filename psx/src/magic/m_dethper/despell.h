/* The spell DeSpell: a large sign in front of the target breaks into its faces, with a light behind it and four small signs around it. */
#ifndef DESPELL_H
#define DESPELL_H

#include "../m_hado/attack_effects.h"
#include "gte.h"

#define PIECES 24                       /* faces the large sign has room for */
#define BREAK_FRAME 33                  /* when the large sign breaks */
#define SMALL_SIGNS 4
#define FAST_RAM 0x1F800000

/* A task of the spell. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the target's middle */
    s16 turn;                   /* 0C */
    s16 turnStep;               /* 0E */
    s16 distance;               /* 10: from the middle towards the camera */
    s16 height;                 /* 12: of a small sign over the middle */
    s16 size;                   /* 14 */
    s16 heightStep;             /* 16 */
    s16 lastFrame;              /* 18 */
    s16 number;                 /* 1A: of the target or of the small sign */
    s16 pieceSet;               /* 1C: which of the sets of pieces belongs to it */
    s16 unk1E;                  /* 1E */
} DeSpellTask;

/* One face of the large sign after it broke. */
typedef struct {
    u8 unk00[8];                /* 00 */
    SVECTOR way;                /* 08: how far it is from where it lay */
    SVECTOR step;               /* 10: along the face's normal */
} SignPiece;

/* The faces of a model. A corner is the distance in bytes from the first point. */
typedef struct {
    u16 corners[3];             /* 00 */
    u16 unk06;                  /* 06 */
    u32 uv0Palette;             /* 08 */
    u16 uv1;                    /* 0C */
    u16 uv2;                    /* 0E */
} TriangleFace;

typedef struct {
    u16 corners[4];             /* 00 */
    u32 uv0Palette;             /* 08 */
    u16 uv1;                    /* 0C */
    u16 uv2;                    /* 0E */
    u16 uv3;                    /* 10 */
    u16 unk12;                  /* 12 */
} QuadFace;

#define CORNER(points, face, n) ((SVECTOR *)((points) + (face)->corners[n]))

/* What the pieces are prepared and drawn with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the faces */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C */
    s32 texturePage;            /* 10: in the upper half */
    s32 facing;                 /* 14: worked out, but not asked for */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 pieceCount;             /* 24 */
    s32 unk28;                  /* 28 */
    s32 pieceSet;               /* 2C */
    u8 unk30[0x50];             /* 30 */
    VECTOR edgeA;               /* 80 */
    VECTOR edgeB;               /* 90 */
    VECTOR normal;              /* A0 */
    u8 unkB0[8];                /* B0 */
    SVECTOR corners[4];         /* B8 */
} PieceWork;

/* A texture word of a packet: its place and the palette or the page after it. */
#define setUV0Palette(p, w) (*(u32 *)&(p)->u0 = (w))
#define setUV1Page(p, w) (*(u32 *)&(p)->u1 = (w))
#define setUV2(p, w) (*(u16 *)&(p)->u2 = (w))
#define setUV3(p, w) (*(u16 *)&(p)->u3 = (w))

/* Moves a corner by a piece's way. */
#define MOVE_CORNER(v, x, y, z) (v).vx += (x), (v).vy += (y), (v).vz += (z)

extern s32 despell_model[];

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);

extern void BreakDeSpellModel(PieceWork *work);
extern void *DrawDeSpellPieces(PieceWork *work, s32 age);

#endif
