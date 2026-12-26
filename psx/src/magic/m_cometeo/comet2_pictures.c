/* The pictures of Comet 2: a rock with its sparks, the blast and the smoke. The sparks and stones are those of Comet. */
#include "../m_comet/comet.h"

#define BLAST_FLASH_FRAMES 10
#define BLAST_FADE_FRAMES 10

extern s32 comet2_blast_model_1[];
extern s32 comet2_blast_model_2[];
extern LongAnimation comet2_smoke_animation;
extern ModelDrawRequest comet2_rock_request;
extern ModelDrawRequest comet2_fire_request;
extern SVECTOR comet2_rock_turn;
extern VECTOR comet2_rock_scale;
extern MATRIX comet2_rock_shadow_matrix;
extern ModelDrawRequest comet2_rock_shadow_request;
extern ModelDrawRequest comet2_blast_request;
extern MATRIX comet2_blast_matrix;
extern SpriteFrameRequest comet2_smoke_request;
extern void *comet2_packet_pointer;

extern void DrawComet2Spark(void);

/*
 * @routine m_cometeo 801B017C DrawComet2Rock
 * WHAT IT DOES: Draws a rock on its way down and moves it on.
 * HOW: Two models in the direction of the flight: the fire round the rock, whose texture changes every frame, and the rock itself, which turns
 *      about three axes. A shadow lies on the ground. Each frame starts three sparks on a circle of 1000 round the rock that fly to its middle. It
 *      ends after ten frames.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawComet2Rock(void)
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
    ScaleMatrix(world, &comet2_rock_scale);
    CompMatrix(&battle_camera_matrix, world, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet2_packet_pointer = DrawEffectModel(&comet2_fire_request, battle_frame->depths, 12, comet2_packet_pointer);
    RotMatrixYXZ(&comet2_rock_turn, turned);
    CompMatrix(screen, turned, turned);
    SetRotMatrix(turned);
    comet2_packet_pointer = DrawEffectModel(&comet2_rock_request, battle_frame->depths, 12, comet2_packet_pointer);
    comet2_rock_shadow_matrix.t[0] = task->place.vx;
    comet2_rock_shadow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet2_rock_shadow_matrix, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet2_packet_pointer = DrawEffectModel(&comet2_rock_shadow_request, UNDER_GROUND, 1, comet2_packet_pointer);
    if (!battle_paused) {
        SetRotMatrix(world);
        SetTransMatrix(world);
        for (i = 0; i < SPARKS_A_FRAME; i++) {
            angle = (i << 12) / SPARKS_A_FRAME + rand() % 0x555;
            point->vx = rsin(angle) * 1000 >> 12;
            point->vy = rcos(angle) * 1000 >> 12;
            point->vz = rand() % 1000;
            RotTrans(point, place, &flag);
            spark = &effect_tasks[StartEffectTask(DrawComet2Spark)];
            spark->place.vx = place->vx;
            spark->place.vy = place->vy;
            spark->place.vz = place->vz;
            point->vz = 0;
            ApplyRotMatrix(point, place);
            spark->step.vx = -place->vx / 6;
            spark->step.vy = -place->vy / 6;
            spark->step.vz = -place->vz / 6;
        }
        comet2_fire_request.textureScroll ^= 0x80;
        comet2_rock_turn.vx += 0x80;
        comet2_rock_turn.vy += 0x100;
        comet2_rock_turn.vz += 0x180;
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_cometeo 801B0608 DrawComet2Blast
 * WHAT IT DOES: Draws the blast where a rock comes down.
 * HOW: Two models that grow all the time. In the first ten frames they go from white to their own colours, in the next ten to black.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawComet2Blast(void)
{
    MovingEffectTask *task;
    MATRIX *screen;
    s32 age;

    task = &effect_tasks[current_effect_task];
    screen = (MATRIX *)FAST_RAM;
    age = task->frame;
    if (age < BLAST_FLASH_FRAMES) {
        comet2_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        comet2_blast_request.fade = age * -0x1000 / BLAST_FLASH_FRAMES + 0x1000;
        SetFarColor(255, 255, 255);
    } else {
        age -= BLAST_FLASH_FRAMES;
        if (age < 0) {          /* never true; the frames between the two parts would come here */
            comet2_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            comet2_blast_request.fade = 0;
        } else if (age < BLAST_FADE_FRAMES) {
            comet2_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            comet2_blast_request.fade = (age << 12) / BLAST_FADE_FRAMES;
            SetFarColor(0, 0, 0);
        } else {
            task->state = -1;
            return;
        }
    }
    comet2_blast_matrix.m[0][0] = comet2_blast_matrix.m[1][1] = comet2_blast_matrix.m[2][2] = task->frame * 0x1200 / 10 + 0x800;
    comet2_blast_matrix.t[0] = task->place.vx;
    comet2_blast_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet2_blast_matrix, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    comet2_blast_request.model = comet2_blast_model_1;
    comet2_packet_pointer = DrawEffectModel(&comet2_blast_request, battle_frame->depths, 12, comet2_packet_pointer);
    comet2_blast_request.model = comet2_blast_model_2;
    comet2_blast_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    comet2_packet_pointer = DrawEffectModel(&comet2_blast_request, battle_frame->depths, 12, comet2_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_cometeo 801B0B88 DrawComet2Smoke
 * WHAT IT DOES: Draws one puff of smoke until its animation ends.
 * HOW: It does not move.
 * Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
 */
void DrawComet2Smoke(void)
{
    MovingEffectTask *task;
    s32 frames;

    task = &effect_tasks[current_effect_task];
    comet2_smoke_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, 0x2500, 0);
    comet2_packet_pointer = DrawEffectSpriteFrame(&comet2_smoke_request, battle_frame->depths, 12, comet2_packet_pointer);
    if (!battle_paused) {
        frames = comet2_smoke_animation.frames;
        task->frame++;
        if (task->frame >= frames) {
            task->state = -1;
        }
    }
}
