/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_lgirl (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer lucky_girl_first_packet_buffer;
extern PacketBuffer lucky_girl_second_packet_buffer;
extern PacketBuffer *lucky_girl_packet_pointer;
extern s32 *lucky_girl_packet_task;

/*
 * @routine m_lgirl 801B0000 LuckyGirlPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void LuckyGirlPacketBufferTask(void)
{
    lucky_girl_packet_pointer = battle_frame_side == 0 ? &lucky_girl_first_packet_buffer : &lucky_girl_second_packet_buffer;
    if (effect_task_count < 2) {
        *lucky_girl_packet_task = -1;
    }
}
