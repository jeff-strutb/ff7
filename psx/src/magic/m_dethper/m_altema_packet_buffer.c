/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_dethper (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer despell_first_packet_buffer;
extern PacketBuffer despell_second_packet_buffer;
extern PacketBuffer *despell_packet_pointer;
extern s32 *despell_packet_task;

/*
 * @routine m_dethper 801B0000 DeSpellPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void DeSpellPacketBufferTask(void)
{
    despell_packet_pointer = battle_frame_side == 0 ? &despell_first_packet_buffer : &despell_second_packet_buffer;
    if (effect_task_count < 2) {
        *despell_packet_task = -1;
    }
}
