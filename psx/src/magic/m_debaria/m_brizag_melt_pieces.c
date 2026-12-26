/* The same code as magic/m_brizag/melt_pieces.c, with the addresses of m_debaria (tools/clone.py). */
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
    u16 corners[3];             /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} IceFace;
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the triangles */
    s32 unk04[4];               /* 04 */
    s32 longestDelay;           /* 14: how many frames the last pieces wait */
    s32 firstSpeed;             /* 18 */
    s32 unk1C[2];               /* 1C */
    s32 pieceCount;             /* 24 */
    u8 unk28[0x54];             /* 28 */
    VECTOR edgeA;               /* 7C */
    VECTOR edgeB;               /* 8C */
    VECTOR normal;              /* 9C */
} IceSetup;
extern void BreakDeBarrierWall(IceSetup *setup);
IceFace *BreakDeBarrierTriangles(IceSetup *setup, u8 *points, s32 *list);
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    POLY_G3 *packet;            /* 0C */
    s32 texturePage;            /* 10: in the upper half; the triangles have no texture */
    s32 facing;                 /* 14: above 0 when the triangle is turned to the camera */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 pieceCount;             /* 24 */
    s32 fadeAge;                /* 28: how old a piece is when it begins to go */
    MATRIX camera;              /* 2C */
    MATRIX piece;               /* 4C */
    VECTOR scale;               /* 6C */
    u8 unk7C[0x30];             /* 7C */
    SVECTOR origin;             /* AC: the place of the whole block */
    SVECTOR corners[4];         /* B4 */
    SVECTOR middle;             /* D4 */
} IceWork;
extern POLY_G3 *DrawDeBarrierWall(IceWork *work, s32 frame);
IceFace *DrawDeBarrierTriangles(IceWork *work, u8 *points, s32 *list, s32 frame);

/*
 * @routine m_debaria 801B0314 BreakDeBarrierWall
 * WHAT IT DOES: Makes the pieces the barrier breaks into.
 * HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
 * Entry: the setup. Exit: nothing.
 */
void BreakDeBarrierWall(IceSetup *setup)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(setup->model + 1);
    list = (s32 *)(points + *setup->model);
    setup->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    BreakDeBarrierTriangles(setup, points, list + 2);
    ResetStack();
}

/*
 * @routine m_debaria 801B0CD4 DrawDeBarrierWall
 * WHAT IT DOES: Draws the barrier while it breaks into its pieces.
 * HOW: Finds the list behind the points and has all triangles drawn, with the stack in the fast RAM.
 * Entry: the drawing work, the frame of the barrier. Exit: the packet pointer after the last packet.
 */
POLY_G3 *DrawDeBarrierWall(IceWork *work, s32 frame)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & 0xFFFF0000;
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    DrawDeBarrierTriangles(work, points, list + 2, frame);
    ResetStack();
    return work->packet;
}
