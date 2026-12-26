/* The start of the magic Stop. */
#include "../m_altema/battle_calls.h"

extern u8 stop_textures[];
extern MovingEffectTask *stop_effect_task;

extern void StopPacketBufferTask(void);
extern void StartStopOnTarget();

/*
 * @routine m_stop 801B0DB8 StartStopTasks
 * WHAT IT DOES: Starts the magic Stop.
 * HOW: Starts the task for the packet buffers and keeps where it is, sends the pictures to the texture memory, lets the effect begin at each
 *      target one frame apart, and plays the sound from the targets' side.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartStopTasks(s32 targets, s32 attacker)
{
    stop_effect_task = &effect_tasks[StartEffectTask(StopPacketBufferTask)];
    EffectTexturesLoad(stop_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartStopOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 87);
}
