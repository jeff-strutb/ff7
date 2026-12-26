/* The same code as magic/m_missile/missile.c, with the addresses of m_yami (tools/clone.py). */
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
#define SOUND_IN_THE_MIDDLE 64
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
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern u8 confu_missile_textures[];
extern void GiveConfuMissilePacketBuffer(void);
extern void FireConfuMissileAtTarget(s32 target, s32 attacker);
void FireConfuMissileAtTarget(s32 target, s32 attacker);

/*
 * @routine m_yami 801B0D5C StartConfuMissileOnTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the
 *      sound of the shot.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartConfuMissileOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(GiveConfuMissilePacketBuffer);
    EffectTexturesLoad(confu_missile_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, FireConfuMissileAtTarget);
    PlayBattleSoundAtActor(130, attacker, SOUND_IN_THE_MIDDLE);
}
