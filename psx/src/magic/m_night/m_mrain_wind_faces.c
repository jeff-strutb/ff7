/* The same code as magic/m_mrain/wind_faces.c, with the addresses of m_night (tools/clone.py). */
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
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    u8 unk00C[6];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[6];
    u8 attachPart7;             /* 032: body parts an effect may hang on */
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x10B];
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
typedef struct {
    s32 *model;                 /* 00: the corners begin one word into it */
    u8 unk04[8];                /* 04 */
    s32 result;                 /* 0C */
    s32 textureBits;            /* 10 */
    u8 unk14[0x88];             /* 14 */
    VECTOR start;               /* 9C: the way angles are counted from */
    VECTOR way;                 /* AC: from the middle to a face */
    VECTOR axis;                /* BC: what the one is turned round to become the other */
} WindWork;
extern s32 PrepareNightmareWind(WindWork *work);
s32 *MapNightmareWindFaces(WindWork *work, u8 *corners, s32 *list);

/*
 * @routine m_night 801B0948 PrepareNightmareWind
 * WHAT IT DOES: Gets the model of the whirl ready.
 * HOW: Finds the list of faces behind the corners and has the texture laid round them. The stack stands at the end of the fast RAM meanwhile.
 * Entry: the work area with the model in it. Exit: the work area's result, which nothing here sets.
 */
s32 PrepareNightmareWind(WindWork *work)
{
    u8 *corners;
    s32 *list;

    corners = (u8 *)(work->model + 1);
    list = (s32 *)(corners + *work->model);
    work->textureBits = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    MapNightmareWindFaces(work, corners, list + 1);
    ResetStack();
    return work->result;
}
