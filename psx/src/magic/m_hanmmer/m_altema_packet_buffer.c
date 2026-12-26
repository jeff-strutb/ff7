/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_hanmmer (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer magic_hammer_first_packet_buffer;
extern PacketBuffer magic_hammer_second_packet_buffer;
extern PacketBuffer *magic_hammer_packet_pointer;
extern s32 *magic_hammer_packet_task;

/*
 * @routine m_hanmmer 801B0000 MagicHammerPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void MagicHammerPacketBufferTask(void)
{
    magic_hammer_packet_pointer = battle_frame_side == 0 ? &magic_hammer_first_packet_buffer : &magic_hammer_second_packet_buffer;
    if (effect_task_count < 2) {
        *magic_hammer_packet_task = -1;
    }
}
