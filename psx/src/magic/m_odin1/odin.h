/* What the two attacks of the summon Odin share: the thrown lance (m_odin1) and the cut with the sword (m_odin2). */
#ifndef ODIN_H
#define ODIN_H

#include "../effect_more.h"

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define FAST_RAM 0x1F800000

/* stage_hide_flags: parts of the stage that are not drawn. */
#define HIDE_STAGE 0x07
#define HIDE_RAIN 0x08

/* ActorModel.displayFlags */
#define SHOW_HALTED 0x02

/* The value that lies so far between two others, 0x1000 is all the way. */
#define BETWEEN(from, to, part) (((part) * ((to) - (from)) >> 12) + (from))

/* A part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} ActorPart;

/* ActorState of effect.h with more of its fields. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    s16 slotOffset;             /* 016: the palette's row by the place in the party */
    u8 unk018[0xD];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[0x13];
    u8 partFlags[0x35];         /* 03F: one for each part, of ModelDrawRequest.flags */
    s32 animationPlace;         /* 074 */
    s32 *partModels[50];        /* 078 */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    ActorPart parts[50];        /* 174 */
} ActorModel;

#define ACTORS ((ActorModel *)battleModels)

/* Working memory for something that is placed in the summon's space, in the fast RAM. */
typedef struct {
    SVECTOR point;              /* 00: a place or a turn */
    MATRIX matrix;              /* 08 */
} PlaceWork;

typedef struct {
    SVECTOR point;              /* 00 */
    VECTOR scale;               /* 08: or a place in wide numbers */
    MATRIX matrix;              /* 18 */
    s32 depth;                  /* 38 */
    s32 cue;                    /* 3C */
    s32 flag;                   /* 40 */
} ScaledWork;

/* The faces of a mesh. They name their points by the distance in bytes from the first one. */
typedef struct {
    s16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

typedef struct {
    s16 points[3];              /* 00 */
    s16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} ShadedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 colours[4];             /* 08 */
} ShadedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
} PsxShadedTriangle;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} PsxShadedQuad;

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of
 * assembly is a statement of its own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_LoadColour(a) gte_Address12(a); GTE("lwc2 $6,0($12)")
#define gte_LoadColours(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $20,0($12)"); GTE("lwc2 $21,0($13)"); GTE("lwc2 $22,0($14)"); GTE("lwc2 $6,0($14)")
#define gte_LoadFade(v) gte_Address12(v); GTE("mtc2 $12,$8")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreColour(a) gte_Address12(a); GTE("swc2 $22,0($12)")
#define gte_StoreColours(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $20,0($12)"); GTE("swc2 $21,0($13)"); GTE("swc2 $22,0($14)")
#define gte_StoreFacing(a) gte_Address12(a); GTE("swc2 $24,0($12)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_Facing() GTE("nop"); GTE("nop"); GTE("cop2 0x1400006")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_AverageFour() GTE("nop"); GTE("nop"); GTE("cop2 0x168002E")
#define gte_FadeOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0780010")
#define gte_FadeThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0F8002A")

/* The face that is being drawn, by the list it is in. */
#define TEXTURED_TRIANGLE ((TexturedTriangle *)face)
#define TEXTURED_QUAD ((TexturedQuad *)face)
#define SHADED_TRIANGLE ((ShadedTriangle *)face)
#define SHADED_QUAD ((ShadedQuad *)face)

extern s16 stage_fade_level;
extern ActorPart battle_creature_parts[];           /* ACTORS[SUMMON_ACTOR].parts */
extern s16 effect_task_count;
extern s16 battleViewDistance;

extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern VECTOR *ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern s32 ReadGeomScreen(void);
extern void SetDrawMode(DR_MODE *mode, s32 onDisplay, s32 dither, s32 page, RECT *window);
extern void CatPrim(void *first, void *second);

extern void MakeMatrixRelative(MATRIX *from, MATRIX *matrix, MATRIX *result);
extern void ChangeTexturePage(u32 *order, s32 page);

#endif
