/* The rocks the spell Quake 3 drives out of the ground, the stones they throw up, and the dust. */
#include "quake.h"

#define ROCK_POINTS 97

/* The model of the rock: the length of its points in bytes, then the points themselves, which are changed while it rises. */
extern s32 quake3_rock_model[];
extern SVECTOR quake3_rock_points[];
extern SVECTOR quake3_rock_first_shape[];
extern s32 quake3_dust_model[];
extern StonePicture quake3_stone_picture;
extern MATRIX quake3_stone_matrix;
extern void *quake3_packet;
extern s32 quake3_targets;
extern SVECTOR quake3_rock_shape_steps[];

extern void *DrawQuake3Pieces(RockPieceWork *work, s32 frame);

/*
 * @routine m_queig 801B1938 DrawQuake3Dust
 * WHAT IT DOES: Draws the dust round the large rock.
 * HOW: A half clear model that gets wider with the task's radius and sinks to nothing over twelve frames.
 * Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
 */
void DrawQuake3Dust(void)
{
    SVECTOR turn;
    SVECTOR unused;
    MATRIX matrix;
    VECTOR scale;
    GroundTask *task;
    ModelDrawRequest *request;
    s32 height;
    s32 size;

    task = RUNNING(GroundTask);
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    size = task->radius * 0x800 / ROCK_RADIUS;
    height = ALL - task->frame * 341;
    scale.vx = size;
    scale.vy = height;
    scale.vz = size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = quake3_dust_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    quake3_packet = DrawEffectModel(request, battle_frame->depths, 12, quake3_packet);
    if (task->frame >= 12) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->radius += task->growth;
        task->frame++;
    }
}

/*
 * @routine m_queig 801B1AE0 DrawQuake3Stone
 * WHAT IT DOES: Draws one stone that flies up from the ground.
 * HOW: A picture that always faces the camera. Its speed changes by the task's pull. From the fifth of its eight frames on it gets darker.
 * Entry: nothing; the running task holds place, picture, size, speed and pull. Exit: the packet pointer moves on.
 */
