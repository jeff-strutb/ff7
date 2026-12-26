/* The models of the second Joker of Cait Sith's slots: a core at the target, a rim before and behind it, and a ring outside each rim. All stand in
 * the direction the target looks. In their tasks stepZ is the distance from the target's middle, valueC the size. */
#include "../m_jibaku2/attack_calls.h"

#define FAST_RAM 0x1F800000

#define GO_AWAY_FRAME 25
#define END_FRAME 35
#define RING_COPIES 4

/* Where an actor's turn lies in its record. */
typedef struct {
    SVECTOR turn;
    u8 rest[0xB94];
} ActorTurn;

extern ActorTurn actor_stands[];
extern s32 joker2_ring_model[];
extern s32 joker2_core_model[];
extern s32 joker2_rim_model[];
extern s16 joker2_ring_copy_angles[];
extern s16 joker2_ring_copy_fades[];
extern void *joker2_packet_pointer;
extern s32 joker2_targets;

/*
 * @routine m_joker2 801B0F9C DrawJoker2Core
 * WHAT IT DOES: Draws the core.
 * HOW: It grows for four frames. The hit comes in frame 25; from there on it turns and gets smaller, until it ends in frame 35.
 * Entry: nothing; the running task is the core. Exit: the packet pointer moves on.
 */
void DrawJoker2Core(void)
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
    request->model = joker2_core_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    joker2_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, joker2_packet_pointer);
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
 * @routine m_joker2 801B11D4 DrawJoker2Rim
 * WHAT IT DOES: Draws one rim.
 * HOW: Nothing is seen for three frames, then it grows for eight. From frame 25 on it turns, moves towards the target's middle and gets smaller,
 *      until it ends in frame 35.
 * Entry: nothing; the running task is the rim. Exit: the packet pointer moves on.
 */
void DrawJoker2Rim(void)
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
        request->model = joker2_rim_model;
        request->flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0x20;
        request->palette = 0;
        joker2_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, joker2_packet_pointer);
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
 * @routine m_joker2 801B1438 DrawJoker2Ring
 * WHAT IT DOES: Draws one ring.
 * HOW: Nothing is seen for 15 frames. Then it turns and gets smaller for eight. With it go up to four fainter, half clear copies of it:
 *      they are one step larger and lie at angles behind it, and only those between 0x800 and 0x1000 are drawn. From frame 25 on the ring turns on,
 *      moves towards the target's middle and gets smaller, until it ends in frame 35.
 * Entry: nothing; the running task is the ring. Exit: the packet pointer moves on.
 */
void DrawJoker2Ring(void)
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
        request->model = joker2_ring_model;
        request->flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES;
        request->textureScroll = 0;
        request->fade = 0;
        request->texturePage = 0;
        request->palette = 0;
        joker2_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, joker2_packet_pointer);
        request->flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
        for (i = 0; i < RING_COPIES; i++) {
            value = joker2_ring_copy_angles[i] + (task->frame - 15) * 256;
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
                request->fade = joker2_ring_copy_fades[i];
                joker2_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, joker2_packet_pointer);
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
 * @routine m_joker2 801B17B8 PlaceJoker2Models
 * WHAT IT DOES: Starts the five models at the target.
 * HOW: The core stands 256 outside the target's body, but at most 1900 from its middle. The sizes follow that distance, which counts as at most
 *      1266 for them. The rims lie a fifth of it before and behind the core, the rings about a quarter. The rims grow, the rings start twice as
 *      large as they end.
 * Entry: the target's number. Exit: nothing.
 */
void PlaceJoker2Models(s32 target)
{
    ShownEffectTask *core;
    ShownEffectTask *part;
    s32 distance;
    s32 size;

    core = START_TASK(DrawJoker2Core);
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

    part = START_TASK(DrawJoker2Rim);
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

    part = START_TASK(DrawJoker2Ring);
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

    part = START_TASK(DrawJoker2Rim);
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

    part = START_TASK(DrawJoker2Ring);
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

/*
 * @routine m_joker2 801B1CE0 StartJoker2Models
 * WHAT IT DOES: Starts the models and their sound.
 * HOW: The sound comes from the side where the targets stand.
 * Entry: the target's number. Exit: nothing.
 */
void StartJoker2Models(s32 target)
{
    PlaceJoker2Models(target);
    PlayEffectSound(32, GetTargetsSoundPan(joker2_targets), 87);
}
