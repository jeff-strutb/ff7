/* The same code as magic/m_osen/pollution.c, with the addresses of m_reito (tools/clone.py). */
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
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;
typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern BattleFrame *battle_frame;
extern void *freeze_ray_packets;
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern s32 freeze_hit_burst_frames;
extern SpriteFrameRequest freeze_hit_burst_request;
extern s32 StartDrawTask(void (*task)(void));

/*
 * @routine m_reito 801B15CC DrawFreezeHitBurst
 * WHAT IT DOES: Draws one puff of mist at the target until its animation ends.
 * HOW: A sprite that faces the camera and does not move.
 * Entry: nothing; the running draw task has the place and counts the frames. Exit: the packet pointer moves on.
 */
void DrawFreezeHitBurst(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    freeze_hit_burst_request.frame = task->frame;
    freeze_ray_packets = DrawEffectSpriteFrame(&freeze_hit_burst_request, battle_frame->depths, 12, freeze_ray_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == freeze_hit_burst_frames) {
            task->state = -1;
        }
    }
}
