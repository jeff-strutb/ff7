/* The course of the second kind of self-destruction. */
#include "attack_calls.h"

#define PIECES 12
#define STREAKS 12

extern u8 jibaku2_textures[];

extern void RandomPointOnSphere(s32 upwards, s32 speed, SVECTOR *step);
extern void Jibaku2PacketBufferTask(void);
extern void DrawJibaku2Blast(void);
extern void DrawJibaku2Smoke(void);
extern void DrawJibaku2Debris(void);
extern void DrawJibaku2Streak(void);
extern void DrawJibaku2Whirl(void);

/*
 * @routine m_jibaku2 801B04C8 DarkenJibaku2Stage
 * WHAT IT DOES: Darkens the stage while the blast lasts.
 * HOW: Frame 0 starts to fade it to black over 20 frames; frame 40 starts to bring it back and ends the task.
 * Entry: nothing. Exit: nothing.
 */
void DarkenJibaku2Stage(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame == 0) {
        stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        FadeStageBrightness(0x1000, 20);
    }
    task->frame++;
    if (task->frame == 40) {
        FadeStageBrightness(0, 20);
        task->state = -1;
    }
}

/*
 * @routine m_jibaku2 801B0D10 RunJibaku2
 * WHAT IT DOES: Runs the blast.
 * HOW: The first 15 frames show small bursts of fire at random places. Frame 15 throws twelve pieces up and twelve streaks out, with a sound. Every
 *      fourth frame of the next twelve starts a whirl on a circle of 1200. The frames 16 to 20 start four clouds of smoke and eight bursts that fly
 *      out, the frames 33 to 43 two more bursts each. The hit comes in frame 40, and frame 50 is the end.
 * Entry: nothing; the running task holds the attacker's middle in step. Exit: nothing.
 */
void RunJibaku2(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 15) {
            started = &effect_tasks[StartEffectTask(DrawJibaku2Blast)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = rand() % 4;
        }
        if (task->frame == 15) {
            for (i = 0; i < PIECES; i++) {
                started = &drawTasks[StartDrawTask(DrawJibaku2Debris)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                RandomPointOnSphere(-300, 100, &started->step);
                started->stepC = rand() % 20;
            }
            for (i = 0; i < STREAKS; i++) {
                started = &drawTasks[StartDrawTask(DrawJibaku2Streak)];
                started->place.vx = task->step.vx;
                started->place.vy = 0;
                started->place.vz = task->step.vz;
                angle = -rand() % 0x400;
                started->valueC = angle;
                way.vx = rcos(angle) * 200 >> 12;
                way.vy = rsin(angle) * 200 >> 12;
                way.vz = 0;
                turn.vx = turn.vz = 0;
                started->stepC = turn.vy = i * 256;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&way, &started->step, &flag);
            }
            PlayBattleSoundAtActor(152, task->otherActor, 0);
        }
        if (task->frame >= 15 && task->frame < 27 && task->frame % 4 == 0) {
            angle = (task->frame - 15) >> 2;
            started = &effect_tasks[StartEffectTask(DrawJibaku2Whirl)];
            started->place.vx = task->step.vx + (rsin(angle * 0x555) * 1200 >> 12);
            started->place.vy = 0;
            started->place.vz = task->step.vz + (rcos(angle * 0x555) * 1200 >> 12);
        }
        if (task->frame > 15 && task->frame < 21) {
            for (i = 0; i < 4; i++) {
                started = &effect_tasks[StartEffectTask(DrawJibaku2Smoke)];
                started->place.vx = task->step.vx + rand() % 1600 - 800;
                started->place.vy = -rand() % 1200;
                started->place.vz = task->step.vz + rand() % 1600 - 800;
            }
            for (i = 0; i < 8; i++) {
                angle = rand() % 0x1000;
                started = &effect_tasks[StartEffectTask(DrawJibaku2Blast)];
                started->place.vx = task->step.vx;
                started->place.vy = -200;
                started->place.vz = task->step.vz;
                started->step.vx = rsin(angle) * 60 >> 12;
                started->step.vz = rcos(angle) * 60 >> 12;
                started->step.vy = -rand() % 40 - 120;
                started->stepC = 5;
            }
        }
        if (task->frame > 32 && task->frame < 44) {
            started = &effect_tasks[StartEffectTask(DrawJibaku2Blast)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = 4;
            started = &effect_tasks[StartEffectTask(DrawJibaku2Blast)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = 6;
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku2 801B15B8 StartJibaku2OnTarget
 * WHAT IT DOES: Starts the blast for one target.
 * HOW: The blast is seen at the middle of the attacker, whatever the target.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartJibaku2OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunJibaku2)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
}

/*
 * @routine m_jibaku2 801B164C StartJibaku2Targets
 * WHAT IT DOES: Starts the self-destruction.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one blast for each target with four frames between
 *      them, plays the sound and darkens the stage.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartJibaku2Targets(s32 targets, s32 attacker)
{
    StartEffectTask(Jibaku2PacketBufferTask);
    EffectTexturesLoad(jibaku2_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartJibaku2OnTarget);
    PlayBattleSoundAtActor(318, attacker, 0);
    StartEffectTask(DarkenJibaku2Stage);
}
