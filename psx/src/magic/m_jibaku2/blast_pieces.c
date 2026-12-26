/* What is seen of the second kind of self-destruction: fire, smoke, pieces, streaks of light and rings. */
#include "attack_calls.h"

extern SpriteFrameRequest jibaku2_blast_request;
extern SpriteAnimation *jibaku2_blast_animations[];
extern TintedSpriteRequest jibaku2_smoke_request;
extern TintedSpriteRequest jibaku2_debris_request;
extern TintedSpriteRequest jibaku2_streak_request;
extern ModelDrawRequest jibaku2_whirl_request;
extern VECTOR jibaku2_whirl_scale;
extern void *jibaku2_packet_pointer;

/*
 * @routine m_jibaku2 801B0560 DrawJibaku2Blast
 * WHAT IT DOES: Draws one burst of fire.
 * HOW: One of seven sprites, one picture for each frame; the sixth is larger than the others and is the only one that moves. It ends after the last
 *      picture.
 * Entry: nothing; the running task holds place and step, and in stepC which sprite it is. Exit: the packet pointer moves on.
 */
void DrawJibaku2Blast(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->stepC == 5 ? 0x3000 : 0x2000, 0);
    jibaku2_blast_request.animation = jibaku2_blast_animations[task->stepC];
    jibaku2_blast_request.frame = task->frame;
    jibaku2_packet_pointer = DrawEffectSpriteFrame(&jibaku2_blast_request, battle_frame->depths, 12, jibaku2_packet_pointer);
    if (!battle_paused) {
        if (task->stepC == 5) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
        }
        task->frame++;
        if (task->frame == *(s32 *)&jibaku2_blast_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku2 801B06B0 DrawJibaku2Smoke
 * WHAT IT DOES: Draws one cloud of smoke.
 * HOW: It grows and gets darker all the time. After its eighth picture it keeps the last one until frame 24.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawJibaku2Smoke(void)
{
    MovingEffectTask *task;
    s16 picture;

    task = &effect_tasks[current_effect_task];
    picture = task->frame < 8 ? task->frame : 7;
    PlaceScaledBillboard(&task->place, task->frame * 192 + 0x2000, 0);
    jibaku2_smoke_request.frame = picture;
    jibaku2_smoke_request.colour.r = jibaku2_smoke_request.colour.g = jibaku2_smoke_request.colour.b = 96 - task->frame * 4;
    jibaku2_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2_smoke_request, battle_frame->depths, 12, jibaku2_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 24) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku2 801B07C4 DrawJibaku2Debris
 * WHAT IT DOES: Draws one piece that flies away and bounces off the ground.
 * HOW: A sprite that always faces the camera but turns in the picture. Its step downwards grows by 20 a frame and turns round at the ground. In the
 *      last eight of its 15 frames it is half clear and gets darker.
 * Entry: nothing; the running drawing task holds place, step and angle, and in stepC which picture it is. Exit: the packet pointer moves on.
 */
void DrawJibaku2Debris(void)
{
    MATRIX own;
    MATRIX screen;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 light;
    s16 i;

    task = &drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    light = task->frame < 7 ? 8 : 15 - task->frame;
    turn.vx = turn.vy = 0;
    turn.vz = task->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = task->stepC < 4 ? 0x2000 : 0x2800;
    RotMatrixYXZ(&turn, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    jibaku2_debris_request.frame = task->stepC;
    jibaku2_debris_request.colour.cd = light == 8 ? FACE_SOLID : FACE_HALF_CLEAR;
    jibaku2_debris_request.colour.r = jibaku2_debris_request.colour.g = jibaku2_debris_request.colour.b = light << 4;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2_debris_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (task->place.vy > 0) {
            task->place.vy = 0;
            task->step.vy *= -1;
        }
        task->step.vy += 20;
        task->valueC += 0x200;
        task->frame++;
        if (task->frame == 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku2 801B09F4 DrawJibaku2Streak
 * WHAT IT DOES: Draws one streak of light that flies from the middle.
 * HOW: A sprite with a turn of its own in space. It gets darker in each of its eight frames.
 * Entry: nothing; the running drawing task holds place and step, and its turn in valueC and stepC. Exit: the packet pointer moves on.
 */
void DrawJibaku2Streak(void)
{
    MATRIX own;
    MATRIX screen;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    turn.vz = task->valueC + 0x400;
    turn.vx = 0;
    turn.vy = task->stepC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = 0x6000;
    MulMatrix(&screen, &battle_camera_matrix);
    RotMatrixYXZ(&turn, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    jibaku2_streak_request.colour.r = jibaku2_streak_request.colour.g = jibaku2_streak_request.colour.b = 128 - task->frame * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2_streak_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku2 801B0BB4 DrawJibaku2Whirl
 * WHAT IT DOES: Draws one whirl at the ground.
 * HOW: A model that turns round its upright axis, grows and gets darker for 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawJibaku2Whirl(void)
{
    SVECTOR turn;
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->frame << 6;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    jibaku2_whirl_scale.vx = jibaku2_whirl_scale.vz = task->frame * 256 + 0x3000;
    jibaku2_whirl_scale.vy = task->frame * 256 + 0x2000;
    ScaleMatrix(&world, &jibaku2_whirl_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    jibaku2_whirl_request.fade = 128 - task->frame * 4;
    jibaku2_packet_pointer = DrawEffectModel(&jibaku2_whirl_request, battle_frame->depths, 12, jibaku2_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}
