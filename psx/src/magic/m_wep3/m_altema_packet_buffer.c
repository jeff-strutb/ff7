/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_wep3 (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer emerald_beam_first_packet_buffer;
extern PacketBuffer emerald_beam_second_packet_buffer;
extern PacketBuffer *emerald_beam_packets;
extern s32 *emerald_beam_packet_task;

/*
 * @routine m_wep3 801B0000 EmeraldBeamPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void EmeraldBeamPacketBufferTask(void)
{
    emerald_beam_packets = battle_frame_side == 0 ? &emerald_beam_first_packet_buffer : &emerald_beam_second_packet_buffer;
    if (effect_task_count < 2) {
        *emerald_beam_packet_task = -1;
    }
}
