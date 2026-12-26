/* The course of the attack Kaen: a ball of fire that bursts at the target. */
#include "../m_jibaku2/attack_calls.h"

extern u8 kaen_textures[];

extern void RandomPointOnSphere(s32 upwards, s32 speed, SVECTOR *step);
extern void KaenPacketBufferTask(void);
extern void DrawKaenFlame(void);
extern void DrawKaenStone(void);
extern void DrawKaenBall(void);
extern void StartKaenOnTarget();

/*
 * @routine m_kaen 801B0AEC RunKaen
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts a burst at the attacker and the ball, which is at the target in eight frames. Frame 8 throws eight pieces up and plays the
 *      sound. The frames 12 to 18 start bursts at random places round the target. The hit comes in frame 15, and frame 30 is the end.
 * Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
 */
void RunKaen(void)
{
    SVECTOR unusedPlace;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &drawTasks[StartDrawTask(DrawKaenFlame)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->stepC = 2;
            started = &effect_tasks[StartEffectTask(DrawKaenBall)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 8;
            started->step.vy = (task->step.vy - task->place.vy) / 8;
            started->step.vz = (task->step.vz - task->place.vz) / 8;
        }
        if (task->frame == 8) {
            for (i = 0; i < 8; i++) {
                started = &effect_tasks[StartEffectTask(DrawKaenStone)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                RandomPointOnSphere(-250, 100, &started->step);
                started->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(250, task->target, 0);
        }
        if (task->frame > 11 && task->frame < 19) {
            started = &drawTasks[StartDrawTask(DrawKaenFlame)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = 1;
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kaen 801B0EAC StartKaenOnTarget
 * WHAT IT DOES: Starts the fireball at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKaenOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKaen)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_kaen 801B0F6C StartKaenTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKaenTargets(s32 targets, s32 attacker)
{
    StartEffectTask(KaenPacketBufferTask);
    EffectTexturesLoad(kaen_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKaenOnTarget);
    PlayBattleSoundAtActor(355, attacker, 0);
}
