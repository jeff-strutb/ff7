/* Wave Artillery: the timetable of the attack and the red of the screen. */
#include "../m_jibaku2/attack_calls.h"

#define NEW_TASK(run) (&effect_tasks[StartEffectTask(run)])

extern s16 wave_artillery_flash_level;
extern s16 wave_artillery_targets;

extern void DrawWaveArtilleryMuzzleFlash(void);
extern void DrawWaveArtilleryExplosion(void);
extern void DrawWaveArtilleryMuzzleLight(void);
extern void DrawWaveArtilleryWave(void);
extern void RunWaveArtilleryBall(void);

/*
 * @routine m_shaku 801B04C8 RunWaveArtilleryScreenFlash
 * WHAT IT DOES: Makes the screen red while the wave runs, and takes the red back.
 * HOW: The red grows by 15 in each of 16 frames, stays, and goes down from frame 35 on. The task ends after 50 frames.
 * Entry: the running task. Exit: nothing.
 */
void RunWaveArtilleryScreenFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(wave_artillery_flash_level, 0, 0);
    if (!battle_paused) {
        if (task->frame < 16) {
            wave_artillery_flash_level += 15;
        }
        if (task->frame > 34) {
            wave_artillery_flash_level -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shaku 801B1590 RunWaveArtillery
 * WHAT IT DOES: Runs Wave Artillery from the first light at the attacker to the hit.
 * HOW: A timetable. The gathering light starts at once, the wave and the red screen in frame 20. In frames 37 to 43 a piece flies off every
 *      target in a way of its own; the hit is shown in frame 40. The camera shakes from frame 21 on. The task ends after 70 frames.
 * Entry: the running task: the place it starts from, the wave's way, the attacker. Exit: nothing.
 */
void RunWaveArtillery(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shown;
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            shown = NEW_TASK(DrawWaveArtilleryMuzzleFlash);
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            shown = NEW_TASK(DrawWaveArtilleryMuzzleLight);
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            PlayBattleSoundAtActor(372, task->otherActor, 64);
        }
        if (task->frame == 20) {
            shown = NEW_TASK(DrawWaveArtilleryWave);
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            shown = NEW_TASK(RunWaveArtilleryBall);
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            shown->step.vx = task->step.vx;
            shown->step.vy = task->step.vy;
            shown->step.vz = task->step.vz;
            PlayBattleSoundAtActor(374, task->otherActor, 64);
        }
        if (task->frame == 20) {
            StartEffectTask(RunWaveArtilleryScreenFlash);
        }
        if (task->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (wave_artillery_targets & 1 << i) {
                    shown = &drawTasks[StartDrawTask(DrawWaveArtilleryExplosion)];
                    GetActorBonePosition(i, actor_part_numbers[i].parts[0], &shown->place);
                    way.vy = 80;
                    way.vx = way.vz = 0;
                    turn.vx = rand() % 0x1000;
                    turn.vz = rand() % 0x1000;
                    turn.vy = 0;
                    RotMatrixYXZ(&turn, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&way, &shown->step, &flag);
                }
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (wave_artillery_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame > 20) {
            camera_target.vy += 16 - task->frame % 2 * 32;
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}
