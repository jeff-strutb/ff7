/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_dragonn (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer dragon_force_first_packet_buffer;
extern PacketBuffer dragon_force_second_packet_buffer;
extern PacketBuffer *dragon_force_packets;
extern s32 *dragon_force_buffer_task;

/*
 * @routine m_dragonn 801B0000 DragonForcePacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void DragonForcePacketBufferTask(void)
{
    dragon_force_packets = battle_frame_side == 0 ? &dragon_force_first_packet_buffer : &dragon_force_second_packet_buffer;
    if (effect_task_count < 2) {
        *dragon_force_buffer_task = -1;
    }
}
