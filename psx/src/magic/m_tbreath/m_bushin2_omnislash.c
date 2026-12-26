/* The same code as magic/m_bushin2/omnislash.c, with the addresses of m_tbreath (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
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
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
#undef battleModels
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032[4];
    u8 attachPart11;            /* 036 */
    u8 unk037[0x109];
    MATRIX matrix;              /* 140: a BodyPart begins here */
    s16 turnX, turnY, turnZ;    /* 160 */
    s16 unk166;                 /* 166 */
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} OmnislashActor;
#define RUNNING_PART (&effect_tasks[current_effect_task])
extern OmnislashActor battleModels[];
extern void *electric_blast_packet_pointer;
extern s16 effect_task_count;
extern void *electric_blast_packet_buffers[2];

/*
 * @routine m_tbreath 801B045C ElectricBlastPacketBufferTask
 * WHAT IT DOES: Gives Electric Blast the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer lies where the textures were, which are in
 *      video memory by then. The task ends itself when fewer than two effects' tasks are left.
 * Entry: nothing; the running task's frame says which buffer is next. Exit: the packet pointer.
 */
void ElectricBlastPacketBufferTask(void)
{
    MovingEffectTask *task;

    task = RUNNING_PART;
    electric_blast_packet_pointer = electric_blast_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}
