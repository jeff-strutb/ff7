/* The sky the summon Bahamut comes from: a wide sheet high above the ground that turns and opens, and lights that flash in it. */
#include "bahamut_program.h"

#define SKY_POINTS 289                  /* 17 rows of 17 */
#define SKY_OPEN_FRAMES 30
#define SKY_LIGHTS 2                    /* new ones in each frame */

extern SpriteAnimation sky_light_animation;
extern SpriteAnimation sky_light_other_animation;
extern s32 sky_model[];
extern SVECTOR sky_open_shape[SKY_POINTS];
extern ModelDrawRequest sky_request;
extern SVECTOR sky_turn;
extern ShadedSpriteRequest *sky_light_request;
extern SVECTOR sky_point_steps[SKY_POINTS];

/*
 * @routine m_vahamut 801B14F8 DrawBahamutFlash
 * WHAT IT DOES: Draws one light in the sky.
 * HOW: A sprite turned to the camera that gets brighter for four frames and darker for four more. A task with a state other than 0 would
 *      take a second animation, but none is started that way.
 * Entry: nothing; the running task holds the place and the size (valueC). Exit: the packet pointer moves on.
 */
void DrawBahamutFlash(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    sky_light_request = (ShadedSpriteRequest *)FAST_RAM;
    frame = task->frame;
    if (frame < 4) {
        sky_light_request->colour.r = sky_light_request->colour.g = sky_light_request->colour.b = frame * 128 / 4;
    } else {
        frame -= 4;
        if (frame < 4) {
            sky_light_request->colour.r = sky_light_request->colour.g = sky_light_request->colour.b = frame * -128 / 4 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    sky_light_request->animation = !task->state ? &sky_light_animation : &sky_light_other_animation;
    sky_light_request->colour.cd = 0x2E;
    sky_light_request->frame = 0;
    PlaceScaledBillboard(&task->place, task->valueC, 0);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)sky_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B1634 StartBahamutFlashes
 * WHAT IT DOES: Lets lights flash in the sky for 41 frames.
 * HOW: Two in each frame, 20000 above the place of the summon and up to 1000 to each side, with random sizes.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutFlashes(void)
{
    MovingEffectTask *task;
    MovingEffectTask *light;
    SVECTOR *place;
    VECTOR *world;
    s32 *flag;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        place = (SVECTOR *)FAST_RAM;
        world = (VECTOR *)(place + 1);
        flag = (s32 *)(world + 1);
        SetRotMatrix(&summon_space);
        SetTransMatrix(&summon_space);
        for (i = 0; i < SKY_LIGHTS; i++) {
            light = &effect_tasks[StartEffectTask(DrawBahamutFlash)];
            place->vx = rand() % 2000 - 1000;
            place->vy = -20000;
            place->vz = rand() % 2000 - 1000;
            RotTrans(place, world, flag);
            light->place.vx = world->vx;
            light->place.vy = world->vy;
            light->place.vz = world->vz;
            light->valueC = rand() % 0x1000 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 41) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut 801B1804 SkyOpenPrepare
 * WHAT IT DOES: Works out how far each point of the sky moves in a frame while it opens.
 * HOW: A fortieth of the way from the closed shape to the open one. The closed sky is flat, the open one a hollow that rises in its middle.
 *      It opens for 30 frames only, so it stops at three quarters.
 * Entry: nothing. Exit: the steps sky_point_steps.
 */
void SkyOpenPrepare(void)
{
    SVECTOR *points;
    s32 i;

    points = (SVECTOR *)(sky_model + 1);
    for (i = 0; i < SKY_POINTS; i++) {
        sky_point_steps[i].vx = (sky_open_shape[i].vx - points[i].vx) / 40;
        sky_point_steps[i].vy = (sky_open_shape[i].vy - points[i].vy) / 40;
        sky_point_steps[i].vz = (sky_open_shape[i].vz - points[i].vz) / 40;
    }
}

/*
 * @routine m_vahamut 801B18F0 DrawBahamutSky
 * WHAT IT DOES: Draws the sky above the summon and opens it.
 * HOW: The same model is drawn twice, 100 apart in height and turning opposite ways, at twice its size: the upper one solid
 *      and at the farthest depth, the lower one half clear. It comes out of the dark from frame 10 to 35, stays for 50 frames and goes dark
 *      again in 60. From frame 35 on its points move for 30 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutSky(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    MATRIX *view;
    VECTOR *scale;
    SVECTOR *points;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    view = matrix + 1;
    scale = (VECTOR *)(view + 1);
    if (!task->frame) {
        SkyOpenPrepare();
    }
    frame = task->frame;
    if (frame < 10) {
        sky_request.fade = 0x1000;
    } else {
        frame -= 10;
        if (frame < 25) {
            sky_request.fade = frame * -0x1000 / 25 + 0x1000;
        } else {
            frame -= 25;
            if (frame < 50) {
                sky_request.fade = 0;
            } else {
                frame -= 50;
                if (frame < 60) {
                    sky_request.fade = (frame << 12) / 60;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    matrix->t[0] = 0;
    matrix->t[1] = -20100;
    matrix->t[2] = 0;
    sky_turn.vy = task->frame * 16;
    RotMatrixYXZ(&sky_turn, matrix);
    scale->vx = scale->vy = scale->vz = 0x2000;
    ScaleMatrix(matrix, scale);
    CompMatrix(&summon_space, matrix, view);
    CompMatrix(&battle_camera_matrix, view, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    sky_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES;
    battle_packet_pointer = DrawEffectModel(&sky_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    matrix->t[1] = -20000;
    sky_turn.vy = task->frame * -16;
    RotMatrixYXZ(&sky_turn, matrix);
    scale->vx = scale->vy = scale->vz = 0x2000;
    ScaleMatrix(matrix, scale);
    CompMatrix(&summon_view, matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    sky_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    battle_packet_pointer = DrawEffectModel(&sky_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 35) {
        } else {
            frame -= 35;
            if (frame < SKY_OPEN_FRAMES) {
                points = (SVECTOR *)(sky_model + 1);
                for (i = 0; i < SKY_POINTS; i++) {
                    points[i].vx += sky_point_steps[i].vx;
                    points[i].vy += sky_point_steps[i].vy;
                    points[i].vz += sky_point_steps[i].vz;
                }
            }
        }
        task->frame++;
    }
}
