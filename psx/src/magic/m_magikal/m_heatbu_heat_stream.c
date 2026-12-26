/* The same code as magic/m_heatbu/heat_stream.c, with the addresses of m_magikal (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    u8 unk00C[6];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[6];
    u8 attachPart7;             /* 032: body parts an effect may hang on */
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x10B];
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
#define PUFF_FRAMES 19
extern TintedSpriteRequest magic_breath_cloud_request;
extern void *magic_breath_packet_pointer;
void DrawMagicBreathCloud(void);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern s32 magic_breath_targets;
extern s32 magic_breath_attacker;
extern SVECTOR magic_breath_mouth;
void RunMagicBreath(void);
void SetUpMagicBreath(void);

/*
 * @routine m_magikal 801B0074 DrawMagicBreathCloud
 * WHAT IT DOES: Moves and draws one ball of light.
 * HOW: The ball flies sideways for 17 frames. It falls from frame 7 on, and from frame 16 on half as fast with each frame. It grows
 *      for 11 frames and gets darker from frame 10 on.
 * Entry: nothing; the running task has the place, the step, the size in valueC and its growth in stepC. Exit: nothing.
 */
void DrawMagicBreathCloud(void)
{
    ShownEffectTask *task;
    u8 shade;

    task = RUNNING_TASK;
    if (task->frame >= 10) {
        shade = 128 - (task->frame - 10) * 16;
    } else {
        shade = 128;
    }
    magic_breath_cloud_request.colour.r = magic_breath_cloud_request.colour.g = magic_breath_cloud_request.colour.b = shade;
    PlaceScaledBillboard(&task->place, task->valueC, -(task->valueC >> 2));
    magic_breath_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&magic_breath_cloud_request, battle_frame->depths, 12, magic_breath_packet_pointer);
    if (task->frame >= PUFF_FRAMES - 1) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 17) {
            task->place.vx += task->stepX;
            task->place.vz += task->stepZ;
        }
        if (task->frame >= 7) {
            task->place.vy += task->stepY;
            if (task->frame >= 16) {
                task->stepY >>= 1;
            }
        }
        if (task->frame < 11) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}

/*
 * @routine m_magikal 801B058C SetUpMagicBreath
 * WHAT IT DOES: Finds where the balls come from and go to, and starts the task that throws them.
 * HOW: The balls leave from the attacker's body part 8. The box they go to is 0x1000 wide and lies over the middle of the targets.
 * Entry: nothing; the targets and the attacker are in the globals. Exit: nothing; the task ends at once.
 */
void SetUpMagicBreath(void)
{
    ShownEffectTask *tasks;
    ShownEffectTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(magic_breath_attacker, battleModels[magic_breath_attacker].attachPart8, &magic_breath_mouth);
    number = StartEffectTask(RunMagicBreath);
    tasks = (ShownEffectTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(magic_breath_targets, &task->place);
    task->place.vy = -0x600;
    task->stepX = 0x800;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->place.vy >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xA3D;
}
