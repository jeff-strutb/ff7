/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_wpea (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer aerith_first_packet_buffer;
extern PacketBuffer aerith_second_packet_buffer;
extern PacketBuffer *aerith_packet_pointer;
extern s32 *aerith_packet_task;

/*
 * @routine m_wpea 801B0000 AerithThrowPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void AerithThrowPacketBufferTask(void)
{
    aerith_packet_pointer = battle_frame_side == 0 ? &aerith_first_packet_buffer : &aerith_second_packet_buffer;
    if (effect_task_count < 2) {
        *aerith_packet_task = -1;
    }
}
