/* The enemy attack Ground Water: a fountain of drops at the attacker. */
#include "../m_altema/battle_calls.h"

#define DROPS 300
#define FOUNTAIN_FRAMES 60
#define FADE_FRAMES 16
#define FALL_SPEED 20                   /* added to a drop's step in every frame */

/* The part of an actor's body the water comes from. */
#define FOUNTAIN_PART(actor) (battleModels[actor].unk02C[8])

/* One drop of the fountain. */
typedef struct {
    s16 used;                   /* 00 */
    s16 fadeFrame;              /* 02: 0 until it begins to fall */
    s16 size;                   /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
} WaterDrop;

/* A SpriteFrameRequest with its colour in bytes. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u8 r, g, b, code;           /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ColouredSpriteRequest;

extern u8 ground_water_textures[];
extern ColouredSpriteRequest ground_water_drop_request;
extern SVECTOR ground_water_place;
extern void *ground_water_packet;
extern WaterDrop ground_water_drops[];

extern void GroundWaterPacketBufferTask(void);

/*
 * @routine m_chikasui 801B008C NewGroundWaterDrop
 * WHAT IT DOES: Finds a free place for a drop and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
 */
WaterDrop *NewGroundWaterDrop(void)
{
    s16 i;

    for (i = 0; i < DROPS; i++) {
        if (!ground_water_drops[i].used) {
            ground_water_drops[i].used = 1;
            ground_water_drops[i].fadeFrame = 0;
            return &ground_water_drops[i];
        }
    }
    return NULL;
}

/*
 * @routine m_chikasui 801B0118 RunGroundWaterFountain
 * WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
 * HOW: In the first 60 frames new drops start, thirteen in a frame and then fewer. Each begins at a random place within a circle round the
 *      attacker's part and gets a random step to the side; its step up gets weaker with time and swings a little. A drop
 *      falls faster in every frame. When it stops rising it begins to fade, and is gone 16 frames later. After the last
 *      one the task ends.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunGroundWaterFountain(void)
{
    MovingEffectTask *task;
    WaterDrop *drop;
    s16 angle;
    s16 distance;
    s16 oldStep;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < DROPS; i++) {
        if (ground_water_drops[i].used == 1) {
            ground_water_drop_request.r = ground_water_drop_request.g = ground_water_drop_request.b = 128 - ground_water_drops[i].fadeFrame * 8;
            PlaceScaledBillboard(&ground_water_drops[i].place, ground_water_drops[i].size, 0);
            ground_water_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&ground_water_drop_request, battle_frame->depths, 12, ground_water_packet);
        }
    }
    if (!battle_paused) {
        if (task->frame < FOUNTAIN_FRAMES) {
            for (i = 0; i < (FOUNTAIN_FRAMES - task->frame) / 5 + 1; i++) {
                drop = NewGroundWaterDrop();
                if (drop) {
                    angle = rand() % 0x1000;
                    distance = rand() % 200;
                    drop->place.vx = ground_water_place.vx + (rcos(angle) * distance >> 12);
                    drop->place.vz = ground_water_place.vz + (rsin(angle) * distance >> 12);
                    drop->place.vy = ground_water_place.vy;
                    angle = rand() % 0x1000;
                    distance = rand() % 100;
                    drop->step.vx = rcos(angle) * distance >> 12;
                    drop->step.vz = rsin(angle) * distance >> 12;
                    drop->step.vy = (rsin(task->frame * 0x400) * 20 >> 12) - 350 + task->frame * 2;
                    drop->size = rand() % 4 * 0x200 + 0x800;
                }
            }
        }
        i = 0;
        alive = 0;
        for (drop = ground_water_drops; i < DROPS; i++) {
            if (drop->used == 1) {
                drop->place.vx += drop->step.vx;
                drop->place.vy += drop->step.vy;
                drop->place.vz += drop->step.vz;
                oldStep = drop->step.vy;
                drop->step.vy += FALL_SPEED;
                if (!drop->fadeFrame) {
                    if (oldStep < 0 && drop->step.vy >= 0) {
                        drop->fadeFrame = 1;
                    }
                } else {
                    drop->fadeFrame++;
                    if (drop->fadeFrame == FADE_FRAMES) {
                        drop->used = 0;
                    }
                }
                alive++;
            }
            drop++;
        }
        task->frame++;
        if (task->frame > FOUNTAIN_FRAMES && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_chikasui 801B05AC RunGroundWater
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: The first frame starts the fountain, frame 60 shows the hit, and ten frames later the task ends.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunGroundWater(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            StartEffectTask(RunGroundWaterFountain);
        }
        if (task->frame == FOUNTAIN_FRAMES) {
            ShowTargetHit(task->valueD);
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_chikasui 801B0650 StartGroundWaterOnTarget
 * WHAT IT DOES: Starts the attack against one target.
 * HOW: Keeps the place of the attacker's part for the fountain, and the target's middle in the task's step.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartGroundWaterOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGroundWater)];
    GetActorBonePosition(attacker, FOUNTAIN_PART(attacker), &ground_water_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueD = target;
}

/*
 * @routine m_chikasui 801B0714 StartGroundWater
 * WHAT IT DOES: Starts Ground Water.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
 *      frames between them, plays the sound and frees all drops.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartGroundWater(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(GroundWaterPacketBufferTask);
    EffectTexturesLoad(ground_water_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartGroundWaterOnTarget);
    PlayBattleSoundAtActor(267, attacker, 64);
    for (i = 0; i < DROPS; i++) {
        ground_water_drops[i].used = 0;
    }
}
