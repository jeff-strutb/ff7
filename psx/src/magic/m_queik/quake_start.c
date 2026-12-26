/* The start of the spell Quake. */
#include "../m_altema/battle_calls.h"

extern u8 quake1_textures[];
extern MovingEffectTask *quake1_packet_task;

extern void Quake1PacketBufferTask(void);
extern void StartQuake1OnTarget(s32 target);

/*
 * @routine m_queik 801B0330 StartQuake1Tasks
 * WHAT IT DOES: Starts the spell Quake.
 * HOW: Starts the task that changes the packet buffers, sends the textures to video RAM, and lets the ground rise under each target, one frame after
 *      the other.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartQuake1Tasks(s32 targets, s32 attacker)
{
    quake1_packet_task = &effect_tasks[StartEffectTask(Quake1PacketBufferTask)];
    EffectTexturesLoad(quake1_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartQuake1OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 71);
}
