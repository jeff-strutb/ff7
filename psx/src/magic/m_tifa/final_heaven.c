/* Final Heaven: Tifa gathers light in her fist, then one blow throws up the ground and the target with it. */
#include "tifa.h"

#define ROCK_KINDS 3
#define STREAKS 6                       /* in one frame */
#define MOST_TASKS 90
#define RAYS 7
#define RINGS 3
#define ROCKS 12
#define GROUND_PICTURE 7                /* the kind of a message to the battle */
#define PACKETS_LEFT 0x1B000            /* shadows are drawn only while the battle's packets stand below this */

/* actorLooks[].flags */
#define LOOK_SCRIPT_ENDED 0x02

typedef struct {
    u8 unk00[0xC];              /* 00 */
    u16 flags;                  /* 0C */
    u8 unk0E[0x66];             /* 0E */
} ActorLook;

extern s32 battle_frame_side;
extern u8 cinematicEffectActive;
extern ActorLook actorLooks[];
extern s16 effect_task_count;
extern s32 final_heaven_blast_model[];
extern s32 final_heaven_ring_model[];
extern u8 tifa_big_buffer[];
extern s32 *rock_models[ROCK_KINDS];
extern RECT tifa_ground_picture_area;
extern s32 rock_model_sizes[ROCK_KINDS];
extern s32 rock_sizes[ROCK_KINDS];
extern SVECTOR target_center;
extern SVECTOR tifa_step;

extern void WaitForEffectLoad(void);
extern void MeasureActorHeight(s32 actor, s16 *top, s16 *bottom);

/*
 * @routine m_tifa 801B9D18 DrawFinalHeavenTrailTask
 * WHAT IT DOES: Draws the trail of Tifa's hand in Final Heaven.
 * HOW: Until the frame in stepD each frame adds a point to the three lines, from places beside the hand. From then on the
 *      oldest point goes in each frame, and with the last one the task ends. The frame it was made in draws nothing.
 * Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
 */
