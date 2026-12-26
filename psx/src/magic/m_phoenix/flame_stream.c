/* The stream of flames that Phoenix flies in at the end, and the rays and the lights that come with it. */
#include "phoenix.h"
#include "phoenix_gte.h"

#define STREAM_PIECES 4
#define STREAM_PIECE_LENGTH 0x2400

/* The order list for what lies far behind. */
#define FAR_DEPTH (&battle_frame->depths[682])

/* A triangle with a colour at each corner. */
typedef struct {
    u32 tag, colour0;
    u32 point0, colour1;
    u32 point1, colour2;
    u32 point2;
} PsxShadedTriangle;

extern ModelDrawRequest phoenix_stream_request;
extern ModelDrawRequest phoenix_stream_end_request;
extern VECTOR phoenix_stream_scale;
extern SVECTOR phoenix_stream_tilt;
extern SVECTOR phoenix_stream_piece_step;
extern SVECTOR phoenix_ray_left;
extern SVECTOR phoenix_ray_right;
extern SVECTOR phoenix_ray_point;
extern s32 phoenix_ray_angle;
extern SpriteFrameRequest phoenix_flying_light_request;
extern SVECTOR phoenix_flying_light_tilt;
extern PlaceWork *phoenix_flying_light_work;

/*
 * @routine m_phoenix 801B28D0 RunPhoenixFlameStream
 * WHAT IT DOES: Draws the stream of flames for 65 frames.
 * HOW: One model is drawn four times, one piece behind the other, and another one closes the end. All of it turns about its length and runs
 *      towards the end; after the length of a piece it goes back, so that it never stops. It goes to black in the last 15 frames.
 * Entry: nothing; the running task has the place of the first piece, and that of the end in step. Exit: the packet pointer moves on.
 */
