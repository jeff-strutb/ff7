/* The same code as magic/m_alex/camera_script.c, with the addresses of m_gospel (tools/clone.py). */
#include "ff7.h"
extern u8 gospel_movements[];
extern void StartGreatGospel(void);
extern s16 gospel_camera_variables[];
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: not 0 once it has begun */
    u8 unk04[8];                /* 04 */
    s16 *script;                /* 0C: the next number */
    MATRIX *parentMatrix;       /* 10: what the script's places are measured in, or 0 */
    s16 actor;                  /* 14: the actor a script means by 0 */
    u8 unk16[10];               /* 16 */
} ScriptedEffectTask;
extern ScriptedEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
void RunGreatGospelCamera(void);

/*
 * @routine m_gospel 801B0048 GreatGospelEntry
 * WHAT IT DOES: Calls StartGreatGospel, which starts Great Gospel.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *GreatGospelEntry(void)
{
    StartGreatGospel();
    return gospel_movements;
}

/*
 * @routine m_gospel 801B018C ReadGreatGospelFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadGreatGospelFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = gospel_camera_variables[-n];
    }
    return n;
}

/*
 * @routine m_gospel 801B120C StartGreatGospelCamera
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void StartGreatGospelCamera(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGreatGospelCamera)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
