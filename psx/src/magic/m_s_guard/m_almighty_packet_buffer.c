/* The same code as magic/m_almighty/packet_buffer.c, with the addresses of m_s_guard (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 state;                  /* -1 ends the task */
    s16 side;
    u8 unk04[0x1C];
} Task;
typedef struct { u8 bytes[0x10000]; } PacketBuffer;
extern s16 current_effect_task;
extern s16 effect_task_count;
extern Task effect_tasks[];
extern PacketBuffer planet_protector_packet_buffers[];
extern PacketBuffer *planet_protector_packet_pointer;

/*
 * @routine m_s_guard 801B0AFC PlanetProtectorPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when
 *      fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void PlanetProtectorPacketBufferTask(void)
{
    Task *task;

    task = &effect_tasks[current_effect_task];
    planet_protector_packet_pointer = &planet_protector_packet_buffers[task->side];
    task->side ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
