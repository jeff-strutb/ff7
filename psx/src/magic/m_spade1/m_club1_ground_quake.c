/* The same code as magic/m_club1/ground_quake.c, with the addresses of m_spade1 (tools/clone.py). */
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
extern s16 current_effect_task;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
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
extern s32 StartDrawTask(void (*task)(void));
extern s32 spade_strike_target;
extern void RunSpadeStrikeCard(void);
extern void NoteSpadeStrikePlaces(void);
void AwaitSpadeStrikeEnd(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
#define ACTORS 10
extern u8 spade_strike_textures[];
extern MovingEffectTask *spade_strike_packet_task;
extern s32 spade_strike_targets;
extern s32 spade_strike_attacker;
extern void SpadeStrikePacketBufferTask(void);
void BeginSpadeStrike(void);

/*
 * @routine m_spade1 801B1090 BeginSpadeStrike
 * WHAT IT DOES: Starts the card and the attack that follows it.
 * HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
 * Entry: nothing. Exit: this task ends.
 */
void BeginSpadeStrike(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(spade_strike_target, battleModels[spade_strike_target].centerPart, &place);
    task = &effect_tasks[StartEffectTask(RunSpadeStrikeCard)];
    task->place = place;
    NoteSpadeStrikePlaces();
    task = &effect_tasks[StartEffectTask(AwaitSpadeStrikeEnd)];
    task->place = place;
}

/*
 * @routine m_spade1 801B118C StartSpadeStrike
 * WHAT IT DOES: Gets the attack with a card ready.
 * HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
 */
void StartSpadeStrike(s32 targets, s32 attacker)
{
    s32 i;
    s32 count;

    spade_strike_packet_task = &effect_tasks[StartEffectTask(SpadeStrikePacketBufferTask)];
    EffectTexturesLoad(spade_strike_textures, 0, 0, 0);
    spade_strike_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                spade_strike_target = i;
            }
        }
    }
    spade_strike_attacker = attacker;
    StartEffectTask(BeginSpadeStrike);
}
