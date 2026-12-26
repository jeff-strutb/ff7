/* The spell Haste: four clocks circle the target, fly to the camera and turn past it, while a part of them that is a mesh of 130 points
 * changes its shape twice. */
#include "../m_heatbu/special_effects.h"

#define MESH_POINTS 130
#define CLOCKS_CIRCLE 20                /* the frames before the clocks leave for the camera */

/* A model's points, with their size before them. */
typedef struct {
    s32 pointBytes;                     /* 000 */
    SVECTOR points[MESH_POINTS];        /* 004 */
} ClockMesh;

extern u8 haste_textures[];
extern s32 haste_second_model[];
extern ClockMesh haste_clock_mesh;
extern SVECTOR haste_shape_1[];
extern SVECTOR haste_shape_2[];
extern SVECTOR haste_shape_3[];
extern void *haste_packet_pointer;
extern MovingEffectTask *haste_packet_task;
extern s32 haste_targets;
extern SVECTOR haste_shape_steps[];

extern void gteMIMefunc(SVECTOR *points, SVECTOR *steps, s32 count, s32 part);
extern void HastePacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *a, VECTOR *b, VECTOR *axis);

/*
 * @routine m_heist 801B048C DrawHasteClock
 * WHAT IT DOES: Moves and draws one of the clocks.
 * HOW: A clock circles the middle of the target on an arm. After 20 frames each waits until it comes past one of four sides as the
 *      camera sees them: before, behind, left or right. From there it flies to a corner of the picture near the camera. Two models are
 *      drawn, the second a little further out; both grow for 20 frames.
 * Entry: nothing; the running task has the middle in its place, the turns in stepX, stepY and valueB, where on the circle the clock is in
 *        stepZ, the length of the arm in stepC, the size in valueD, its growth in stepD and the side in valueE. Exit: nothing.
 */
