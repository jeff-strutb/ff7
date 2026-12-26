/* The course of Satellite Beam. */
#include "satellite_beam.h"

/* The enemies' side as bits. */
#define ALL_ENEMIES 0x3F0

extern u8 satellite_beam_textures[];
extern s32 satellite_aiming_frames;

extern void SatelliteBeamPacketBufferTask(void);

/*
 * @routine m_s_beam 801B20EC RunSatelliteBeam
 * WHAT IT DOES: Runs Satellite Beam's timetable.
 * HOW: Frame 18 starts the search for the targets and its sound. Frame 90 lets the beam come down for every enemy's place, 5 frames apart,
 *      starts the shots beside the targets and ends the task.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunSatelliteBeam(void)
{
    MovingEffectTask *started;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 18) {
            started = &effect_tasks[StartEffectTask(RunSatelliteBeamAiming)];
            started->state = 0;
            PlayEffectSound(32, SOUND_IN_THE_MIDDLE, 582);
        }
        if (task->frame == 90) {
            ForEachTarget(ALL_ENEMIES, 0, 5, StartSatelliteBeamImpact);
            StartEffectTask(StartSatelliteBeamStrays);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B2220 StartSatelliteBeam
 * WHAT IT DOES: Starts Barret's limit break Satellite Beam.
 * HOW: Keeps the targets, a length that grows by 5 for each of them, and their middle, sends the pictures to the texture memory and starts the tasks
 *      for the packet buffers and the timetable. The columns lean to one side or the other, by the way the attacker looks.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartSatelliteBeam(s32 targets, s32 attacker)
{
    satellite_targets = targets;
    satellite_aiming_frames = (CountTargets(targets) - 1) * 5 + 23;
    GetTargetsCentre(targets, &satellite_targets_middle);
    EffectTexturesLoad(satellite_beam_textures, 0, 0, 0);
    StartEffectTask(SatelliteBeamPacketBufferTask);
    StartEffectTask(RunSatelliteBeam);
    satellite_column_lean = battleModels[attacker].turn.vy + 0x400 < 0x800 ? -0x100 : 0x100;
}
