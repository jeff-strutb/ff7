/* Shadow Flare: the blast at the target, a wave on the ground with a flame above it, and parts of it that are not used. */
#include "shadow_flare.h"

/*
 * @routine m_sflea 801B0144 DrawShadowFlareTurningModel
 * WHAT IT DOES: Draws a model that turns and grows, with a second angle added to its turn. Nothing is known to start this task.
 * HOW: The place, the turn and the size make a matrix; the request for the model is made in the fast RAM. It fades from frame 22 on and ends after
 *      frame 30.
 * Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
 */
void DrawShadowFlareTurningModel(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vy + task->step.vz;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = shadow_flare_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = 0x80;
    WORK_REQUEST->texturePage = 0x40;
    WORK_REQUEST->palette = 0;
    if (task->frame >= FADE_FRAME) {
        WORK_REQUEST->fade -= (task->frame - FADE_FRAME) * 16;
    }
    shadow_flare_packets = DrawEffectModel(WORK_REQUEST, battle_frame->depths, 12, shadow_flare_packets);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        task->step.vy += task->step.pad;
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B0304 DrawShadowFlareGrowingModel
 * WHAT IT DOES: Draws another model that turns and grows. Nothing is known to start this task.
 * HOW: As in the routine before it, with one angle. It fades from frame 22 on and ends after frame 30.
 * Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
 */
void DrawShadowFlareGrowingModel(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vy;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = shadow_flare_second_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = 0x80;
    WORK_REQUEST->texturePage = 0x40;
    WORK_REQUEST->palette = 0;
    if (task->frame >= FADE_FRAME) {
        WORK_REQUEST->fade -= (task->frame - FADE_FRAME) * 16;
    }
    shadow_flare_packets = DrawEffectModel(WORK_REQUEST, battle_frame->depths, 12, shadow_flare_packets);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        task->step.vy += task->step.pad;
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B04BC DrawShadowFlareLongModel
 * WHAT IT DOES: Draws the same model as the routine before it, two frames longer. Nothing is known to start this task.
 * HOW: The same steps. It fades from frame 24 on and ends after frame 32.
 * Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
 */
void DrawShadowFlareLongModel(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vy;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = shadow_flare_second_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = 0x80;
    WORK_REQUEST->texturePage = 0x40;
    WORK_REQUEST->palette = 0;
    if (task->frame >= 24) {
        WORK_REQUEST->fade -= (task->frame - 24) * 16;
    }
    shadow_flare_packets = DrawEffectModel(WORK_REQUEST, battle_frame->depths, 12, shadow_flare_packets);
    if (task->frame >= 32) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        task->step.vy += task->step.pad;
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B0674 DrawShadowFlareBlast
 * WHAT IT DOES: Draws the flame of the blast.
 * HOW: A sprite that grows. Its picture stays the first one for five frames, then steps once in each frame up to the sixteenth.
 * Entry: the running task: the place, the size and its growth, the picture, how much nearer it is drawn. Exit: nothing.
 */
void DrawShadowFlareBlast(void)
{
    MovingEffectTask *task;
    u8 shade;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    VECTOR unusedScale;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueC, -task->step.pad);
    shade = 0x80;
    if (task->frame >= FADE_FRAME) {
        shade -= (task->frame - FADE_FRAME) * 16;
    }
    shadow_flare_flame_sprite.colour.r = shadow_flare_flame_sprite.colour.g = shadow_flare_flame_sprite.colour.b = shade;
    shadow_flare_flame_sprite.frame = task->step.vx;
    shadow_flare_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&shadow_flare_flame_sprite, battle_frame->depths, 12, shadow_flare_packets);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        if (task->frame > 4) {
            task->step.vx++;
        }
        if (task->step.vx > 15) {
            task->step.vx = 15;
        }
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B07C8 DrawShadowFlareRing
 * WHAT IT DOES: Draws the wave of the blast on the ground.
 * HOW: One textured face laid flat that grows. It fades from frame 22 on and ends after frame 30.
 * Entry: the running task: the place, the size and its growth. Exit: nothing.
 */
void DrawShadowFlareRing(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR corner0;
    SVECTOR corner1;
    SVECTOR corner2;
    SVECTOR corner3;
    s32 cue;
    s32 flag;
    PairedTexturedQuad *face;
    s32 shade;
    s32 depth;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    face = shadow_flare_packets;
    corner0.vx = -288;
    corner0.vy = -288;
    corner0.vz = 0;
    corner1.vx = 288;
    corner1.vy = -288;
    corner1.vz = 0;
    corner2.vx = -288;
    corner2.vy = 288;
    corner2.vz = 0;
    corner3.vx = 288;
    corner3.vy = 288;
    corner3.vz = 0;
    shade = 0x80;
    if (task->frame >= FADE_FRAME) {
        shade -= (task->frame - FADE_FRAME) * 16;
    }
    shade = shade | shade << 8 | shade << 16;
    depth = RotAverage4(&corner0, &corner1, &corner2, &corner3, &face->point0, &face->point1, &face->point2, &face->point3, &cue, &flag);
    setPolyFT4(face);
    face->colour = shade | 0x2E000000;
    face->texturePage = 79;
    face->palette = 0x7908;
    face->uv0 = 0x8000;
    face->uv1 = 0x8080;
    face->uv2 = 0xFF00;
    face->uv3 = 0xFF80;
    addPrim(&battle_frame->depths[depth >> 2], face);
    face++;
    shadow_flare_packets = face;
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B0A3C DrawShadowFlareGroundSprite
 * WHAT IT DOES: Draws a sprite laid flat on the ground that grows. Nothing is known to start this task.
 * HOW: It takes the first picture of the animation, fades from frame 22 on and ends after frame 30.
 * Entry: the running task: the place, the size and its growth. Exit: nothing.
 */
void DrawShadowFlareGroundSprite(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    VECTOR scale;
    MATRIX matrix;
    u8 shade;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    shade = 0x80;
    if (task->frame >= FADE_FRAME) {
        shade -= (task->frame - FADE_FRAME) * 16;
    }
    shadow_flare_ground_sprite.colour.r = shadow_flare_ground_sprite.colour.g = shadow_flare_ground_sprite.colour.b = shade;
    shadow_flare_ground_sprite.frame = 0;
    shadow_flare_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&shadow_flare_ground_sprite, battle_frame->depths, 12, shadow_flare_packets);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = LARGEST_SIZE;
        }
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B0E10 StartShadowFlareBlast
 * WHAT IT DOES: Starts the blast after 44 frames: the wave on the ground and the flame.
 * HOW: Both grow so that they have the size of the target after 24 frames. The flame stands half that size above the place.
 * Entry: the running task: the place and the size. Exit: nothing.
 */
void StartShadowFlareBlast(void)
{
    MovingEffectTask *task;
    MovingEffectTask *wave;
    MovingEffectTask *flame;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 44) {
            wave = NEW_TASK(DrawShadowFlareRing);
            wave->place = task->place;
            wave->place.vy = 0;
            wave->valueC = 0;
            wave->stepC = (task->valueC << 12) / 288 / 24;
            flame = NEW_TASK(DrawShadowFlareBlast);
            flame->place = wave->place;
            flame->place.vy = -(task->valueC >> 1);
            flame->step.vx = 0;
            flame->step.pad = task->valueC >> 3;
            flame->valueC = 0;
            flame->stepC = (task->valueC << 12) / 384 / 24;
            task->state = -1;
        }
        task->frame++;
    }
}
