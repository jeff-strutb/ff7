/* The limit break Hyper Jump: a ring of force hangs on the weapon as it comes down, 54 frames in. At 60 it hits the ground under a dome of
 * light with rings, rays and sparks. The dome breaks into shards 20 frames later. */
#include "../m_heatbu/special_effects.h"

#define JUMP_SOUND 48
#define FORCE_SOUND 212
#define BLAST_SOUND 152
#define HIT_SOUND 250
#define IMPACT 60                       /* the frame of the hit on the ground */
#define SHARDS 176
#define DOME_POINTS 114
#define DOME_FRAMES 20
#define FULL_TURN 0x1000

/* A model from its number of points on. */
typedef struct {
    s32 size;                   /* 00: of the points, in bytes */
    SVECTOR points[DOME_POINTS];    /* 04 */
} DomeMesh;

extern u8 hyper_jump_textures[];
extern s32 hyper_jump_dome_model[];
extern DomeMesh hyper_jump_dome_mesh_1;
extern DomeMesh hyper_jump_dome_mesh_2;
extern SVECTOR hyper_jump_dome_1_from[DOME_POINTS];
extern SVECTOR hyper_jump_dome_1_to[DOME_POINTS];
extern SVECTOR hyper_jump_dome_2_from[DOME_POINTS];
extern SVECTOR hyper_jump_dome_2_to[DOME_POINTS];
extern SVECTOR hyper_jump_ring_turn;
extern ModelDrawRequest hyper_jump_ring_request;
extern s32 *hyper_jump_ring_models[2];
extern ModelDrawRequest hyper_jump_ray_request;
extern VECTOR hyper_jump_ray_scale;
extern ModelDrawRequest hyper_jump_shards_request;
extern VECTOR hyper_jump_shards_scale;
extern SVECTOR hyper_jump_shards_turn;
extern VECTOR hyper_jump_dome_scale;
extern SVECTOR hyper_jump_dome_turn;
extern ModelDrawRequest hyper_jump_dome_request;
extern VECTOR hyper_jump_force_scale;
extern SVECTOR hyper_jump_force_turn;
extern ModelDrawRequest hyper_jump_force_request;
extern s16 hyper_jump_ring_heights[3];
extern void *hyper_jump_packet_pointer;
extern s16 hyper_jump_targets;
extern SVECTOR hyper_jump_targets_centre;
extern SVECTOR hyper_jump_last_place;
extern SVECTOR hyper_jump_way;
extern SVECTOR hyper_jump_shard_places[SHARDS];
extern SVECTOR hyper_jump_shard_steps[SHARDS];

extern void *DrawHyperJumpShards(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *places, MATRIX *view, MATRIX *own);
extern void HyperJumpPacketBufferTask(void);
extern void DrawHyperJumpExplosion(void);
extern void DrawHyperJumpDust(void);

/* Gives one point of a mesh its place between two shapes. */
extern __inline__ void PlaceDomePoint(s32 number, SVECTOR *from, SVECTOR *to, s16 time, SVECTOR *point)
{
    SVECTOR *a;
    SVECTOR *b;

    a = from + number;
    b = to + number;
    point->vx = a->vx + (b->vx - a->vx) * time / DOME_FRAMES;
    point->vy = a->vy + (b->vy - a->vy) * time / DOME_FRAMES;
    point->vz = a->vz + (b->vz - a->vz) * time / DOME_FRAMES;
}

/*
 * @routine m_hyper 801B1160 PrepareHyperJumpShards
 * WHAT IT DOES: Puts the 176 shards of the dome at rest and gives each a random step.
 * HOW: The steps go outward in all directions with a speed of up to 199, and upward with 100 to 199.
 * Entry: nothing. Exit: nothing.
 */
void PrepareHyperJumpShards(void)
{
    s16 i;
    s16 speed;
    s16 angle;

    for (i = 0; i < SHARDS; i++) {
        speed = rand() % 200;
        angle = rand() % FULL_TURN;
        hyper_jump_shard_places[i].vx = hyper_jump_shard_places[i].vy = hyper_jump_shard_places[i].vz = 0;
        hyper_jump_shard_steps[i].vx = rcos(angle) * speed >> 12;
        hyper_jump_shard_steps[i].vz = rsin(angle) * speed >> 12;
        hyper_jump_shard_steps[i].vy = -rand() % 100 - 100;
    }
}

/*
 * @routine m_hyper 801B12E8 MoveHyperJumpShards
 * WHAT IT DOES: Moves the shards of the dome by one frame.
 * HOW: Each falls faster by 20 a frame. One that is lower than its start goes back to that height and jumps up again.
 * Entry: nothing. Exit: nothing.
 */
