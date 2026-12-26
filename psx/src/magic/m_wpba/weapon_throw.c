/* A weapon of Barret that is thrown: point first, or tumbling. */
#include "weapon_throw.h"

extern VECTOR barret_model_axis;
extern void *barret_packet_pointer;
extern MovingEffectTask *barret_packet_task;
extern s32 barret_throw_target_mask;
extern s32 barret_throw_target;
extern s32 barret_throw_thrower;
extern SVECTOR barret_throw_target_place;
extern SVECTOR barret_throw_start_place;
extern VECTOR barret_throw_facing;
extern VECTOR barret_throw_direction;
extern s32 *barret_throw_model;
extern s32 barret_throw_motion;
extern SVECTOR barret_throw_last_place;

extern void BarretThrowPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_wpba 801B07D8 DrawBarretPointedWeapon
 * WHAT IT DOES: Moves and draws an arm of Barret that flies point first in a bow and bounces off the target.
 * HOW: For 12 frames its height follows half a sine wave, higher the more the target stands to the side of the thrower. After that it goes on past
 *      the target and is driven upwards by 60 to 89 a frame. It is turned along the way it went since the last frame. From frame 24 on it fades.
 *      While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on, the weapon's place is kept.
 */
void DrawBarretPointedWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 rise;
    s32 factor;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    if (weapon->frame < 12) {
        angle = AngleBetweenVectors(&barret_throw_facing, &barret_throw_direction, &axis);
        factor = angle / 190 + 1;
        rise = (rsin(BOW(weapon)) * -400 >> 12) * factor;
    } else {
        rise = BOW(weapon);
    }
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy + rise;
    matrix.t[2] = weapon->place.vz;
    way.vx = matrix.t[0] - barret_throw_last_place.vx;
    way.vy = matrix.t[1] - barret_throw_last_place.vy;
    way.vz = matrix.t[2] - barret_throw_last_place.vz;
    VectorNormal(&way, &way);
    angle = AngleBetweenVectors(&barret_model_axis, &way, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    if (!battle_paused) {
        barret_throw_last_place.vx = matrix.t[0];
        barret_throw_last_place.vy = matrix.t[1];
        barret_throw_last_place.vz = matrix.t[2];
    }
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 80;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = barret_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 24) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 24) * 682;
    }
    SetFarColor(0, 0, 0);
    barret_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, barret_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        BOW(weapon) += BOW_STEP(weapon);
        if (weapon->frame == 12) {
            BOW(weapon) = 0;
            BOW_STEP(weapon) = -(rand() % 30 + 60);
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpba 801B0BA0 DrawBarretTumblingWeapon
 * WHAT IT DOES: Moves and draws a gun of Barret that tumbles in a bow to the target and on past it.
 * HOW: Its height follows a sine wave, higher the more the target stands to the side of the thrower. The wave starts again at frame 18, so the weapon
 *      makes a second bow behind the target. From frame 24 on it fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC and valueD are its turns about x and z. Exit: the packet pointer moves on.
 */
void DrawBarretTumblingWeapon(void)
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
    angle = AngleBetweenVectors(&barret_throw_facing, &barret_throw_direction, &axis);
    factor = angle / 190 + 1;
    rise = (rsin(BOW(weapon)) * -600 >> 12) * factor;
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
    way.vz = 80;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = barret_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 24) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 24) * 682;
    }
    SetFarColor(0, 0, 0);
    barret_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, barret_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        BOW(weapon) += BOW_STEP(weapon);
        if (weapon->frame == 18) {
            BOW(weapon) = 0;
        }
        weapon->valueC += weapon->stepC;
        weapon->valueD += weapon->stepD;
        weapon->frame++;
    }
}

/*
 * @routine m_wpba 801B0E6C RunBarretPointedFlight
 * WHAT IT DOES: Runs the throw of an arm of Barret that flies point first.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 12 frames to the target. The hit shows with its sound
 *      on frame 13. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw, the weapon's place before the first frame.
 */
void RunBarretPointedFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            barret_throw_direction.vx = barret_throw_target_place.vx - barret_throw_start_place.vx;
            barret_throw_direction.vy = barret_throw_target_place.vy - barret_throw_start_place.vy;
            barret_throw_direction.vz = barret_throw_target_place.vz - barret_throw_start_place.vz;
            distance = VectorNormal(&barret_throw_direction, &barret_throw_direction);
            speed = SquareRoot0(distance) / 12;
            weapon = &effect_tasks[StartEffectTask(DrawBarretPointedWeapon)];
            weapon->place = barret_throw_start_place;
            weapon->step.vx = speed * barret_throw_direction.vx >> 12;
            weapon->step.vy = speed * barret_throw_direction.vy >> 12;
            weapon->step.vz = speed * barret_throw_direction.vz >> 12;
            BOW(weapon) = BOW_STEP(weapon) = 170;
            barret_throw_last_place.vx = weapon->place.vx - weapon->step.vx;
            barret_throw_last_place.vy = weapon->place.vy - weapon->step.vy;
            barret_throw_last_place.vz = weapon->place.vz - weapon->step.vz;
        }
        if (throw->frame == 13) {
            ShowTargetHit(barret_throw_target);
            PlayEffectSound(32, GetSoundPan(&barret_throw_target_place), 484);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpba 801B10B0 RunBarretTumblingFlight
 * WHAT IT DOES: Runs the throw of a gun of Barret that tumbles through the air.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 18 frames to the target and gets a random spin about
 *      two axes. The hit shows with its sound on frame 18. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunBarretTumblingFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            barret_throw_direction.vx = barret_throw_target_place.vx - barret_throw_start_place.vx;
            barret_throw_direction.vy = barret_throw_target_place.vy - barret_throw_start_place.vy;
            barret_throw_direction.vz = barret_throw_target_place.vz - barret_throw_start_place.vz;
            distance = VectorNormal(&barret_throw_direction, &barret_throw_direction);
            speed = SquareRoot0(distance) / 18;
            weapon = &effect_tasks[StartEffectTask(DrawBarretTumblingWeapon)];
            weapon->place = barret_throw_start_place;
            weapon->step.vx = speed * barret_throw_direction.vx >> 12;
            weapon->step.vy = speed * barret_throw_direction.vy >> 12;
            weapon->step.vz = speed * barret_throw_direction.vz >> 12;
            BOW(weapon) = BOW_STEP(weapon) = 113;
            weapon->valueC = weapon->stepC = rand() % 200 + 180;
            weapon->valueD = weapon->stepD = rand() % 150 + 160;
        }
        if (throw->frame == 18) {
            ShowTargetHit(barret_throw_target);
            PlayEffectSound(32, GetSoundPan(&barret_throw_target_place), 484);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpba 801B133C BeginBarretWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Motion 0 is the first way to fly, motion 1 the second. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginBarretWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(barret_throw_target, battleModels[barret_throw_target].centerPart, &barret_throw_target_place);
    GetActorBonePosition(barret_throw_thrower, battleModels[barret_throw_thrower].centerPart, &barret_throw_start_place);
    barret_throw_start_place.pad = ACTOR_BODIES[barret_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = barret_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &barret_model_axis, &barret_throw_facing);
    switch (barret_throw_motion) {
    case 0:
        task = &effect_tasks[StartEffectTask(RunBarretPointedFlight)];
        break;
    case 1:
        task = &effect_tasks[StartEffectTask(RunBarretTumblingFlight)];
        break;
    }
    task->target = 0;
}

/*
 * @routine m_wpba 801B14D8 StartBarretWeaponThrow
 * WHAT IT DOES: Starts the throw of the weapon that is chosen.
 * HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
 *      begins the flight.
 * Entry: the mask of the targets, the actor that throws. Exit: both are kept.
 */
void StartBarretWeaponThrow(s32 targets, s32 thrower)
{
    s32 count;
    s32 i;

    barret_packet_task = &effect_tasks[StartEffectTask(BarretThrowPacketBufferTask)];
    barret_throw_target_mask = targets;
    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                barret_throw_target = i;
            }
        }
    }
    barret_throw_thrower = thrower;
    StartEffectTask(BeginBarretWeaponFlight);
}
