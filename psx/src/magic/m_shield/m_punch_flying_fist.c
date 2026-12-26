/* The same code as magic/m_punch/flying_fist.c, with the addresses of m_shield (tools/clone.py). */
#include "ff7.h"
extern s16 arm_shot_double;
extern s16 arm_shot_flight_frames;
extern void StartArmShotOnTargets(s32 targets, s32 actor);
void StartArmShotOnTargets(s32 targets, s32 actor);
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80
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
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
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
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
#define IMAGE_FRAMES 4
extern SVECTOR arm_shot_angles;
extern ModelDrawRequest arm_shot_image_request;
extern s32 *arm_shot_models[2];
extern void *arm_shot_packet_pointer;
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
void DrawArmShotImage(void);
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
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
void RunArmShot(void);

/*
 * @routine m_shield 801B0010 StartDoubleArmShotEffect
 * WHAT IT DOES: Starts the attack with both arms.
 * HOW: Sets how many frames a shot flies, and that there are two.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartDoubleArmShotEffect(s32 targets, s32 actor)
{
    arm_shot_flight_frames = 6;
    arm_shot_double = 1;
    StartArmShotOnTargets(targets, actor);
}

/*
 * @routine m_shield 801B0048 StartSingleArmShotEffect
 * WHAT IT DOES: Starts the attack with one arm.
 * HOW: Sets how many frames a shot flies. That there is one is what the program is loaded with.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartSingleArmShotEffect(s32 targets, s32 actor)
{
    arm_shot_flight_frames = 6;
    StartArmShotOnTargets(targets, actor);
}

/*
 * @routine m_shield 801B01D8 DrawArmShotImage
 * WHAT IT DOES: Draws a shot at a place of its flight, for 4 frames, so that a trail stays behind it.
 * HOW: The model is turned to the way the shot flies. In the first frame it is solid. After that it is half clear and goes to black.
 * Entry: nothing; the running task has the place, the way in step and in stepC which shot it is. Exit: the program's packet pointer moves on.
 */
void DrawArmShotImage(void)
{
    MovingEffectTask *task;
    MATRIX direction;
    MATRIX placed;
    MATRIX view;
    SVECTOR unused;
    VECTOR scale = { 0x1000, 0x1000, 0x1000 };

    task = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&task->step, &direction);
    RotMatrixYXZ(&arm_shot_angles, &placed);
    MulMatrix0(&direction, &placed, &placed);
    ScaleMatrix(&placed, &scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    arm_shot_image_request.flags = DRAW_OWN_SHADE;
    arm_shot_image_request.flags |= task->frame ? DRAW_HALF_CLEAR : 0;
    arm_shot_image_request.fade = task->frame * 0x300;
    arm_shot_image_request.model = arm_shot_models[task->stepC];
    arm_shot_packet_pointer = DrawEffectModel(&arm_shot_image_request, battle_frame->depths, 12, arm_shot_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == IMAGE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shield 801B0388 MoveArmShot
 * WHAT IT DOES: Moves a flying shot on and leaves an image of it at every place.
 * HOW: The image is a task of its own that gets the place, the way and which shot it is.
 * Entry: nothing; the running task has the place, the step and which shot it is. Exit: nothing; the task ends when the shot has arrived.
 */
void MoveArmShot(void)
{
    MovingEffectTask *task;
    MovingEffectTask *image;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        image = &effect_tasks[StartEffectTask(DrawArmShotImage)];
        image->place.vx = task->place.vx;
        image->place.vy = task->place.vy;
        image->place.vz = task->place.vz;
        image->step.vx = task->step.vx;
        image->step.vy = task->step.vy;
        image->step.vz = task->step.vz;
        image->stepC = task->stepC;
        task->frame++;
        if (task->frame == arm_shot_flight_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shield 801B07EC StartArmShotOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The task that runs it gets the middle of the target, the target and the attacker.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartArmShotOnTarget(s32 target, s32 actor)
{
    MovingEffectTask *made;

    made = &effect_tasks[StartEffectTask(RunArmShot)];
    GetActorBonePosition(target, battleModels[target].centerPart, &made->step);
    made->otherActor = actor;
    made->target = target;
}
