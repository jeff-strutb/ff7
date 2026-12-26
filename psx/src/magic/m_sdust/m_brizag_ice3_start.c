/* The same code as magic/m_brizag/ice3_start.c, with the addresses of m_sdust (tools/clone.py). */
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
extern u8 stardust_ray_textures[];
extern MovingEffectTask *stardust_ray_packet_buffer_task;
extern s32 stardust_ray_targets;
extern void SwapStardustRayBufferTask(void);
extern void SetUpStardustRayTask(void);

/*
 * @routine m_sdust 801B355C StartStardustRay
 * WHAT IT DOES: Starts the limit break Stardust Ray.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that sets the attack up.
 * Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
 */
void StartStardustRay(s32 targets)
{
    stardust_ray_packet_buffer_task = &effect_tasks[StartEffectTask(SwapStardustRayBufferTask)];
    EffectTexturesLoad(stardust_ray_textures, 0, 0, 0);
    StartEffectTask(SetUpStardustRayTask);
    stardust_ray_targets = targets;
}
