/* What the summon Neo Bahamut does to its targets: they ride up on the piece of ground, their shadows are taken away, and they fall down
 * again among yellow rays. */
#include "neo_bahamut.h"

#define RIDE_FRAMES 45
#define CLIMB_FRAMES 100
#define HANG_FRAMES 320
#define RAY_RATE 256                    /* rays in each frame, in 256ths */
#define RAY_FRAMES 40
#define FULL_FRAMES 0                   /* frames a yellow ray stays at its full length */

extern SVECTOR *target_ride_place;
extern StreakWork *yellow_ray_work;
extern s32 target_shadows_hidden;
extern u8 kept_display_flags[TARGETS];

/*
 * @routine m_vahamut2 801B6C18 RunNeoBahamutTargetRide
 * WHAT IT DOES: Moves one target through the summon: up with the piece of ground and down again.
 * HOW: For 45 frames it rises 5000, for 100 it climbs 20000. While the piece of ground hangs in the sky and is blown up, the target is on it at
 *      height zero. Then it falls along the slant for up to 40 frames, faster and faster, and is put back at the place it had.
 * Entry: nothing; the running task holds the target's number (state). Exit: the target's place.
 */
void RunNeoBahamutTargetRide(void)
{
    MovingEffectTask *task;
    ActorState *actor;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    actor = &battleModels[task->state];
    if (!battle_paused) {
        if (!task->frame) {
            task->place.vx = actor->x;
            task->place.vy = actor->y;
            task->place.vz = actor->z;
        }
        frame = task->frame;
        if (frame < RIDE_FRAMES) {
            done = (frame << 12) / RIDE_FRAMES;
            actor->y = done * -5000 >> 12;
        } else {
            frame -= RIDE_FRAMES;
            if (frame < CLIMB_FRAMES) {
                done = (frame << 12) / CLIMB_FRAMES;
                actor->y = done * SKY_LEVEL >> 12;
            } else {
                frame -= CLIMB_FRAMES;
                if (frame < HANG_FRAMES) {
                    if (!frame) {
                        actor->y = 0;
                    }
                } else {
                    frame -= HANG_FRAMES;
                    if (frame < 30) {
                    } else {
                        frame -= 30;
                        if (frame < 40) {
                            if (!frame) {
                                task->step.vy = 0;
                                actor->y += SKY_LEVEL;
                            }
                            if (actor->y < 0) {
                                actor->y += task->step.vy;
                                task->step.vy = (task->step.vy * 0xFC0 >> 12) + 60;
                                target_ride_place->vx = SlantNeoBahamutFall(actor->y);
                                target_ride_place->vy = 0;
                                target_ride_place->vz = 0;
                                ApplyMatrixSV(&neo_bahamut_space, target_ride_place, target_ride_place);
                                actor->x = task->place.vx + target_ride_place->vx;
                                actor->z = task->place.vz + target_ride_place->vz;
                            } else {
                                actor->y = 0;
                            }
                        } else {
                            *(SVECTOR *)&actor->x = task->place;
                            task->state = -1;
                            return;
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B6EF4 RunNeoBahamutYellowRay
 * WHAT IT DOES: Draws one yellow ray from the sky.
 * HOW: The place it begins at is projected first, then the ray is laid flat on the screen from that point. It gets longer for five frames and shorter
 *      for five. It is gone at the latest when the last one has been sent out.
 * Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and the frame it began in (state).
 * Exit: the packet pointer moves on.
 */
void RunNeoBahamutYellowRay(void)
{
    MovingEffectTask *task;
    POLY_G3 *triangle;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        yellow_ray_work->scale.vx = task->valueD * done >> 12;
    } else {
        frame -= 5;
        if (frame < FULL_FRAMES) {
            yellow_ray_work->scale.vx = task->valueD;
        } else {
            frame -= FULL_FRAMES;
            if (frame < 5) {
                done = (frame << 12) / 5;
                yellow_ray_work->scale.vx = task->valueD * (0x1000 - done) >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    SetRotMatrix(&neo_bahamut_view);
    SetTransMatrix(&neo_bahamut_view);
    yellow_ray_work->depth = RotTransPers(&task->place, &yellow_ray_work->screen, &yellow_ray_work->cue, &yellow_ray_work->flag);
    RotMatrixYXZ(&task->step, &yellow_ray_work->matrix);
    ReadGeomOffset(&yellow_ray_work->centerX, &yellow_ray_work->centerY);
    yellow_ray_work->matrix.t[0] = yellow_ray_work->screen.vx - yellow_ray_work->centerX;
    yellow_ray_work->matrix.t[1] = yellow_ray_work->screen.vy - yellow_ray_work->centerY;
    yellow_ray_work->matrix.t[2] = ReadGeomScreen();
    yellow_ray_work->scale.vy = yellow_ray_work->scale.vz = 0x1000;
    ScaleMatrix(&yellow_ray_work->matrix, &yellow_ray_work->scale);
    SetRotMatrix(&yellow_ray_work->matrix);
    SetTransMatrix(&yellow_ray_work->matrix);
    triangle = ProjectNeoBahamutRay();
    setColour0(triangle, 0x32808080);
    setColour1(triangle, setColour2(triangle, 0x32208080));
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH - 2], triangle);
    if (!battle_paused) {
        task->frame++;
        if (task->frame + task->state >= RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B712C StartNeoBahamutYellowRays
 * WHAT IT DOES: Sends yellow rays down from the sky for 40 frames.
 * HOW: One in each frame, from the place where everything falls from, each with a random slant and length.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutYellowRays(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ray;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * RAY_RATE & 0xFF) + RAY_RATE;
        while (due >= 256) {
            ray = &effect_tasks[StartEffectTask(RunNeoBahamutYellowRay)];
            ray->state = task->frame;
            ray->place.vx = -5000;
            ray->place.vy = SKY_LEVEL;
            ray->place.vz = 0;
            ray->step.vx = ray->step.vy = 0;
            ray->step.vz = rand() % 0x800 - 0x200;
            ray->valueD = rand() % 0x1000 + 0x800;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B7254 ToggleNeoBahamutTargetShadows
 * WHAT IT DOES: Takes the targets' shadows away; when it is called again, gives them back.
 * HOW: Keeps the display flags of every target while the shadows are gone.
 * Entry: nothing. Exit: target_shadows_hidden tells which of the two comes next.
 */
void ToggleNeoBahamutTargetShadows(void)
{
    s32 i;

    if (!target_shadows_hidden) {
        for (i = 0; i < TARGETS; i++) {
            if (neo_bahamut_targets >> i & 1) {
                kept_display_flags[i] = DISPLAY_FLAGS(i);
                DISPLAY_FLAGS(i) |= NO_SHADOW;
            }
        }
    } else {
        for (i = 0; i < TARGETS; i++) {
            if (neo_bahamut_targets >> i & 1) {
                DISPLAY_FLAGS(i) = kept_display_flags[i];
            }
        }
    }
    target_shadows_hidden ^= 1;
}
