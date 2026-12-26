/* The same code as magic/m_minimam/mini.c, with the addresses of m_todo (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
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
extern MovingEffectTask effect_tasks[];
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
extern s32 GetTargetsSoundPan(s32 targets);
extern u8 toad_textures[];
extern s32 *toad_packet_task;
extern s32 toad_next_puff;
extern void ToadPacketBufferTask(void);
void StartToadOnTarget(s32 target);

/*
 * @routine m_todo 801B04E8 StartToadTasks
 * WHAT IT DOES: Begins Toad.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the spell on every target, one frame apart, and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: the puffs begin at their first place.
 */
void StartToadTasks(s32 targets, s32 attacker)
{
    toad_packet_task = (s32 *)&effect_tasks[StartEffectTask(ToadPacketBufferTask)];
    EffectTexturesLoad(toad_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartToadOnTarget);
    toad_next_puff = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 308);
}
