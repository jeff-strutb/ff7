/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_debaria (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer debarrier_packet_buffer_a;
extern PacketBuffer debarrier_packet_buffer_b;
extern PacketBuffer *debarrier_packet_pointer;
extern s32 *debarrier_buffer_task;

/*
 * @routine m_debaria 801B0000 DeBarrierPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void DeBarrierPacketBufferTask(void)
{
    debarrier_packet_pointer = battle_frame_side == 0 ? &debarrier_packet_buffer_a : &debarrier_packet_buffer_b;
    if (effect_task_count < 2) {
        *debarrier_buffer_task = -1;
    }
}
