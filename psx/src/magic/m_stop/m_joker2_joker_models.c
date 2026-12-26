/* The same code as magic/m_joker2/joker_models.c, with the addresses of m_stop (tools/clone.py). */
#define PlayEffectSound playSoundAsInEffectMoreHeader
#include "ff7.h"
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
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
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
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
#undef PlayEffectSound
extern s32 StartDrawTask(void (*task)(void));
#define FAST_RAM 0x1F800000
#define GO_AWAY_FRAME 25
#define END_FRAME 35
extern s32 stop_clock_model[];
extern void *stop_packet_pointer;
#define DRAW_HALF_CLEAR 0x08
#define DRAW_BOTH_SIDES 0x20
extern s32 stop_disc_model[];
extern void SetFarColor(s32 r, s32 g, s32 b);
#define RING_COPIES 4
extern s32 stop_hand_model[];
extern s16 stop_hand_copy_angles[];
extern s16 stop_hand_copy_fades[];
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
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])
#define BODY_RADIUS(actor) (*(s16 *)&battleModels[actor].unk008[0xA])
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
typedef struct {
    SVECTOR turn;
    u8 rest[0xB94];
} ActorTurn;
extern ActorTurn actor_stands[];
void DrawStopClockFace(void);
void DrawStopDisc(void);
void DrawStopHand(void);

/*
 * @routine m_stop 801B0074 DrawStopClockFace
 * WHAT IT DOES: Draws the clock.
 * HOW: It grows for four frames. The hit comes in frame 25; from there on it turns and gets smaller, until it ends in frame 35.
 * Entry: nothing; the running task is the clock. Exit: the packet pointer moves on.
 */
void DrawStopClockFace(void)
{
    SVECTOR turn;
    SVECTOR facing;
    SVECTOR way;
    MATRIX world;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = task->stepY;
    turn.vz = task->stepX;
    RotMatrix(&turn, &world);
    facing.vx = 0;
    facing.vy = task->stepY;
    facing.vz = 0;
    RotMatrix(&facing, &matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -task->stepZ;
    ApplyMatrix(&matrix, &way, (VECTOR *)world.t);
    world.t[0] += task->place.vx;
    world.t[1] += task->place.vy;
    world.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = stop_clock_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    stop_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, stop_packet_pointer);
    if (task->frame >= END_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == GO_AWAY_FRAME) {
            ShowTargetHit(task->valueE);
        }
        if (task->frame < 4) {
            task->valueC += task->stepC;
        }
        if (task->frame >= GO_AWAY_FRAME) {
            task->stepX += 0x80;
            task->valueC -= task->stepD;
        }
        task->frame++;
    }
}

/*
 * @routine m_stop 801B02AC DrawStopDisc
 * WHAT IT DOES: Draws one of the two half clear discs before and behind the clock.
 * HOW: Nothing is seen for three frames, then it grows for eight. From frame 25 on it turns, moves towards the target's middle and gets smaller,
 *      until it ends in frame 35.
 * Entry: nothing; the running task is the disc. Exit: the packet pointer moves on.
 */
