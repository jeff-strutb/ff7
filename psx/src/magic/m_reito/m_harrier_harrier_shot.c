/* The same code as magic/m_harrier/harrier_shot.c, with the addresses of m_reito (tools/clone.py). */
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
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
extern LongAnimation freeze_muzzle_light_animation;
extern SpriteFrameRequest freeze_muzzle_light_request;
extern SVECTOR freeze_muzzle_light_turn;
extern VECTOR freeze_muzzle_light_scale;
extern void *freeze_ray_packets;
extern MATRIX freeze_ray_matrix;
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
void RunFreezeRayEffect(void);

/*
 * @routine m_reito 801B1350 DrawFreezeMuzzleLight
 * WHAT IT DOES: Draws the shine where the ray leaves the attacker.
 * HOW: The sprite is laid along the line of fire and plays over and over. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFreezeMuzzleLight(void)
{
    MATRIX flame;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&freeze_muzzle_light_turn, &flame);
    MulMatrix0(&freeze_ray_matrix, &flame, &flame);
    ScaleMatrix(&flame, &freeze_muzzle_light_scale);
    flame.t[0] = task->place.vx;
    flame.t[1] = task->place.vy;
    flame.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &flame, &flame);
    SetRotMatrix(&flame);
    SetTransMatrix(&flame);
    freeze_muzzle_light_request.frame = task->frame % freeze_muzzle_light_animation.frames;
    freeze_ray_packets = DrawEffectSpriteFrame(&freeze_muzzle_light_request, battle_frame->depths, 12, freeze_ray_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_reito 801B221C StartFreezeRayOnTarget
 * WHAT IT DOES: Starts Freeze Ray at one target and finds the way there.
 * HOW: The task keeps where the ray starts and, where other tasks hold their step, the middle of the target. The turn from one to the other goes to
 *      a matrix all targets share.
 * Entry: the target, the attacker. Exit: the matrix.
 */
void StartFreezeRayOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunFreezeRayEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart6, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    way.vx = (task->step.vx - task->place.vx) / 8;
    way.vy = (task->step.vy - task->place.vy) / 8;
    way.vz = (task->step.vz - task->place.vz) / 8;
    BuildDirectionMatrix(&way, &freeze_ray_matrix);
}
