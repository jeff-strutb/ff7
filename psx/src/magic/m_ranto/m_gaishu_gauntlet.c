/* The same code as magic/m_gaishu/gauntlet.c, with the addresses of m_ranto (tools/clone.py). */
#define stage_colour_red stageRedAsInEffectHeader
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
extern u8 stage_colour_red;
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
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
#undef stage_colour_red
typedef struct {
    u8 red, green, blue;        /* 00 */
} StageColour;
extern StageColour stage_colour_red;
extern u8 big_brawl_textures[];
extern s16 big_brawl_targets;
extern SVECTOR big_brawl_middle;
extern void BigBrawlPacketBufferTask(void);
void DirectBigBrawlTask(void);

/*
 * @routine m_ranto 801B079C StartBigBrawl
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The buffer for drawing commands, the textures, the middle of the targets and the task that runs it all.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartBigBrawl(s32 targets, s32 attacker)
{
    StartEffectTask(BigBrawlPacketBufferTask);
    EffectTexturesLoad(big_brawl_textures, 0, 0, 0);
    big_brawl_targets = targets;
    GetTargetsCentre(targets, &big_brawl_middle);
    effect_tasks[StartEffectTask(DirectBigBrawlTask)].otherActor = attacker;
}
