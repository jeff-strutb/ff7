/* The weapons of Vincent when they are thrown. */
#include "../m_wpba/weapon_throw.h"

extern VECTOR vincent_model_axis;
extern void *vincent_packet_pointer;
extern s32 vincent_throw_target;
extern s32 vincent_throw_thrower;
extern SVECTOR vincent_throw_target_place;
extern SVECTOR vincent_throw_start_place;
extern VECTOR vincent_throw_facing;
extern VECTOR vincent_throw_direction;
extern s32 *vincent_throw_model;
extern s32 vincent_throw_motion;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);

/*
 * @routine m_wpbi 801B0744 DrawVincentThrownWeapon
 * WHAT IT DOES: Moves and draws the thrown weapon of Vincent, which tumbles in a bow to the target and on past it.
 * HOW: Its height follows a sine wave, higher the more the target stands to the side of the thrower. The wave starts again at frame 16, so the weapon
 *      makes a second bow behind the target. From frame 22 on it fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon, valueC and valueD are its turns about x and z. Exit: the packet pointer moves on.
 */
void DrawVincentThrownWeapon(void)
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
    angle = AngleBetweenVectors(&vincent_throw_facing, &vincent_throw_direction, &axis);
    factor = angle / 190 + 1;
    rise = (rsin(BOW(weapon)) * -500 >> 12) * factor;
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
    request->model = vincent_throw_model;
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
    vincent_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, vincent_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        BOW(weapon) += BOW_STEP(weapon);
        if (weapon->frame == 16) {
            BOW(weapon) = 0;
        }
        weapon->valueC += weapon->stepC;
        weapon->valueD += weapon->stepD;
        weapon->frame++;
    }
}

/*
 * @routine m_wpbi 801B09F4 RunVincentWeaponFlight
 * WHAT IT DOES: Runs the throw of the weapon of Vincent.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 16 frames to the target and gets a random spin about
 *      two axes. The hit shows with its sound on frame 17. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunVincentWeaponFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            vincent_throw_direction.vx = vincent_throw_target_place.vx - vincent_throw_start_place.vx;
            vincent_throw_direction.vy = vincent_throw_target_place.vy - vincent_throw_start_place.vy;
            vincent_throw_direction.vz = vincent_throw_target_place.vz - vincent_throw_start_place.vz;
            distance = VectorNormal(&vincent_throw_direction, &vincent_throw_direction);
            speed = SquareRoot0(distance) / 16;
            weapon = &effect_tasks[StartEffectTask(DrawVincentThrownWeapon)];
            weapon->place = vincent_throw_start_place;
            weapon->step.vx = speed * vincent_throw_direction.vx >> 12;
            weapon->step.vy = speed * vincent_throw_direction.vy >> 12;
            weapon->step.vz = speed * vincent_throw_direction.vz >> 12;
            BOW(weapon) = BOW_STEP(weapon) = 128;
            weapon->valueC = weapon->stepC = rand() % 200 + 180;
            weapon->valueD = weapon->stepD = rand() % 150 + 160;
        }
        if (throw->frame == 17) {
            ShowTargetHit(vincent_throw_target);
            PlayEffectSound(32, GetSoundPan(&vincent_throw_target_place), 274);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpbi 801B0C60 BeginVincentWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Motion 0 is the only one there is. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginVincentWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(vincent_throw_target, battleModels[vincent_throw_target].centerPart, &vincent_throw_target_place);
    GetActorBonePosition(vincent_throw_thrower, battleModels[vincent_throw_thrower].centerPart, &vincent_throw_start_place);
    vincent_throw_start_place.pad = ACTOR_BODIES[vincent_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = vincent_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &vincent_model_axis, &vincent_throw_facing);
    if (vincent_throw_motion == 0) {
        task = &effect_tasks[StartEffectTask(RunVincentWeaponFlight)];
    }
    task->target = 0;
}
