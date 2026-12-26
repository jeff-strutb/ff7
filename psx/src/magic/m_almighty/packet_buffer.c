/* The effect's own memory for drawing commands. */
#include "ff7.h"

typedef struct {
    s16 state;                  /* -1 ends the task */
    s16 side;
    u8 unk04[0x1C];
} Task;

typedef struct { u8 bytes[0x10000]; } PacketBuffer;

extern s16 current_effect_task;
extern s16 effect_task_count;
extern Task effect_tasks[];
extern PacketBuffer spark_packet_buffers[];
extern PacketBuffer *spark_packet_pointer;

/*
 * @routine m_almighty 801B0488 SparkPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when
 *      fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void SparkPacketBufferTask(void)
{
    Task *task;

    task = &effect_tasks[current_effect_task];
    spark_packet_pointer = &spark_packet_buffers[task->side];
    task->side ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
