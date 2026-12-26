/* The limit break Landscaper: a shot flies into the targets, a blast lifts the ground with everybody on it, and the ground breaks into pieces. */
#include "landscaper.h"

#define SHOT_FRAMES 10
#define BLAST_FRAMES 15
#define LIFT_FRAMES 30                  /* the ground rises, then it breaks */
#define GROUND_FRAMES 50
#define GROUND_BURST_FRAMES 30
#define FRAME_SHOT 32
#define FRAME_BLAST 42
#define FRAME_PICTURE 56
#define FRAME_GROUND 57
#define FRAME_END 112

#define COPY_PLACE(to, from) (to)->vx = (from)->vx, (to)->vy = (from)->vy, (to)->vz = (from)->vz

extern u8 landscaper_textures[];
extern SVECTOR landscaper_ground_start[];
extern SVECTOR landscaper_ground_end[];
extern GroundMesh landscaper_ground_mesh;
extern SpriteFrameRequest landscaper_burst_request;
extern LongAnimation *landscaper_burst_animations[2];
extern SVECTOR landscaper_growing_blast_turn;
extern ModelDrawRequest landscaper_growing_blast_request;
extern SVECTOR landscaper_shrinking_blast_turn;
extern ModelDrawRequest landscaper_shrinking_blast_request;
extern VECTOR landscaper_eruption_scale;
extern SVECTOR landscaper_eruption_turn;
extern ModelDrawRequest landscaper_eruption_request;
extern VECTOR landscaper_ground_scale;
extern SVECTOR landscaper_ground_turn;
extern ModelDrawRequest landscaper_ground_request;
extern s16 landscaper_flash_level;
extern RECT landscaper_stage_area;
extern SVECTOR landscaper_stage_eye;
extern u16 landscaper_texture_patch[2];
extern RECT landscaper_texture_patch_area;
extern SVECTOR landscaper_burst_turn;
extern SVECTOR landscaper_burst_offset;

extern void ImageQueueLoad(RECT *area, u16 *colours);

/*
 * @routine m_gaisei 801B1AF0 UpdateLandscaperBurst
 * WHAT IT DOES: Draws one burst and moves it on.
 * HOW: A sprite at twice its size, one of two animations. Its speed drops by a sixteenth in every frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place, the step and in stepD which animation it is. Exit: the packet pointer moves on.
 */
