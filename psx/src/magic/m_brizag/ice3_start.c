/* The start of the spell Ice 3. */
#include "../effect_more.h"

extern u8 ice3_textures[];
extern MovingEffectTask *ice3_packet_task;
extern s32 ice3_targets;

extern void Ice3PacketBufferTask(void);
extern void SetUpIce3(void);

/*
 * @routine m_brizag 801B324C StartIce3Tasks
 * WHAT IT DOES: Starts the spell.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that picks the course.
 * Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
 */
void StartIce3Tasks(s32 targets)
{
    ice3_packet_task = &effect_tasks[StartEffectTask(Ice3PacketBufferTask)];
    EffectTexturesLoad(ice3_textures, 0, 0, 0);
    StartEffectTask(SetUpIce3);
    ice3_targets = targets;
}
