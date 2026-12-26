/* The weapons of Aerith when they are thrown: straight, or spinning. */
#include "../m_wpba/weapon_throw.h"

#define RISE(weapon) ((weapon)->place.pad)      /* added to its height in each frame after the hit */

extern VECTOR aerith_model_axis;
extern void *aerith_packet_pointer;
extern s32 aerith_throw_target;
extern SVECTOR aerith_throw_target_place;
extern SVECTOR aerith_throw_start_place;
extern VECTOR aerith_throw_direction;
extern s32 *aerith_throw_model;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_wpea 801B0910 DrawAerithStraightWeapon
 * WHAT IT DOES: Moves and draws the thrown weapon of Aerith, which flies straight and point first and sticks in the target.
 * HOW: The weapon is turned from its own long axis to the direction of the throw. It moves for 6 frames and then stands still. From frame 22 on it
 *      fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
 */
void DrawAerithStraightWeapon(void)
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
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&aerith_model_axis, &aerith_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 380;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = aerith_throw_model;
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
    aerith_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, aerith_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 6) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpea 801B0B68 DrawAerithSpinningWeapon
 * WHAT IT DOES: Moves and draws the thrown weapon of Aerith, which spins on its way to the target and bounces off upwards.
 * HOW: The weapon is tilted from its own long axis to the direction of the throw and spins about y. From frame 5 on it also rises, each frame half as
 *      much again as the one before. From frame 6 on it fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
 */
void DrawAerithSpinningWeapon(void)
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
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&aerith_model_axis, &aerith_throw_direction, &axis);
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
    request->model = aerith_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 6) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 6) * 170;
    }
    SetFarColor(0, 0, 0);
    aerith_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, aerith_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        if (weapon->frame >= 5) {
            weapon->place.vy += RISE(weapon);
            RISE(weapon) += RISE(weapon) >> 1;
        }
        weapon->valueC += weapon->stepC;
        weapon->frame++;
    }
}

/*
 * @routine m_wpea 801B0DF8 RunAerithStraightFlight
 * WHAT IT DOES: Runs the throw of the weapon of Aerith.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 6 frames to the target. The hit shows with its sound on
 *      frame 6. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunAerithStraightFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            aerith_throw_direction.vx = aerith_throw_target_place.vx - aerith_throw_start_place.vx;
            aerith_throw_direction.vy = aerith_throw_target_place.vy - aerith_throw_start_place.vy;
            aerith_throw_direction.vz = aerith_throw_target_place.vz - aerith_throw_start_place.vz;
            distance = VectorNormal(&aerith_throw_direction, &aerith_throw_direction);
            speed = SquareRoot0(distance) / 6;
            weapon = &effect_tasks[StartEffectTask(DrawAerithStraightWeapon)];
            weapon->place = aerith_throw_start_place;
            weapon->step.vx = speed * aerith_throw_direction.vx >> 12;
            weapon->step.vy = speed * aerith_throw_direction.vy >> 12;
            weapon->step.vz = speed * aerith_throw_direction.vz >> 12;
        }
        if (throw->frame == 6) {
            ShowTargetHit(aerith_throw_target);
            PlayEffectSound(32, GetSoundPan(&aerith_throw_target_place), 50);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpea 801B0FE4 RunAerithSpinningFlight
 * WHAT IT DOES: Runs the throw of the weapon of Aerith.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 5 frames to the target and spins. The hit shows with
 *      its sound on frame 5. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunAerithSpinningFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            aerith_throw_direction.vx = aerith_throw_target_place.vx - aerith_throw_start_place.vx;
            aerith_throw_direction.vy = aerith_throw_target_place.vy - aerith_throw_start_place.vy;
            aerith_throw_direction.vz = aerith_throw_target_place.vz - aerith_throw_start_place.vz;
            distance = VectorNormal(&aerith_throw_direction, &aerith_throw_direction);
            speed = SquareRoot0(distance) / 5;
            weapon = &effect_tasks[StartEffectTask(DrawAerithSpinningWeapon)];
            weapon->place = aerith_throw_start_place;
            RISE(weapon) = -12;
            weapon->step.vx = speed * aerith_throw_direction.vx >> 12;
            weapon->step.vy = speed * aerith_throw_direction.vy >> 12;
            weapon->step.vz = speed * aerith_throw_direction.vz >> 12;
            weapon->valueC = 0;
            weapon->stepC = 800;
        }
        if (throw->frame == 5) {
            ShowTargetHit(aerith_throw_target);
            PlayEffectSound(32, GetSoundPan(&aerith_throw_target_place), 50);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}
