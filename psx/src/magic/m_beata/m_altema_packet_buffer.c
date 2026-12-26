/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_beata (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer beta_first_packet_buffer;
extern PacketBuffer beta_second_packet_buffer;
extern PacketBuffer *beta_packet_pointer;
extern s32 *beta_packet_task;

/*
 * @routine m_beata 801B0000 BetaPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void BetaPacketBufferTask(void)
{
    beta_packet_pointer = battle_frame_side == 0 ? &beta_first_packet_buffer : &beta_second_packet_buffer;
    if (effect_task_count < 2) {
        *beta_packet_task = -1;
    }
}
