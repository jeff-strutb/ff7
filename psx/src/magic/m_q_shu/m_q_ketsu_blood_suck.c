/* The same code as magic/m_q_ketsu/blood_suck.c, with the addresses of m_q_shu (tools/clone.py). */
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
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#undef battleModels
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;
extern ActorBody battleModels[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern SpriteFrameRequest absorbing_drop_request;
extern SpriteAnimation *absorbing_drop_animations[];
extern void *absorbing_packet_pointer;
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 absorbing_whirl_pictures;
extern SpriteFrameRequest absorbing_whirl_request;
extern s32 rand(void);
extern s32 absorbing_ball_pictures;
extern SpriteFrameRequest absorbing_ball_request;
extern void DrawAbsorbingBallSpark(void);
void DrawAbsorbingDrop(void);
#define DRAW_HALF_CLEAR 0x08
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern s16 absorbing_brightness;
extern VECTOR absorbing_model_scale;
extern s32 absorbing_model[];
void DrawAbsorbingWhirl(void);
void DrawAbsorbingBall(void);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 absorbing_textures[];
extern void AbsorbingPacketBufferTask(void);
extern void StartAbsorbingOnTarget(s32 target, s32 attacker);

/*
 * @routine m_q_shu 801B0138 DrawAbsorbingDrop
 * WHAT IT DOES: Draws one drop that falls from a ball of light.
 * HOW: One of two animated sprites, played over and over. It sinks by 100 a frame for ten frames.
 * Entry: nothing; the running task holds the place, and in valueC which sprite it is. Exit: the packet pointer moves on.
 */
void DrawAbsorbingDrop(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    absorbing_drop_request.frame = task->frame % *(s32 *)&absorbing_drop_animations[task->valueC]->frames;
    absorbing_drop_request.animation = absorbing_drop_animations[task->valueC];
    absorbing_packet_pointer = DrawEffectSpriteFrame(&absorbing_drop_request, battle_frame->depths, 12, absorbing_packet_pointer);
    if (!battle_paused) {
        task->place.vy += 100;
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_shu 801B0264 DrawAbsorbingWhirl
 * WHAT IT DOES: Draws one light of the whirl round the target.
 * HOW: It runs round the place on a circle that gets a tenth narrower in each of its 20 frames, and rises by 50.
 * Entry: nothing; the running task holds the place, the angle in valueC, the circle's radius in valueD and the height in stepD. Exit: the packet
 *      pointer moves on.
 */
void DrawAbsorbingWhirl(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    place.vx = task->place.vx + (rsin(task->valueC) * task->valueD >> 12);
    place.vz = task->place.vz + (rcos(task->valueC) * task->valueD >> 12);
    place.vy = task->place.vy + task->stepD;
    PlaceScaledBillboard(&place, 0x2000, 0);
    absorbing_whirl_request.frame = task->frame % absorbing_whirl_pictures;
    absorbing_packet_pointer = DrawEffectSpriteFrame(&absorbing_whirl_request, battle_frame->depths, 12, absorbing_packet_pointer);
    if (!battle_paused) {
        task->valueD -= task->valueD / 10;
        task->stepD -= 50;
        task->valueC += 0x80;
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_shu 801B04B4 DrawAbsorbingBall
 * WHAT IT DOES: Draws one ball of light that flies back to the attacker.
 * HOW: It grows for 30 frames at the target. For ten frames it flies, on a circle round its path that opens and closes, and leaves a spark behind
 *      in each. Then it gets smaller again and lets drops fall. It ends at frame 60.
 * Entry: nothing; the running task holds place and step, the size in stepC and what the size is divided by in target; the circle is in valueC and
 *      valueD, and stepD opens it. Exit: the packet pointer moves on.
 */
void DrawAbsorbingBall(void)
{
    SVECTOR place;
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    place.vx = task->place.vx + (rsin(task->valueC) * task->valueD >> 12);
    place.vy = task->place.vy + (rcos(task->valueC) * task->valueD >> 12);
    place.vz = task->place.vz;
    PlaceScaledBillboard(&place, task->stepC * 5 / task->target, 0);
    absorbing_ball_request.frame = task->frame % absorbing_ball_pictures;
    absorbing_packet_pointer = DrawEffectSpriteFrame(&absorbing_ball_request, battle_frame->depths, 12, absorbing_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 30) {
            task->stepC += 0xC0;
        }
        if (task->frame >= 30 && task->frame < 40) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->stepD += 204;
            task->valueD = rsin(task->stepD) * 400 >> 12;
            task->valueC += 0x200;
            piece = &effect_tasks[StartEffectTask(DrawAbsorbingBallSpark)];
            piece->place.vx = task->place.vx + rand() % 800 - 400;
            piece->place.vy = task->place.vy + rand() % 800 - 400;
            piece->place.vz = task->place.vz + rand() % 800 - 400;
        }
        if (task->frame > 40) {
            task->stepC -= 0x100;
            piece = &effect_tasks[StartEffectTask(DrawAbsorbingDrop)];
            piece->place.vx = task->place.vx + rand() % 600 - 300;
            piece->place.vy = task->place.vy + rand() % 600 - 300;
            piece->place.vz = task->place.vz + rand() % 600 - 300;
            piece->valueC = rand() & 1;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_shu 801B08E0 DrawAbsorbingModel
 * WHAT IT DOES: Draws the thing that flies to the target and sucks there.
 * HOW: A half clear model that turns, with five textures in turn, three times its size. It comes in and gets brighter for 20 frames. For 30 more it
 *      stays and is surrounded by the lights of a whirl; three balls of light leave it between frames 38 and 43. Then it fades and ends.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawAbsorbingModel(void)
{
    MATRIX world;
    MATRIX screen;
    ModelDrawRequest model = { absorbing_model, DRAW_HALF_CLEAR, 0, 0, 32, 0 };
    SVECTOR turn;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 texture;
    s16 i;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = task->frame << 7;
    RotMatrixYXZ(&turn, &world);
    ScaleMatrix(&world, &absorbing_model_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    model.fade = absorbing_brightness;
    texture = task->frame % 5;
    model.palette = texture * 192;
    absorbing_packet_pointer = DrawEffectModel(&model, battle_frame->depths, 12, absorbing_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 20) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            absorbing_brightness += 6;
        }
        if (task->frame >= 20 && task->frame < 50) {
            for (i = 0; i < 1; i++) {
                piece = &effect_tasks[StartEffectTask(DrawAbsorbingWhirl)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                piece->valueC = rand() & 0xFFF;
                piece->valueD = 1000;
                piece->stepD = 1000;
            }
        }
        if (task->frame >= 38 && task->frame < 44 && task->frame % 2 == 0) {
            piece = &effect_tasks[StartEffectTask(DrawAbsorbingBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy - 500;
            piece->place.vz = task->place.vz;
            piece->step.vx = -task->step.vx << 1;
            piece->step.vy = -task->step.vy << 1;
            piece->step.vz = -task->step.vz << 1;
            piece->stepC = 0x100;
            piece->valueD = piece->stepD = 0;
            piece->target = (task->frame - 38) / 2 + 5;
        }
        if (task->frame > 50) {
            absorbing_brightness -= 6;
            if (absorbing_brightness == 0) {
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_q_shu 801B1028 StartAbsorbing
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that changes the packet buffers, sends the textures to video RAM, starts a run for each target, four frames apart, and plays
 *      the attacker's sound.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartAbsorbing(s32 targets, s32 attacker)
{
    StartEffectTask(AbsorbingPacketBufferTask);
    EffectTexturesLoad(absorbing_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartAbsorbingOnTarget);
    PlayBattleSoundAtActor(126, attacker, 64);
}
