/* The same code as magic/m_chikasui/ground_water.c, with the addresses of m_onsen (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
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
extern ActorState battleModels[];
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
#define DROPS 300
typedef struct {
    s16 used;                   /* 00 */
    s16 fadeFrame;              /* 02: 0 until it begins to fall */
    s16 size;                   /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
} WaterDrop;
extern WaterDrop hot_spring_drops[];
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
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#define FOUNTAIN_FRAMES 60
#define FADE_FRAMES 16
#define FALL_SPEED 20                   /* added to a drop's step in every frame */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u8 r, g, b, code;           /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ColouredSpriteRequest;
extern ColouredSpriteRequest hot_spring_drop_request;
extern SVECTOR hot_spring_place;
extern void *hot_spring_packet_pointer;
WaterDrop *TakeHotSpringDrop(void);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#define FOUNTAIN_PART(actor) (battleModels[actor].unk02C[8])
void RunHotSpringEffect(void);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 hot_spring_textures[];
extern void HotSpringPacketBufferTask(void);
void StartHotSpringOnTarget(s32 target, s32 attacker);

/*
 * @routine m_onsen 801B008C TakeHotSpringDrop
 * WHAT IT DOES: Finds a free place for a drop and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
 */
WaterDrop *TakeHotSpringDrop(void)
{
    s16 i;

    for (i = 0; i < DROPS; i++) {
        if (!hot_spring_drops[i].used) {
            hot_spring_drops[i].used = 1;
            hot_spring_drops[i].fadeFrame = 0;
            return &hot_spring_drops[i];
        }
    }
    return NULL;
}

/*
 * @routine m_onsen 801B0118 RunHotSpringDrops
 * WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
 * HOW: In the first 60 frames new drops start, thirteen in a frame and then fewer. Each begins at a random place within a circle round the
 *      attacker's part and gets a random step to the side; its step up gets weaker with time and swings a little. A drop
 *      falls faster in every frame. When it stops rising it begins to fade, and is gone 16 frames later. After the last
 *      one the task ends.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunHotSpringDrops(void)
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
        if (hot_spring_drops[i].used == 1) {
            hot_spring_drop_request.r = hot_spring_drop_request.g = hot_spring_drop_request.b = 128 - hot_spring_drops[i].fadeFrame * 8;
            PlaceScaledBillboard(&hot_spring_drops[i].place, hot_spring_drops[i].size, 0);
            hot_spring_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hot_spring_drop_request, battle_frame->depths, 12, hot_spring_packet_pointer);
        }
    }
    if (!battle_paused) {
        if (task->frame < FOUNTAIN_FRAMES) {
            for (i = 0; i < (FOUNTAIN_FRAMES - task->frame) / 5 + 1; i++) {
                drop = TakeHotSpringDrop();
                if (drop) {
                    angle = rand() % 0x1000;
                    distance = rand() % 200;
                    drop->place.vx = hot_spring_place.vx + (rcos(angle) * distance >> 12);
                    drop->place.vz = hot_spring_place.vz + (rsin(angle) * distance >> 12);
                    drop->place.vy = hot_spring_place.vy;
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
        for (drop = hot_spring_drops; i < DROPS; i++) {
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
 * @routine m_onsen 801B06C8 StartHotSpringOnTarget
 * WHAT IT DOES: Starts the attack against one target.
 * HOW: Keeps the place of the attacker's part for the fountain, and the target's middle in the task's step.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartHotSpringOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunHotSpringEffect)];
    GetActorBonePosition(attacker, FOUNTAIN_PART(attacker), &hot_spring_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueD = target;
}

/*
 * @routine m_onsen 801B078C StartHotSpringOnTargets
 * WHAT IT DOES: Starts the attack with hot water from the ground.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
 *      frames between them, plays the sound and frees all drops.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartHotSpringOnTargets(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(HotSpringPacketBufferTask);
    EffectTexturesLoad(hot_spring_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartHotSpringOnTarget);
    PlayBattleSoundAtActor(267, attacker, 64);
    for (i = 0; i < DROPS; i++) {
        hot_spring_drops[i].used = 0;
    }
}
