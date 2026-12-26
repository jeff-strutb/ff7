/* The lights that show where Kjata will stand: the glow and the bursts on the ground, the lights that jump to the summon's
 * place and their trail, the circles there with their rays, and the glints. */
#include "kjata.h"

extern SpriteAnimation *trail_light_pictures[16];
extern ModelDrawRequest ground_glow_request;
extern ScaledModelWork *ground_glow_work;
extern ModelDrawRequest ground_burst_request;
extern ScaledModelWork *ground_burst_work;
extern s32 next_trail_light;
extern TrailWork *trail_light_work;
extern SpriteFrameRequest jumping_light_sprite;
extern WayWork *jumping_light_work;
extern ModelDrawRequest circle_rings_request;
extern ModelDrawRequest circle_still_request;
extern MATRIX circle_ring_place;
extern MATRIX circle_other_ring_place;
extern MATRIX circle_still_place;
extern ScaledModelWork *circle_work;
extern ModelDrawRequest circle_ray_request;
extern ScaledModelWork *circle_ray_work;
extern ModelDrawRequest glint_request;
extern TrailLight trail_lights[TRAIL_LIGHTS];
extern s32 circle_size;

/*
 * @routine m_kujata 801B6034 RunKjataGroundGlow
 * WHAT IT DOES: Shows the glow on the ground in the middle: it comes in ten frames, stays for twenty and fades in ten.
 * HOW: It turns all the time. The size has a last phase that lasts no frames, with a division by its length of 0; it is
 *      never reached.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataGroundGlow(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 10) {
        done = (frame << 12) / 10;
        ground_glow_request.fade = 0x1000 - done;
    } else {
        frame -= 10;
        if (frame < 20) {
            ground_glow_request.fade = 0;
        } else {
            frame -= 20;
            if (frame < 10) {
                done = (frame << 12) / 10;
                ground_glow_request.fade = done;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    frame = task->frame;
    if (frame < 10) {
        done = (frame << 12) / 10;
        size = done * 0x1200 >> 12;
    } else {
        frame -= 10;
        if (frame < 30) {
            size = 0x1200;
        } else {
            frame -= 30;
            if (frame < 0) {
                done = (frame << 12) / 0;
                size = (done * -0x1200 >> 12) + 0x1200;
            }
        }
    }
    RotMatrixYXZ((SVECTOR *)&task->stepX, &ground_glow_work->matrix);
    ground_glow_work->matrix.t[0] = task->place.vx;
    ground_glow_work->matrix.t[1] = task->place.vy;
    ground_glow_work->matrix.t[2] = task->place.vz;
    ground_glow_work->scale.vx = ground_glow_work->scale.vy = ground_glow_work->scale.vz = size;
    ScaleMatrix(&ground_glow_work->matrix, &ground_glow_work->scale);
    CompMatrix(&summon_view, &ground_glow_work->matrix, &ground_glow_work->matrix);
    SetRotMatrix(&ground_glow_work->matrix);
    SetTransMatrix(&ground_glow_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&ground_glow_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->stepY += 80;
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B62C0 RunKjataGroundBurst
 * WHAT IT DOES: Shows one burst of light on the ground: it comes, stays and fades in five frames each and grows all the time.
 * HOW: It is wider than high. The arms for phases of no frames are never reached.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataGroundBurst(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 wide;
    s32 high;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        ground_burst_request.fade = 0x1000 - done;
    } else {
        frame -= 5;
        if (frame < 5) {
            ground_burst_request.fade = 0;
        } else {
            frame -= 5;
            if (frame < 5) {
                done = (frame << 12) / 5;
                ground_burst_request.fade = done;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    frame = task->frame;
    if (frame < 15) {
        done = (frame << 12) / 15;
        wide = done << 13 >> 12;
        high = done * 0x1800 >> 12;
    } else {
        frame -= 15;
        if (frame < 0) {
            wide = 0x2000;
            high = 0x1800;
        } else if (frame < 0) {
            done = (frame << 12) / 0;
            wide = (done * -0x2000 >> 12) + 0x2000;
            high = (done * -0x1800 >> 12) + 0x1800;
        }
    }
    RotMatrixYXZ((SVECTOR *)&task->stepX, &ground_burst_work->matrix);
    ground_burst_work->matrix.t[0] = task->place.vx;
    ground_burst_work->matrix.t[1] = task->place.vy;
    ground_burst_work->matrix.t[2] = task->place.vz;
    ground_burst_work->scale.vx = ground_burst_work->scale.vz = wide;
    ground_burst_work->scale.vy = high;
    ScaleMatrix(&ground_burst_work->matrix, &ground_burst_work->scale);
    CompMatrix(&summon_view, &ground_burst_work->matrix, &ground_burst_work->matrix);
    SetRotMatrix(&ground_burst_work->matrix);
    SetTransMatrix(&ground_burst_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&ground_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->stepY += 80;
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B6500 StartKjataGroundBursts
 * WHAT IT DOES: Starts the bursts on the ground, one in every second of thirty frames, at places round the middle by chance.
 * HOW: Fifteen bursts in all, each on the ground at any angle and 1000 to 1499 away from the middle. Nothing happens
 *      while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataGroundBursts(void)
{
    ShownEffectTask *task;
    ShownEffectTask *burst;
    s32 angle;
    s32 distance;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    if (!(task->frame % 2)) {
        burst = START_TASK(RunKjataGroundBurst);
        angle = rand() & 0xFFF;
        distance = rand() % 500 + 1000;
        burst->place.vx = distance * rsin(angle) >> 12;
        burst->place.vy = 0;
        burst->place.vz = distance * rcos(angle) >> 12;
        burst->stepX = burst->stepY = burst->stepZ = 0;
    }
    task->frame++;
    if (task->frame >= 30) {
        task->stepY += 64;
        task->state = -1;
    }
}

/*
 * @routine m_kujata 801B6644 ClearKjataTrailLights
 * WHAT IT DOES: Empties the trail of lights.
 * HOW: Marks all 160 places of the list as free.
 * Entry: nothing. Exit: nothing.
 */
