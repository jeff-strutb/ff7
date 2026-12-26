/* The weapons of Yuffie when they are thrown: through the target, there and back, or as seven blades. */
#include "yuffie_throw.h"

/*
 * @routine m_wpyu 801B07D0 DrawYuffieThroughWeapon
 * WHAT IT DOES: Moves and draws a weapon of Yuffie that flies through the target and on.
 * HOW: The weapon keeps its speed. It spins about its own axis, with the model laid flat by a quarter turn, and is turned from its own axis to the
 *      direction of the throw. From frame 22 on it fades, and the task ends on frame 30. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
 */
void DrawYuffieThroughWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = weapon->valueC;
    turn.vz = -QUARTER_TURN;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&yuffie_throw_model_axis, &yuffie_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 0;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = yuffie_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 22) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 22) * 512;
    }
    SetFarColor(0, 0, 0);
    yuffie_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, yuffie_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        weapon->valueC += weapon->stepC;
        weapon->frame++;
    }
}

/*
 * @routine m_wpyu 801B0A24 DrawYuffieReturnWeapon
 * WHAT IT DOES: Moves and draws a weapon of Yuffie that flies out and back again.
 * HOW: Flies out for 12 frames, far behind the target, and the same way back for 12. Then the task ends. It spins about its own axis, with the model
 *      laid flat by a quarter turn. The sound of a hit is also played on frame 6. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
 */
void DrawYuffieReturnWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = weapon->valueC;
    turn.vz = -QUARTER_TURN;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&yuffie_throw_model_axis, &yuffie_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 0;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = yuffie_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    SetFarColor(0, 0, 0);
    yuffie_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, yuffie_packet_pointer);
    if (weapon->frame >= 24) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 12) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
            weapon->valueC += weapon->stepC;
        } else if (weapon->frame < 24) {
            weapon->place.vx -= weapon->step.vx;
            weapon->place.vy -= weapon->step.vy;
            weapon->place.vz -= weapon->step.vz;
            weapon->valueC += weapon->stepC;
        }
        if (weapon->frame == 6) {
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&yuffie_throw_target_place), 345);
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpyu 801B0CD0 DrawYuffieSwarmWeapon
 * WHAT IT DOES: Moves and draws the weapon of Yuffie that vanishes after the throw.
 * HOW: The weapon spins about its own axis and keeps its speed. It is turned from its own axis to the direction of the throw. From frame 2 on it
 *      fades, and the task ends on frame 4. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
 */
void DrawYuffieSwarmWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = weapon->valueC;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&yuffie_throw_model_axis, &yuffie_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 0;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = yuffie_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 2) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 2) * 512;
    }
    SetFarColor(0, 0, 0);
    yuffie_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, yuffie_packet_pointer);
    if (weapon->frame >= 4) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        weapon->valueC += weapon->stepC;
        weapon->frame++;
    }
}

/*
 * @routine m_wpyu 801B0F20 DrawYuffieSwarmBlade
 * WHAT IT DOES: Moves and draws one of the seven blades that strike the target.
 * HOW: The blade fades in while it flies for 4 frames, then sticks where it is. It fades out in the last 4 frames of its life. It is turned from its
 *      own axis to the direction of the throw. A sound is played on frame 4. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the blade, valueC is its spin and target the frame it ends in. Exit: the packet pointer moves on.
 */
void DrawYuffieSwarmBlade(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = weapon->valueC;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&yuffie_throw_model_axis, &yuffie_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 0;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = yuffie_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame < 4) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = FADE_FULL - weapon->frame * 0x400;
    } else if (weapon->frame >= LIFE(weapon) - 4) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - (LIFE(weapon) - 4)) * 0x400;
    }
    SetFarColor(0, 0, 0);
    yuffie_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, yuffie_packet_pointer);
    if (weapon->frame >= LIFE(weapon)) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 4) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
            weapon->valueC += weapon->stepC;
        }
        if (weapon->frame == 4) {
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&yuffie_throw_target_place), 345);
        }
        weapon->frame++;
    }
}
