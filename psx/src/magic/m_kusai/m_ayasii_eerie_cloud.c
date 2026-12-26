/* The same code as magic/m_ayasii/eerie_cloud.c, with the addresses of m_kusai (tools/clone.py). */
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
#define PICTURES 222
#define PICTURES_A_FRAME 4
typedef struct {
    SVECTOR place;              /* 00 */
    s16 size;                   /* 08 */
    s16 unk0A[3];               /* 0A */
} CloudPicture;
extern SpriteFrameRequest bad_breath_cloud_request;
extern void *bad_breath_packet_pointer;
extern CloudPicture bad_breath_clouds[];
extern s32 rand(void);
#define ACTORS 10
extern void ShowTargetHit(s32 target);
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the middle of the targets */
    s16 reach;                  /* 0C: how far pictures start from the middle, along x and z */
    s16 width;                  /* 0E */
    s16 above;                  /* 10 */
    s16 height;                 /* 12 */
    s16 size;                   /* 14 */
    s16 unk16[5];               /* 16 */
} CloudTask;
extern s32 bad_breath_targets;
extern s32 bad_breath_next_cloud;
void DrawBadBreathClouds(void);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
void RunBadBreath(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetTargetsSoundPan(s32 targets);
extern u8 bad_breath_textures[];
extern MovingEffectTask *bad_breath_packet_task;
extern void BadBreathPacketBufferTask(void);
void SetUpBadBreath(void);

/*
 * @routine m_kusai 801B0074 DrawBadBreathClouds
 * WHAT IT DOES: Draws the four pictures that were started in one frame.
 * HOW: All four are sprites that face the camera and show the picture of the task's frame. It ends after eleven frames.
 * Entry: nothing; the running task holds the number of its first picture. Exit: the packet pointer moves on.
 */
void DrawBadBreathClouds(void)
{
    MovingEffectTask *task;
    s32 number;
    s32 i;

    task = &effect_tasks[current_effect_task];
    bad_breath_cloud_request.frame = task->frame;
    number = task->valueD;
    for (i = 0; i < PICTURES_A_FRAME; i++) {
        PlaceScaledBillboard(&bad_breath_clouds[number].place, bad_breath_clouds[number].size, -(bad_breath_clouds[number].size >> 2));
        bad_breath_packet_pointer = DrawEffectSpriteFrame(&bad_breath_cloud_request, battle_frame->depths, 12, bad_breath_packet_pointer);
        number++;
        if (number >= PICTURES) {
            number = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kusai 801B0190 RunBadBreath
 * WHAT IT DOES: Runs the cloud: starts its pictures and hits the targets.
 * HOW: From frame 2 to 32 four pictures start in each frame, at random places round the targets and with random sizes. The hit comes in
 *      frame 40 and the end in frame 48.
 * Entry: nothing; the running task holds the size of the space. Exit: nothing.
 */
void RunBadBreath(void)
{
    CloudTask *task;
    MovingEffectTask *pictures;
    s32 size;
    s32 scale;
    s32 number;
    s32 i;

    if (!battle_paused) {
        task = (CloudTask *)&effect_tasks[current_effect_task];
        if (task->frame > 1 && task->frame < 33) {
            number = bad_breath_next_cloud;
            pictures = &effect_tasks[StartEffectTask(DrawBadBreathClouds)];
            pictures->valueD = number;
            for (i = 0; i < PICTURES_A_FRAME; i++) {
                scale = rand() % 0x1000 + 0x800;
                bad_breath_clouds[number].place.vx = task->place.vx + rand() % task->width - task->reach;
                bad_breath_clouds[number].place.vy = task->place.vy - rand() % task->height + task->above;
                bad_breath_clouds[number].place.vz = task->place.vz + rand() % task->width - task->reach;
                size = task->size * scale >> 12;
                bad_breath_clouds[number].size = size;
                number++;
                if (number >= PICTURES) {
                    number = 0;
                }
            }
            bad_breath_next_cloud = number;
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & bad_breath_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 48) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_kusai 801B0428 SetUpBadBreath
 * WHAT IT DOES: Starts the cloud's task, one frame after the effect's start.
 * HOW: Its place is the middle of the targets, at a fixed height. The space for the pictures follows from that height.
 * Entry: nothing. Exit: the task that ran it ends.
 */
void SetUpBadBreath(void)
{
    CloudTask *tasks;
    CloudTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunBadBreath);
    tasks = (CloudTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(bad_breath_targets, &task->place);
    task->place.vy = -0x540;
    task->reach = 0x8C0;
    task->width = task->reach * 2;
    task->above = -(task->place.vy >> 1);
    task->height = task->above * 2 + task->above;
    task->above += task->above;
    task->size = 0x27D2;
}

/*
 * @routine m_kusai 801B04E4 BeginBadBreath
 * WHAT IT DOES: Starts the enemy skill Bad Breath.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the sound from the targets' side.
 * Entry: the targets as bits. Exit: the targets are kept for the hit.
 */
void BeginBadBreath(s32 targets)
{
    bad_breath_packet_task = &effect_tasks[StartEffectTask(BadBreathPacketBufferTask)];
    EffectTexturesLoad(bad_breath_textures, 0, 0, 0);
    StartEffectTask(SetUpBadBreath);
    bad_breath_targets = targets;
    bad_breath_next_cloud = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 162);
}