void ClearKjataTrailLights(void)
{
    s32 i;

    for (i = 0; i < TRAIL_LIGHTS; i++) {
        trail_lights[i].active = 0;
    }
}

/*
 * @routine m_kujata 801B666C AddKjataTrailLight
 * WHAT IT DOES: Leaves a light at a place.
 * HOW: The lights go round in a table, so the oldest one is written over.
 * Entry: the place. Exit: the light's record.
 */
TrailLight *AddKjataTrailLight(SVECTOR *place)
{
    TrailLight *light;

    light = &trail_lights[next_trail_light];
    next_trail_light++;
    next_trail_light %= TRAIL_LIGHTS;
    light->active = 1;
    light->frame = 0;
    light->place = *place;
    return light;
}

/*
 * @routine m_kujata 801B66F8 RunKjataTrailLights
 * WHAT IT DOES: Draws the trail of lights, which rise and go out after sixteen frames.
 * HOW: Goes through the 160 places of the list. Each light that is there is drawn facing the camera at two and a half
 *      times its size, with the picture a table gives for its age, and goes up by 50 a frame. They stay as they are
 *      while the battle is paused.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends once no light is left.
 */
void RunKjataTrailLights(void)
{
    ShownEffectTask *task;
    TrailLight *light;
    s32 i;
    s32 shown;

    task = RUNNING_TASK;
    trail_light_work->matrix.m[0][0] = trail_light_work->matrix.m[1][1] = trail_light_work->matrix.m[2][2] = 0x2800;
    trail_light_work->matrix.m[0][1] = trail_light_work->matrix.m[0][2] = trail_light_work->matrix.m[1][0] = trail_light_work->matrix.m[1][2] =
        trail_light_work->matrix.m[2][0] = trail_light_work->matrix.m[2][1] = 0;
    trail_light_work->sprite.colour = 0x2E808080;
    trail_light_work->sprite.frame = 0;
    shown = 0;
    light = trail_lights;
    for (i = 0; i < TRAIL_LIGHTS; i++) {
        if (light->active) {
            SetRotMatrix(&summon_view);
            SetTransMatrix(&summon_view);
            RotTrans(&light->place, (VECTOR *)trail_light_work->matrix.t, &trail_light_work->flag);
            SetRotMatrix(&trail_light_work->matrix);
            SetTransMatrix(&trail_light_work->matrix);
            trail_light_work->sprite.animation = trail_light_pictures[light->frame];
            battle_packet_pointer = DrawEffectSpriteFrame(&trail_light_work->sprite, battle_frame->depths, 12, battle_packet_pointer);
            if (!battle_paused) {
                light->frame++;
                if (light->frame >= 16) {
                    light->active = 0;
                }
                light->place.vy -= 50;
            }
            shown++;
        }
        light++;
    }
    if (!shown) {
        task->state = -1;
    }
}

/*
 * @routine m_kujata 801B68C4 RunKjataJumpingLight
 * WHAT IT DOES: Moves one light in three jumps from the middle to the summon's place.
 * HOW: A jump takes ten frames, then the light lies on the ground for two. At the start of each one the direction turns
 *      towards the summon: by none of the way for the first, half of it for the second and all of it for the last. The
 *      light leaves a trail.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends after the third jump.
 */
