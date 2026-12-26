/* What both effects of the program begin with: their own memory for drawing commands, their textures and their first tasks. */
#include "creature.h"

typedef struct { u8 bytes[0xC000]; } PacketBuffer;

extern s32 battle_frame_side;
extern u8 confusion_textures[];
extern PacketBuffer confusion_packets_1;
extern PacketBuffer confusion_packets_2;

/*
 * @routine m_conf 801B002C ConfusionPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two effects' tasks are left. The vector that
 *      ScatterConfusionPictures starts from lies in front of it.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void ConfusionPacketBufferTask(void)
{
    confusion_packet_pointer = battle_frame_side == 0 ? &confusion_packets_1 : &confusion_packets_2;
    if (effect_task_count < 2) {
        *confusion_packet_task = -1;
    }
}

/*
 * @routine m_conf 801B2618 ConfusionOrChocobuckleStart
 * WHAT IT DOES: Starts Confusion or Chocobuckle.
 * HOW: Starts the task that changes the drawing buffers, sends the textures to video RAM and starts the task that sets the effect up.
 * Entry: targets as bits, attacker, 0 for Confusion. Exit: targets and attacker in the effect's globals.
 */
void ConfusionOrChocobuckleStart(s32 targets, s32 attacker, s32 isChocobuckle)
{
    void (*setUp)(void);

    confusion_packet_task = (s32 *)START(ConfusionPacketBufferTask);
    EffectTexturesLoad(confusion_textures, 0, 0, 0);
    if (isChocobuckle) {
        setUp = SetUpChocobuckle;
    } else {
        setUp = SetUpConfusion;
    }
    StartEffectTask(setUp);
    confusion_targets = targets;
    confusion_attacker = attacker;
}
