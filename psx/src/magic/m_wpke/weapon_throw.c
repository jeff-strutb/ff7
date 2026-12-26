/* The weapons of Cait Sith when they are thrown. */
#include "../m_wpba/weapon_throw.h"

extern void *cait_sith_packet_pointer;
extern s32 cait_sith_throw_target;
extern SVECTOR cait_sith_throw_target_place;
extern SVECTOR cait_sith_throw_start_place;
extern VECTOR cait_sith_throw_facing;
extern VECTOR cait_sith_throw_direction;
extern s32 *cait_sith_throw_model;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);

/*
 * @routine m_wpke 801B0744 DrawCaitSithThrownWeapon
 * WHAT IT DOES: Moves and draws the thrown weapon of Cait Sith, which tumbles in a bow to the target and on past it.
 * HOW: Its height follows a sine wave, higher the more the target stands to the side of the thrower. The wave starts again at frame 20, so the weapon
 *      makes a second bow behind the target. From frame 26 on it fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC and valueD are its turns about x and z. Exit: the packet pointer moves on.
 */
void DrawCaitSithThrownWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;                /* never used; the original keeps room for it */
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 rise;
    s32 factor;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    angle = AngleBetweenVectors(&cait_sith_throw_facing, &cait_sith_throw_direction, &axis);
    factor = angle / 190 + 1;
    rise = (rsin(BOW(weapon)) * -700 >> 12) * factor;
    turn.vx = weapon->valueC;
    turn.vy = 0;
    turn.vz = weapon->valueD;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy + rise;
    matrix.t[2] = weapon->place.vz;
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
    request->model = cait_sith_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 26) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 26) * 1024;
    }
    SetFarColor(0, 0, 0);
    cait_sith_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, cait_sith_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        BOW(weapon) += BOW_STEP(weapon);
        if (weapon->frame == 20) {
            BOW(weapon) = 0;
        }
        weapon->valueC += weapon->stepC;
        weapon->valueD += weapon->stepD;
        weapon->frame++;
    }
}

/*
 * @routine m_wpke 801B09FC RunCaitSithWeaponFlight
 * WHAT IT DOES: Runs the throw of the weapon of Cait Sith.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 20 frames to the target and gets a random spin about
 *      two axes. The hit shows with its sound on frame 21. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunCaitSithWeaponFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            cait_sith_throw_direction.vx = cait_sith_throw_target_place.vx - cait_sith_throw_start_place.vx;
            cait_sith_throw_direction.vy = cait_sith_throw_target_place.vy - cait_sith_throw_start_place.vy;
            cait_sith_throw_direction.vz = cait_sith_throw_target_place.vz - cait_sith_throw_start_place.vz;
            distance = VectorNormal(&cait_sith_throw_direction, &cait_sith_throw_direction);
            speed = SquareRoot0(distance) / 20;
            weapon = &effect_tasks[StartEffectTask(DrawCaitSithThrownWeapon)];
            weapon->place = cait_sith_throw_start_place;
            weapon->step.vx = speed * cait_sith_throw_direction.vx >> 12;
            weapon->step.vy = speed * cait_sith_throw_direction.vy >> 12;
            weapon->step.vz = speed * cait_sith_throw_direction.vz >> 12;
            BOW(weapon) = BOW_STEP(weapon) = 102;
            weapon->valueC = weapon->stepC = rand() % 200 + 180;
            weapon->valueD = weapon->stepD = rand() % 150 + 160;
        }
        if (throw->frame == 21) {
            ShowTargetHit(cait_sith_throw_target);
            PlayEffectSound(32, GetSoundPan(&cait_sith_throw_target_place), 225);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}