void RunKjataJumpingLight(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 part;
    s32 distance;

    task = RUNNING_TASK;
    if (!battle_paused) {
        frame = task->frame % 12;
        if (!frame) {
            if (task->state >= 3) {
                task->state = -1;
                return;
            }
            part = (task->state << 12) / 2;
            jumping_light_work->apart.vx = -task->place.vx;
            jumping_light_work->apart.vy = 0;
            jumping_light_work->apart.vz = CIRCLE_Z - task->place.vz;
            distance = SquareRoot0(VectorNormalS(&jumping_light_work->apart, &jumping_light_work->way));
            distance = distance * (0x2000 - part) >> 12;
            task->stepX = task->stepX * (0x1000 - part) + jumping_light_work->way.vx * part >> 12;
            task->stepY = task->stepY * (0x1000 - part) + jumping_light_work->way.vy * part >> 12;
            task->stepZ = task->stepZ * (0x1000 - part) + jumping_light_work->way.vz * part >> 12;
            part = 0x1000 / (3 - task->state);
            task->stepC = distance * part / 10 >> 12;
            task->valueC = rand() % 1000 + 2000;
            task->state++;
        }
        if (frame < 10) {
            part = (frame << 12) / 10;
            task->place.vx += task->stepX * task->stepC >> 12;
            task->place.vy = -task->valueC * rsin(part / 2) >> 12;
            task->place.vz += task->stepZ * task->stepC >> 12;
        } else {
            task->place.vy = 0;
        }
        AddKjataTrailLight(&task->place);
    }
    PlaceKjataBillboard(&task->place, 0x2800, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&jumping_light_sprite, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B6C18 StartKjataJumpingLights
 * WHAT IT DOES: Starts the jumping lights, one in each of ten frames, in directions by chance.
 * HOW: Each light starts in the middle and gets its direction as the sine and cosine of an angle by chance. Nothing
 *      happens while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataJumpingLights(void)
{
    ShownEffectTask *task;
    ShownEffectTask *light;
    s32 angle;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    light = START_TASK(RunKjataJumpingLight);
    light->state = 0;
    light->place.vx = light->place.vy = light->place.vz = 0;
    angle = rand() & 0xFFF;
    light->stepX = rsin(angle);
    light->stepY = 0;
    light->stepZ = rcos(angle);
    task->frame++;
    if (task->frame >= 10) {
        task->state = -1;
    }
}

/*
 * @routine m_kujata 801B6CE0 RunKjataCircle
 * WHAT IT DOES: Shows the circles on the ground at the summon's place.
 * HOW: Two rings of one model turn against each other, one of them half faded, and a third model lies still. They grow for
 *      thirty frames, and fade in the last ten of these. The arms for phases of no frames are never reached.
 * Entry: nothing. Exit: circle_size, the circles' size, which the rays use; the packet pointer moves on; the task ends itself.
 */
void RunKjataCircle(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 fade;
    s32 size;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 0) {
        done = (frame << 12) / 0;
        fade = 0x1000 - done;
    } else if (frame < 20) {
        fade = 0;
    } else {
        frame -= 20;
        if (frame < 10) {
            done = (frame << 12) / 10;
            fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    frame = task->frame;
    if (frame < 30) {
        done = (frame << 12) / 30;
        done = EaseKjataValue(done, 767);
        size = done * 0x1400 >> 12;
    } else {
        frame -= 30;
        if (frame < 0) {
            size = 0x1400;
        } else if (frame < 0) {
            done = (frame << 12) / 0;
            size = (done * -0x1400 >> 12) + 0x1400;
        }
    }
    SetFarColor(0, 0, 0);
    circle_work->scale.vx = circle_work->scale.vy = circle_work->scale.vz = size;
    circle_size = size;
    CompMatrix(&summon_view, &circle_ring_place, &circle_work->matrix);
    ScaleMatrix(&circle_work->matrix, &circle_work->scale);
    circle_rings_request.fade = fade;
    SetRotMatrix(&circle_work->matrix);
    SetTransMatrix(&circle_work->matrix);
    battle_packet_pointer = DrawEffectModel(&circle_rings_request, battle_frame->depths, 12, battle_packet_pointer);
    CompMatrix(&summon_view, &circle_other_ring_place, &circle_work->matrix);
    ScaleMatrix(&circle_work->matrix, &circle_work->scale);
    circle_rings_request.fade = fade / 2 + 0x800;
    SetRotMatrix(&circle_work->matrix);
    SetTransMatrix(&circle_work->matrix);
    battle_packet_pointer = DrawEffectModel(&circle_rings_request, battle_frame->depths, 12, battle_packet_pointer);
    CompMatrix(&summon_view, &circle_still_place, &circle_work->matrix);
    ScaleMatrix(&circle_work->matrix, &circle_work->scale);
    circle_still_request.fade = fade;
    SetRotMatrix(&circle_work->matrix);
    SetTransMatrix(&circle_work->matrix);
    battle_packet_pointer = DrawEffectModel(&circle_still_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        RotMatrixY(64, &circle_ring_place);
        RotMatrixY(-64, &circle_other_ring_place);
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B7028 RunKjataCircleRay
 * WHAT IT DOES: Shows one ray that shoots up from the edge of the circles.
 * HOW: Grows in length for three frames, then fades in five. Its place goes out with the circles' size.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataCircleRay(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;

    task = RUNNING_TASK;
    circle_ray_work->scale.vy = circle_ray_work->scale.vz = 0x2000;
    frame = task->frame;
    if (frame < 3) {
        done = (frame << 12) / 3;
        circle_ray_work->scale.vx = done << 13 >> 12;
        circle_ray_request.fade = 0;
    } else {
        frame -= 3;
        if (frame < 5) {
            done = (frame << 12) / 5;
            circle_ray_work->scale.vx = 0x2000;
            circle_ray_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ((SVECTOR *)&task->stepX, &circle_ray_work->matrix);
    circle_ray_work->matrix.t[0] = task->place.vx * circle_size >> 12;
    circle_ray_work->matrix.t[1] = 0;
    circle_ray_work->matrix.t[2] = (task->place.vz * circle_size >> 12) + CIRCLE_Z;
    CompMatrix(&summon_view, &circle_ray_work->matrix, &circle_ray_work->matrix);
    ScaleMatrix(&circle_ray_work->matrix, &circle_ray_work->scale);
    SetRotMatrix(&circle_ray_work->matrix);
    SetTransMatrix(&circle_ray_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&circle_ray_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B7208 StartKjataCircleRays
 * WHAT IT DOES: Starts the rays of the circles, one in each of twenty frames, at places on their edge by chance.
 * HOW: The place is a point at any angle on a circle of radius 0x111C, and the ray is turned by the same angle and
 *      leans by 0x100. Nothing happens while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataCircleRays(void)
{
    ShownEffectTask *task;
    ShownEffectTask *ray;
    s32 i;
    s32 angle;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    for (i = 0; i < 1; i++) {
        ray = START_TASK(RunKjataCircleRay);
        angle = rand() & 0xFFF;
        ray->place.vx = rsin(angle) * 0x111C >> 12;
        ray->place.vz = rcos(angle) * 0x111C >> 12;
        ray->stepX = -0x100;
        ray->stepY = angle;
        ray->stepZ = 0;
    }
    task->frame++;
    if (task->frame >= 20) {
        task->state = -1;
    }
}

/*
 * @routine m_kujata 801B731C RunKjataGlint
 * WHAT IT DOES: Shows one glint: it grows for two frames, then fades in four.
 * HOW: It faces the camera. Its size goes from nothing to the one the task was given, by half of it a frame, and then
 *      stays while the fade goes up by a quarter a frame.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataGlint(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 2) {
        done = (frame << 12) / 2;
        size = task->valueC * done >> 12;
        glint_request.fade = 0;
    } else {
        frame -= 2;
        if (frame < 4) {
            done = (frame << 12) / 4;
            size = task->valueC;
            glint_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceKjataBillboard(&task->place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&glint_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B7438 StartKjataGlints
 * WHAT IT DOES: Starts the glints, one in every second of thirty frames, over the ground round the middle by chance.
 * HOW: Fifteen glints in all, at any angle, 500 to 1499 away from the middle and up to 1000 above the ground. Each
 *      gets a size by chance from 0x200 to 0xFFF. Nothing happens while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataGlints(void)
{
    ShownEffectTask *task;
    ShownEffectTask *glint;
    s32 angle;
    s32 distance;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    if (!(task->frame % 2)) {
        glint = START_TASK(RunKjataGlint);
        angle = rand() & 0xFFF;
        distance = rand() % 1000 + 500;
        glint->place.vx = distance * rsin(angle) >> 12;
        glint->place.vy = rand() % 1000 - 1000;
        glint->place.vz = distance * rcos(angle) >> 12;
        glint->valueC = rand() % 0xE00 + 0x200;
    }
    task->frame++;
    if (task->frame >= 30) {
        task->state = -1;
    }
}
