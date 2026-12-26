/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_brizag (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer ice3_first_packet_buffer;
extern PacketBuffer ice3_second_packet_buffer;
extern PacketBuffer *ice3_next_packet;
extern s32 *ice3_packet_task;

/*
 * @routine m_brizag 801B0000 Ice3PacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void Ice3PacketBufferTask(void)
{
    ice3_next_packet = battle_frame_side == 0 ? &ice3_first_packet_buffer : &ice3_second_packet_buffer;
    if (effect_task_count < 2) {
        *ice3_packet_task = -1;
    }
}
