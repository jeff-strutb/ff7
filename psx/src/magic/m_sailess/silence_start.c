/* How the spell Silence begins. */
#include "../m_raise/spell_calls.h"

extern u8 silence_textures[];
extern MovingEffectTask *silence_packet_buffer_task;

extern void SilencePacketBufferTask(void);
extern void StartSilenceOnTarget(s32 target, s32 attacker);

/*
 * @routine m_sailess 801B03FC StartSilenceTasks
 * WHAT IT DOES: Starts Silence.
 * HOW: Starts the task that changes the packet buffers, loads the textures, lets the signs at the targets follow each other one frame apart, and
 *      gives a sound from the targets' side.
 * Entry: the targets as bits, the attacker's number. Exit: the tasks run.
 */
void StartSilenceTasks(s32 targets, s32 attacker)
{
    silence_packet_buffer_task = &effect_tasks[StartEffectTask(SilencePacketBufferTask)];
    EffectTexturesLoad(silence_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartSilenceOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 84);
}
