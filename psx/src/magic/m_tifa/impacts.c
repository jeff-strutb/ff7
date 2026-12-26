/* What a blow leaves where it lands: dust under the feet, flashes, rings and waves. */
#include "tifa.h"

extern s32 hit_flash_model[];
extern s32 ground_wave_model[];
extern SpriteFrameRequest hit_picture_request;
extern SpriteFrameRequest splash_picture_request;
extern SpriteFrameRequest splash_long_picture_request;
extern s32 hit_flash_sizes[5];
extern s32 hit_short_flash_sizes[3];

/*
 * @routine m_tifa 801B2378 StartTifaFootDust
 * WHAT IT DOES: Lets dust rise under one of Tifa's feet.
 * HOW: Two puffs, the second a little beside the first and up to 29 lower.
 * Entry: which foot. Exit: nothing.
 */
void StartTifaFootDust(s32 otherFoot)
{
    SVECTOR place;

    if (otherFoot) {
        GetActorBonePosition(tifa_actor, PART_OTHER_FOOT, &place);
    } else {
        GetActorBonePosition(tifa_actor, PART_ONE_FOOT, &place);
    }
    StartDustPuff(&place, 0x1000, 0x1000);
    place.vx += rand() % 100 - 50;
    place.vy += rand() % 30;
    place.vz += rand() % 100 - 50;
    StartDustPuff(&place, 0x1000, 0x1000);
}

/*
 * @routine m_tifa 801B24A8 HitPictureTask
 * WHAT IT DOES: Draws the picture of a hit, eight frames long.
 * HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for. Beat Rush, the
 *      somersault and the water kick use it.
 * Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
 *        on.
 */
void HitPictureTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    hit_picture_request.frame = task->frame | 0x8000;
    hit_picture_request.palette = task->valueD << 6;
    PlaceScaledBillboard(&task->place, task->step.vx, -(task->step.vx >> 3));
    tifa_next_packet = DrawEffectSpriteFrame(&hit_picture_request, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B258C SplashPictureTask
 * WHAT IT DOES: Draws a splash, eight frames long.
 * HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for. The water kick
 *      and Meteodrive use it.
 * Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
 *        on.
 */
void SplashPictureTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    splash_picture_request.frame = task->frame | 0x8000;
    splash_picture_request.palette = task->valueD << 6;
    PlaceScaledBillboard(&task->place, task->step.vx, -(task->step.vx >> 3));
    tifa_next_packet = DrawEffectSpriteFrame(&splash_picture_request, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B2670 SplashLongPictureTask
 * WHAT IT DOES: Draws the picture of a splash up to the frame in stepD. Nothing known starts it.
 * HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for.
 * Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
 *        on.
 */
void SplashLongPictureTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    splash_long_picture_request.frame = task->frame | 0x8000;
    splash_long_picture_request.palette = task->valueD << 6;
    PlaceScaledBillboard(&task->place, task->step.vx, -(task->step.vx >> 3));
    tifa_next_packet = DrawEffectSpriteFrame(&splash_long_picture_request, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->stepD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B2758 HitFlashTask
 * WHAT IT DOES: Draws the flash of a hit.
 * HOW: A flat model that is turned to the camera, in its own size for each of the five frames.
 * Entry: nothing; the running task has the place, and the size in step.vx. Exit: the packet pointer moves on.
 */
void HitFlashTask(void)
{
    MovingEffectTask *task;
    s32 size;

    task = &effect_tasks[current_effect_task];
    size = task->step.vx * hit_flash_sizes[task->frame];
    PlaceScaledBillboard(&task->place, size >> 12, -(size >> 16));
    SET_REQUEST(hit_flash_model, DRAW_OWN_SHADE | DRAW_HALF_CLEAR, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= 4) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B286C HitShortFlashTask
 * WHAT IT DOES: Draws a short flash.
 * HOW: A flat model that is turned to the camera, in its own size for each of the three frames.
 * Entry: nothing; the running task has the place, and the size in step.vx. Exit: the packet pointer moves on.
 */
void HitShortFlashTask(void)
{
    MovingEffectTask *task;
    s32 size;

    task = &effect_tasks[current_effect_task];
    size = task->step.vx * hit_short_flash_sizes[task->frame];
    PlaceScaledBillboard(&task->place, size >> 12, -(size >> 16));
    SET_REQUEST(hit_flash_model, DRAW_OWN_SHADE | DRAW_HALF_CLEAR, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= 2) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B2980 DrawWaterkickRingTask
 * WHAT IT DOES: Draws a ring of light that faces the camera, grows ever slower and fades to black.
 * HOW: The growth loses a quarter in each frame. It fades from the frame in stepD to the one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
 *        moves on.
 */
void DrawWaterkickRingTask(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    DiscWork *work;
    s32 fade;
    u32 outer;
    u32 fadedOuter;
    u32 inner;
    u32 fadedInner;

    task = &effect_tasks[current_effect_task];
    work = (DiscWork *)FAST_RAM;
    matrix = PlaceScaledBillboard(&task->place, task->step.vx, -(task->step.vx >> 3));
    if (task->frame >= task->stepD) {
        fade = 0x1000 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    } else {
        fade = 0;
    }
    outer = 0x785858;
    inner = 0x280202;
    SetFarColor(0, 0, 0);
    DpqColor(&outer, fade, &fadedOuter);
    DpqColor(&inner, fade, &fadedInner);
    if (matrix->t[2] > 0) {
        DrawTifaRing(work, RING_POINTS, fadedOuter, fadedInner);
    }
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy >> 2;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B2B10 GroundWaveEvenTask
 * WHAT IT DOES: Draws the wave that a blow sends over the ground: a ring that grows and then fades to black.
 * HOW: A model, larger in each frame. The growth stays the same. It fades from the frame in stepD to the one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
 *        moves on.
 */
void GroundWaveEvenTask(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(ground_wave_model, DRAW_OWN_SHADE | DRAW_HALF_CLEAR, 0, 0);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 0x1000 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    SetFarColor(0, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B2CEC GroundWaveSlowingTask
 * WHAT IT DOES: Draws the wave that a blow sends over the ground: a ring that grows and then fades to black.
 * HOW: A model, larger in each frame. The growth loses a part in each frame, one over step.pad. It fades from the frame in stepD to the
 *      one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
 *        moves on.
 */
void GroundWaveSlowingTask(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(ground_wave_model, DRAW_OWN_SHADE | DRAW_HALF_CLEAR, 0, 0);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 0x1000 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    SetFarColor(0, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy / task->step.pad;
        task->frame++;
    }
}
