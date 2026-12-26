/* The same code as magic/m_alex/camera_script.c, with the addresses of m_odin1 (tools/clone.py). */
#include "ff7.h"
extern u8 odin_lance_battle_data[];
extern void StartOdinLanceScene(void);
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
void RunOdinLanceCamera(void);

/*
 * @routine m_odin1 801B0040 OdinLanceEntry
 * WHAT IT DOES: Calls StartOdinLanceScene, which starts the summon Odin with his lance on one target.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *OdinLanceEntry(void)
{
    StartOdinLanceScene();
    return odin_lance_battle_data;
}

/*
 * @routine m_odin1 801B1630 ReadOdinLanceCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadOdinLanceCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = camera_script_variables[-n];
    }
    return n;
}

/*
 * @routine m_odin1 801B2778 StartOdinLanceCamera
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void StartOdinLanceCamera(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunOdinLanceCamera)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
