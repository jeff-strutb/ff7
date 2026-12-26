/* The same code as magic/m_kama/sickle.c, with the addresses of m_kama2 (tools/clone.py). */
#define PlayEffectSound playSoundAsInEffectMoreHeader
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
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef PlayEffectSound
extern s32 StartDrawTask(void (*task)(void));
extern SpriteFrameRequest kama2_spark_request;
extern SpriteAnimation *kama2_spark_animations[];
extern void *kama2_packet_pointer;
extern s32 kama2_puff_animation;
extern SpriteFrameRequest kama2_puff_request;
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern u8 kama2_textures[];
extern void Kama2PacketBufferTask(void);
extern void StartKama2OnTarget();

/*
 * @routine m_kama2 801B007C DrawKama2Spark
 * WHAT IT DOES: Draws one spark at the target.
 * HOW: One of five sprites that face the camera, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place, and in valueD which sprite it is. Exit: the packet pointer moves on.
 */
void DrawKama2Spark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    kama2_spark_request.frame = task->frame;
    kama2_spark_request.animation = kama2_spark_animations[task->valueD];
    kama2_packet_pointer = DrawEffectSpriteFrame(&kama2_spark_request, battle_frame->depths, 12, kama2_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= *(s32 *)&kama2_spark_animations[task->valueD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama2 801B0170 DrawKama2Puff
 * WHAT IT DOES: Draws one puff at the attacker.
 * HOW: A sprite that faces the camera and rises by 50 a frame, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawKama2Puff(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1600, 0);
    kama2_puff_request.frame = task->frame;
    kama2_packet_pointer = DrawEffectSpriteFrame(&kama2_puff_request, battle_frame->depths, 12, kama2_packet_pointer);
    if (!battle_paused) {
        task->place.vy -= 50;
        task->frame++;
        if (task->frame >= kama2_puff_animation) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama2 801B09D4 StartKama2Effect
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKama2Effect(s32 targets, s32 attacker)
{
    StartEffectTask(Kama2PacketBufferTask);
    EffectTexturesLoad(kama2_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKama2OnTarget);
    PlayBattleSoundAtActor(131, attacker, 64);
}
