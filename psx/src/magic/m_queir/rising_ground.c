/* The ground the spell Quake 2 lifts under its targets. */
#include "../m_queig/quake.h"

/* A size that is neither below nothing nor above the whole. */
#define WITHIN_ALL(size) ((size) < 0 ? 0 : (size) > ALL ? ALL : (size))

extern s32 quake2_ground_model[];
extern void *quake2_packet;
extern s32 quake2_targets;

extern void *DrawQuake2Pieces(GroundPieceWork *work, s32 frame);
extern void DrawQuake2Stone(void);

/*
 * @routine m_queir 801B19EC DrawQuake2BreakingGround
 * WHAT IT DOES: Runs the ground that rises under several targets and then breaks.
 * HOW: The model grows for 24 frames and throws up four stones in each. At frame 32 the targets are hit, and from then on the pieces are drawn in
 *      place of the model. It ends at frame 74.
 * Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
 */
void DrawQuake2BreakingGround(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    GroundTask *task;
    StoneTask *stone;
    ModelDrawRequest *request;
    GroundPieceWork *work;
    s32 picture;
    s32 i;
    s32 value;                  /* the size, then an actor, then the radius */

    task = RUNNING(GroundTask);
    if (task->frame < 32) {
        turn.vx = turn.vy = turn.vz = 0;
        RotMatrix(&turn, &matrix);
        matrix.t[0] = task->place.vx;
        matrix.t[1] = task->place.vy;
        matrix.t[2] = task->place.vz;
        value = (task->radius << 12) / GROUND_RADIUS;
        value = WITHIN_ALL(value);
        if (task->frame < 24 && !battle_paused) {
            task->radius += task->growth;
        }
        scale.vx = scale.vy = scale.vz = value;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = quake2_ground_model;
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        quake2_packet = DrawEffectModel(request, battle_frame->depths, 12, quake2_packet);
    } else {
        work = (GroundPieceWork *)FAST_RAM;
        work->model = quake2_ground_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = quake2_packet;
        work->camera = battle_camera_matrix;
        work->origin = task->place;
        quake2_packet = DrawQuake2Pieces(work, task->frame - 28);
    }
    if (task->frame >= 74) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 32) {
            for (value = 0; value < ACTORS; value++) {
                if (1 << value & quake2_targets) {
                    ShowTargetHit(value);
                }
            }
        }
        task->frame++;
        if (task->frame < 24) {
            picture = rand() % 4;
            for (i = 0; i < 4; i++) {
                stone = START(StoneTask, DrawQuake2Stone);
                value = task->radius;
                stone->place.vx = task->place.vx + rand() % (value * 2) - value;
                stone->place.vy = task->place.vy - rand() % (task->radius >> 3);
                stone->place.vz = task->place.vz + rand() % (value * 2) - value;
                stone->picture = (picture + i & 3) * 32;
                stone->size = rand() % 4 * 0x555 + 0x800;
                stone->speed = stone->picture - 384 + (task->frame << 1);
                stone->pull = rand() % 12 + 12 + task->frame;
                stone->picture += 128;
            }
        }
    }
}

/*
 * @routine m_queir 801B1F00 DrawQuake2RisingGround
 * WHAT IT DOES: Runs the ground that rises under a single target and sinks again.
 * HOW: The model grows for six frames, stays for twelve and gets smaller for six. The target is hit as it begins to sink.
 * Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
 */
void DrawQuake2RisingGround(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    GroundTask *task;
    ModelDrawRequest *request;
    s32 value;                  /* the size, then an actor */

    task = RUNNING(GroundTask);
    turn.vx = turn.vy = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    value = (task->radius << 12) / GROUND_RADIUS;
    value = WITHIN_ALL(value);
    scale.vx = scale.vy = scale.vz = value;
    ScaleMatrix(&matrix, &scale);
    if (!battle_paused) {
        if (task->frame < 6) {
            task->radius += task->growth;
        } else if (task->frame >= 18) {
            task->radius -= task->growth;
        }
    }
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = quake2_ground_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    quake2_packet = DrawEffectModel(request, battle_frame->depths, 12, quake2_packet);
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 18) {
            for (value = 0; value < ACTORS; value++) {
                if (1 << value & quake2_targets) {
                    ShowTargetHit(value);
                }
            }
        }
        task->frame++;
    }
}