void DrawQuake3Stone(void)
{
    StoneTask *task;
    u32 colour;

    task = RUNNING(StoneTask);
    quake3_stone_picture.u = task->picture;
    quake3_stone_matrix.m[0][0] = task->size;
    quake3_stone_matrix.m[1][1] = task->size;
    PlaceBillboard(&task->place, -(task->size >> 4), &quake3_stone_matrix);
    SetRotMatrix(&quake3_stone_matrix);
    SetTransMatrix(&quake3_stone_matrix);
    if (task->frame >= 4) {
        colour = QUAD_COLOUR | QUAD_HALF_CLEAR;
        colour -= (task->frame - 4) * 0x202020;
        quake3_stone_picture.colour = colour;
    }
    quake3_packet = DrawEffectSprite(&quake3_stone_picture, battle_frame->depths, 12, quake3_packet);
    if (!battle_paused) {
        task->place.vy += task->speed;
        task->speed += task->pull;
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_queig 801B1C38 SetQuake3RockPoints
 * WHAT IT DOES: Gives the model of the rock a set of points.
 * HOW: Copies 97 of them over its own.
 * Entry: the points. Exit: nothing.
 */
void SetQuake3RockPoints(SVECTOR *points)
{
    SVECTOR *own;
    s32 i;

    own = quake3_rock_points;
    for (i = 0; i < ROCK_POINTS; i++) {
        own[i] = points[i];
    }
}

/*
 * @routine m_queig 801B1C84 MakeQuake3ShapeSteps
 * WHAT IT DOES: Works out how far each point of the rock moves from one shape to the other.
 * HOW: The difference of 97 pairs of points.
 * Entry: the points it starts with, those it ends with, where the ways go. Exit: nothing.
 */
void MakeQuake3ShapeSteps(SVECTOR *from, SVECTOR *to, SVECTOR *ways)
{
    s32 i;

    for (i = 0; i < ROCK_POINTS; i++) {
        ways[i].vx = to[i].vx - from[i].vx;
        ways[i].vy = to[i].vy - from[i].vy;
        ways[i].vz = to[i].vz - from[i].vz;
    }
}

/*
 * @routine m_queig 801B1CDC DrawQuake3LargeRock
 * WHAT IT DOES: Runs the large rock that rises under several targets and then breaks.
 * HOW: It spreads flat over the ground for twelve frames and throws up four stones in each. Then it rises in four steps. From frame 15 on its points
 *      go over to a second shape in the same way a face is animated. At frame 26 the targets are hit, and from then on the pieces are drawn in
 *      place of the model. It ends at frame 45.
 * Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
 */
void DrawQuake3LargeRock(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    GroundTask *task;
    StoneTask *stone;
    ModelDrawRequest *request;
    RockPieceWork *work;
    s32 picture;
    s32 other;                  /* the height, then which stone it is */
    s32 value;                  /* the size, then an actor, then half the radius */

    task = RUNNING(GroundTask);
    value = (task->radius << 12) / ROCK_RADIUS;
    if (task->frame < 12) {
        other = 16;
    } else if (task->frame < 16) {
        other = value - value / 4 * (16 - task->frame);
    } else {
        other = value;
    }
    if (task->frame < 26) {
        turn.vx = turn.vy = turn.vz = 0;
        RotMatrix(&turn, &matrix);
        matrix.t[0] = task->place.vx;
        matrix.t[1] = task->place.vy;
        matrix.t[2] = task->place.vz;
        scale.vx = value;
        scale.vy = other;
        scale.vz = value;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = quake3_rock_model;
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        quake3_packet = DrawEffectModel(request, battle_frame->depths, 12, quake3_packet);
    } else {
        work = (RockPieceWork *)FAST_RAM;
        work->model = quake3_rock_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = quake3_packet;
        work->fadeAge = 3;
        work->camera = battle_camera_matrix;
        work->scale.vx = work->scale.vy = work->scale.vz = value;
        work->origin = task->place;
        quake3_packet = DrawQuake3Pieces(work, task->frame - 26);
    }
    if (task->frame >= 45) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 26) {
            for (value = 0; value < ACTORS; value++) {
                if (1 << value & quake3_targets) {
                    ShowTargetHit(value);
                }
            }
        }
        if (task->frame < 12) {
            task->radius += task->growth;
            picture = rand() % 4;
            value = task->radius >> 1;
            for (other = 0; other < 4; other++) {
                stone = START(StoneTask, DrawQuake3Stone);
                stone->place.vx = task->place.vx + rand() % (value * 2) - value;
                stone->place.vy = task->place.vy - rand() % (value >> 3);
                stone->place.vz = task->place.vz + rand() % (value * 2) - value;
                stone->picture = (picture + other & 3) * 32;
                stone->size = rand() % 4 * 0x555 + 0x800;
                stone->speed = stone->picture - 384 + (task->frame << 1);
                stone->pull = rand() % 12 + 12 + task->frame;
                stone->picture += 128;
            }
        } else if (task->frame >= 15 && task->frame < 20) {
            SetQuake3RockPoints(quake3_rock_first_shape);
            gteMIMefunc(quake3_rock_points, quake3_rock_shape_steps, ROCK_POINTS, task->shape);
            task->shape += task->shapeStep;
            if (task->shape > ALL) {
                task->shape = ALL;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_queig 801B2274 DrawQuake3SmallRock
 * WHAT IT DOES: Runs the rock that rises under a single target and then breaks.
 * HOW: As the large rock, but it throws up three smaller stones in a frame, hits and breaks at frame 24, and ends at frame 43.
 * Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
 */
void DrawQuake3SmallRock(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    GroundTask *task;
    StoneTask *stone;
    ModelDrawRequest *request;
    RockPieceWork *work;
    s32 picture;
    s32 other;                  /* the height, then which stone it is */
    s32 value;                  /* the size, then an actor, then half the radius */

    task = RUNNING(GroundTask);
    value = (task->radius << 12) / ROCK_RADIUS;
    if (task->frame < 12) {
        other = 16;
    } else if (task->frame < 16) {
        other = value - value / 4 * (16 - task->frame);
    } else {
        other = value;
    }
    if (task->frame < 24) {
        turn.vx = turn.vy = turn.vz = 0;
        RotMatrix(&turn, &matrix);
        matrix.t[0] = task->place.vx;
        matrix.t[1] = task->place.vy;
        matrix.t[2] = task->place.vz;
        scale.vx = value;
        scale.vy = other;
        scale.vz = value;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = quake3_rock_model;
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        quake3_packet = DrawEffectModel(request, battle_frame->depths, 12, quake3_packet);
    } else {
        work = (RockPieceWork *)FAST_RAM;
        work->model = quake3_rock_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = quake3_packet;
        work->fadeAge = 3;
        work->camera = battle_camera_matrix;
        work->scale.vx = work->scale.vy = work->scale.vz = value;
        work->origin = task->place;
        quake3_packet = DrawQuake3Pieces(work, task->frame - 24);
    }
    if (task->frame >= 43) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 24) {
            for (value = 0; value < ACTORS; value++) {
                if (1 << value & quake3_targets) {
                    ShowTargetHit(value);
                }
            }
        }
        if (task->frame < 12) {
            task->radius += task->growth;
            picture = rand() % 4;
            for (other = 0; other < 3; other++) {
                stone = START(StoneTask, DrawQuake3Stone);
                value = task->radius >> 1;
                stone->place.vx = task->place.vx + rand() % (value * 2) - value;
                stone->place.vy = task->place.vy - rand() % (value >> 3);
                stone->place.vz = task->place.vz + rand() % (value * 2) - value;
                stone->picture = (picture + other & 3) * 32;
                stone->size = rand() % 4 * 0x555 + 0x400;
                stone->speed = stone->picture - 384 + (task->frame << 1);
                stone->pull = rand() % 12 + 12 + task->frame;
                stone->picture += 128;
            }
        } else if (task->frame >= 15 && task->frame < 20) {
            SetQuake3RockPoints(quake3_rock_first_shape);
            gteMIMefunc(quake3_rock_points, quake3_rock_shape_steps, ROCK_POINTS, task->shape);
            task->shape += task->shapeStep;
            if (task->shape > ALL) {
                task->shape = ALL;
            }
        }
        task->frame++;
    }
}
