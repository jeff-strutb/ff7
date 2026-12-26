/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_renbaku (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer chain_explosion_first_packet_buffer;
extern PacketBuffer chain_explosion_second_packet_buffer;
extern PacketBuffer *chain_explosion_packets;
extern s32 *chain_explosion_packet_buffer_task;

/*
 * @routine m_renbaku 801B0000 ChainExplosionPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void ChainExplosionPacketBufferTask(void)
{
    chain_explosion_packets = battle_frame_side == 0 ? &chain_explosion_first_packet_buffer : &chain_explosion_second_packet_buffer;
    if (effect_task_count < 2) {
        *chain_explosion_packet_buffer_task = -1;
    }
}
