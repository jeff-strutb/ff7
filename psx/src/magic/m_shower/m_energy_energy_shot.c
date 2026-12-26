/* The same code as magic/m_energy/energy_shot.c, with the addresses of m_shower (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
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
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
#undef battleModels
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} FigurePart;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[4];
    s16 homeTurn;               /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    FigurePart parts[50];       /* 174 */
} JointedFigure;
extern JointedFigure battleModels[];
extern u8 poison_shower_textures[];
extern void PoisonShowerPacketBufferTask(void);
void StartPoisonShowerOnTarget(s32 target, s32 attacker);

/*
 * @routine m_shower 801B0D58 StartPoisonShowerOnTargets
 * WHAT IT DOES: Starts the poison shower.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets the showers on the targets follow each other, 4 frames apart.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartPoisonShowerOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(PoisonShowerPacketBufferTask);
    EffectTexturesLoad(poison_shower_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartPoisonShowerOnTarget);
}
