/* The summon Typhon: the shards of ground that the whirlwind tears out. */
#include "typhon.h"

#define SHAPES 3

/* A coordinate of a place on the ground, as one in the picture of the ground: 40 dots over 10000, from dot 20 on. */
#define GROUND_DOT(x) ((u8)(((x) + 5000) / 250 + 20))

extern ModelDrawRequest typhon_ground_piece_request;
extern s32 *typhon_ground_piece_models[SHAPES];
extern ModelWork *typhon_shard_work;

/*
 * @routine m_tupon 801B4194 DrawTyphonGroundPiece
 * WHAT IT DOES: Draws a piece of ground.
 * HOW: It has one of three models, and the ground's own picture on it from the place where it lay.
 * Entry: its matrix, which model, the place in the picture. Exit: the packet pointer moves on.
 */
void DrawTyphonGroundPiece(MATRIX *matrix, s32 shape, s32 texturePlace)
{
    typhon_ground_piece_request.model = typhon_ground_piece_models[shape];
    typhon_ground_piece_request.textureScroll = texturePlace;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&typhon_ground_piece_request, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_tupon 801B421C DrawTyphonShard
 * WHAT IT DOES: Draws a shard of the ground and moves it on, for 15 frames.
 * HOW: It rises at one speed and tumbles.
 * Entry: nothing; the running task has the shard. Exit: the packet pointer moves on.
 */
void DrawTyphonShard(void)
{
    TyphonPiece *task;

    task = (TyphonPiece *)&effect_tasks[current_effect_task];
    typhon_shard_work->turn.vx = task->turn.angle.x * 16;
    typhon_shard_work->turn.vy = task->turn.angle.y * 16;
    typhon_shard_work->turn.vz = task->turn.angle.z * 16;
    RotMatrixYXZ(&typhon_shard_work->turn, &typhon_shard_work->matrix);
    typhon_shard_work->matrix.t[0] = task->place.vx;
    typhon_shard_work->matrix.t[1] = task->place.vy;
    typhon_shard_work->matrix.t[2] = task->place.vz;
    typhon_shard_work->scale.vx = typhon_shard_work->scale.vy = typhon_shard_work->scale.vz = task->size;
    ScaleMatrix(&typhon_shard_work->matrix, &typhon_shard_work->scale);
    CompMatrix(&typhon_scene_view_matrix, &typhon_shard_work->matrix, &typhon_shard_work->matrix);
    DrawTyphonGroundPiece(&typhon_shard_work->matrix, task->state, task->texturePlace);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        } else {
            task->place.vy += task->step.vy;
            task->turn.angle.x++;
            task->turn.angle.y += 16;
            task->turn.angle.z += 32;
        }
    }
}

/*
 * @routine m_tupon 801B4378 StartTyphonShards
 * WHAT IT DOES: Tears shards out of the ground for 50 frames.
 * HOW: Two in each frame, 1000 to 5000 away from the middle of the targets.
 * Entry: nothing; the running task counts the frames. Exit: the shards run as tasks.
 */
void StartTyphonShards(void)
{
    TyphonPiece *shard;
    s32 i;
    s32 z;
    s32 x;
    MovingEffectTask *task;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            shard = (TyphonPiece *)&effect_tasks[StartEffectTask(DrawTyphonShard)];
            shard->state = rand() % SHAPES;
            angle = rand() & 0xFFF;
            distance = rand() % 4000 + 1000;
            x = PART_OF(distance, rsin(angle));
            z = PART_OF(distance, rcos(angle));
            shard->place.vx = x;
            shard->place.vy = 0;
            shard->place.vz = z + SCENE_DISTANCE;
            shard->step.vy = -(rand() % 200 + 400);
            shard->turn.all = rand() & 0xFFFFFF;
            shard->size = rand() % 384 + 128;
            shard->texturePlace = GROUND_DOT(x) | GROUND_DOT(z) << 8;
        }
        task->frame++;
        if (task->frame >= 50) {
            task->state = -1;
        }
    }
}
