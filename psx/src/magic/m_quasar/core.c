/* The core that the ball turns into, with the ring that goes out from it. */
#include "quasar.h"

#define CORE_FRAMES 50
#define RING_FRAMES 16

extern s32 kueisa_core_dark_model[];
extern s32 kueisa_core_flicker_model[];
extern s16 kueisa_core_brightness;
extern ModelDrawRequest kueisa_core_request;
extern s32 *kueisa_core_models[10];
extern TintedSpriteRequest kueisa_ring_request;
extern s16 kueisa_ring_brightness;
extern VECTOR kueisa_core_scale;

extern MATRIX *MulMatrix(MATRIX *m, MATRIX *by);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

/*
 * @routine m_quasar 801B07BC DrawKueisaCore
 * WHAT IT DOES: Draws the core for 50 frames and lets sparks and rocks fly out of it.
 * HOW: Three models lie in one place: one of ten that follow each other, one that turns fast and flickers, and one that turns slowly and comes
 *      out of black. Their light comes in 8 frames and goes in the last seven. Every second frame a spark starts, every third a rock. They fly
 *      to the targets, but turned by any small angle, and are there after 15 frames.
 * Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
 */
void DrawKueisaCore(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    SVECTOR turn;
    SVECTOR ahead;
    MATRIX view;
    MATRIX placed;
    s32 flag;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &placed);
    kueisa_core_scale.vx = kueisa_core_scale.vy = kueisa_core_scale.vz = 0x1000;
    ScaleMatrix(&placed, &kueisa_core_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kueisa_core_request.flags = DRAW_HALF_CLEAR;
    kueisa_core_request.fade = kueisa_core_brightness << 4;
    kueisa_core_request.model = kueisa_core_models[task->frame % 10];
    kueisa_packet_pointer = DrawEffectModel(&kueisa_core_request, battle_frame->depths, 12, kueisa_packet_pointer);
    turn.vx = 0;
    turn.vy = task->frame << 9;
    turn.vz = task->frame << 8;
    RotMatrixYXZ(&turn, &placed);
    kueisa_core_scale.vx = kueisa_core_scale.vy = kueisa_core_scale.vz = 0x1000;
    ScaleMatrix(&placed, &kueisa_core_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kueisa_core_request.model = kueisa_core_flicker_model;
    kueisa_core_request.fade = (rand() % 64 + 64) * kueisa_core_brightness / 8;
    kueisa_packet_pointer = DrawEffectModel(&kueisa_core_request, battle_frame->depths, 12, kueisa_packet_pointer);
    turn.vx = 0;
    turn.vy = task->frame << 6;
    turn.vz = task->frame << 6;
    RotMatrixYXZ(&turn, &placed);
    kueisa_core_scale.vx = kueisa_core_scale.vy = kueisa_core_scale.vz = 0x1000;
    ScaleMatrix(&placed, &kueisa_core_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    kueisa_core_request.fade = 0x1000 - kueisa_core_brightness * 512;
    kueisa_core_request.flags = DRAW_OWN_SHADE;
    kueisa_core_request.model = kueisa_core_dark_model;
    kueisa_packet_pointer = DrawEffectModel(&kueisa_core_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 8) {
            kueisa_core_brightness++;
        }
        if (task->frame > 42) {
            kueisa_core_brightness--;
        }
        if (task->frame % 2 == 0) {
            made = &effect_tasks[StartEffectTask(DrawKueisaSpark)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->valueD = rand() % 0x800 + 0x800;
            turn.vx = rand() % 0x400 - 0x200;
            turn.vy = rand() % 0x400 - 0x200;
            turn.vz = 0;
            RotMatrix(&turn, &placed);
            MulMatrix(&placed, &kueisa_matrix);
            placed.t[0] = placed.t[1] = placed.t[2] = 0;
            SetRotMatrix(&placed);
            SetTransMatrix(&placed);
            ahead.vx = 0;
            ahead.vy = 0;
            ahead.vz = kueisa_distance / 15;
            RotTransSV(&ahead, &made->step, &flag);
        }
        if (task->frame % 3 == 0) {
            made = &effect_tasks[StartEffectTask(DrawKueisaRock)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->stepC = rand() % 6;
            made->valueD = 0x800;
            turn.vx = rand() % 512 - 256;
            turn.vy = rand() % 512 - 256;
            turn.vz = 0;
            RotMatrix(&turn, &placed);
            MulMatrix(&placed, &kueisa_matrix);
            placed.t[0] = placed.t[1] = placed.t[2] = 0;
            SetRotMatrix(&placed);
            SetTransMatrix(&placed);
            ahead.vx = 0;
            ahead.vy = 0;
            ahead.vz = kueisa_distance / 15;
            RotTransSV(&ahead, &made->step, &flag);
        }
        task->frame++;
        if (task->frame == CORE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_quasar 801B0E88 DrawKueisaRing
 * WHAT IT DOES: Draws the ring that goes out from the core, for 16 frames.
 * HOW: It grows by half of the full size in each frame, and its light goes down.
 * Entry: nothing; the running task has the place and the size. Exit: the program's packet pointer moves on.
 */
void DrawKueisaRing(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueD, 0);
    kueisa_ring_request.colour.r = kueisa_ring_request.colour.g = kueisa_ring_request.colour.b = kueisa_ring_brightness * 8;
    kueisa_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisa_ring_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        task->valueD += 0x800;
        kueisa_ring_brightness--;
        task->frame++;
        if (task->frame == RING_FRAMES) {
            task->state = -1;
        }
    }
}
