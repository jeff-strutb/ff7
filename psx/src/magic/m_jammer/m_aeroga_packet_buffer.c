/* The same code as magic/m_aeroga/packet_buffer.c, with the addresses of m_jammer (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 state;                  /* -1 ends the task */
    s16 side;
    u8 unk04[0x1C];
} Task;
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s16 current_effect_task;
extern s16 effect_task_count;
extern Task effect_tasks[];
extern PacketBuffer jammer_packet_buffers[];
extern PacketBuffer *jammer_packet_pointer;

/*
 * @routine m_jammer 801B0020 JammerPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when
 *      fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void JammerPacketBufferTask(void)
{
    Task *task;

    task = &effect_tasks[current_effect_task];
    jammer_packet_pointer = &jammer_packet_buffers[task->side];
    task->side ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