void MoveHyperJumpShards(void)
{
    s16 i;

    for (i = 0; i < SHARDS; i++) {
        hyper_jump_shard_places[i].vx += hyper_jump_shard_steps[i].vx;
        hyper_jump_shard_places[i].vy += hyper_jump_shard_steps[i].vy;
        hyper_jump_shard_places[i].vz += hyper_jump_shard_steps[i].vz;
        hyper_jump_shard_steps[i].vy += 20;
        if (hyper_jump_shard_places[i].vy > 0) {
            hyper_jump_shard_places[i].vy = 0;
            hyper_jump_shard_steps[i].vy = -hyper_jump_shard_steps[i].vy;
        }
    }
}

/*
 * @routine m_hyper 801B1630 DrawHyperJumpRingTask
 * WHAT IT DOES: Draws one ring that spreads from the hit.
 * HOW: The ring grows from nothing and gets darker for 20 frames.
 * Entry: nothing; the running task has the place, and which of two models it is in stepD. Exit: nothing.
 */
void DrawHyperJumpRingTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX seen;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&hyper_jump_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = task->frame * 1200;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    hyper_jump_ring_request.fade = task->frame * 200;
    hyper_jump_ring_request.model = hyper_jump_ring_models[task->stepD];
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_ring_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B179C DrawHyperJumpRayTask
 * WHAT IT DOES: Draws one ray of the hit.
 * HOW: The ray goes round the upright axis and leans to and fro. It gets longer for 20 frames, then it gets darker for 20.
 * Entry: nothing; the running task has the place, the lean and the angle in step, the turn per frame in valueC, the length in valueD and
 *        the side it leans to in stepD. Exit: nothing.
 */
void DrawHyperJumpRayTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX seen;
    SVECTOR turn;

    task = &effect_tasks[current_effect_task];
    hyper_jump_ray_request.fade = task->frame < 20 ? 0 : (task->frame - 20) * 200;
    turn.vx = task->step.vx + (rsin(task->frame * 512) * 64 >> 12) * task->stepD;
    turn.vy = task->step.vy;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    hyper_jump_ray_scale.vy = task->valueD;
    ScaleMatrix(&matrix, &hyper_jump_ray_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_ray_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 20) {
            task->valueD += 120;
        }
        task->step.vy += task->valueC;
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B1958 DrawHyperJumpBreakTask
 * WHAT IT DOES: Draws the dome as it breaks into shards.
 * HOW: The shards turn by 256 a frame and get darker for 20 frames.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHyperJumpBreakTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX tumble;
    MATRIX seen;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&hyper_jump_shards_turn, &matrix);
    ScaleMatrix(&matrix, &hyper_jump_shards_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    RotMatrixYXZ(&hyper_jump_shards_turn, &tumble);
    RotMatrixX(task->frame * 256, &tumble);
    SetFarColor(0, 0, 0);
    hyper_jump_shards_request.fade = 128 - task->frame * 6;
    hyper_jump_packet_pointer = DrawHyperJumpShards(&hyper_jump_shards_request, battle_frame->depths, 12, hyper_jump_packet_pointer, hyper_jump_shard_places, &seen, &tumble);
    if (!battle_paused) {
        MoveHyperJumpShards();
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B1AC0 DrawHyperJumpDomeTask
 * WHAT IT DOES: Draws the dome of light over the hit.
 * HOW: Three models make the dome. Two of them go from one shape to another in 20 frames, point by point. Then the shards take over with
 *      another blast.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHyperJumpDomeTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shards;
    MATRIX matrix;
    MATRIX unusedMatrix;
    MATRIX seen;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *points;
    SVECTOR *point;
    s16 time;
    s16 i;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&hyper_jump_dome_turn, &matrix);
    hyper_jump_dome_scale.vx = hyper_jump_dome_scale.vy = hyper_jump_dome_scale.vz = task->frame * 200 + 0x2000;
    ScaleMatrix(&matrix, &hyper_jump_dome_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    hyper_jump_dome_request.model = (s32 *)&hyper_jump_dome_mesh_1;
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_dome_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    hyper_jump_dome_request.model = (s32 *)&hyper_jump_dome_mesh_2;
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_dome_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    hyper_jump_dome_request.model = hyper_jump_dome_model;
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_dome_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    if (!battle_paused) {
        time = task->frame;
        from = hyper_jump_dome_1_from;
        to = hyper_jump_dome_1_to;
        points = hyper_jump_dome_mesh_1.points;
        for (i = 0; i < DOME_POINTS; i++) {
            point = points + i;
            PlaceDomePoint(i, from, to, time, point);
        }
        from = hyper_jump_dome_2_from;
        to = hyper_jump_dome_2_to;
        points = hyper_jump_dome_mesh_2.points;
        for (i = 0; i < DOME_POINTS; i++) {
            point = points + i;
            PlaceDomePoint(i, from, to, time, point);
        }
        task->frame++;
        if (task->frame == DOME_FRAMES) {
            shards = &effect_tasks[StartEffectTask(DrawHyperJumpBreakTask)];
            shards->place.vx = task->place.vx;
            shards->place.vy = task->place.vy;
            shards->place.vz = task->place.vz;
            PlayBattleSoundAtActor(BLAST_SOUND, task->otherActor, 0);
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B1EA4 DrawHyperJumpForceTask
 * WHAT IT DOES: Draws the force round the weapon as it comes down.
 * HOW: The model hangs on a body part of the attacker and points the way he moved since the last frame. It lasts six frames.
 * Entry: nothing; the running task has the attacker in otherActor. Exit: nothing.
 */
void DrawHyperJumpForceTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX seen;
    MATRIX along;
    SVECTOR unused;

    task = &effect_tasks[current_effect_task];
    GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart7, &task->place);
    BuildDirectionMatrix(&hyper_jump_way, &along);
    RotMatrixYXZ(&hyper_jump_force_turn, &matrix);
    MulMatrix0(&along, &matrix, &matrix);
    ScaleMatrix(&matrix, &hyper_jump_force_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    hyper_jump_packet_pointer = DrawEffectModel(&hyper_jump_force_request, battle_frame->depths, 12, hyper_jump_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B2014 DirectHyperJumpTask
 * WHAT IT DOES: Runs Hyper Jump frame by frame.
 * HOW: Each frame notes how far the attacker moved. Frame 28 plays the sound of the jump, 54 starts the force round the weapon. Frame 60
 *      starts the dome, a ring, a flash and eight rays on the ground under the attacker. Frames 60, 62 and 64 add a ring each at other
 *      heights, and frames 60 to 79 three sparks each. Frame 80 tells the battle of the hits. The task ends after 100 frames.
 * Entry: nothing; the running task has the attacker in otherActor. Exit: nothing.
 */
void DirectHyperJumpTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    SVECTOR unused;
    SVECTOR place;
    SVECTOR unused2;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        GetActorBonePosition(task->otherActor, battleModels[task->otherActor].centerPart, &place);
        hyper_jump_way.vx = place.vx - hyper_jump_last_place.vx;
        hyper_jump_way.vy = place.vy - hyper_jump_last_place.vy;
        hyper_jump_way.vz = place.vz - hyper_jump_last_place.vz;
        hyper_jump_last_place.vx = place.vx;
        hyper_jump_last_place.vy = place.vy;
        hyper_jump_last_place.vz = place.vz;
        if (task->frame == 28) {
            PlayBattleSoundAtActor(JUMP_SOUND, task->otherActor, 0);
        }
        if (task->frame == 54) {
            piece = &effect_tasks[StartEffectTask(DrawHyperJumpForceTask)];
            piece->otherActor = task->otherActor;
            PlayBattleSoundAtActor(FORCE_SOUND, task->otherActor, 0);
        }
        if (task->frame == IMPACT) {
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].centerPart, &task->place);
            task->place.vy = 0;
            piece = &effect_tasks[StartEffectTask(DrawHyperJumpRingTask)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->stepD = 0;
            piece = &effect_tasks[StartEffectTask(DrawHyperJumpExplosion)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            for (i = 0; i < 8; i++) {
                piece = &effect_tasks[StartEffectTask(DrawHyperJumpRayTask)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                piece->step.vx = i / 4 * 256 + 512;
                piece->step.vy = i * 0x400;
                piece->valueC = 256;
                piece->valueD = 1000;
                piece->stepD = i / 4 * 2 - 1;
            }
            piece = &effect_tasks[StartEffectTask(DrawHyperJumpDomeTask)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            PlayBattleSoundAtActor(BLAST_SOUND, task->otherActor, 0);
        }
        if (task->frame >= IMPACT && task->frame < IMPACT + 6 && !(task->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawHyperJumpRingTask)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->place.vy += hyper_jump_ring_heights[(task->frame - IMPACT) / 2];
            piece->stepD = 1;
        }
        if (task->frame >= IMPACT && task->frame < IMPACT + 20) {
            for (i = 0; i < 3; i++) {
                angle = rand() % FULL_TURN;
                piece = &effect_tasks[StartEffectTask(DrawHyperJumpDust)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                piece->step.vx = rsin(angle) * 300 >> 12;
                piece->step.vz = rcos(angle) * 300 >> 12;
                piece->step.vy = -rand() % 100;
            }
        }
        if (task->frame == 80) {
            for (i = 0; i < ACTORS; i++) {
                if (hyper_jump_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(HIT_SOUND, task->otherActor, 0);
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hyper 801B254C StartHyperJump
 * WHAT IT DOES: Starts Hyper Jump.
 * HOW: Loads the textures, notes the targets and their middle, and starts the task that runs it.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartHyperJump(s32 targets, s32 attacker)
{
    StartEffectTask(HyperJumpPacketBufferTask);
    EffectTexturesLoad(hyper_jump_textures, 0, 0, 0);
    hyper_jump_targets = targets;
    GetTargetsCentre(targets, &hyper_jump_targets_centre);
    effect_tasks[StartEffectTask(DirectHyperJumpTask)].otherActor = attacker;
    PrepareHyperJumpShards();
}
