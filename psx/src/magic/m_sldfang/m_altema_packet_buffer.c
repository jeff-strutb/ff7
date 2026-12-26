/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_sldfang (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer fang_first_packet_buffer;
extern PacketBuffer fang_second_packet_buffer;
extern PacketBuffer *fang_packet_pointer;
extern s32 *fang_packet_task;

/*
 * @routine m_sldfang 801B0000 FangPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void FangPacketBufferTask(void)
{
    fang_packet_pointer = battle_frame_side == 0 ? &fang_first_packet_buffer : &fang_second_packet_buffer;
    if (effect_task_count < 2) {
        *fang_packet_task = -1;
    }
}
