/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_queir (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer quake2_first_packet_buffer;
extern PacketBuffer quake2_second_packet_buffer;
extern PacketBuffer *quake2_packet;
extern s32 *quake2_packet_buffer_task;

/*
 * @routine m_queir 801B0020 Quake2PacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void Quake2PacketBufferTask(void)
{
    quake2_packet = battle_frame_side == 0 ? &quake2_first_packet_buffer : &quake2_second_packet_buffer;
    if (effect_task_count < 2) {
        *quake2_packet_buffer_task = -1;
    }
}
