/* The course of the attack Atomic Ray. */
#include "atomic.h"

#define SPARKS 6

extern u8 atomic_textures[];

/* The start of the task in packet_buffer.c, behind the matrix that lies before it. */
extern void AtomicPacketBufferTask(void);

/*
 * @routine m_atomic 801B1050 RunAtomic
 * WHAT IT DOES: Runs Atomic Ray against one target.
 * HOW: Frame 0 lights the ground and darkens the stage. Rings of smoke come every fifth frame from 10 to 25. In frame 20 the ball starts to
 *      rise, in the frames 30 to 37 lightning strikes. Frame 30 also starts the beam, turned from the ball to the target and as
 *      long as the way there, and the lights at its ends; frame 50 starts six sparks in circles that lie one above the other.
 *      Bursts at random places at the target follow. The hit comes in frame 90, with larger bursts round it, and frame 100 is the end.
 * Entry: nothing; the running task holds the target's middle in step. Exit: nothing.
 */
void RunAtomic(void)
{
    SVECTOR way;
    SVECTOR direction;
    MATRIX unusedMatrix;
    SVECTOR unusedPlace;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    MovingEffectTask *second;
    s16 length;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawAtomicGround)];
            started->place.vx = 0;
            started->place.vy = 0;
            started->place.vz = 0;
            stage_colour_red.red = stage_colour_red.green = stage_colour_red.blue = 0;
            FadeStageBrightness(0x1000, 20);
        }
        if (task->frame == 20) {
            started = &effect_tasks[StartEffectTask(DrawAtomicBall)];
            atomic_ball_task = started;
            started->place.vx = 0;
            started->place.vy = -400;
            started->place.vz = 0;
            started->step.vy = -140;
        }
        if (task->frame >= 10 && task->frame < 30 && task->frame % 5 == 0) {
            started = &effect_tasks[StartEffectTask(DrawAtomicSmokeRing)];
            started->place.vx = 0;
            started->place.vy = 0;
            started->place.vz = 0;
        }
        if (task->frame >= 30 && task->frame < 38) {
            started = &effect_tasks[StartEffectTask(DrawAtomicLightning)];
            started->place.vx = rand() % 4000 - 2000;
            started->place.vy = 0;
            started->place.vz = rand() % 4000 - 2000;
            started->stepC = rand() % 2;
            second = &effect_tasks[StartEffectTask(DrawAtomicDome)];
            second->place.vx = started->place.vx;
            second->place.vy = 0;
            second->place.vz = started->place.vz;
        }
        if (task->frame == 30) {
            started = &effect_tasks[StartEffectTask(DrawAtomicLight)];
            direction.vx = task->step.vx - atomic_ball_task->place.vx;
            direction.vy = task->step.vy - atomic_ball_task->place.vy;
            direction.vz = task->step.vz - atomic_ball_task->place.vz;
            BuildDirectionMatrix(&direction, &atomic_beam_direction);
            atomic_beam_direction.t[0] = atomic_ball_task->place.vx;
            atomic_beam_direction.t[1] = atomic_ball_task->place.vy;
            atomic_beam_direction.t[2] = atomic_ball_task->place.vz;
            SetRotMatrix(&atomic_beam_direction);
            SetTransMatrix(&atomic_beam_direction);
            direction.vx = 0;
            direction.vy = 0;
            direction.vz = 600;
            RotTransSV(&direction, &started->place, &flag);
            started->stepC = 0;
            second = &effect_tasks[StartEffectTask(DrawAtomicBeam)];
            way.vx = task->step.vx - started->place.vx;
            way.vy = task->step.vy - started->place.vy;
            way.vz = task->step.vz - started->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            second->valueD = (length << 12) / 900;
            second->place.vx = started->place.vx;
            second->place.vy = started->place.vy;
            second->place.vz = started->place.vz;
            second->step.vx = 0;
            second->step.vy = -0x400;
            second->step.vz = 0x400;
            started = &effect_tasks[StartEffectTask(DrawAtomicLight)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            started->stepC = 1;
        }
        if (task->frame == 50) {
            for (i = 0; i < SPARKS; i++) {
                started = &effect_tasks[StartEffectTask(DrawAtomicSpark)];
                started->place.vx = task->step.vx;
                started->place.vy = task->step.vy;
                started->place.vz = task->step.vz;
                started->step.vx = started->step.vy = 0;
                started->step.vz = i * 170 - 512;
                started->valueC = rand() % 0x1000;
                started->valueD = rand() % 4 * 512 + 0x1800;
            }
        }
        if (task->frame > 50 && task->frame < 80) {
            started = &effect_tasks[StartEffectTask(DrawAtomicHit)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->place.vx += rand() % 1000 - 500;
            started->place.vy += rand() % 1000 - 500;
            started->place.vz += rand() % 1000 - 500;
            started->stepC = rand() % 4;
        }
        if (task->frame > 86 && task->frame < 94) {
            started = &effect_tasks[StartEffectTask(DrawAtomicHit)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->place.vx += rand() % 1000 - 500;
            started->place.vy += rand() % 1000 - 500;
            started->place.vz += rand() % 1000 - 500;
            started->stepC = 4;
        }
        if (task->frame == 90) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(250, task->target, 0);
            FadeStageBrightness(0, 20);
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B18B8 StartAtomicOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: Its task starts with the middle of the attacker's body as its place and the middle of the target's body in step.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartAtomicOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunAtomic)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_atomic 801B1978 PlayAtomic
 * WHAT IT DOES: Starts Atomic Ray.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
 *      frames between them, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void PlayAtomic(s32 targets, s32 attacker)
{
    StartEffectTask(AtomicPacketBufferTask);
    EffectTexturesLoad(atomic_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartAtomicOnTarget);
    PlayBattleSoundAtActor(207, attacker, 0);
}