void UpdateLandscaperBurst(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    landscaper_burst_request.animation = (SpriteAnimation *)landscaper_burst_animations[task->stepD];
    landscaper_burst_request.frame = task->frame;
    DRAW_SPRITE(&landscaper_burst_request, landscaper_packets);
    if (!battle_paused) {
        task->step.vx -= task->step.vx / 16;
        task->step.vy -= task->step.vy / 16;
        task->step.vz -= task->step.vz / 16;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= landscaper_burst_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B1C70 UpdateLandscaperShot
 * WHAT IT DOES: Moves the shot towards the targets.
 * HOW: Each of its 10 frames leaves two bursts where it is, one that stands and one that rises, and throws up a piece from the ground below in a
 *      random direction.
 * Entry: nothing; the running task holds the place and the step. Exit: nothing.
 */
void UpdateLandscaperShot(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        made = &effect_tasks[StartEffectTask(UpdateLandscaperBurst)];
        made->place.vx = task->place.vx;
        made->place.vy = task->place.vy;
        made->place.vz = task->place.vz;
        made->step.vx = 0;
        made->step.vy = 0;
        made->step.vz = 0;
        made->stepD = 0;
        made = &effect_tasks[StartEffectTask(UpdateLandscaperBurst)];
        made->place.vx = task->place.vx;
        made->place.vy = task->place.vy;
        made->place.vz = task->place.vz;
        made->step.vx = 0;
        made->step.vy = -50;
        made->step.vz = 0;
        made->stepD = 1;
        made = &effect_tasks[StartEffectTask(UpdateLandscaperRock)];
        made->place.vx = task->place.vx;
        made->place.vz = task->place.vz;
        made->place.vy = 0;
        angle = rand() % 0x1000;
        made->step.vx = rcos(angle) * 100 >> 12;
        made->step.vz = rsin(angle) * 100 >> 12;
        made->step.vy = -rand() % 200 - 100;
        made->stepD = rand() % 3;
        task->frame++;
        if (task->frame == SHOT_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B1EA0 DrawLandscaperGrowingBlast
 * WHAT IT DOES: Draws the part of the blast that grows.
 * HOW: A model that starts from nothing and fades out in 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawLandscaperGrowingBlast(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&landscaper_growing_blast_turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 1000;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    landscaper_growing_blast_request.fade = task->frame * 256;
    DRAW_MODEL(&landscaper_growing_blast_request, landscaper_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == BLAST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B1FE0 DrawLandscaperShrinkingBlast
 * WHAT IT DOES: Draws the part of the blast that shrinks.
 * HOW: A model that starts at four times its size and fades out in 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawLandscaperShrinkingBlast(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&landscaper_shrinking_blast_turn, &world);
    scale.vx = scale.vy = scale.vz = 0x4000 - task->frame * 1000;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    landscaper_shrinking_blast_request.fade = task->frame * 256;
    DRAW_MODEL(&landscaper_shrinking_blast_request, landscaper_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == BLAST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B2128 DropActorFromLandscaper
 * WHAT IT DOES: Lets one actor fall when the ground under it is gone.
 * HOW: It flies up a little first. Where it stood at the start it lands, and if it is a target the battle is told of the hit.
 * Entry: nothing; the running task holds the actor's number as its target, and the speed in step. Exit: nothing.
 */
void DropActorFromLandscaper(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        battleModels[task->target].place.vy += task->step.vy;
        task->step.vy += 10;
        if (landscaper_actor_places[task->target].vy <= battleModels[task->target].place.vy) {
            battleModels[task->target].place.vy = landscaper_actor_places[task->target].vy;
            if (landscaper_targets >> task->target & 1) {
                ShowTargetHit(task->target);
                PlayBattleSoundAtActor(329, task->target, 64);
            }
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B226C FindLandscaperGroundPoints
 * WHAT IT DOES: Notes where the actors stand, and finds for each the point of the ground's mesh that is nearest to it.
 * HOW: Compares the squares of the distances along x and z.
 * Entry: nothing. Exit: the actors' places and the numbers of their points.
 */
void FindLandscaperGroundPoints(void)
{
    VECTOR place;
    VECTOR way;
    VECTOR square;
    SVECTOR *points;
    SVECTOR *point;
    u32 nearest;
    s16 count;
    s16 best;
    s16 i;
    s16 j;

    count = landscaper_ground_mesh.size / 8;
    points = landscaper_ground_mesh.points;
    for (i = 0; i < ACTORS; i++) {
        COPY_PLACE(&landscaper_actor_places[i], &battleModels[i].place);
        COPY_PLACE(&place, &battleModels[i].place);
        place.vx -= landscaper_center.vx;
        place.vy = 0;
        place.vz -= landscaper_center.vz;
        nearest = -1;
        best = 0;
        for (j = 0; j < count; j++) {
            point = &points[j];
            way.vx = point->vx;
            way.vy = point->vy;
            way.vz = point->vz;
            way.vx -= place.vx;
            way.vz -= place.vz;
            square.vx = way.vx * way.vx;
            square.vz = way.vz * way.vz;
            if (nearest > square.vx + square.vz) {
                nearest = square.vx + square.vz;
                best = j;
            }
        }
        landscaper_actor_points[i] = best;
    }
}

/*
 * @routine m_gaisei 801B2420 ClearLandscaperPieces
 * WHAT IT DOES: Puts all pieces of the ground in their places and gives each its speed.
 * HOW: The speed is 200 to 400 up and a little to a random side.
 * Entry: nothing. Exit: nothing.
 */
void ClearLandscaperPieces(void)
{
    s16 i;

    for (i = 0; i < PIECES; i++) {
        landscaper_piece_offsets[i].vx = landscaper_piece_offsets[i].vy = landscaper_piece_offsets[i].vz = 0;
        RandomPointOnSphere(-300, 100, &landscaper_piece_speeds[i]);
    }
}

/*
 * @routine m_gaisei 801B24B4 MoveLandscaperPieces
 * WHAT IT DOES: Moves the pieces of the broken ground.
 * HOW: Each falls faster by 20 a frame and bounces when it comes below its first height.
 * Entry: nothing. Exit: nothing.
 */
void MoveLandscaperPieces(void)
{
    s16 i;

    for (i = 0; i < PIECES; i++) {
        landscaper_piece_offsets[i].vx += landscaper_piece_speeds[i].vx;
        landscaper_piece_offsets[i].vy += landscaper_piece_speeds[i].vy;
        landscaper_piece_offsets[i].vz += landscaper_piece_speeds[i].vz;
        landscaper_piece_speeds[i].vy += 20;
        if (landscaper_piece_offsets[i].vy > 0) {
            landscaper_piece_offsets[i].vy = 0;
            landscaper_piece_speeds[i].vy = -landscaper_piece_speeds[i].vy;
        }
    }
}

/*
 * @routine m_gaisei 801B25F0 UpdateLandscaperEruption
 * WHAT IT DOES: Draws the eruption where the ground breaks.
 * HOW: A model for 30 frames, half clear and fading in the last 7. In the first 8 frames eight bursts a frame fly up and outwards from it.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void UpdateLandscaperEruption(void)
{
    MATRIX world;
    MATRIX unused;              /* never used; the original keeps room for it */
    MATRIX screen;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 i;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&landscaper_eruption_turn, &world);
    ScaleMatrix(&world, &landscaper_eruption_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    if (task->frame > 22) {
        landscaper_eruption_request.fade = (30 - task->frame) * 12;
        landscaper_eruption_request.flags = DRAW_HALF_CLEAR;
    }
    DRAW_MODEL(&landscaper_eruption_request, landscaper_packets);
    if (!battle_paused) {
        if (task->frame < 8) {
            for (i = 0; i < 8; i++) {
                made = &effect_tasks[StartEffectTask(UpdateLandscaperBurst)];
                landscaper_burst_offset.vx = 0;
                landscaper_burst_offset.vy = -1000;
                landscaper_burst_offset.vz = 0;
                landscaper_burst_turn.vx = rand() % 0x400;
                landscaper_burst_turn.vy = rand() % 0x1000;
                landscaper_burst_turn.vz = 0;
                RotMatrixYXZ(&landscaper_burst_turn, &world);
                ApplyMatrixSV(&world, &landscaper_burst_offset, &landscaper_burst_offset);
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                made->place.vx += landscaper_burst_offset.vx;
                made->place.vy += landscaper_burst_offset.vy;
                made->place.vz += landscaper_burst_offset.vz;
                made->step.vx = landscaper_burst_offset.vx / 2;
                made->step.vy = landscaper_burst_offset.vy / 2;
                made->step.vz = landscaper_burst_offset.vz / 2;
                made->stepD = 1;
            }
        }
        task->frame++;
        if (task->frame == GROUND_BURST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B28DC UpdateLandscaperGround
 * WHAT IT DOES: Lifts the ground under the targets and breaks it.
 * HOW: For 30 frames each point of the mesh goes from its first place to its last, the actors stand on their points, and three bursts a frame
 *      come out of random points. Then the mesh is drawn as loose pieces that fly up, turn and fade, and the actors fall. Ends at 50.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void UpdateLandscaperGround(void)
{
    MATRIX world;
    MATRIX own;
    MATRIX screen;
    MovingEffectTask *task;
    MovingEffectTask *made;
    SVECTOR *starts;
    SVECTOR *ends;
    SVECTOR *points;
    SVECTOR *start;
    SVECTOR *end;
    SVECTOR *point;
    s16 count;
    s16 i;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&landscaper_ground_turn, &world);
    ScaleMatrix(&world, &landscaper_ground_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    if (task->frame < LIFT_FRAMES) {
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        DRAW_MODEL(&landscaper_ground_request, landscaper_packets);
    } else {
        landscaper_ground_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
        landscaper_ground_request.fade = (GROUND_FRAMES - task->frame) * 16;
        RotMatrixYXZ(&landscaper_ground_turn, &own);
        RotMatrixX((task->frame - LIFT_FRAMES) * 400, &own);
        RotMatrixZ((task->frame - LIFT_FRAMES) * 200, &own);
        landscaper_packets = DrawLandscaperPieces(&landscaper_ground_request, battle_frame->depths, 12, landscaper_packets, landscaper_piece_offsets, &screen, &own);
    }
    if (!battle_paused) {
        if (task->frame < LIFT_FRAMES) {
            starts = landscaper_ground_start;
            ends = landscaper_ground_end;
            points = landscaper_ground_mesh.points;
            count = landscaper_ground_mesh.size / 8;
            for (i = 0; i < count; i++) {
                start = &starts[i];
                end = &ends[i];
                point = &points[i];
                point->vx = start->vx + (end->vx - start->vx) * task->frame / LIFT_FRAMES;
                point->vy = start->vy + (end->vy - start->vy) * task->frame / LIFT_FRAMES;
                point->vz = start->vz + (end->vz - start->vz) * task->frame / LIFT_FRAMES;
            }
            for (i = 0; i < 3; i++) {
                made = &effect_tasks[StartEffectTask(UpdateLandscaperBurst)];
                point = &points[rand() % count];
                made->place.vx = point->vx + landscaper_center.vx;
                made->place.vy = point->vy + landscaper_center.vy - 400;
                made->place.vz = point->vz + landscaper_center.vz;
                made->stepD = 1;
                made->step.vy = -200;
            }
            for (i = 0; i < ACTORS; i++) {
                point = &points[landscaper_actor_points[i]];
                battleModels[i].place.vy = point->vy;
            }
        } else {
            MoveLandscaperPieces();
        }
        if (task->frame == LIFT_FRAMES) {
            for (i = 0; i < ACTORS; i++) {
                made = &effect_tasks[StartEffectTask(DropActorFromLandscaper)];
                made->step.vy = -40;
                made->target = i;
            }
            PlayBattleSoundAtActor(338, -1, 64);
            made = &effect_tasks[StartEffectTask(UpdateLandscaperEruption)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
        }
        task->frame++;
        if (task->frame == GROUND_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B2DFC ShakeForLandscaperBlast
 * WHAT IT DOES: Lights the whole picture up and shakes the camera when the blast comes.
 * HOW: The light goes down by 64 a frame from what the program starts with. The point the camera looks at goes up and down by 32 for 40 frames.
 * Entry: nothing. Exit: the battle's packet pointer moves on.
 */
void ShakeForLandscaperBlast(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (landscaper_flash_level > 0) {
        battle_packet_pointer = AddScreenColour(landscaper_flash_level, landscaper_flash_level, landscaper_flash_level);
    }
    if (!battle_paused) {
        if (landscaper_flash_level > 0) {
            landscaper_flash_level -= 64;
        }
        camera_target.vy += 32 - task->frame % 2 * 64;
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B2EEC ShakeForLandscaperBlow
 * WHAT IT DOES: Shakes the camera when the shot is fired.
 * HOW: The point the camera looks at goes up and down, 60 at first and less in each of the 6 frames.
 * Entry: nothing. Exit: nothing.
 */
void ShakeForLandscaperBlow(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        camera_target.vy += (6 - task->frame) * 10 * (1 - task->frame % 2 * 2);
        task->frame++;
        if (task->frame == 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B2F9C RunLandscaper
 * WHAT IT DOES: Runs the limit break frame by frame.
 * HOW: Frame 32 fires the shot, 42 starts the blast with its light, 56 makes the picture of the ground and 57 lifts the ground. Ends at 112.
 * Entry: nothing; the running task holds the place the shot comes from, and the attacker. Exit: nothing.
 */
void RunLandscaper(void)
{
    MATRIX unused;              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == FRAME_SHOT) {
            made = &effect_tasks[StartEffectTask(UpdateLandscaperShot)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->step.vx = (landscaper_center.vx - task->place.vx) / SHOT_FRAMES;
            made->step.vy = (landscaper_center.vy - task->place.vy) / SHOT_FRAMES;
            made->step.vz = (landscaper_center.vz - task->place.vz) / SHOT_FRAMES;
            PlayBattleSoundAtActor(373, task->otherActor, 64);
            StartEffectTask(ShakeForLandscaperBlow);
        }
        if (task->frame == FRAME_BLAST) {
            made = &effect_tasks[StartEffectTask(DrawLandscaperGrowingBlast)];
            made->place.vx = landscaper_center.vx;
            made->place.vy = landscaper_center.vy;
            made->place.vz = landscaper_center.vz;
            made = &effect_tasks[StartEffectTask(DrawLandscaperShrinkingBlast)];
            made->place.vx = landscaper_center.vx;
            made->place.vy = landscaper_center.vy;
            made->place.vz = landscaper_center.vz;
            StartEffectTask(ShakeForLandscaperBlast);
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame == FRAME_PICTURE) {
            CopyStageForLandscaper(&landscaper_stage_eye, &landscaper_stage_area);
        }
        if (task->frame == FRAME_GROUND) {
            made = &effect_tasks[StartEffectTask(UpdateLandscaperGround)];
            made->place.vx = landscaper_center.vx;
            made->place.vy = landscaper_center.vy;
            made->place.vz = landscaper_center.vz;
            PlayBattleSoundAtActor(428, -1, 64);
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaisei 801B322C StartLandscaperTasks
 * WHAT IT DOES: Starts the whole limit break.
 * HOW: The buffer for drawing commands, the textures, two pixels of the ground's texture, the task that runs it all, the places of the attacker
 *      and of the targets' middle, whose x is set to 0, and the state of the ground.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartLandscaperTasks(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(LandscaperPacketBufferTask);
    landscaper_targets = targets;
    EffectTexturesLoad(landscaper_textures, 0, 0, 0);
    ImageQueueLoad(&landscaper_texture_patch_area, landscaper_texture_patch);
    task = &effect_tasks[StartEffectTask(RunLandscaper)];
    task->otherActor = attacker;
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetTargetsCentre(targets, &landscaper_center);
    landscaper_center.vx = 0;
    landscaper_stage_center.vx = landscaper_center.vx;
    landscaper_stage_center.vy = landscaper_center.vy;
    landscaper_stage_center.vz = landscaper_center.vz;
    FindLandscaperGroundPoints();
    ClearLandscaperPieces();
}
