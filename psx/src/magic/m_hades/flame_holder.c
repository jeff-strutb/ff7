/* The thing the summon Hades holds, with four flames on it. */
#include "hades.h"

#define FLAMES 4
#define FLAME_PICTURES 8
#define FLAME_LIGHT 80
#define FLAME_SCALE 6400
#define GLOW_SCALE 7372
#define GLOW_SIDEWAYS 0
#define GLOW_UP 50
#define HOLDER_SCALE 5718

extern s32 holder_model[];
extern s32 holder_part_model[];
extern s32 holder_flame_x[FLAMES];
extern s32 holder_flame_z[FLAMES];
extern s32 holder_glow_speeds[FLAMES];
extern TintedSpriteRequest holder_flame_sprite;
extern MATRIX holder_glow_scale;

/*
 * @routine m_hades 801B64FC RunHadesHolderFlame
 * WHAT IT DOES: A task that burns one flame of the holder with its glow.
 * HOW: The flame goes where the holder sizes. The rest is as for the flames on the ground, but it does not go away
 *      before the end.
 * Entry: nothing; the running task holds the two mirrorings (valueC, stepC), the first picture (valueD), the glow's angle
 *        (stepD) and which flame it is (valueE). Exit: the task ends with the summon.
 */
void RunHadesHolderFlame(void)
{
    SVECTOR turn;
    SVECTOR arm;
    MATRIX placed;
    MATRIX view;
    VECTOR scale;
    VECTOR direction;
    ShownEffectTask *task;
    ModelDrawRequest *glow;
    s32 which;
    u8 light;
    s32 size;                   /* of the flame, then other things of a moment */
    s32 rest;

    task = RUNNING_TASK;
    which = task->valueE;
    arm.vx = holder_flame_x[which];
    arm.vy = 10;
    arm.vz = holder_flame_z[which];
    ApplyMatrix(&holder_view, &arm, (VECTOR *)placed.t);
    placed.t[0] += holder_view.t[0];
    placed.t[1] += holder_view.t[1];
    placed.t[2] += holder_view.t[2];
    holder_flame_sprite.frame = (task->frame + task->valueD) % FLAME_PICTURES;
    if (task->frame < 8) {
        light = task->frame * 10;
    } else {
        light = FLAME_LIGHT;
    }
    holder_flame_sprite.colour.r = holder_flame_sprite.colour.g = holder_flame_sprite.colour.b = light;
    size = FLAME_SCALE;
    scale.vx = scale.vy = scale.vz = size;
    turn.vx = 0;
    turn.vy = task->valueC * 0x800;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &placed);
    ScaleMatrix(&placed, &scale);
    SetRotMatrix(&placed);
    VectorNormal((VECTOR *)placed.t, &direction);
    size = -(size >> 3);
    view.t[0] = placed.t[0] + (size * direction.vx >> 12);
    view.t[1] = placed.t[1] + (size * direction.vy >> 12);
    view.t[2] = placed.t[2] + (size * direction.vz >> 12);
    SetTransMatrix(&view);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&holder_flame_sprite, battle_frame->depths, 12, battle_packet_pointer);
    holder_flame_sprite.frame = (holder_flame_sprite.frame + 4) % FLAME_PICTURES;
    turn.vy = task->stepC * 0x800;
    RotMatrixYXZ(&turn, &placed);
    ScaleMatrix(&placed, &scale);
    SetRotMatrix(&placed);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&holder_flame_sprite, battle_frame->depths, 12, battle_packet_pointer);
    glow = FAST_MODEL_REQUEST;
    glow->model = glow_model;
    glow->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    glow->textureScroll = 0;
    glow->fade = 0x1000 - light * 64;
    glow->texturePage = 0;
    glow->palette = 0;
    if (glow->fade < 0) {
        glow->fade = 0;
    }
    size = rsin(task->stepD);
    if (size < 0) {
        size = -size;
    }
    size += 0x300;
    if (size > 0x1000) {
        size = 0x1000;
    }
    rest = 0x1000 - glow->fade;
    glow->fade = 0x1000 - (size * rest >> 12);
    if (glow->fade < 0) {
        glow->fade = 0;
    }
    size = GLOW_SCALE;
    holder_glow_scale.m[0][0] = holder_glow_scale.m[1][1] = holder_glow_scale.m[2][2] = size;
    SetRotMatrix(&holder_glow_scale);
    view.t[0] += GLOW_SIDEWAYS;
    view.t[1] -= GLOW_UP;
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(glow, battle_frame->depths, 12, battle_packet_pointer);
    if (summon_over < 0) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (holder_flame_sprite.frame == 0) {
            task->stepC = rand() % 2;
        }
        if (holder_flame_sprite.frame == 4) {
            task->valueC = rand() % 2;
        }
        task->stepD += holder_glow_speeds[which];
        task->frame++;
    }
}

/*
 * @routine m_hades 801B69C4 RunHadesFlameHolder
 * WHAT IT DOES: A task that draws the holder of the flames, sizeing like a pendulum.
 * HOW: The size turns an arm of 2100, at whose end the holder hangs level. The holder comes up out of black in twelve
 *      frames. Its second part is drawn with it. The view it leaves places its flames.
 * Entry: nothing; the running task holds the size (stepX) and its angle (valueB). Exit: the task ends with the summon.
 */
void RunHadesFlameHolder(void)
{
    SVECTOR turn;
    SVECTOR arm;
    MATRIX placed;
    MATRIX tilt;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 612;
    turn.vz = 0;
    RotMatrix(&turn, &placed);
    arm.vx = 0;
    arm.vy = 2100;
    arm.vz = 0;
    turn.vx = task->stepX;
    turn.vy = 300;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &tilt);
    MulMatrix2(&tilt, &placed);
    ApplyMatrix(&tilt, &arm, (VECTOR *)placed.t);
    placed.t[1] -= 6600;
    scale.vx = scale.vy = scale.vz = HOLDER_SCALE;
    ScaleMatrix(&placed, &scale);
    CompMatrix(&summon_view, &placed, &holder_view);
    SetRotMatrix(&holder_view);
    SetTransMatrix(&holder_view);
    request = FAST_MODEL_REQUEST;
    request->model = holder_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame < 12) {
        request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
        request->fade = 0x1000 - task->frame * 341;
    }
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, battle_packet_pointer);
    request->model = holder_part_model;
    request->flags = 0x20 | DRAW_OWN_SHADE;
    battle_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, battle_packet_pointer);
    if (summon_over < 0) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepX = rcos(task->valueB) * 200 >> 12;
        task->valueB += 64;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B6C34 StartHadesFlameHolder
 * WHAT IT DOES: A task that starts the holder and its four flames after two frames.
 * HOW: The flames get their pictures, mirrorings and glow by chance.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesFlameHolder(void)
{
    ShownEffectTask *task;
    ShownEffectTask *part;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 2) {
            part = START_TASK(RunHadesFlameHolder);
            part->stepX = 200;
            part->valueB = 64;
            for (i = 0; i < FLAMES; i++) {
                part = START_TASK(RunHadesHolderFlame);
                part->valueC = rand() % 2;
                part->stepC = part->valueC ^ 1;
                part->valueD = rand() % FLAME_PICTURES;
                part->stepD = rand() % 4 * 1024;
                part->valueE = i;
            }
            task->state = -1;
        }
        task->frame++;
    }
}
