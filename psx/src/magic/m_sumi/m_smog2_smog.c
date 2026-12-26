/* The same code as magic/m_smog2/smog.c, with the addresses of m_sumi (tools/clone.py). */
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
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
extern ActorLook battleModels[];
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern u8 ink_textures[];
extern void InkPacketBufferTask(void);
void InkTargetStart(s32 target, s32 attacker);

/*
 * @routine m_sumi 801B0B38 StartInkOnTargets
 * WHAT IT DOES: Starts the attack Ink on all its targets, one after the other.
 * HOW: Starts the task of the packet buffers, loads the textures and has the battle start the ink on one target after the other, 4 frames apart.
 *      The sound comes from the attacker.
 * Entry: the targets as bits, the attacker. Exit: the tasks run.
 */
void StartInkOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(InkPacketBufferTask);
    EffectTexturesLoad(ink_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, InkTargetStart);
    PlayBattleSoundAtActor(138, attacker, 64);
}
