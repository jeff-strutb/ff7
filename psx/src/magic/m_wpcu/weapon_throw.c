/* The weapons of Cloud when they are thrown. */
#include "../m_wpba/weapon_throw.h"

extern VECTOR cloud_model_axis;
extern void *cloud_packet_pointer;
extern s32 cloud_throw_target;
extern SVECTOR cloud_throw_target_place;
extern SVECTOR cloud_throw_start_place;
extern VECTOR cloud_throw_direction;
extern s32 *cloud_throw_model;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_wpcu 801B07B4 DrawCloudThrownWeapon
 * WHAT IT DOES: Moves and draws the thrown weapon of Cloud, which flies straight and point first and sticks in the target.
 * HOW: The weapon is turned from its own long axis to the direction of the throw. It moves for 4 frames and then stands still. From frame 22 on it
 *      fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
 */
void DrawCloudThrownWeapon(void)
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
    angle = AngleBetweenVectors(&cloud_model_axis, &cloud_throw_direction, &axis);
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
    request->model = cloud_throw_model;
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
    cloud_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, cloud_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 4) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpcu 801B0A0C RunCloudWeaponFlight
 * WHAT IT DOES: Runs the throw of the weapon of Cloud.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 4 frames to the target. The hit shows with its sound on
 *      frame 4. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunCloudWeaponFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            cloud_throw_direction.vx = cloud_throw_target_place.vx - cloud_throw_start_place.vx;
            cloud_throw_direction.vy = cloud_throw_target_place.vy - cloud_throw_start_place.vy;
            cloud_throw_direction.vz = cloud_throw_target_place.vz - cloud_throw_start_place.vz;
            distance = VectorNormal(&cloud_throw_direction, &cloud_throw_direction);
            speed = SquareRoot0(distance) / 4;
            weapon = &effect_tasks[StartEffectTask(DrawCloudThrownWeapon)];
            weapon->place = cloud_throw_start_place;
            weapon->step.vx = speed * cloud_throw_direction.vx >> 12;
            weapon->step.vy = speed * cloud_throw_direction.vy >> 12;
            weapon->step.vz = speed * cloud_throw_direction.vz >> 12;
        }
        if (throw->frame == 4) {
            ShowTargetHit(cloud_throw_target);
            PlayEffectSound(32, GetSoundPan(&cloud_throw_target_place), 18);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}