void DrawFinalHeavenTrailTask(void)
{
    MovingEffectTask *task;
    TrailWork *work;
    TrailRing *middle;
    TrailRing *side;
    TrailRing *otherSide;
    SVECTOR *middlePoints;
    SVECTOR *sidePoints;
    SVECTOR *otherSidePoints;
    s32 at;
    s32 next;
    s32 step;
    s32 steps;

    task = &effect_tasks[current_effect_task];
    work = (TrailWork *)FAST_RAM;
    middle = &trail_lines[task->valueD];
    side = &trail_lines[task->valueD + 1];
    otherSide = &trail_lines[task->valueD + 2];
    middlePoints = trail_line_points[task->valueD];
    sidePoints = trail_line_points[task->valueD + 1];
    otherSidePoints = trail_line_points[task->valueD + 2];
    if (!battle_paused && task->frame < task->stepD) {
        work->offset.vx = -170;
        work->offset.vy = 0;
        work->offset.vz = -130;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &middlePoints[middle->head]);
        AddTifaTrailRecordPoint(middle, &middlePoints[middle->head]);
        work->offset.vx = -110;
        work->offset.vy = -120;
        work->offset.vz = -130;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &sidePoints[side->head]);
        AddTifaTrailRecordPoint(side, &sidePoints[side->head]);
        work->offset.vx = -110;
        work->offset.vy = 120;
        work->offset.vz = -130;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &otherSidePoints[otherSide->head]);
        AddTifaTrailRecordPoint(otherSide, &otherSidePoints[otherSide->head]);
    }
    if (!task->frame) {
        task->frame++;
    } else {
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        work->edgeFarColour = 0x201010;
        work->edgeColour = work->edgeBlended = 0x60000;
        work->middleFarColour = 0x785858;
        work->middleColour = work->middleBlended = 0x280202;
        at = middle->first;
        steps = middle->count - 1;
        TransformBeatRushPoints(work, side->points[at], otherSide->points[at], middle->points[at]);
        for (step = 1; step <= steps; at++, step++) {
            if (at >= middle->capacity) {
                at = 0;
            }
            next = at + 1;
            if (next >= middle->capacity) {
                next = 0;
            }
            work->lastScreen[0] = work->screen[0];
            work->lastScreen[1] = work->screen[1];
            work->lastScreen[2] = work->screen[2];
            work->lastDepth = work->depth;
            work->lastEdgeBlended = work->edgeBlended;
            work->lastMiddleBlended = work->middleBlended;
            TransformBeatRushPoints(work, side->points[next], otherSide->points[next], middle->points[next]);
            DrawBeatRushTrailStep(work, step, steps);
        }
        if (!battle_paused) {
            if (task->frame >= task->stepD) {
                middle->first++;
                side->first++;
                otherSide->first++;
                middle->count--;
                side->count--;
                otherSide->count--;
                if (middle->first >= middle->capacity) {
                    middle->first = side->first = otherSide->first = 0;
                }
                if (!middle->count) {
                    task->state = -1;
                }
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_tifa 801BA1A8 ThrowFinalHeavenTargetTask
 * WHAT IT DOES: Throws the target of Final Heaven up into the air.
 * HOW: Frame 0 keeps the target's place, finds the actors that stand at it and chooses how fast it goes up and turns. It turns round the
 *      middle of its body while it goes up and falls. Back at its own height it lies on the ground and is hit; the camera shakes for six more
 *      frames. All who stand with it follow. At frame 31 everything goes back. The top of the target is put into vx of target_top, but the
 *      height it lies at is read from vy, which this routine never sets.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void ThrowFinalHeavenTargetTask(void)
{
    SVECTOR place;
    SVECTOR turned;
    SVECTOR thrown;
    MATRIX turn;
    MovingEffectTask *task;
    s32 i;
    s32 actor;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            KEEP_TARGET_PLACE();
            FIND_FOLLOWERS(i);
            MeasureActorHeight(task->valueC, &target_top.vx, &target_bottom.vx);
            GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].centerPart, &target_center);
            task->step.vx = rand() % 180 + 168;
            task->step.vy = rand() % 208 + 150;
            task->step.vz = -(rand() % 100 + 650);
            task->step.pad = rand() % 14 + 38;
            target_step.vy = target_own_place.vy;
        } else {
            target_step.vy += task->step.vz;
            task->step.vz += task->step.pad;
            task->step.pad += task->step.pad >> 4;
            FIGHTERS[task->valueC].root.turn.vx += task->step.vx;
            FIGHTERS[task->valueC].root.turn.vz += task->step.vy;
            RotMatrixYXZ(&FIGHTERS[task->valueC].root.turn, &turn);
            place.vx = target_center.vx - target_own_place.vx;
            place.vy = target_center.vy - target_own_place.vy;
            place.vz = target_center.vz - target_own_place.vz;
            ApplyMatrixSV(&turn, &place, &turned);
            thrown.vx = target_own_place.vx + place.vx - turned.vx;
            thrown.vy = target_own_place.vy + place.vy - turned.vy + target_step.vy - target_center.vy;
            thrown.vz = target_own_place.vz + place.vz - turned.vz;
            if (target_step.vy < target_own_place.vy) {
                if (task->step.vx) {
                    FIGHTERS[task->valueC].root.place = thrown;
                }
            } else if (task->step.vx && task->step.vy) {
                FIGHTERS[task->valueC].root.place = target_own_place;
                FIGHTERS[task->valueC].root.place.vy = target_top.vy;
                FIGHTERS[task->valueC].root.turn.vx = 0x800;
                FIGHTERS[task->valueC].root.turn.vy = task->step.vx + task->step.vy << 2;
                FIGHTERS[task->valueC].root.turn.vz = 0;
                task->step.vy = 0;
                task->step.vx = 0;
                ShowTargetHit(task->valueC);
            }
            if (task->step.vy < 6) {
                cameraShakeY.y = (task->frame & 1) * 300;
                task->step.vy++;
            } else if (task->step.vy < 8 && !(task->frame & 1)) {
                cameraShakeY.y = 0;
            }
            MOVE_FOLLOWERS(i);
            if (task->frame >= 31) {
                cameraShakeY.y = 0;
                PUT_TARGET_BACK();
                PUT_FOLLOWERS_BACK(i, actor);
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_tifa 801BADB8 DrawFinalHeavenRockTask
 * WHAT IT DOES: Draws a rock that flies out of the ground, and its shadow.
 * HOW: The shadow is the same model without height, in black on the ground, turned by its own angle. In the last four frames it gets
 *      smaller. It goes into the battle's own packets, and only while these still have room. The rock ends when it is back in the ground
 *      or at the frame in target.
 * Entry: nothing; the running task has the place, the turn in step.vx and step.vz with their speeds in stepC and stepD, the speed upwards in
 *        step.vy, the size in valueC and the kind of rock in valueD. Exit: the packet pointers move on.
 */
void DrawFinalHeavenRockTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX flat;
    VECTOR scale;
    MovingEffectTask *task;
    s32 limit;
    s32 size;

    task = &effect_tasks[current_effect_task];
    turn.vx = task->step.vx;
    turn.vy = 0;
    turn.vz = task->step.vz;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(rock_models[task->valueD], DRAW_OWN_SHADE, 0, 32);
    SetFarColor(0, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    limit = !battle_frame_side ? 0x168000 : 0x184000;
    limit += PACKETS_LEFT;
    if (((s32)battle_packet_pointer & 0x7FFFFFFF) < limit) {
        turn.vx = 0;
        turn.vy = task->place.pad;
        turn.vz = 0;
        RotMatrix(&turn, &flat);
        flat.t[0] = task->place.vx;
        flat.t[1] = 0;
        flat.t[2] = task->place.vz;
        if (task->frame < task->target - 4) {
            size = task->valueC;
        } else {
            size = task->valueC - task->valueC / 4 * (task->frame - (task->target - 4));
        }
        scale.vx = scale.vz = size;
        scale.vy = 0;
        ScaleMatrix(&flat, &scale);
        CompMatrix(&battle_camera_matrix, &flat, &flat);
        SetRotMatrix(&flat);
        SetTransMatrix(&flat);
        SET_REQUEST(rock_models[task->valueD], DRAW_OWN_SHADE, 0x1000, 32);
        SetFarColor(0, 0, 0);
        battle_packet_pointer = DrawEffectModel(REQUEST, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (task->place.vy > 0) {
        task->state = -1;
    }
    if (task->frame >= task->target) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vy += task->step.vy;
        task->step.vy += task->step.pad;
        task->step.pad += task->step.pad >> 4;
        task->step.vx += task->stepC;
        task->step.vz += task->stepD;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801BB144 DrawFinalHeavenRingTask
 * WHAT IT DOES: Draws a ring that goes out from the target over the ground.
 * HOW: A model that turns round, wider in each frame and always of the same height. The growth loses a sixth in each frame. It fades to
 *      black from the frame in stepD to the one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the height in place.pad, the width in step.vx with its growth in step.vy, the turn in
 *        step.vz with its speed in step.pad. Exit: the packet pointer moves on.
 */
void DrawFinalHeavenRingTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vz;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vz = task->step.vx;
    scale.vy = task->place.pad;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(final_heaven_ring_model, DRAW_OWN_SHADE | DRAW_HALF_CLEAR, 0, 0);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 0x1000 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    SetFarColor(0, 0, 0);
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy / 6;
        task->step.vz += task->step.pad;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801BB364 DrawFinalHeavenBlastTask
 * WHAT IT DOES: Draws the blast on the ground under the target.
 * HOW: A model, larger in each frame. The growth loses a sixth in each frame. It gets darker from the frame in stepD to the one in
 *      valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx with its growth in step.vy, and the turn in step.vz. Exit: the packet
 *        pointer moves on.
 */
void DrawFinalHeavenBlastTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vz;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(final_heaven_blast_model, DRAW_HALF_CLEAR, 128, 32);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 128 - 128 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy / 6;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801BB568 DrawFinalHeavenBallTask
 * WHAT IT DOES: Draws the ball of light at Tifa's fist.
 * HOW: It waits for frame 12, grows until 17, then gets larger and smaller by turns until 67 and shrinks by an eighth in each frame after
 *      that. From 84 on it also fades to black, and it ends at frame 88.
 * Entry: nothing; the running task has the size in step.vx, its growth in step.vy and the angle for the change of size in step.vz. Exit: the
 *        packet pointer moves on.
 */
void DrawFinalHeavenBallTask(void)
{
    u32 colour;
    u32 fadedColour;
    u32 edgeColour;
    u32 fadedEdgeColour;
    MovingEffectTask *task;
    s32 fade;

    task = &effect_tasks[current_effect_task];
    if (task->frame < 12) {
        if (!battle_paused) {
            task->frame++;
        }
    } else {
        if (task->frame >= 84) {
            fade = (task->frame - 84) * 0x400;
        } else {
            fade = 0;
        }
        colour = 0x108888;
        edgeColour = 0x404;
        SetFarColor(0, 0, 0);
        DpqColor(&colour, fade, &fadedColour);
        DpqColor(&edgeColour, fade, &fadedEdgeColour);
        PlaceScaledBillboard(&tifa_fist, task->step.vx, -(task->step.vx >> 4));
        DrawTifaDisc((DiscWork *)FAST_RAM, RING_POINTS, fadedColour, fadedEdgeColour);
        if (task->frame >= 88) {
            task->state = -1;
        }
        if (!battle_paused) {
            if (task->frame < 18) {
                task->step.vx += task->step.vy;
            } else if (task->frame < 68) {
                task->step.vx += rsin(task->step.vz) * 240 >> 12;
                task->step.vz += 380;
            } else {
                task->step.vx -= task->step.vx >> 3;
                if (task->step.vx < 0) {
                    task->step.vx = 0;
                }
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_tifa 801BB734 DrawFinalHeavenStreakTask
 * WHAT IT DOES: Draws a streak of light that flies to Tifa's fist.
 * HOW: A half clear line in green that gets brighter, from its place back by the length in step.vx. It ends when it is near the fist, when it
 *      gets farther away again or when it has no length left.
 * Entry: nothing; the running task has the place, the length in step.vx with what it loses in step.vy, the speed in step.vz, the
 *      brightness in step.pad and the last two distances in valueD and stepD. Exit: the packet pointer moves on.
 */
void DrawFinalHeavenStreakTask(void)
{
    VECTOR way;
    SVECTOR end;
    s32 cue;
    s32 flag;
    MovingEffectTask *task;
    LINE_G2 *packet;
    s32 distance;
    s32 depth;
    u32 colour;

    task = &effect_tasks[current_effect_task];
    way.vx = tifa_fist.vx - task->place.vx;
    way.vy = tifa_fist.vy - task->place.vy;
    way.vz = tifa_fist.vz - task->place.vz;
    distance = VectorNormal(&way, &way);
    distance = SquareRoot0(distance);
    end.vx = task->place.vx + (-task->step.vx * way.vx >> 12);
    end.vy = task->place.vy + (-task->step.vx * way.vy >> 12);
    end.vz = task->place.vz + (-task->step.vx * way.vz >> 12);
    colour = (task->step.pad + 56) * 256 | 0x200020;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = tifa_next_packet;
    depth = RotTransPers(&task->place, (u32 *)&packet->x0, &cue, &flag);
    RotTransPers(&end, (u32 *)&packet->x1, &cue, &flag);
    setColour1(packet, colour);
    setColour0(packet, colour);
    setlen(packet, 4);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    packet++;
    tifa_next_packet = packet;
    task->valueD = task->stepD;
    task->stepD = distance;
    if (distance < 60 || task->valueD < task->stepD || task->step.vx < 0) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->step.vz * way.vx >> 12;
        task->place.vy += task->step.vz * way.vy >> 12;
        task->place.vz += task->step.vz * way.vz >> 12;
        task->step.vx -= task->step.vy;
        task->step.vy += task->step.vy >> 3;
        task->step.pad++;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801BBA30 DirectFinalHeavenTask
 * WHAT IT DOES: The timetable of Final Heaven.
 * HOW: The ball at the fist starts at frame 0. From 12 to 61 six streaks start in each frame and fly to it, while fewer than 90 tasks
 *      run. At 68 the ground round the target is drawn into the texture memory and the battle is told of it; 68 to 70 send out seven rays
 *      each. Tifa goes a third of the way to the target in each frame from 84 to 86. The blow lands at 85 with a flash, and the camera
 *      shakes until 94. At 89 the blast and three rings start and the target is thrown up; twelve rocks fly in each frame until 94. The
 *      stage gets dark in the first 16 frames and light again from 117. The task ends at frame 125.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectFinalHeavenTask(void)
{
    VECTOR way;
    VECTOR across;
    SVECTOR offset;
    MATRIX turn;
    SVECTOR piece;
    MovingEffectTask *task;
    MovingEffectTask *made;
    MovingEffectTask *flying;   /* a ray, a rock */
    EffectMessage *message;
    s32 distance;
    s32 width;
    s32 kind;
    s32 size;
    s32 i;
    s16 level;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -180;
    GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &offset, &tifa_fist);
    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            made = &effect_tasks[StartEffectTask(DrawFinalHeavenBallTask)];
            made->step.vx = 0;
            made->step.vy = 150;
            made->step.vz = 0;
            MakeTifaCirclePoints(RING_POINTS, 0x400);
        }
        if (task->frame == 12) {
            PlayEffectSound(32, GetSoundPan(&tifa_fist), 577);
        }
        if (task->frame >= 12 && task->frame <= 61) {
            width = task->frame >> 2;       /* not used */
            if (width > 8) {
                width = 8;
            }
            for (i = 0; i < STREAKS; i++) {
                if (effect_task_count >= MOST_TASKS) {
                    break;
                }
                made = &effect_tasks[StartEffectTask(DrawFinalHeavenStreakTask)];
                made->place = tifa_fist;
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = rand() % 0x1000 - 0x800;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                distance = task->frame * 9 + 350 + rand() % 240;
                made->place.vx += distance * way.vx >> 12;
                made->place.vy += distance * way.vy >> 12;
                made->place.vz += distance * way.vz >> 12;
                made->step.vx = rand() % 100 + 210;
                made->step.vy = (task->frame >> 1) + 16 + rand() % 16;
                made->step.vz = (task->frame >> 1) + 22 + rand() % 26;
                made->step.pad = (task->frame >> 1) + 10 + rand() % 56;
                made->valueD = made->stepD = 10000;
            }
        }
        if (task->frame == 68) {
            for (i = 0; i < FOLLOWERS; i++) {
                actorLooks[i].flags |= LOOK_SCRIPT_ENDED;
            }
            GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].centerPart, &task->place);
            i = FIGHTERS[task->valueC].bodyRadius + 300;
            if (i < 1000) {
                i = 1000;
            }
            if (i > 1900) {
                i = 1900;
            }
            task->step.vx = i + (i >> 1);
            piece.vx = task->place.vx;
            piece.vy = task->place.vz;
            piece.vz = piece.pad = i * 2;
            CopyFinalHeavenGround(&piece, &tifa_ground_picture_area);
            GetActorBonePosition(tifa_actor, FIGHTERS[tifa_actor].centerPart, &tifa_place);
            tifa_step.vx = (task->place.vx - tifa_place.vx) / 3;
            tifa_step.vz = (task->place.vz - tifa_place.vz) / 3;
            message = NewEffectMessage(GROUND_PICTURE);
            message->value = 26;
            message->data = tifa_big_buffer;
        }
        if (task->frame >= 68 && task->frame <= 70) {
            rays_middle = tifa_fist;
            for (i = 0; i < RAYS; i++) {
                flying = &effect_tasks[StartEffectTask(DrawTifaRayTask)];
                flying->target = 10;
                flying->otherActor = 1;
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = rand() % 0x1000 - 0x800;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                flying->place.vx = way.vx;
                flying->place.vy = way.vy;
                flying->place.vz = way.vz;
                flying->place.pad = rand() % 96 + 126;
                flying->valueC = flying->stepC = (rand() % 300 + 1000) / flying->target;
                flying->valueD = 4500;
                flying->stepD = 0;
                across.vx = -way.vy - way.vz;
                across.vy = way.vx - way.vz;
                across.vz = way.vx + way.vy;
                VectorNormal(&across, &across);
                distance = rand() % 0x1000;
                BuildAxisAngleMatrix(distance, &turn, &way);
                ApplyMatrixLV(&turn, &across, &across);
                flying->step.vx = across.vx;
                flying->step.vy = across.vy;
                flying->step.vz = across.vz;
            }
        }
        if (task->frame == 80) {
            WaitForEffectLoad();
            EffectTexturesLoad(tifa_big_buffer, 0, 0, 0);
        }
        if (task->frame == 82) {
            for (i = 0; i < FOLLOWERS; i++) {
                actorLooks[i].flags &= ~LOOK_SCRIPT_ENDED;
            }
        }
        if (task->frame == 85) {
            made = &effect_tasks[StartEffectTask(HitShortFlashTask)];
            made->place = task->place;
            made->step.vx = (task->step.vx * 3 << 12) / 1000;
        }
        if (task->frame == 89) {
            made = &effect_tasks[StartEffectTask(DrawFinalHeavenBlastTask)];
            made->place = task->place;
            made->place.vy = 0;
            made->step.vx = made->step.vy = (task->step.vx << 12) / 4290;
            made->step.vz = rand() % 0x1000;
            made->valueD = 18;
            made->stepD = 12;
            for (i = 0; i < RINGS; i++) {
                width = rand() % 100;
                distance = task->step.vx + 100 + i * (width + 100) + rand() % 200;
                made = &effect_tasks[StartEffectTask(DrawFinalHeavenRingTask)];
                made->place = task->place;
                made->place.vy = -(i * (width * 4 + 700) + 500 + rand() % 650);
                made->place.pad = 2293;
                made->step.vx = made->step.vy = (distance << 12) / 3750;
                made->step.vz = rand() % 0x1000;
                made->step.pad = rand() % 64 + 46;
                made->valueD = 18;
                made->stepD = 12;
            }
            PlayEffectSound(32, GetSoundPan(&task->place), 374);
        }
        if (task->frame >= 89 && task->frame <= 94) {
            distance = task->step.vx + (task->step.vx >> 1);
            width = distance * 2;
            for (i = 0; i < ROCKS; i++) {
                kind = rand() % ROCK_KINDS;
                flying = &effect_tasks[StartEffectTask(DrawFinalHeavenRockTask)];
                flying->place = task->place;
                flying->place.vx += rand() % width - distance;
                flying->place.vy += -(rand() % (distance >> 2) + 450);
                flying->place.vz += rand() % width - distance;
                flying->step.vy = -(rand() % 240 + 380);
                flying->step.pad = rand() % 16 + 24;
                flying->place.pad = flying->step.vx = flying->step.vz = rand() % 0x1000;
                flying->stepC = rand() % 180 + 96;
                flying->stepD = rand() % 200 + 78;
                size = (rock_sizes[kind] << 12) / rock_model_sizes[kind];
                flying->valueC = size * (rand() % 0x1600 + 0x500) >> 12;
                flying->valueD = kind;
                flying->target = rand() % 10 + 12;
                flying->otherActor = flying->target - 6;
            }
        }
        if (task->frame == 89) {
            effect_tasks[StartEffectTask(ThrowFinalHeavenTargetTask)].valueC = task->valueC;
        }
        if (task->frame == 11 || task->frame == 69) {
            StartFootDust(tifa_actor);
        }
        if (task->frame >= 82 && task->frame <= 87) {
            StartFootDust(tifa_actor);
        }
        if (task->frame >= 85 && task->frame <= 94) {
            cameraShakeY.y = (task->frame & 1) * 340;
        }
        if (task->frame >= 84 && task->frame <= 86) {
            FIGHTERS[tifa_actor].root.place.vx += tifa_step.vx;
            FIGHTERS[tifa_actor].root.place.vz += tifa_step.vz;
        }
        if (task->frame == 82) {
            made = &effect_tasks[StartEffectTask(DrawFinalHeavenTrailTask)];
            made->stepD = 10;
            made->valueD = trail_next_line;
            START_TRAIL_LINE(16);
            START_TRAIL_LINE(16);
            START_TRAIL_LINE(16);
        }
        if (task->frame < 16) {
            stage_colour_red.red = stage_colour_red.green = stage_colour_red.blue = 0;
            level = task->frame * 128;
        } else if (task->frame >= 117) {
            level = 0x800 - (task->frame - 117) * 256;
        } else {
            level = 0x800;
        }
        if (task->frame >= 125) {
            cameraShakeY.y = 0;
            level = 0;
            task->state = -1;
            cinematicEffectActive = 0;
        }
        stage_colour_red.level = level;
        task->frame++;
    }
}
