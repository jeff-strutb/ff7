/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_club2 (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer club_beam_first_packet_buffer;
extern PacketBuffer club_beam_second_packet_buffer;
extern PacketBuffer *club_beam_packet_pointer;
extern s32 *club_beam_buffer_task;

/*
 * @routine m_club2 801B0000 ClubBeamPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void ClubBeamPacketBufferTask(void)
{
    club_beam_packet_pointer = battle_frame_side == 0 ? &club_beam_first_packet_buffer : &club_beam_second_packet_buffer;
    if (effect_task_count < 2) {
        *club_beam_buffer_task = -1;
    }
}