void DrawStopDisc(void)
{
    SVECTOR turn;
    SVECTOR facing;
    SVECTOR way;
    MATRIX world;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    if (task->frame < 3) {
        if (!battle_paused) {
            task->frame++;
        }
    } else {
        turn.vx = 0;
        turn.vy = task->stepY;
        turn.vz = task->stepX;
        RotMatrix(&turn, &world);
        facing.vx = 0;
        facing.vy = task->stepY;
        facing.vz = 0;
        RotMatrix(&facing, &matrix);
        way.vx = 0;
        way.vy = 0;
        way.vz = -task->stepZ;
        ApplyMatrix(&matrix, &way, (VECTOR *)world.t);
        world.t[0] += task->place.vx;
        world.t[1] += task->place.vy;
        world.t[2] += task->place.vz;
        scale.vx = scale.vy = scale.vz = task->valueC;
        ScaleMatrix(&world, &scale);
        CompMatrix(&battle_camera_matrix, &world, &world);
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = stop_disc_model;
        request->flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0x20;
        request->palette = 0;
        stop_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, stop_packet_pointer);
        if (task->frame >= END_FRAME) {
            task->state = -1;
        }
        if (!battle_paused) {
            if (task->frame < 11) {
                task->valueC += task->stepC;
            }
            if (task->frame >= GO_AWAY_FRAME) {
                task->stepX += 0x80;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_stop 801B0510 DrawStopHand
 * WHAT IT DOES: Draws one of the two hands of the clock.
 * HOW: Nothing is seen for 15 frames. Then it turns and gets smaller for eight. With it go up to four fainter, half clear copies of it:
 *      they are one step larger and lie at angles behind it, and only those between 0x800 and 0x1000 are drawn. From frame 25 on the hand turns on,
 *      moves towards the target's middle and gets smaller, until it ends in frame 35.
 * Entry: nothing; the running task is the hand. Exit: the packet pointer moves on.
 */
void DrawStopHand(void)
{
    SVECTOR turn;
    SVECTOR facing;
    SVECTOR way;
    MATRIX world;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;
    s32 value;
    s32 i;

    task = RUNNING_TASK;
    if (task->frame < 15) {
        if (!battle_paused) {
            task->frame++;
        }
    } else {
        turn.vx = 0;
        turn.vy = task->stepY;
        turn.vz = task->stepX;
        RotMatrix(&turn, &world);
        facing.vx = 0;
        facing.vy = task->stepY;
        facing.vz = 0;
        RotMatrix(&facing, &matrix);
        way.vx = 0;
        way.vy = 0;
        way.vz = -task->stepZ;
        ApplyMatrix(&matrix, &way, (VECTOR *)world.t);
        world.t[0] += task->place.vx;
        world.t[1] += task->place.vy;
        world.t[2] += task->place.vz;
        scale.vx = scale.vy = scale.vz = task->valueC;
        ScaleMatrix(&world, &scale);
        CompMatrix(&battle_camera_matrix, &world, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = stop_hand_model;
        request->flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES;
        request->textureScroll = 0;
        request->fade = 0;
        request->texturePage = 0;
        request->palette = 0;
        stop_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, stop_packet_pointer);
        request->flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
        for (i = 0; i < RING_COPIES; i++) {
            value = stop_hand_copy_angles[i] + (task->frame - 15) * 256;
            if (value >= 0x800 && value < 0x1000) {
                turn.vz = value;
                RotMatrix(&turn, &world);
                value = task->stepC + scale.vx;
                value = value > task->valueD ? task->valueD : value;
                scale.vx = scale.vy = scale.vz = value;
                ScaleMatrix(&world, &scale);
                CompMatrix(&battle_camera_matrix, &world, &matrix);
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                SetFarColor(0, 0, 0);
                request->fade = stop_hand_copy_fades[i];
                stop_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, stop_packet_pointer);
            }
        }
        if (task->frame >= END_FRAME) {
            task->state = -1;
        }
        if (!battle_paused) {
            if (task->frame < 23) {
                task->stepX += 0x100;
                task->valueC -= task->stepC;
            }
            if (task->frame >= GO_AWAY_FRAME) {
                task->stepX += 0x80;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_stop 801B0890 StartStopOnTarget
 * WHAT IT DOES: Starts the clock at the target, with a disc and a hand on each side.
 * HOW: The clock stands 256 outside the target's body, but at most 1900 from its middle. The sizes follow that distance, which counts as at most
 *      1266 for them. The discs lie a fifth of it before and behind the clock, the hands about a quarter. The discs grow, the hands start twice as
 *      large as they end.
 * Entry: the target's number. Exit: nothing.
 */
void StartStopOnTarget(s32 target)
{
    ShownEffectTask *core;
    ShownEffectTask *part;
    s32 distance;
    s32 size;

    core = START_TASK(DrawStopClockFace);
    GetActorBonePosition(target, battleModels[target].centerPart, &core->place);
    core->stepX = 0;
    core->stepY = actor_stands[target].turn.vy;
    distance = BODY_RADIUS(target) + 256;
    if (distance > 1900) {
        distance = 1900;
    }
    core->stepZ = distance;
    if (distance > 1266) {
        distance = 1266;
    }
    size = distance << 12;
    core->valueC = 0;
    core->stepC = core->stepD = size / 1000;
    core->stepC = core->stepC / 4;
    core->stepD = core->stepD / 10;
    core->valueE = target;

    part = START_TASK(DrawStopDisc);
    part->place = core->place;
    part->stepX = 0;
    part->stepY = core->stepY;
    part->valueB = distance * 200 / 1000;
    part->stepZ = core->stepZ + part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = 0;
    part->stepC = part->stepD = size / 1120;
    part->stepC = part->stepC / 8;
    part->stepD = part->stepD / 10;

    part = START_TASK(DrawStopHand);
    part->place = core->place;
    part->stepX = 0x800;
    part->stepY = core->stepY;
    part->valueB = distance * 264 / 1000;
    part->stepZ = core->stepZ + part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = part->stepD = size / 1000;
    part->stepC = part->valueC / 8;
    part->valueC <<= 1;
    part->valueD = part->valueC;
    part->stepD = part->stepD / 10;

    part = START_TASK(DrawStopDisc);
    part->place = core->place;
    part->stepX = 0;
    part->stepY = core->stepY;
    part->valueB = distance * 200 / 1000;
    part->stepZ = core->stepZ - part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = 0;
    part->stepC = part->stepD = size / 1120;
    part->stepC = part->stepC / 8;
    part->stepD = part->stepD / 10;

    part = START_TASK(DrawStopHand);
    part->place = core->place;
    part->stepX = 0x800;
    part->stepY = core->stepY;
    part->valueB = distance * 264 / 1000;
    part->stepZ = core->stepZ - part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = part->stepD = size / 1000;
    part->stepC = part->valueC / 8;
    part->valueC <<= 1;
    part->valueD = part->valueC;
    part->stepD = part->stepD / 10;
}
