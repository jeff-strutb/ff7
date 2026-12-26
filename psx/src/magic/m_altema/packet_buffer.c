/* The effect's own memory for drawing commands. */
#include "ff7.h"

typedef struct { u8 bytes[0xC000]; } PacketBuffer;

extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer ultima_first_packet_buffer;
extern PacketBuffer ultima_second_packet_buffer;
extern PacketBuffer *ultima_packet;
extern s32 *ultima_buffer_task;

/*
 * @routine m_altema 801B0000 UltimaPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void UltimaPacketBufferTask(void)
{
    ultima_packet = battle_frame_side == 0 ? &ultima_first_packet_buffer : &ultima_second_packet_buffer;
    if (effect_task_count < 2) {
        *ultima_buffer_task = -1;
    }
}
