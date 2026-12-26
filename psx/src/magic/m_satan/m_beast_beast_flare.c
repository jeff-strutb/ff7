/* The same code as magic/m_beast/beast_flare.c, with the addresses of m_satan (tools/clone.py). */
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
void StartSatanSlamTasks(s32 targets, s32 attacker);
void ResumeSatanSlam(s32 targets, s32 attacker);

/*
 * @routine m_satan 801B00E0 StartSatanSlam
 * WHAT IT DOES: Calls StartSatanSlamTasks, which starts the effect.
 * HOW: The same few steps as StartBeastFlare of m_beast.
 * Entry and exit: those of what it calls.
 */
s32 StartSatanSlam(s32 targets, s32 attacker)
{
    StartSatanSlamTasks(targets, attacker);
    return 0;
}

/*
 * @routine m_satan 801B0104 ContinueSatanSlam
 * WHAT IT DOES: Calls ResumeSatanSlam, which lets the second part of Satan Slam run.
 * HOW: The same few steps as StartBeastFlare of m_beast.
 * Entry and exit: those of what it calls.
 */
s32 ContinueSatanSlam(s32 targets, s32 attacker)
{
    ResumeSatanSlam(targets, attacker);
    return 0;
}
