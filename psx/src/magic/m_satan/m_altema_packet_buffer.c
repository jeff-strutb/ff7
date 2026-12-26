/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_satan (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer satan_packets_a;
extern PacketBuffer satan_packets_b;
extern PacketBuffer *satan_packet_pointer;
extern s32 *satan_packet_task;

/*
 * @routine m_satan 801B008C SatanSlamPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void SatanSlamPacketBufferTask(void)
{
    satan_packet_pointer = battle_frame_side == 0 ? &satan_packets_a : &satan_packets_b;
    if (effect_task_count < 2) {
        *satan_packet_task = -1;
    }
}
