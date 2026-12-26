/* The course of the foam. */
#include "foam.h"

extern u8 foam_textures[];

extern s32 ratan2(s32 y, s32 x);

extern void FoamJetPacketBufferTask(void);
extern void StartFoamJetOnTarget();

/*
 * @routine m_awa 801B0CB4 RunFoamJet
 * WHAT IT DOES: Runs the foam against one target.
 * HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there. From frame 21 to 39 splashes
 *      start round the target. Frame 30 starts the bubble of water and turns the stage dark blue; the hit comes in
 *      frame 60, and frame 70 gives the stage its light back.
 * Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
 */
void RunFoamJet(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 length;
    s16 turn;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            turn = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            started = &effect_tasks[StartEffectTask(RunFoamBubbles)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 20;
            started->step.vy = 0;
            started->step.vz = (task->step.vz - task->place.vz) / 20;
            started->valueC = turn;
            started->stepD = 0;
            started = &effect_tasks[StartEffectTask(DrawFoamSwirl)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vz = 0x400;
            started->step.vy = turn - 0x400;
            way.vx = task->step.vx - task->place.vx;
            way.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            started->valueD = length * 0x1500 / 0xAF0;
            started->stepD = 0;
        }
        if (task->frame == 60) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 30) {
            started = &effect_tasks[StartEffectTask(RunFoamWaterBubble)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            started->valueD = 0;
            started->stepC = 0;
            stage_colour_red.red = stage_colour_red.green = 0;
            stage_colour_red.blue = 32;
            FadeStageBrightness(0x1000, 10);
        }
        if (task->frame > 20 && task->frame < 40) {
            started = &effect_tasks[StartEffectTask(DrawFoamSplash)];
            started->place.vx = task->step.vx + rand() % 1400 - 700;
            started->place.vy = task->step.vy + rand() % 1400 - 700;
            started->place.vz = task->step.vz + rand() % 1400 - 700;
        }
        task->frame++;
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_awa 801B1068 StartFoamJetOnTarget
 * WHAT IT DOES: Starts the foam at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartFoamJetOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunFoamJet)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_awa 801B1128 StartFoamJet
 * WHAT IT DOES: Starts the foam.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
 *      frames between them, plays the sound and frees all bubbles.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartFoamJet(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(FoamJetPacketBufferTask);
    EffectTexturesLoad(foam_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartFoamJetOnTarget);
    PlayBattleSoundAtActor(287, attacker, 64);
    for (i = 0; i < FOAM_BUBBLES; i++) {
        foam_bubbles[i].used = 0;
    }
}
