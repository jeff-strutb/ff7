/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_aqua (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer aqualung_first_packet_buffer;
extern PacketBuffer aqualung_second_packet_buffer;
extern PacketBuffer *aqualung_packet;
extern s32 *aqualung_buffer_task;

/*
 * @routine m_aqua 801B0000 AqualungPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void AqualungPacketBufferTask(void)
{
    aqualung_packet = battle_frame_side == 0 ? &aqualung_first_packet_buffer : &aqualung_second_packet_buffer;
    if (effect_task_count < 2) {
        *aqualung_buffer_task = -1;
    }
}