void DrawHasteClock(void)
{
    ShownEffectTask *task;
    SVECTOR turn;
    SVECTOR circle;
    SVECTOR arm;
    MATRIX first;
    MATRIX work;
    MATRIX second;
    VECTOR scale;
    VECTOR outward;
    VECTOR sight;
    VECTOR axis;
    s32 angle;
    s32 frames;

    task = RUNNING_TASK;
    turn.vx = task->valueC;
    turn.vy = task->stepX - 0x400 + task->stepZ;
    turn.vz = 0;
    RotMatrix(&turn, &first);
    turn.vz = task->valueB;
    RotMatrix(&turn, &second);
    circle.vx = 0;
    circle.vy = task->stepY + task->stepZ;
    circle.vz = 0;
    RotMatrix(&circle, &work);
    arm.vx = task->stepC;
    arm.vy = 0;
    arm.vz = 0;
    ApplyMatrix(&work, &arm, (VECTOR *)first.t);
    angle = task->frame * 3;
    arm.vx += angle > 60 ? 60 : angle;
    ApplyMatrix(&work, &arm, (VECTOR *)second.t);
    first.t[0] += task->place.vx;
    first.t[1] += task->place.vy;
    first.t[2] += task->place.vz;
    second.t[0] += task->place.vx;
    second.t[1] += task->place.vy;
    second.t[2] += task->place.vz;
    if (task->valueE == 0 && task->frame >= CLOCKS_CIRCLE) {
        outward.vx = task->place.vx - first.t[0];
        outward.vy = 0;
        outward.vz = task->place.vz - first.t[2];
        sight.vx = camera_target.vx - camera_eye.vx;
        sight.vy = 0;
        sight.vz = camera_target.vz - camera_eye.vz;
        VectorNormal(&outward, &outward);
        VectorNormal(&sight, &sight);
        angle = AngleBetweenVectors(&sight, &outward, &axis);
        if (angle <= 128) {
            task->valueE = 4;
        }
        if (angle >= 0x780 && angle <= 0x880) {
            task->valueE = 2;
        }
        if (angle >= 0x380 && angle <= 0x480) {
            if (axis.vy > 0) {
                task->valueE = 3;
            } else {
                task->valueE = 1;
            }
        }
    }
    if (task->valueE != 0) {
        switch (task->valueE) {
        case 2:
            circle.vx = 64;
            circle.vy = -80;
            circle.vz = 0;
            frames = 16;
            break;
        case 3:
            circle.vx = 32;
            circle.vy = 64;
            circle.vz = 0;
            frames = 12;
            break;
        case 4:
            circle.vx = -64;
            circle.vy = -96;
            circle.vz = 0;
            frames = 10;
            break;
        case 1:
            circle.vx = -80;
            circle.vy = 96;
            circle.vz = 0;
            frames = 21;
        }
        RotMatrix(&circle, &work);
        arm.vx = camera_eye.vx - camera_target.vx;
        arm.vy = camera_eye.vy - camera_target.vy;
        arm.vz = camera_eye.vz - camera_target.vz;
        ApplyMatrixSV(&battle_camera_matrix, &arm, &arm);
        ApplyMatrixSV(&work, &arm, &arm);
        TransposeMatrix(&battle_camera_matrix, &work);
        ApplyMatrixSV(&work, &arm, &arm);
        arm.vx += camera_target.vx;
        arm.vy += camera_target.vy;
        arm.vz += camera_target.vz;
        angle = task->frame - CLOCKS_CIRCLE;
        first.t[0] += (arm.vx - first.t[0]) / frames * angle;
        first.t[1] += (arm.vy - first.t[1]) / frames * angle;
        first.t[2] += (arm.vz - first.t[2]) / frames * angle;
        second.t[0] += (arm.vx - second.t[0]) / frames * angle;
        second.t[1] += (arm.vy - second.t[1]) / frames * angle;
        second.t[2] += (arm.vz - second.t[2]) / frames * angle;
    }
    scale.vx = scale.vy = scale.vz = task->valueD;
    CompMatrix(&battle_camera_matrix, &first, &work);
    ScaleMatrix(&work, &scale);
    SetRotMatrix(&work);
    SetTransMatrix(&work);
    FAST_REQUEST->model = (s32 *)&haste_clock_mesh;
    FAST_REQUEST->flags = DRAW_OWN_SHADE;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    haste_packet_pointer = DrawEffectModel(FAST_REQUEST, battle_frame->depths, 12, haste_packet_pointer);
    CompMatrix(&battle_camera_matrix, &second, &work);
    work.t[2] -= task->frame * 2;
    ScaleMatrix(&work, &scale);
    SetRotMatrix(&work);
    SetTransMatrix(&work);
    FAST_REQUEST->model = haste_second_model;
    haste_packet_pointer = DrawEffectModel(FAST_REQUEST, battle_frame->depths, 12, haste_packet_pointer);
    if (task->frame >= 41) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepX -= 256;
        task->valueB += 384;
        if (task->valueE != 0) {
            task->stepX += 384;
            task->valueC += 64;
        }
        if (task->valueE == 0) {
            task->stepY -= 256;
        }
        if (task->frame < CLOCKS_CIRCLE) {
            task->valueD += task->stepD;
        }
        if (task->frame < CLOCKS_CIRCLE || task->valueE != 0) {
            task->frame++;
        }
    }
}

/*
 * @routine m_heist 801B0C5C SetHasteClockShape
 * WHAT IT DOES: Gives the mesh of the clocks a shape.
 * HOW: Copies its 130 points.
 * Entry: shape: the points. Exit: nothing.
 */
void SetHasteClockShape(SVECTOR *shape)
{
    s32 i;

    for (i = 0; i < MESH_POINTS; i++) {
        haste_clock_mesh.points[i] = shape[i];
    }
}

/*
 * @routine m_heist 801B0CA8 MakeHasteShapeSteps
 * WHAT IT DOES: Works out how far each point of the mesh goes from one shape to another.
 * HOW: Subtracts the points one by one.
 * Entry: from, to: the two shapes. steps: takes the ways. Exit: nothing.
 */
void MakeHasteShapeSteps(SVECTOR *from, SVECTOR *to, SVECTOR *steps)
{
    s32 i;

    for (i = 0; i < MESH_POINTS; i++) {
        steps[i].vx = to[i].vx - from[i].vx;
        steps[i].vy = to[i].vy - from[i].vy;
        steps[i].vz = to[i].vz - from[i].vz;
    }
}

/*
 * @routine m_heist 801B0D00 RunHasteShapes
 * WHAT IT DOES: Changes the shape of the clocks' mesh, and tells the battle of the hits.
 * HOW: Goes from the first shape to the second in frames 1 to 6 and on to the third from frame 7. The library adds a part of the way to
 *      each point. Frame 20 reports the hits and ends the task.
 * Entry: nothing; the running task has how far the change is in valueD and its speed in stepD. Exit: nothing.
 */
