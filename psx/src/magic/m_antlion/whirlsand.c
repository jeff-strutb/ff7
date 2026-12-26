/* The course of the effect Whirlsand. */
/* @build new early */
#include "whirlsand.h"

extern u8 whirlsand_textures[];
extern SVECTOR whirlsand_turn;
extern s16 whirlsand_camera_script[];

extern void StartWhirlsandCamera(s16 *script, MATRIX *parentMatrix, s32 actor);

/*
 * @routine m_antlion 801B3BD8 RunWhirlsand
 * WHAT IT DOES: Runs the effect's timetable.
 * HOW: Works out the pit's matrix for this frame. Frame 5 starts the mesh, the sand, the ground, the actors' tasks and the grains and plays three
 *      sounds. From frame 125 on the camera is given back, the sounds stop and the task ends.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunWhirlsand(void)
{
    MovingEffectTask *task;
    s32 n;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &whirlsand_space, &whirlsand_view);
    if (!battle_paused) {
        n = task->frame;
        if (n >= 5) {
            n -= 5;
            if (n < OPENING) {
                if (!n) {
                    StartEffectTask(RunWhirlsandPit);
                    StartEffectTask(RunWhirlsandSand);
                    StartEffectTask(RunWhirlsandGround);
                    ForEachTarget(7, 0, 0, StartWhirlsandActor);
                    StartEffectTask(StartWhirlsandGrains);
                    PlayEffectSound(34, 64, 261, 383, 638);
                }
            } else {
                n -= OPENING;
                if (n >= OPEN) {
                    n -= OPEN;
                    if (n >= CLOSING) {
                        cinematicEffectActive = 0;
                        task->state = -1;
                        PlayEffectSound(34, 64, 0, 0, 0);
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_antlion 801B3D30 StartWhirlsand
 * WHAT IT DOES: Starts the effect Whirlsand.
 * HOW: Sends the pictures to the texture memory, puts the pit before the party's side, starts the camera's script and the timetable. A
 *      random number chooses between two camera scripts, but both are the same one.
 * Entry: the targets as bits, the attacker's number. Exit: the effect has the camera.
 */
void StartWhirlsand(s32 targets, s32 attacker)
{
    SVECTOR unused;

    EffectTexturesLoad(whirlsand_textures, 0, 0, 0);
    whirlsand_targets = targets;
    whirlsand_space.t[2] = -2000;
    RotMatrixYXZ(&whirlsand_turn, &whirlsand_space);
    if (rand() & 0x100) {
        StartWhirlsandCamera(whirlsand_camera_script, &whirlsand_space, attacker);
    } else {
        StartWhirlsandCamera(whirlsand_camera_script, &whirlsand_space, attacker);
    }
    StartEffectTask(RunWhirlsand);
    cinematicEffectActive = 1;
}
