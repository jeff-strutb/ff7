/* The same code as magic/m_alex/camera_script.c, with the addresses of m_odin2 (tools/clone.py). */
#include "ff7.h"
extern u8 odin_sword_battle_data[];
extern void StartOdinSwordScene(void);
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
void RunOdinSwordCamera(void);

/*
 * @routine m_odin2 801B0040 OdinSwordEntry
 * WHAT IT DOES: Calls StartOdinSwordScene, which starts the summon Odin who cuts all enemies with his sword.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *OdinSwordEntry(void)
{
    StartOdinSwordScene();
    return odin_sword_battle_data;
}

/*
 * @routine m_odin2 801B0068 ReadOdinSwordCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadOdinSwordCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = camera_script_variables[-n];
    }
    return n;
}

/*
 * @routine m_odin2 801B10E8 StartOdinSwordCamera
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void StartOdinSwordCamera(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunOdinSwordCamera)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
