/* The effect's own memory for drawing commands. */
#include "../effect_more.h"

#define PACKET_BYTES 0x8000

extern s16 effect_task_count;
extern u8 blaster_packet_buffers[][PACKET_BYTES];
extern void *blaster_next_packet;

/*
 * @routine m_blaster 801B0020 SwitchBlasterPacketBuffer
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
 * Entry: nothing; the running task's frame says which buffer. Exit: the buffer's address in the effect's global.
 */
void SwitchBlasterPacketBuffer(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    blaster_next_packet = blaster_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