void RunHasteShapes(void)
{
    ShownEffectTask *task;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame < 7) {
            if (task->frame == 1) {
                task->valueD = 0;
                task->stepD = 682;
                MakeHasteShapeSteps(haste_shape_1, haste_shape_2, haste_shape_steps);
            }
            SetHasteClockShape(haste_shape_1);
        } else {
            if (task->frame == 7) {
                task->valueD = 0;
                task->stepD = 819;
                MakeHasteShapeSteps(haste_shape_2, haste_shape_3, haste_shape_steps);
            }
            SetHasteClockShape(haste_shape_2);
        }
        gteMIMefunc(haste_clock_mesh.points, haste_shape_steps, MESH_POINTS, task->valueD);
        if (task->frame == 20) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & haste_targets) {
                    ShowTargetHit(i);
                }
            }
            task->state = -1;
        }
        task->valueD += task->stepD;
        if (task->valueD > 0x1000) {
            task->valueD = 0x1000;
        }
        task->frame++;
    }
}

/*
 * @routine m_heist 801B0E88 SetUpHaste
 * WHAT IT DOES: Starts the four clocks and the change of their shape.
 * HOW: Around a single target the circle fits its body, but is never wider than 1900. Around several it has a fixed size and height. The
 *      other three clocks are copies of the first, each a quarter of the circle further.
 * Entry: nothing; the targets are in the global. Exit: nothing; the task ends at once.
 */
void SetUpHaste(void)
{
    ShownEffectTask *clock;
    ShownEffectTask *copy;
    s32 single;
    s32 count;
    s32 i;

    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (1 << i & haste_targets) {
            count++;
            if (count == 1) {
                single = i;
            }
        }
    }
    clock = RUNNING_TASK;
    clock->state = -1;
    clock = START_TASK(RunHasteShapes);
    clock = START_TASK(DrawHasteClock);
    if (count == 1) {
        GetActorBonePosition(single, battleModels[single].centerPart, &clock->place);
        clock->stepC = battleModels[single].bodyRadius + 224;
        if (clock->stepC > 1900) {
            clock->stepC = 1900;
        }
    } else {
        GetTargetsCentre(haste_targets, &clock->place);
        clock->place.vy = -0x380;
        clock->stepC = 0x540;
    }
    clock->valueC = 0;
    clock->valueB = 0;
    clock->stepY = 0;
    clock->stepX = 0;
    clock->stepZ = 0;
    clock->valueD = 0x400;
    clock->stepD = 256;
    clock->valueE = 0;
    copy = START_TASK(DrawHasteClock);
    copy->place = clock->place;
    copy->valueC = 0;
    copy->valueB = 0;
    copy->stepY = 0;
    copy->stepX = 0;
    copy->stepZ = 0x400;
    copy->stepC = clock->stepC;
    copy->valueD = clock->valueD;
    copy->stepD = clock->stepD;
    copy->valueE = 0;
    copy = START_TASK(DrawHasteClock);
    copy->place = clock->place;
    copy->valueC = 0;
    copy->valueB = 0;
    copy->stepY = 0;
    copy->stepX = 0;
    copy->stepZ = 0x800;
    copy->stepC = clock->stepC;
    copy->valueD = clock->valueD;
    copy->stepD = clock->stepD;
    copy->valueE = 0;
    copy = START_TASK(DrawHasteClock);
    copy->place = clock->place;
    copy->valueC = 0;
    copy->valueB = 0;
    copy->stepY = 0;
    copy->stepX = 0;
    copy->stepZ = 0xC00;
    copy->stepC = clock->stepC;
    copy->valueD = clock->valueD;
    copy->stepD = clock->stepD;
    copy->valueE = 0;
    SetHasteClockShape(haste_shape_1);
}

/*
 * @routine m_heist 801B1170 StartHasteTasks
 * WHAT IT DOES: Loads the texture and starts Haste with its sound.
 * HOW: The task that changes the packet buffer comes first, then the one that sets up the clocks.
 * Entry: targets: the mask of the targets. Exit: nothing.
 */
void StartHasteTasks(s32 targets)
{
    haste_packet_task = &effect_tasks[StartEffectTask(HastePacketBufferTask)];
    EffectTexturesLoad(haste_textures, 0, 0, 0);
    StartEffectTask(SetUpHaste);
    haste_targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 83);
}
