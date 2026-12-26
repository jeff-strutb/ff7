/* The two glows of Omnislash at Cloud, with their rays: one as he gathers his strength, one before the leap. */
#include "omnislash.h"

extern ModelDrawRequest omnislash_glow_ray_request;
extern VECTOR omnislash_glow_ray_scale;
extern SVECTOR omnislash_glow_ray_turn;
extern ModelDrawRequest omnislash_leap_ray_request;
extern VECTOR omnislash_leap_ray_scale;
extern SVECTOR omnislash_leap_ray_turn;
extern ModelDrawRequest omnislash_glow_request;
extern s32 omnislash_glow_count;
extern ModelDrawRequest omnislash_leap_glow_request;
extern s16 omnislash_leap_glow_fade;

/*
 * @routine m_bushin2 801B060C DrawOmnislashGlowRay
 * WHAT IT DOES: Draws one ray of the first glow.
 * HOW: The ray lies flat to the screen at a random turn. Its length grows and shrinks again with half a sine wave over 8 frames.
 * Entry: nothing; the running task has the place and the turn. Exit: the packet pointer.
 */
void DrawOmnislashGlowRay(void)
{
    MovingEffectTask *ray;
    MATRIX matrix;
    MATRIX unused;
    s32 flag;

    ray = RUNNING_PART;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&ray->place, (VECTOR *)matrix.t, &flag);
    omnislash_glow_ray_turn.vz = ray->valueC;
    RotMatrixYXZ(&omnislash_glow_ray_turn, &matrix);
    omnislash_glow_ray_scale.vx = rsin(ray->frame * 256) * 0x7F00 >> 12;
    ScaleMatrix(&matrix, &omnislash_glow_ray_scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&omnislash_glow_ray_request, omnislash_packet_pointer);
    if (!battle_paused) {
        ray->frame++;
        if (ray->frame == 8) {
            ray->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B0740 DrawOmnislashLeapRay
 * WHAT IT DOES: Draws one ray of the second glow.
 * HOW: As a ray of the first one, but with a width of its own; it turns by 96 a frame and is brightest in the middle of its 8 frames.
 * Entry: nothing; the running task has the place, the turn and the width. Exit: the packet pointer.
 */
void DrawOmnislashLeapRay(void)
{
    MovingEffectTask *ray;
    MATRIX matrix;
    MATRIX unused;
    s32 flag;

    ray = RUNNING_PART;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&ray->place, (VECTOR *)matrix.t, &flag);
    omnislash_leap_ray_turn.vz = ray->valueC;
    RotMatrixYXZ(&omnislash_leap_ray_turn, &matrix);
    omnislash_leap_ray_scale.vx = rsin(ray->frame * 256) * 0x7F00 >> 12;
    omnislash_leap_ray_scale.vy = ray->valueD;
    ScaleMatrix(&matrix, &omnislash_leap_ray_scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    omnislash_leap_ray_request.fade = 0x1000 - (rsin(ray->frame * 256) << 12 >> 12);
    DRAW_MODEL(&omnislash_leap_ray_request, omnislash_packet_pointer);
    if (!battle_paused) {
        ray->valueC += 96;
        ray->frame++;
        if (ray->frame == 8) {
            ray->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B0D34 DrawOmnislashGlow
 * WHAT IT DOES: Draws the first glow above Cloud when he gathers his strength.
 * HOW: The glow stands 700 units above a part of his body and faces the camera, drawn 200 units off. It shrinks to three quarters in each of the
 *      first 10 frames; the next 18 frames each start a ray at it. From frame 32 on it shrinks by an eighth per frame, and the task ends after 40.
 * Entry: nothing; the running task has the size. Exit: the packet pointer.
 */
void DrawOmnislashGlow(void)
{
    MATRIX unused[2];
    SVECTOR place;
    MovingEffectTask *glow;
    MovingEffectTask *ray;

    glow = RUNNING_PART;
    GetActorBonePosition(omnislash_actor, battleModels[omnislash_actor].attachPart6, &place);
    place.vy -= 700;
    PlaceScaledBillboard(&place, glow->valueD, 200);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&omnislash_glow_request, omnislash_packet_pointer);
    if (!battle_paused) {
        if (glow->frame < 10) {
            glow->valueD = glow->valueD * 192 / 256;
            omnislash_glow_count++;
        } else if (glow->frame < 28) {
            ray = START_PART(DrawOmnislashGlowRay);
            ray->place.vx = place.vx;
            ray->place.vy = place.vy;
            ray->place.vz = place.vz;
            ray->valueC = rand() % 0x1000;
        }
        if (glow->frame >= 32) {
            glow->valueD = glow->valueD * 224 / 256;
        }
        glow->frame++;
        if (glow->frame == 40) {
            glow->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B1D2C DrawOmnislashLeapGlow
 * WHAT IT DOES: Draws the second glow, in front of Cloud before the leap.
 * HOW: The glow stands 500 units to one side of a part of his body, by the way he faces, and 700 below it. It grows for 10 frames, less in each; the
 *      first 28 frames each start a ray at it. From frame 32 on it grows fast and fades to black, and the task ends after 40.
 * Entry: nothing; the running task has the size. Exit: the packet pointer.
 */
void DrawOmnislashLeapGlow(void)
{
    MATRIX unused[2];
    SVECTOR place;
    MovingEffectTask *glow;
    MovingEffectTask *ray;
    s16 amount;

    glow = RUNNING_PART;
    GetActorBonePosition(omnislash_actor, battleModels[omnislash_actor].attachPart6, &place);
    amount = battleModels[omnislash_actor].turnY;
    place.vz += amount == 0 ? 500 : -500;
    place.vy += 700;
    PlaceScaledBillboard(&place, glow->valueD, 200);
    SetFarColor(0, 0, 0);
    omnislash_leap_glow_request.fade = omnislash_leap_glow_fade;
    DRAW_MODEL(&omnislash_leap_glow_request, omnislash_packet_pointer);
    if (!battle_paused) {
        if (glow->frame < 10) {
            amount = 10 - glow->frame;
            glow->valueD += amount * 20;
        }
        if (glow->frame < 28) {
            ray = START_PART(DrawOmnislashLeapRay);
            ray->place.vx = place.vx;
            ray->place.vy = place.vy;
            ray->place.vz = place.vz;
            ray->valueC = rand() % 0x1000;
            ray->valueD = rand() % 0x1000 + 0x2000;
        }
        if (glow->frame >= 32) {
            amount = 40 - glow->frame;
            glow->valueD += amount * 200;
            omnislash_leap_glow_fade += 0x200;
        }
        glow->frame++;
        if (glow->frame == 40) {
            glow->state = -1;
        }
    }
}
