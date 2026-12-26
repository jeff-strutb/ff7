/* Satellite Beam, the second part: columns of light come down, on the targets and beside them. */
#include "satellite_beam.h"

#define SPLINTERS 15

extern s32 satellite_blast_turning_mesh[];
extern s32 satellite_blast_second_mesh[];
extern s32 satellite_blast_first_mesh[];
extern ModelDrawRequest satellite_column_request;
extern ModelDrawRequest satellite_blast_request;
extern SVECTOR satellite_blast_turn;
extern ModelDrawRequest satellite_ring_request;
extern MATRIX satellite_ring_matrix;
extern TintedSpriteRequest satellite_splinter_request;
extern ModelDrawRequest satellite_glow_request;
extern MATRIX satellite_glow_matrix;
extern MATRIX *satellite_glow_work;
extern ModelDrawRequest satellite_thin_column_request;

/*
 * @routine m_s_beam 801B0E84 DrawSatelliteBeamColumn
 * WHAT IT DOES: Draws the column of light that hits a place.
 * HOW: A model that stands upright and is turned about that axis to the camera, then moved along the line of sight by the task's own
 *      amount. It has its full width for 10 frames, gets thinner for 5 and ends.
 * Entry: nothing; the running task holds the place, the turn in step and, in valueD, how far it moves to the camera. Exit: the packet pointer
 *      moves on.
 */
