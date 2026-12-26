/* The same code as magic/m_altema/packet_buffer.c, with the addresses of m_reazer (tools/clone.py). */
#include "ff7.h"
typedef struct { u8 bytes[0xC000]; } PacketBuffer;
extern s32 battle_frame_side;
extern s16 effect_task_count;
extern PacketBuffer laser_skill_packet_buffer_0;
extern PacketBuffer laser_skill_packet_buffer_1;
extern PacketBuffer *laser_skill_packets;
extern s32 *laser_skill_packet_task;

/*
 * @routine m_reazer 801B0034 LaserSkillPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
 *      effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void LaserSkillPacketBufferTask(void)
{
    laser_skill_packets = battle_frame_side == 0 ? &laser_skill_packet_buffer_0 : &laser_skill_packet_buffer_1;
    if (effect_task_count < 2) {
        *laser_skill_packet_task = -1;
    }
}
