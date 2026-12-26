/* The same code as magic/m_joker1/creature.c, with the addresses of m_sennkoku (tools/clone.py). */
#define PlayEffectSound playSoundAsInEffectMoreHeader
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
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
typedef struct {
    s16 target;                 /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    void *data;                 /* 0C: the textures, for most kinds */
    s16 angle;                  /* 10 */
    s16 unk12;                  /* 12 */
} EffectMessage;
extern EffectMessage *NewEffectMessage(s32 kind);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
extern s32 GetSoundPan(SVECTOR *place);
#undef PlayEffectSound
extern s32 StartDrawTask(void (*task)(void));
extern s32 roulette_target;

/*
 * @routine m_sennkoku 801B00B8 RunDeathSentence
 * WHAT IT DOES: Runs the creature at the target.
 * HOW: Message 1 to the battle in frame 1 puts it at its place with the target's turn, message 2 in frame 32 lets it go on. A sound comes in frame
 *      17, the hit in frame 36, the end in frame 50.
 * Entry: nothing; the running task holds the place and, in stepX, the turn. Exit: nothing.
 */
void RunDeathSentence(void)
{
    ShownEffectTask *task;
    EffectMessage *message;

    task = RUNNING_TASK;
    if (task->frame == 1) {
        message = NewEffectMessage(1);
        *(SVECTOR *)&message->x = task->place;
        message->angle = task->stepX;
    } else if (task->frame == 17) {
        PlayEffectSound(32, GetSoundPan(&task->place), 420);
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame >= 50) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 36) {
            ShowTargetHit(roulette_target);
        }
        task->frame++;
    }
}
