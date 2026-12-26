/* The same code as magic/m_brizag/ice3_start.c, with the addresses of m_queir (tools/clone.py). */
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
extern u8 quake2_textures[];
extern MovingEffectTask *quake2_packet_buffer_task;
extern s32 quake2_targets;
extern void Quake2PacketBufferTask(void);
extern void SetUpQuake2(void);

/*
 * @routine m_queir 801B2DCC StartQuake2Tasks
 * WHAT IT DOES: Starts the spell.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that picks the course.
 * Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
 */
void StartQuake2Tasks(s32 targets)
{
    quake2_packet_buffer_task = &effect_tasks[StartEffectTask(Quake2PacketBufferTask)];
    EffectTexturesLoad(quake2_textures, 0, 0, 0);
    StartEffectTask(SetUpQuake2);
    quake2_targets = targets;
}
