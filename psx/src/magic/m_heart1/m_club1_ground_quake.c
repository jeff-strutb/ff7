/* The same code as magic/m_club1/ground_quake.c, with the addresses of m_heart1 (tools/clone.py). */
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
extern s32 heart_card_target;
extern s32 heart_card_attacker;
void PlayHeartSparkles(s32 target, s32 attacker);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void RunHeartCard(void);
extern void NoteHeartCardPlaces(void);
void AwaitHeartCardEnd(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
#define ACTORS 10
extern u8 heart_card_textures[];
extern MovingEffectTask *heart_card_packet_task;
extern s32 heart_sparkle_targets;
extern void HeartCardPacketBufferTask(void);
void BeginHeartCard(void);

/*
 * @routine m_heart1 801B13BC AwaitHeartCardEnd
 * WHAT IT DOES: A task that starts the attack when the card has reached the target.
 * HOW: Waits until frame 90.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void AwaitHeartCardEnd(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == CARD_LANDS_FRAME) {
            PlayHeartSparkles(heart_card_target, heart_card_attacker);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_heart1 801B1440 BeginHeartCard
 * WHAT IT DOES: Starts the card and the attack that follows it.
 * HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
 * Entry: nothing. Exit: this task ends.
 */
void BeginHeartCard(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(heart_card_target, battleModels[heart_card_target].centerPart, &place);
    task = &effect_tasks[StartEffectTask(RunHeartCard)];
    task->place = place;
    NoteHeartCardPlaces();
    task = &effect_tasks[StartEffectTask(AwaitHeartCardEnd)];
    task->place = place;
}

/*
 * @routine m_heart1 801B153C StartHeartCard
 * WHAT IT DOES: Gets the attack with a card ready.
 * HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
 */
void StartHeartCard(s32 targets, s32 attacker)
{
    s32 i;
    s32 count;

    heart_card_packet_task = &effect_tasks[StartEffectTask(HeartCardPacketBufferTask)];
    EffectTexturesLoad(heart_card_textures, 0, 0, 0);
    heart_sparkle_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                heart_card_target = i;
            }
        }
    }
    heart_card_attacker = attacker;
    StartEffectTask(BeginHeartCard);
}
