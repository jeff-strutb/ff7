/* The same code as magic/m_dethper/sign_pieces.c, with the addresses of m_queir (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern ActorState battleModels[];
#define SetFastStack(top) \
    __asm__ volatile("move $8,%0" : : "r"(top) : "$8", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); \
    __asm__ volatile("move $29,$8" : : : "$8", "memory")
#define ResetStack() \
    __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "$8", "memory")
#define FAST_STACK_TOP 0x1F8003FC
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
#include "gte.h"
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
extern void PrepareQuake2Pieces(PieceWork *work);
u16 *PrepareQuake2Triangles(PieceWork *work, u8 *points, u16 *list);
u16 *PrepareQuake2Quads(PieceWork *work, u8 *points, u16 *list);
extern void *DrawQuake2Pieces(PieceWork *work, s32 age);
u16 *DrawQuake2Triangles(PieceWork *work, u8 *points, u16 *list, s32 age);
u16 *DrawQuake2Quads(PieceWork *work, u8 *points, u16 *list, s32 age);

/*
 * @routine m_queir 801B05EC PrepareQuake2Pieces
 * WHAT IT DOES: Makes the pieces the ground will break into.
 * HOW: The lists of faces stand behind the model's points. The stack lies in the fast RAM while the two lists are read.
 * Entry: the work, with the model and the set of pieces. Exit: nothing.
 */
void PrepareQuake2Pieces(PieceWork *work)
{
    u8 *points;
    u16 *list;

    points = (u8 *)(work->model + 1);
    list = (u16 *)(points + *work->model);
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    list = PrepareQuake2Triangles(work, points, list);
    PrepareQuake2Quads(work, points, list);
    ResetStack();
}

/*
 * @routine m_queir 801B17F4 DrawQuake2Pieces
 * WHAT IT DOES: Moves and draws all pieces of the ground.
 * HOW: The texture page is the upper half of the word in front of the triangles. The stack lies in the fast RAM while the pieces are drawn.
 * Entry: the work, frames since the ground broke. Exit: where the next packet goes.
 */
void *DrawQuake2Pieces(PieceWork *work, s32 age)
{
    u8 *points;
    u16 *list;

    points = (u8 *)(work->model + 1);
    list = (u16 *)(points + *work->model);
    work->texturePage = *(s32 *)list & 0xFFFF0000;
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawQuake2Triangles(work, points, list, age);
    DrawQuake2Quads(work, points, list, age);
    ResetStack();
    return work->packet;
}
