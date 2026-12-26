/* The timetable of the wave shot, an attack of an enemy: a ball of energy with a beam behind it is shot at the target, and a dome of
 * light opens there. */
#include "attack_effects.h"

extern void DrawWaveShotFragment(void);
extern void DrawWaveShotRing(void);
extern void DrawWaveShotDome(void);
extern void DrawWaveShotExplosion(void);
extern void DrawWaveShotMuzzleLight(void);
extern void DrawWaveShotBeam(void);
extern void DrawWaveShotBall(void);
extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);

/*
 * @routine m_hado 801B13F4 RunWaveShot
 * WHAT IT DOES: Runs the wave shot on one target frame by frame.
 * HOW: Frame 0 starts the light at the attacker, the beam and the ball. Explosions show at random places around the target in
 *      frames 7 to 13, two a frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound. Frame 35 tells
 *      the battle of the hit. The task ends at 45 and the stage gets light again.
 * Entry: nothing; the running task has the place the shot leaves from, and the target's middle where others have their step.
 * Exit: nothing.
 */
void RunWaveShot(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    SVECTOR way;
    VECTOR unused;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawWaveShotMuzzleLight)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawWaveShotBeam)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->step.vx - piece->place.vx;
            way.vy = task->step.vy - piece->place.vy;
            way.vz = task->step.vz - piece->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            piece->valueD = distance * 0x1200 / 3000;
            piece->stepD = 0;
            piece = &effect_tasks[StartEffectTask(DrawWaveShotBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueD = distance;
            piece->stepD = 0;
        }
        if (task->frame > 6 && task->frame < 14) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawWaveShotExplosion)];
                piece->place.vx = task->step.vx + rand() % 1200 - 600;
                piece->place.vy = task->step.vy + rand() % 1200 - 600;
                piece->place.vz = task->step.vz + rand() % 1200 - 600;
            }
        }
        if (task->frame == 10) {
            piece = &effect_tasks[StartEffectTask(DrawWaveShotDome)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            piece->stepC = 0;
            piece = &effect_tasks[StartEffectTask(DrawWaveShotRing)];
            piece->place.vx = task->step.vx;
            piece->place.vy = -300;
            piece->place.vz = task->step.vz;
            for (i = 0; i < 20; i++) {
                piece = &effect_tasks[StartEffectTask(DrawWaveShotFragment)];
                piece->place.vx = task->step.vx;
                piece->place.vz = task->step.vz;
                piece->place.vy = 0;
                RandomPointOnSphere(-250, 100, &piece->step);
                piece->stepC = rand() % 7;
            }
            PlayBattleSoundAtActor(374, task->target, 64);
        }
        if (task->frame == 35) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}
