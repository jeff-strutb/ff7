/* The same code as magic/m_blaster/packet_buffer.c, with the addresses of m_seija (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
#define PACKET_BYTES 0x8000
extern s16 effect_task_count;
extern u8 doom_of_the_living_packet_buffers[][PACKET_BYTES];
extern void *doom_of_the_living_packet_pointer;

/*
 * @routine m_seija 801B0028 DoomOfTheLivingPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
 * Entry: nothing; the running task's frame says which buffer. Exit: the buffer's address in the effect's global.
 */
void DoomOfTheLivingPacketBufferTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    doom_of_the_living_packet_pointer = doom_of_the_living_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
