/* The same code as magic/m_brizag/ice3_start.c, with the addresses of m_queig (tools/clone.py). */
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
extern MovingEffectTask effect_tasks[];
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 quake3_textures[];
extern MovingEffectTask *quake3_packet_buffer_task;
extern s32 quake3_targets;
extern void Quake3PacketBufferTask(void);
extern void SetUpQuake3(void);

/*
 * @routine m_queig 801B33B4 StartQuake3Tasks
 * WHAT IT DOES: Starts the spell.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that picks the course.
 * Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
 */
void StartQuake3Tasks(s32 targets)
{
    quake3_packet_buffer_task = &effect_tasks[StartEffectTask(Quake3PacketBufferTask)];
    EffectTexturesLoad(quake3_textures, 0, 0, 0);
    StartEffectTask(SetUpQuake3);
    quake3_targets = targets;
}