void RunPhoenixFlameStream(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    MATRIX *view;
    MATRIX *tilted;
    VECTOR *step;
    SVECTOR *turn;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    view = matrix + 1;
    tilted = view + 1;
    step = (VECTOR *)(tilted + 1);
    turn = (SVECTOR *)(step + 1);
    frame = task->frame;
    if (frame < 50) {
        phoenix_stream_request.fade = phoenix_stream_end_request.fade = 0;
    } else {
        frame -= 50;
        if (frame < 15) {
            phoenix_stream_request.fade = phoenix_stream_end_request.fade = (frame << 12) / 15;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&phoenix_stream_tilt, tilted);
    tilted->t[0] = 0;
    tilted->t[1] = 0;
    tilted->t[2] = 0;
    CompMatrix(&phoenix_view_matrix, tilted, tilted);
    turn->vx = 0;
    turn->vy = 0x800;
    turn->vz = task->frame * 32;
    RotMatrix(turn, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    ScaleMatrix(matrix, &phoenix_stream_scale);
    CompMatrix(tilted, matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    ApplyRotMatrix(&phoenix_stream_piece_step, step);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&phoenix_stream_request, FAR_DEPTH, 0, battle_packet_pointer);
    for (i = 1; i < STREAM_PIECES; i++) {
        view->t[0] += step->vx;
        view->t[1] += step->vy;
        view->t[2] += step->vz;
        SetTransMatrix(view);
        battle_packet_pointer = DrawEffectModel(&phoenix_stream_request, FAR_DEPTH, 0, battle_packet_pointer);
    }
    turn->vz = task->frame * 32;
    RotMatrix(turn, matrix);
    matrix->t[0] = task->step.vx;
    matrix->t[1] = task->step.vy;
    matrix->t[2] = task->step.vz;
    ScaleMatrix(matrix, &phoenix_stream_scale);
    CompMatrix(tilted, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&phoenix_stream_end_request, FAR_DEPTH, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
    task->place.vz += 1000;
    if (task->place.vz >= 15000) {
        task->place.vz -= STREAM_PIECE_LENGTH;
    }
}

/*
 * @routine m_phoenix 801B2C04 RunPhoenixRay
 * WHAT IT DOES: Draws one ray that goes out from Phoenix, for 11 frames.
 * HOW: The ray is a triangle that lies flat on the screen, so its matrix only has the angle and the place on the screen, with the
 *      distance of the screen itself. Only its order comes from the real depth. It is bright at its point and nearly black at its wide end,
 *      gets wide and narrow again, and turns.
 * Entry: nothing; the running task has the place, the angle in step, half the width in valueC and how fast it turns in stepC. Exit: the
 *        packet pointer moves on.
 */
void RunPhoenixRay(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 *depth;
    s32 *cue;
    s32 *flag;
    DVECTOR *screen;
    s32 *middleX;
    s32 *middleY;
    PsxShadedTriangle *packet;
    s32 frame;
    s32 width;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    depth = (s32 *)(matrix + 1);
    cue = depth + 1;
    flag = cue + 1;
    screen = (DVECTOR *)(flag + 1);
    middleX = (s32 *)(screen + 1);
    middleY = middleX + 1;
    frame = task->frame;
    if (frame < 5) {
        width = task->valueC * frame / 5;
    } else {
        frame -= 5;
        if (frame < 1) {
            width = task->valueC;
        } else {
            frame--;
            if (frame < 5) {
                width = task->valueC + -task->valueC * frame / 5;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    phoenix_ray_left.vx = -width;
    phoenix_ray_right.vx = width;
    SetRotMatrix(&phoenix_view_matrix);
    SetTransMatrix(&phoenix_view_matrix);
    *depth = RotTransPers(&task->place, (u32 *)screen, cue, flag);
    ReadGeomOffset(middleX, middleY);
    RotMatrixYXZ(&task->step, matrix);
    matrix->t[0] = (screen->vx - *middleX) * 8;
    matrix->t[1] = (screen->vy - *middleY) * 8;
    matrix->t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    packet = battle_packet_pointer;
    gte_RotateAverage3(&phoenix_ray_left, &phoenix_ray_right, &phoenix_ray_point, &packet->point0, &packet->point1, &packet->point2, cue, flag, cue);
    if (!(*flag & TOO_FAR_OUT)) {
        packet->tag = 0x06000000;
        packet->colour0 = packet->colour1 = 0x32001010;
        packet->colour2 = 0x32FFFFFF;
        AddPrim(&battle_frame->depths[*depth >> 2], packet);
        battle_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        task->frame++;
        task->step.vz += task->stepC;
    }
}

/*
 * @routine m_phoenix 801B2F34 StartPhoenixRays
 * WHAT IT DOES: Starts a ray in each of 54 frames.
 * HOW: The angle goes on by between a quarter of a turn and three from ray to ray. Each ray gets a width and turns slowly one way or the other.
 * Entry: nothing; the running task has the place of all rays. Exit: nothing.
 */
void StartPhoenixRays(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ray;
    s32 share;                  /* 0x100 is one ray */
    s32 advance;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        share = (u8)(task->frame * 0x100) + 0x100;
        while (share >= 0x100) {
            ray = &effect_tasks[StartEffectTask(RunPhoenixRay)];
            ray->place = task->place;
            ray->step.vx = 0;
            ray->step.vy = 0;
            advance = (rand() & 0x7FF) + 0x400;
            ray->step.vz = phoenix_ray_angle = advance + phoenix_ray_angle & 0xFFF;
            ray->valueC = rand() % 200 + 100;
            ray->stepC = rand() % 48 + 16;
            if (rand() & 1) {
                ray->stepC = -ray->stepC;
            }
            share -= 0x100;
        }
        task->frame++;
        if (task->frame >= 54) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_phoenix 801B30D0 RunPhoenixFlyingLight
 * WHAT IT DOES: Draws one light that flies along the stream of flames, for 30 frames.
 * HOW: Its place is measured along the stream, so it is turned the way the stream lies before it is drawn.
 * Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
 */
void RunPhoenixFlyingLight(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&phoenix_flying_light_tilt, &phoenix_flying_light_work->matrix);
    phoenix_flying_light_work->matrix.t[0] = 0;
    phoenix_flying_light_work->matrix.t[1] = -3000;
    phoenix_flying_light_work->matrix.t[2] = 0;
    SetRotMatrix(&phoenix_flying_light_work->matrix);
    SetTransMatrix(&phoenix_flying_light_work->matrix);
    RotTrans(&task->place, &phoenix_flying_light_work->moved, &phoenix_flying_light_work->flag);
    phoenix_flying_light_work->place.vx = phoenix_flying_light_work->moved.vx;
    phoenix_flying_light_work->place.vy = phoenix_flying_light_work->moved.vy;
    phoenix_flying_light_work->place.vz = phoenix_flying_light_work->moved.vz;
    SetPhoenixSpriteMatrix(&phoenix_flying_light_work->place, task->valueC, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&phoenix_flying_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_phoenix 801B3210 StartPhoenixFlyingLights
 * WHAT IT DOES: Starts two flying lights in each of 35 frames.
 * HOW: They start on a circle of 1800 about the stream, each with any speed and size.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartPhoenixFlyingLights(void)
{
    MovingEffectTask *task;
    MovingEffectTask *light;
    s32 share;                  /* 0x100 is one light */
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        share = (task->frame * 0x200 & 0xFF) + 0x200;
        while (share >= 0x100) {
            light = &effect_tasks[StartEffectTask(RunPhoenixFlyingLight)];
            angle = rand() & 0xFFF;
            light->place.vx = rsin(angle) * 1800 >> 12;
            light->place.vy = rcos(angle) * 1800 >> 12;
            light->place.vz = 0;
            light->step.vz = rand() % 200 + 300;
            light->valueC = rand() % 0x2000 + 0x1000;
            share -= 0x100;
        }
        task->frame++;
        if (task->frame >= 35) {
            task->state = -1;
        }
    }
}
