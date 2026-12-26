/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_todo (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer toad_first_packet_buffer;
extern PacketBuffer toad_second_packet_buffer;
extern PacketBuffer *toad_packet;
extern s32 *toad_packet_task;

/*
 * @routine m_todo 801B0000 ToadPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void ToadPacketBufferTask(void)
{
    toad_packet = battle_frame_side == 0 ? &toad_first_packet_buffer : &toad_second_packet_buffer;
    if (effect_task_count < 2) {
        *toad_packet_task = -1;
    }
}
