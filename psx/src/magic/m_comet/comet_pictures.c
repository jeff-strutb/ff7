/* The pictures of Comet: the rock with its sparks, the blast, the stones that jump off and the smoke. */
#include "comet.h"

#define BLAST_FLASH_FRAMES 10
#define BLAST_FADE_FRAMES 15

extern s32 comet_blast_model_1[];
extern s32 comet_blast_model_2[];
extern s32 comet_stone_model_1[];
extern s32 comet_stone_model_2[];
extern LongAnimation comet_smoke_animation;
extern ModelDrawRequest comet_rock_request;
extern ModelDrawRequest comet_fire_request;
extern SVECTOR comet_rock_turn;
extern VECTOR comet_rock_scale;
extern MATRIX comet_rock_shadow_matrix;
extern ModelDrawRequest comet_rock_shadow_request;
extern ModelDrawRequest comet_blast_request;
extern MATRIX comet_blast_matrix;
extern ModelDrawRequest comet_stone_request;
extern MATRIX comet_stone_shadow_matrix;
extern ModelDrawRequest comet_stone_shadow_request;
extern SpriteFrameRequest comet_smoke_request;
extern void *comet_packet_pointer;

/*
 * @routine m_comet 801B0020 DrawCometSpark
 * WHAT IT DOES: Draws one spark of the rock and moves it on.
 * HOW: A single dot, red with a random part of green. It moves for six frames and ends after eight.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawCometSpark(void)
{
    MovingEffectTask *task;
    TILE_1 *dot;
    s32 depth;
    s32 cue;
    s32 flag;

    task = &effect_tasks[current_effect_task];
    dot = comet_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    depth = RotTransPers(&task->place, (u32 *)&dot->x0, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        SetTile1(dot);
        dot->r0 = 255;
        dot->g0 = rand();
        dot->b0 = 0;
        AddPrim(&battle_frame->depths[depth >> 2], dot);
        comet_packet_pointer = dot + 1;
    }
    if (!battle_paused) {
        if (task->frame < 6) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
        }
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_comet 801B017C DrawCometRock
 * WHAT IT DOES: Draws the rock on its way down and moves it on.
 * HOW: Two models in the direction of the flight: the fire round the rock, whose texture changes every frame, and the rock itself, which turns
 *      about three axes. A shadow lies on the ground. Each frame starts three sparks on a circle of 1000 round the rock that fly to its middle. It
 *      ends after 15 frames.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawCometRock(void)
{
    SVECTOR back;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *spark;
    MATRIX *world;
    MATRIX *screen;
    MATRIX *turned;
    SVECTOR *point;
    VECTOR *place;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    world = (MATRIX *)FAST_RAM;
    screen = world + 1;
    turned = screen + 1;
    point = (SVECTOR *)(turned + 1);
    place = (VECTOR *)(point + 1);
    back.vx = -task->step.vx;
    back.vy = -task->step.vy;
    back.vz = -task->step.vz;
    BuildDirectionMatrix(&back, world);
    world->t[0] = task->place.vx;
    world->t[1] = task->place.vy;
    world->t[2] = task->place.vz;
    ScaleMatrix(world, &comet_rock_scale);
    CompMatrix(&battle_camera_matrix, world, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet_packet_pointer = DrawEffectModel(&comet_fire_request, battle_frame->depths, 12, comet_packet_pointer);
    RotMatrixYXZ(&comet_rock_turn, turned);
    CompMatrix(screen, turned, turned);
    SetRotMatrix(turned);
    comet_packet_pointer = DrawEffectModel(&comet_rock_request, battle_frame->depths, 12, comet_packet_pointer);
    comet_rock_shadow_matrix.t[0] = task->place.vx;
    comet_rock_shadow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet_rock_shadow_matrix, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet_packet_pointer = DrawEffectModel(&comet_rock_shadow_request, UNDER_GROUND, 1, comet_packet_pointer);
    if (!battle_paused) {
        SetRotMatrix(world);
        SetTransMatrix(world);
        for (i = 0; i < SPARKS_A_FRAME; i++) {
            angle = (i << 12) / SPARKS_A_FRAME + rand() % 0x555;
            point->vx = rsin(angle) * 1000 >> 12;
            point->vy = rcos(angle) * 1000 >> 12;
            point->vz = rand() % 1000;
            RotTrans(point, place, &flag);
            spark = &effect_tasks[StartEffectTask(DrawCometSpark)];
            spark->place.vx = place->vx;
            spark->place.vy = place->vy;
            spark->place.vz = place->vz;
            point->vz = 0;
            ApplyRotMatrix(point, place);
            spark->step.vx = -place->vx / 6;
            spark->step.vy = -place->vy / 6;
            spark->step.vz = -place->vz / 6;
        }
        comet_fire_request.textureScroll ^= 0x80;
        comet_rock_turn.vx += 0x80;
        comet_rock_turn.vy += 0x100;
        comet_rock_turn.vz += 0x180;
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_comet 801B0608 DrawCometBlast
 * WHAT IT DOES: Draws the blast where the rock comes down.
 * HOW: Two models that grow all the time. In the first ten frames they go from white to their own colours, in the next 15 to black.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCometBlast(void)
{
    MovingEffectTask *task;
    MATRIX *screen;
    s32 age;

    task = &effect_tasks[current_effect_task];
    screen = (MATRIX *)FAST_RAM;
    age = task->frame;
    if (age < BLAST_FLASH_FRAMES) {
        comet_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        comet_blast_request.fade = age * -0x1000 / BLAST_FLASH_FRAMES + 0x1000;
        SetFarColor(255, 255, 255);
    } else {
        age -= BLAST_FLASH_FRAMES;
        if (age < 0) {          /* never true; the frames between the two parts would come here */
            comet_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            comet_blast_request.fade = 0;
        } else if (age < BLAST_FADE_FRAMES) {
            comet_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            comet_blast_request.fade = (age << 12) / BLAST_FADE_FRAMES;
            SetFarColor(0, 0, 0);
        } else {
            task->state = -1;
            return;
        }
    }
    comet_blast_matrix.m[0][0] = comet_blast_matrix.m[1][1] = comet_blast_matrix.m[2][2] = task->frame * 0x1600 / (BLAST_FLASH_FRAMES + BLAST_FADE_FRAMES) + 0xA00;
    comet_blast_matrix.t[0] = task->place.vx;
    comet_blast_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet_blast_matrix, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet_blast_request.model = comet_blast_model_1;
    comet_packet_pointer = DrawEffectModel(&comet_blast_request, battle_frame->depths, 12, comet_packet_pointer);
    comet_blast_request.model = comet_blast_model_2;
    comet_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    comet_packet_pointer = DrawEffectModel(&comet_blast_request, battle_frame->depths, 12, comet_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_comet 801B0850 DrawCometStone
 * WHAT IT DOES: Draws one stone with its shadow and moves it on.
 * HOW: It falls, turning. Each time it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved.
 *      From the second touch on it fades and ends after eight frames.
 * Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
 */
void DrawCometStone(void)
{
    MATRIX matrix;
    VECTOR scale;
    SVECTOR turn;
    CometTask *task;

    task = (CometTask *)&effect_tasks[current_effect_task];
    if (task->kind == 0) {
        comet_stone_request.model = comet_stone_model_1;
    } else {
        comet_stone_request.model = comet_stone_model_2;
    }
    if (task->state < 2) {
        comet_stone_request.flags = DRAW_OWN_SHADE;
        comet_stone_request.fade = 0;
    } else {
        comet_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        comet_stone_request.fade = task->frame * 0x200;
    }
    turn.vx = task->turnX * 16;
    turn.vy = task->turnY * 16;
    turn.vz = task->turnZ * 16;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    comet_packet_pointer = DrawEffectModel(&comet_stone_request, battle_frame->depths, 12, comet_packet_pointer);
    comet_stone_shadow_matrix.t[0] = task->place.vx;
    comet_stone_shadow_matrix.t[1] = 0;
    comet_stone_shadow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet_stone_shadow_matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    comet_packet_pointer = DrawEffectModel(&comet_stone_shadow_request, UNDER_GROUND, 1, comet_packet_pointer);
    if (!battle_paused) {
        if (task->state >= 2 && ++task->frame >= 8) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vy += 50;
            if (task->place.vy > 0) {
                task->place.vy = -task->place.vy;
                task->step.vy = -task->step.vy / 4;
                task->step.vx >>= 1;
                task->step.vz >>= 1;
                task->turnStepX >>= 1;
                task->turnStepY >>= 1;
                task->turnStepZ >>= 1;
                task->state++;
            }
            task->turnX += task->turnStepX;
            task->turnY += task->turnStepY;
            task->turnZ += task->turnStepZ;
        }
    }
}

/*
 * @routine m_comet 801B0B94 DrawCometSmoke
 * WHAT IT DOES: Draws one puff of smoke until its animation ends.
 * HOW: It does not move.
 * Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
 */
void DrawCometSmoke(void)
{
    MovingEffectTask *task;
    s32 frames;

    task = &effect_tasks[current_effect_task];
    comet_smoke_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, 0x2800, 0);
    comet_packet_pointer = DrawEffectSpriteFrame(&comet_smoke_request, battle_frame->depths, 12, comet_packet_pointer);
    if (!battle_paused) {
        frames = comet_smoke_animation.frames;
        task->frame++;
        if (task->frame >= frames) {
            task->state = -1;
        }
    }
}
