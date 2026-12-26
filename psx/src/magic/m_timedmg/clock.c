/* The clock over the disc: turning rings of lights and the two hands. */
#include "time_damage.h"

/*
 * @routine m_timedmg 801B0F74 DrawTimeDamageLightRing
 * WHAT IT DOES: Draws one ring of sixteen lights and turns it.
 * HOW: The ring is wavy and turns about all three axes in a space of its own in front of the camera. Each light is projected from there, and drawn
 *      at that place without a turn, moved to the disc's middle. The ring opens and lights up in ten frames, stays for 25, and flies apart
 *      in ten while the lights go out. It stops turning before that.
 * Entry: nothing; the running task holds the three angles. Exit: the packet pointer moves on.
 */
void DrawTimeDamageLightRing(void)
{
    s32 middleX;
    s32 middleY;
    s32 cue;
    s32 flag;
    MovingEffectTask *task;
    SVECTOR *point;
    MATRIX *ring;
    DVECTOR *screen;
    MATRIX *light;
    s32 time;
    s32 radius;
    s32 i;

    point = (SVECTOR *)0x1F800008;
    ring = (MATRIX *)(point + 1);
    screen = (DVECTOR *)(ring + 1);
    light = (MATRIX *)(screen + 1);
    task = &effect_tasks[current_effect_task];
    time = task->frame;
    if (time < 10) {
        time_damage_light_request.colour.r = time_damage_light_request.colour.g = time_damage_light_request.colour.b = time * 128 / 10;
        radius = time * 1000 / 10;
    } else {
        time -= 10;
        if (time < 25) {
            time_damage_light_request.colour.r = time_damage_light_request.colour.g = time_damage_light_request.colour.b = 128;
            radius = 1000;
        } else {
            time -= 25;
            if (time < 10) {
                time_damage_light_request.colour.r = time_damage_light_request.colour.g = time_damage_light_request.colour.b = time * -128 / 10 + 128;
                radius = time * 4000 / 10 + 1000;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    ReadGeomOffset(&middleX, &middleY);
    RotMatrixYXZ(&task->step, ring);
    ring->t[0] = 0;
    ring->t[1] = 0;
    ring->t[2] = ReadGeomScreen() * 5;
    for (i = 0; i < 16; i++) {
        SetRotMatrix(ring);
        SetTransMatrix(ring);
        point->vx = rsin(i << 8) * radius >> 12;
        point->vy = rsin(i << 10) * radius >> 15;
        point->vz = rcos(i << 8) * radius >> 12;
        RotTransPers(point, screen, &cue, &flag);
        light->t[0] = screen->vx - middleX + (time_damage_centre.vx - middleX) * 5;
        light->t[1] = screen->vy - middleY + (time_damage_centre.vy - middleY) * 5;
        light->t[2] = ring->t[2];
        SetRotMatrix(&time_damage_light_matrix);
        SetTransMatrix(light);
        time_damage_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&time_damage_light_request, OVERLAY_ORDER, 0, time_damage_packet);
    }
    if (!battle_paused) {
        if (task->frame < 35) {
            task->step.vx += 16;
            task->step.vy += 192;
            task->step.vz += 64;
        }
        task->frame++;
    }
}

/*
 * @routine m_timedmg 801B128C DrawTimeDamageClockHands
 * WHAT IT DOES: Draws the two hands of the clock.
 * HOW: One sprite with two sizes. The long hand makes a sixteenth of a turn in each frame, the short one goes twelve times as slowly. They come out
 *      of nothing in ten frames, are solid for 25 and fade in ten.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawTimeDamageClockHands(void)
{
    s32 middleX;
    s32 middleY;
    ShownEffectTask *task;
    MATRIX *matrix;
    SVECTOR *turn;
    s32 time;

    matrix = (MATRIX *)0x1F800000;
    turn = (SVECTOR *)(matrix + 1);
    task = RUNNING_TASK;
    time = task->frame;
    if (time < 10) {
        time_damage_hand_request.colour.cd = 46;
        time_damage_hand_request.colour.r = time_damage_hand_request.colour.g = time_damage_hand_request.colour.b = time * 128 / 10;
    } else {
        time -= 10;
        if (time < 25) {
            setSpriteColour(time_damage_hand_request, 0x2C808080);
        } else {
            time -= 25;
            if (time < 10) {
                time_damage_hand_request.colour.cd = 46;
                time_damage_hand_request.colour.r = time_damage_hand_request.colour.g = time_damage_hand_request.colour.b = time * -128 / 10 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    ReadGeomOffset(&middleX, &middleY);
    turn->vx = 0;
    turn->vy = 0;
    turn->vz = task->frame * 256;
    RotMatrixYXZ(turn, matrix);
    ScaleMatrix(matrix, &time_damage_long_hand_scale);
    matrix->t[0] = (time_damage_centre.vx - middleX) * 4;
    matrix->t[1] = (time_damage_centre.vy - middleY) * 4;
    matrix->t[2] = ReadGeomScreen() * 4;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    time_damage_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&time_damage_hand_request, &battle_frame->behind, 0, time_damage_packet);
    turn->vz = turn->vz / 12;
    RotMatrixYXZ(turn, matrix);
    ScaleMatrix(matrix, &time_damage_hour_hand_scale);
    SetRotMatrix(matrix);
    time_damage_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&time_damage_hand_request, &battle_frame->behind, 0, time_damage_packet);
    if (!battle_paused) {
        task->frame++;
    }
}
