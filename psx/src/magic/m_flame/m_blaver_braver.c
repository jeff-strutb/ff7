/* The same code as magic/m_blaver/braver.c, with the addresses of m_flame (tools/clone.py). */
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
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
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
extern u8 flame_thrower_textures[];
extern void FlameThrowerPacketBufferTask(void);
void StartFlameStream(s32 target, s32 attacker);
void StartFlameStreamOtherPart(s32 target, s32 attacker);

/*
 * @routine m_flame 801B1014 StartFlameStreams
 * WHAT IT DOES: Starts a stream of fire at every target.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartFlameStreams(s32 targets, s32 attacker)
{
    EffectTexturesLoad(flame_thrower_textures, 0, 0, 0);
    StartEffectTask(FlameThrowerPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartFlameStream);
}

/*
 * @routine m_flame 801B1084 StartFlameStreamsOtherPart
 * WHAT IT DOES: Starts a stream of fire from another body part of the attacker at every target.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartFlameStreamsOtherPart(s32 targets, s32 attacker)
{
    EffectTexturesLoad(flame_thrower_textures, 0, 0, 0);
    StartEffectTask(FlameThrowerPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartFlameStreamOtherPart);
}
