/* The same code as magic/m_alex/camera_script.c, with the addresses of m_vahamut0 (tools/clone.py). */
#include "ff7.h"
extern u8 bahamut_zero_data[];
extern void StageBahamutZeroSummon(void);
extern s16 camera_script_variables[];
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
void RunBahamutZeroCameraScript(void);

/*
 * @routine m_vahamut0 801B0060 StartBahamutZeroSummon
 * WHAT IT DOES: Calls StageBahamutZeroSummon, which starts the summon.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartBahamutZeroSummon(void)
{
    StageBahamutZeroSummon();
    return bahamut_zero_data;
}

/*
 * @routine m_vahamut0 801B01A4 ReadBahamutZeroCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadBahamutZeroCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = camera_script_variables[-n];
    }
    return n;
}

/*
 * @routine m_vahamut0 801B13AC StartBahamutZeroCameraScript
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void StartBahamutZeroCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunBahamutZeroCameraScript)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
