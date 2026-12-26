/* Dust: puffs at the feet of a unit that lands, and single puffs at a point. */
#include "battle_actions.h"

#define PUFF_PICTURES 8                 /* they stand side by side, 32 points wide each */
#define BONE_LEFT_FOOT 11
#define NO_BONE 255

/* A flat picture for DrawEffectSprite. */
typedef struct {
    s16 x, y;                           /* 0x0 */
    u8 u, v, width, height;             /* 0x4 */
    u32 colour;                         /* 0x8 */
    u16 page, palette;                  /* 0xC */
} SpriteRequest;

/* A task that draws a puff, or starts puffs. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task; for the feet the unit */
    s16 frame;                          /* 0x02 */
    SVECTOR place;                      /* 0x04 */
    s16 delay;                          /* 0x0C */
    s16 width;                          /* 0x0E  0x1000 is 1 */
    s16 height;                         /* 0x10 */
    s16 unit;                           /* 0x12 */
    u8 unk14[12];                       /* 0x14 */
} DustTask;                             /* 0x20 bytes */

extern u8 battle_paused;
extern SpriteRequest dust_puff_picture;
extern MATRIX dust_puff_matrix;
extern SpriteRequest foot_puff_picture;

extern void *DrawEffectSprite(SpriteRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine battle 800D3AF0 DustPuffTask
 * WHAT IT DOES: A task that draws a puff of dust at a point, in eight pictures.
 * HOW: The puff faces the camera and is moved nearer by a sixteenth of its width. While the battle is halted it
 *      stays as it is.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void DustPuffTask(void)
{
    DustTask *puff;

    puff = (DustTask *)&drawTasks[currentDrawTask];
    dust_puff_picture.u = puff->frame * 32;
    dust_puff_matrix.m[0][0] = puff->width;
    dust_puff_matrix.m[1][1] = puff->height;
    PlaceBillboard(&puff->place, -puff->width >> 4, &dust_puff_matrix);
    SetRotMatrix(&dust_puff_matrix);
    SetTransMatrix(&dust_puff_matrix);
    battle_packet_pointer = DrawEffectSprite(&dust_puff_picture, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused && puff->frame++ >= PUFF_PICTURES - 1) {
        puff->state = -1;
    }
}

/*
 * @routine battle 800D3BF0 FootPuffTask
 * WHAT IT DOES: A task that draws a puff of dust at a foot, in eight pictures.
 * HOW: As DustPuffTask, but it grows by an eighth in each picture and is moved straight to the camera by a sixteenth
 *      of its height.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void FootPuffTask(void)
{
    MATRIX m = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0x1000 } } };
    s32 flag;
    DustTask *puff;

    puff = (DustTask *)&drawTasks[currentDrawTask];
    foot_puff_picture.u = puff->frame * 32;
    SetRotMatrix(&battle_camera_matrix.m);
    SetTransMatrix(&battle_camera_matrix.m);
    RotTrans(&puff->place, (VECTOR *)m.t, &flag);
    m.t[2] -= puff->height >> 4;
    m.m[0][0] = puff->width + (puff->width * puff->frame >> 3);
    m.m[1][1] = puff->height + (puff->height * puff->frame >> 3);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    battle_packet_pointer = DrawEffectSprite(&foot_puff_picture, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused && puff->frame++ >= PUFF_PICTURES - 1) {
        puff->state = -1;
    }
}

/*
 * @routine battle 800D3D88 FootDustTask
 * WHAT IT DOES: A task that lets dust rise from a unit's feet for four pictures.
 * HOW: Starts a puff under one foot and then under the other. A foot a model does not have is 255.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void FootDustTask(void)
{
    DustTask *dust;
    DustTask *puff;
    s32 unit;
    u8 bone;

    dust = (DustTask *)&drawTasks[currentDrawTask];
    unit = dust->state;
    bone = battleModels[unit].bones[BONE_LEFT_FOOT + (dust->frame & 1)];
    if (bone != NO_BONE) {
        puff = (DustTask *)&drawTasks[StartDrawTask(FootPuffTask)];
        GetActorBonePosition(unit, bone, &puff->place);
        puff->place.vy = 0;
        puff->width = dust->width;
        puff->height = dust->height;
    }
    dust->frame++;
    if (dust->frame == 4) {
        dust->state = -1;
    }
}

/*
 * @routine battle 800D3E8C StartFootDust
 * WHAT IT DOES: Starts the dust at the feet of a unit.
 * HOW: The puffs are as large as the unit's scale.
 * Entry: the unit. Exit: nothing.
 */
void StartFootDust(s32 unit)
{
    DustTask *dust;

    dust = (DustTask *)&drawTasks[StartDrawTask(FootDustTask)];
    dust->state = unit;
    dust->width = dust->height = battleModels[unit].scale;
}

/*
 * @routine battle 800D3F0C StartDustPuff
 * WHAT IT DOES: Starts a puff of dust at a point.
 * HOW: Fills a task for DustPuffTask.
 * Entry: the point, the width, the height. Exit: nothing.
 */
void StartDustPuff(SVECTOR *place, s32 width, s32 height)
{
    DustTask *puff;

    puff = (DustTask *)&drawTasks[StartDrawTask(DustPuffTask)];
    puff->place = *place;
    puff->width = width;
    puff->height = height;
}

/*
 * @routine battle 800D3F8C ActorDustPuffTask
 * WHAT IT DOES: A task that waits and then starts a puff of dust beside a unit.
 * HOW: The place is kept as the unit sees it, so it is turned with the unit when the time has come.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void ActorDustPuffTask(void)
{
    DustTask *task;
    DustTask *puff;
    MATRIX *turn;
    SVECTOR *turned;

    task = (DustTask *)&drawTasks[currentDrawTask];
    if (!battle_paused) {
        task->delay--;
        if (task->delay == -1) {
            turned = (SVECTOR *)0x1F800000;
            turn = (MATRIX *)0x1F800008;
            puff = (DustTask *)&drawTasks[StartDrawTask(DustPuffTask)];
            RotMatrixYXZ(&battleModels[task->unit].root.turn, turn);
            ApplyMatrixSV(turn, &task->place, turned);
            puff->place.vx = battleModels[task->unit].root.place.vx + turned->vx;
            puff->place.vy = battleModels[task->unit].root.place.vy + turned->vy;
            puff->place.vz = battleModels[task->unit].root.place.vz + turned->vz;
            puff->width = task->width;
            puff->height = task->height;
            task->state = -1;
        }
    }
}

/*
 * @routine battle 800D415C StartActorDustPuff
 * WHAT IT DOES: Starts a puff of dust beside a unit after a wait.
 * HOW: Fills a task for ActorDustPuffTask.
 * Entry: the unit, the place as the unit sees it, the wait, the width, the height. Exit: nothing.
 */
void StartActorDustPuff(s32 unit, SVECTOR *place, s32 delay, s32 width, s16 height)
{
    DustTask *task;

    task = (DustTask *)&drawTasks[StartDrawTask(ActorDustPuffTask)];
    task->unit = unit;
    task->place = *place;
    task->delay = delay;
    task->width = width;
    task->height = height;
}
