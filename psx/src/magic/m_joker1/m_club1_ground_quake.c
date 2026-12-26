/* The same code as magic/m_club1/ground_quake.c, with the addresses of m_joker1 (tools/clone.py). */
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
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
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
#define CARD_LANDS_FRAME 90
extern s32 joker1_target;
extern s32 joker1_attacker;
void StartJoker1Creature(s32 target, s32 attacker);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void RunJoker1Card(void);
extern void PlaceJoker1Hand(void);
void WaitForJoker1Creature(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
#define ACTORS 10
extern u8 joker1_textures[];
extern MovingEffectTask *joker1_packet_task;
extern s32 joker1_targets;
extern void Joker1PacketBufferTask(void);
void PlaceJoker1(void);

/*
 * @routine m_joker1 801B11C0 WaitForJoker1Creature
 * WHAT IT DOES: A task that starts the attack when the card has reached the target.
 * HOW: Waits until frame 90.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void WaitForJoker1Creature(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == CARD_LANDS_FRAME) {
            StartJoker1Creature(joker1_target, joker1_attacker);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_joker1 801B1244 PlaceJoker1
 * WHAT IT DOES: Starts the card and the attack that follows it.
 * HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
 * Entry: nothing. Exit: this task ends.
 */
void PlaceJoker1(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(joker1_target, battleModels[joker1_target].centerPart, &place);
    task = &effect_tasks[StartEffectTask(RunJoker1Card)];
    task->place = place;
    PlaceJoker1Hand();
    task = &effect_tasks[StartEffectTask(WaitForJoker1Creature)];
    task->place = place;
}

/*
 * @routine m_joker1 801B1340 StartJoker1Tasks
 * WHAT IT DOES: Gets the attack with a card ready.
 * HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
 */
void StartJoker1Tasks(s32 targets, s32 attacker)
{
    s32 i;
    s32 count;

    joker1_packet_task = &effect_tasks[StartEffectTask(Joker1PacketBufferTask)];
    EffectTexturesLoad(joker1_textures, 0, 0, 0);
    joker1_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                joker1_target = i;
            }
        }
    }
    joker1_attacker = attacker;
    StartEffectTask(PlaceJoker1);
}