void DrawSatelliteBeamColumn(void)
{
    MATRIX *matrix;
    MovingEffectTask *task;
    VECTOR *scale;
    s32 age;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(FAST_RAM + 0x20);
    age = task->frame;
    if (age < 10) {
        scale->vx = scale->vz = 0x800;
        scale->vy = 0x800;
    } else {
        age -= 10;
        if (age < 5) {
            scale->vx = scale->vz = age * -0x800 / 5 + 0x800;
            scale->vy = 0x800;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    OrthonormalizeFromSecondColumn(matrix);
    ScaleMatrix(matrix, scale);
    VectorNormal((VECTOR *)matrix->t, scale);
    matrix->t[0] -= task->valueD * scale->vx >> 12;
    matrix->t[1] -= task->valueD * scale->vy >> 12;
    matrix->t[2] -= task->valueD * scale->vz >> 12;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    DRAW_MODEL(&satellite_column_request, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B1084 DrawSatelliteBeamBlast
 * WHAT IT DOES: Draws the blast where the column hits the ground.
 * HOW: Two models that grow for 20 frames and get darker after the fifth, then a third one twice as large with a turn of its own.
 * Entry: nothing; the running task holds the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawSatelliteBeamBlast(void)
{
    MATRIX *view;
    MATRIX *matrix;
    MovingEffectTask *task;
    VECTOR *scale;
    s32 age;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(FAST_RAM + 0x20);
    view = (MATRIX *)(FAST_RAM + 0x30);
    age = task->frame;
    if (age < 5) {
        satellite_blast_request.fade = 0;
    } else {
        age -= 5;
        if (age < 15) {
            satellite_blast_request.fade = (age << 12) / 15;
        } else {
            task->state = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = (task->frame << 12) / 20;
    RotMatrixYXZ(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&battle_camera_matrix, matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    SetFarColor(0, 0, 0);
    satellite_blast_request.model = satellite_blast_first_mesh;
    DRAW_MODEL(&satellite_blast_request, satellite_packet_pointer);
    satellite_blast_request.model = satellite_blast_second_mesh;
    DRAW_MODEL(&satellite_blast_request, satellite_packet_pointer);
    RotMatrixYXZ(&satellite_blast_turn, matrix);
    scale->vx = scale->vy = scale->vz = scale->vx * 2;
    ScaleMatrix(matrix, scale);
    CompMatrix(&battle_camera_matrix, matrix, view);
    SetRotMatrix(view);
    satellite_blast_request.model = satellite_blast_turning_mesh;
    DRAW_MODEL(&satellite_blast_request, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B1304 DrawSatelliteBeamRing
 * WHAT IT DOES: Draws one ring of the pile that rises over the place that was hit.
 * HOW: A model that gets darker for 3 frames and ends.
 * Entry: nothing; the running task holds the place and the size in stepC. Exit: the packet pointer moves on.
 */
void DrawSatelliteBeamRing(void)
{
    MATRIX *view;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    view = (MATRIX *)FAST_RAM;
    satellite_ring_request.fade = (task->frame << 12) / 3;
    satellite_ring_matrix.m[0][0] = satellite_ring_matrix.m[1][1] = satellite_ring_matrix.m[2][2] = task->stepC;
    satellite_ring_matrix.t[0] = task->place.vx;
    satellite_ring_matrix.t[1] = task->place.vy;
    satellite_ring_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &satellite_ring_matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&satellite_ring_request, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 3) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_s_beam 801B144C StartSatelliteBeamRings
 * WHAT IT DOES: Starts the rings, each higher and larger than the one before.
 * HOW: One ring in each of 13 frames, 100 up each time. The last two begin a frame or two later in their own course, so that they are darker.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void StartSatelliteBeamRings(void)
{
    MovingEffectTask *ring;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        ring = &effect_tasks[StartEffectTask(DrawSatelliteBeamRing)];
        ring->place = task->place;
        ring->stepC = task->frame * 0xC00 / 13 + 0x400;
        if (task->frame > 10) {
            ring->frame = task->frame - 10;
        }
        task->place.vy -= 100;
        task->frame++;
        if (task->frame >= 13) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_s_beam 801B1550 DrawSatelliteBeamSplinter
 * WHAT IT DOES: Draws one splinter that is thrown out and moves it on.
 * HOW: A sprite that turns about two axes, solid for 10 frames, then half clear and darker for 5. Each frame takes a sixteenth of its speed away
 *      and lets it fall faster.
 * Entry: nothing; the running task holds the place, the step and, in stepC and valueD, how fast it turns. Exit: the packet pointer moves on.
 */
void DrawSatelliteBeamSplinter(void)
{
    MATRIX *matrix;
    SVECTOR *turn;
    MovingEffectTask *task;
    s32 age;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    turn = (SVECTOR *)(FAST_RAM + 0x20);
    age = task->frame;
    if (age < 10) {
        *(u32 *)&satellite_splinter_request.red = 0x2C808080;
    } else {
        age -= 10;
        if (age < 5) {
            satellite_splinter_request.red = satellite_splinter_request.green = satellite_splinter_request.blue = age * -128 / 5 + 128;
            satellite_splinter_request.code = 0x2E;
        } else {
            task->state = -1;
            return;
        }
    }
    turn->vx = task->frame * task->stepC;
    turn->vy = task->frame * task->valueD;
    turn->vz = 0;
    RotMatrixYXZ(turn, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    DRAW_SPRITE(&satellite_splinter_request, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vx = task->step.vx * 0xF00 >> 12;
        task->step.vy = (task->step.vy * 0xF00 >> 12) + 60;
        task->step.vz = task->step.vz * 0xF00 >> 12;
    }
}

/*
 * @routine m_s_beam 801B1760 DrawSatelliteBeamGroundGlow
 * WHAT IT DOES: Draws the glow that spreads over the ground from the place that was hit.
 * HOW: A model that gets eight times as wide in 10 frames while its fade value goes from 128 towards 0. It goes into the farthest list, so that all
 *      else is drawn over it.
 * Entry: nothing; the running task holds the place and the size in stepC. Exit: the packet pointer moves on.
 */
void DrawSatelliteBeamGroundGlow(void)
{
    s32 part;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    part = (task->frame << 12) / 10;
    satellite_glow_request.fade = (part * -128 >> 12) + 128;
    part = (part * 0xE00 >> 12) + 0x200;
    satellite_glow_matrix.m[0][0] = satellite_glow_matrix.m[1][1] = satellite_glow_matrix.m[2][2] = task->stepC * part >> 12;
    satellite_glow_matrix.t[0] = task->place.vx;
    satellite_glow_matrix.t[1] = 0;
    satellite_glow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &satellite_glow_matrix, satellite_glow_work);
    SetRotMatrix(satellite_glow_work);
    SetTransMatrix(satellite_glow_work);
    satellite_packet_pointer = DrawEffectModel(&satellite_glow_request, &battle_frame->depths[FARTHEST_DEPTH], 0, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_s_beam 801B18D8 RunSatelliteBeamImpact
 * WHAT IT DOES: Runs what happens at one place that is hit.
 * HOW: Frame 0 starts the column on the ground. Frame 1 starts the blast, the rings, 15 splinters thrown up at random angles and the glow on the
 *      ground, shows the hit if a target stands there, and ends the task.
 * Entry: nothing; the running task holds the place and, in valueC, the target's number or -1. Exit: nothing.
 */
void RunSatelliteBeamImpact(void)
{
    MovingEffectTask *started;
    MATRIX *matrix;
    SVECTOR *turn;
    s32 i;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        turn = (SVECTOR *)FAST_RAM;
        matrix = (MATRIX *)(FAST_RAM + 0x08);
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamColumn)];
            started->place = task->place;
            started->place.vy = 0;
            started->step.vx = satellite_column_lean;
            started->step.vy = 0;
            started->step.vz = 0;
            started->valueD = -1000;
        }
        if (task->frame == 1) {
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamBlast)];
            started->place = task->place;
            started->step.vx = 0;
            started->step.vy = 0;
            started->step.vz = 0;
            started = &effect_tasks[StartEffectTask(StartSatelliteBeamRings)];
            started->place = task->place;
            for (i = 0; i < SPLINTERS; i++) {
                started = &effect_tasks[StartEffectTask(DrawSatelliteBeamSplinter)];
                started->place = task->place;
                turn->vx = 0;
                turn->vy = rand() & 0xFFF;
                turn->vz = -((rand() & 0x1FF) + 0x200);
                RotMatrixYXZ(turn, matrix);
                turn->vx = rand() % 300 + 500;
                turn->vy = 0;
                turn->vz = 0;
                ApplyMatrixSV(matrix, turn, &started->step);
                started->stepC = rand() & 0x3F;
                started->valueD = rand() & 0x3F;
            }
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamGroundGlow)];
            started->place = task->place;
            started->stepC = 0x2000;
            if (task->valueC != -1) {
                ShowTargetHit(task->valueC);
            }
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B1BA4 DrawSatelliteBeamStray
 * WHAT IT DOES: Draws the thin column of a shot beside the targets.
 * HOW: Like the column that hits, but a quarter as wide; it has its full width for 5 frames, gets thinner for 5 and ends.
 * Entry: nothing; the running task holds the place, the turn in step and, in valueD, how far it moves to the camera. Exit: the packet pointer
 *      moves on.
 */
void DrawSatelliteBeamStray(void)
{
    MATRIX *matrix;
    MovingEffectTask *task;
    VECTOR *scale;
    s32 age;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(FAST_RAM + 0x20);
    age = task->frame;
    if (age < 5) {
        scale->vx = scale->vz = 0x200;
        scale->vy = 0x800;
    } else {
        age -= 5;
        if (age < 5) {
            scale->vx = scale->vz = age * -0x200 / 5 + 0x200;
            scale->vy = 0x800;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    OrthonormalizeFromSecondColumn(matrix);
    ScaleMatrix(matrix, scale);
    VectorNormal((VECTOR *)matrix->t, scale);
    matrix->t[0] -= task->valueD * scale->vx >> 12;
    matrix->t[1] -= task->valueD * scale->vy >> 12;
    matrix->t[2] -= task->valueD * scale->vz >> 12;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    DRAW_MODEL(&satellite_thin_column_request, satellite_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B1DA8 StartSatelliteBeamStrays
 * WHAT IT DOES: Lets thin columns come down at random places round the targets.
 * HOW: Every third frame starts one with a small glow on the ground under it. It ends after 33 frames.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartSatelliteBeamStrays(void)
{
    MovingEffectTask *column;
    MovingEffectTask *task;
    MovingEffectTask *glow;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame % 3 == 0) {
            column = &effect_tasks[StartEffectTask(DrawSatelliteBeamStray)];
            column->place.vx = satellite_targets_middle.vx + (rand() % (STRAY_RANGE * 2) - STRAY_RANGE);
            column->place.vy = 0;
            column->place.vz = satellite_targets_middle.vz + (rand() % (STRAY_RANGE * 2) - STRAY_RANGE);
            column->step.vx = satellite_column_lean;
            column->step.vy = 0;
            column->step.vz = 0;
            column->valueD = -300;
            glow = &effect_tasks[StartEffectTask(DrawSatelliteBeamGroundGlow)];
            glow->place = column->place;
            glow->stepC = 0x800;
        }
        task->frame++;
        if (task->frame >= 33) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_s_beam 801B1F78 StartSatelliteBeamImpact
 * WHAT IT DOES: Starts one hit of the beam, at an actor or beside the targets.
 * HOW: If the actor is a target, the place is under its middle. If not, it is a random place round the targets, and nobody is hit.
 * Entry: an actor's number. Exit: nothing.
 */
void StartSatelliteBeamImpact(s32 actor)
{
    MovingEffectTask *hit;

    hit = &effect_tasks[StartEffectTask(RunSatelliteBeamImpact)];
    if (satellite_targets & 1 << actor) {
        GetActorBonePosition(actor, battleModels[actor].centerPart, &hit->place);
        hit->place.vy = 0;
        hit->valueD = battleModels[actor].bodyRadius;
        hit->valueC = actor;
    } else {
        hit->place.vx = satellite_targets_middle.vx + (rand() % (STRAY_RANGE * 2) - STRAY_RANGE);
        hit->place.vy = 0;
        hit->place.vz = satellite_targets_middle.vz + (rand() % (STRAY_RANGE * 2) - STRAY_RANGE);
        hit->valueD = 1000;
        hit->valueC = -1;
    }
}
