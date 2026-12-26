/* The ghosts of Satan Slam: they come out of the ground, turn towards their targets and leave a trail of light. */
#include "satan_slam.h"

#define GHOST_SIZE 7045
#define GHOST_REACH 1200                /* it has arrived when it is this near */
#define TRAIL_SPRITE_SIZE 8000

extern s32 satan_ghost_model[];
extern GhostPlan satan_ghost_plans[GHOSTS];
extern VECTOR satan_ghost_front;
extern TintedSpriteRequest satan_trail_sprite;
extern s32 satan_ghost_count;
extern Ghost satan_ghosts[GHOSTS];
extern GhostTrail satan_ghost_trails[GHOSTS];
extern SVECTOR satan_trail_places[GHOSTS][GHOST_TRAIL];

/*
 * @routine m_satan 801B4350 ClearSatanSlamTrails
 * WHAT IT DOES: Empties the trails of all ghosts.
 * HOW: Sets their counts and every place to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearSatanSlamTrails(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < GHOSTS; i++) {
        satan_ghost_trails[i].next = satan_ghost_trails[i].first = satan_ghost_trails[i].count = 0;
        for (j = 0; j < GHOST_TRAIL; j++) {
            satan_ghost_trails[i].places[j] = 0;
        }
    }
}

/*
 * @routine m_satan 801B43B0 AddSatanSlamTrailPlace
 * WHAT IT DOES: Adds a place to a ghost's trail.
 * HOW: The places go round in a list. When it is full the oldest one drops out.
 * Entry: the trail, the place. Exit: nothing.
 */
void AddSatanSlamTrailPlace(GhostTrail *trail, SVECTOR *place)
{
    s32 next;
    s32 first;
    s32 count;

    next = trail->next;
    first = trail->first;
    count = trail->count;
    trail->places[next] = place;
    next++;
    count++;
    if (count >= GHOST_TRAIL) {
        count = GHOST_TRAIL;
    }
    if (next >= GHOST_TRAIL) {
        next = 0;
    }
    if (next == first) {
        first++;
        count--;
        if (count < 0) {
            count = 0;
        }
        if (first >= GHOST_TRAIL) {
            first = 0;
        }
    }
    trail->next = next;
    trail->first = first;
    trail->count = count;
}

/*
 * @routine m_satan 801B4424 ClearSatanSlamGhosts
 * WHAT IT DOES: Takes all ghosts away.
 * HOW: Sets their number and their flags to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearSatanSlamGhosts(void)
{
    s32 i;

    satan_ghost_count = 0;
    for (i = 0; i < GHOSTS; i++) {
        satan_ghosts[i].flags = 0;
    }
}

/*
 * @routine m_satan 801B4454 MoveSatanSlamGhost
 * WHAT IT DOES: Moves a ghost one frame on towards its target and turns its model that way.
 * HOW: Its way is turned towards the target, by no more than its limit when it has one. It has arrived when the target is near enough,
 *      unless that is its second one. A step cut short at the target is worked out and then replaced by the full one. The model is
 *      turned from its own front to the way it flies, in one turn or first level and then up or down.
 * Entry: the ghost. Exit: its place, way, matrix and measurements.
 */
void MoveSatanSlamGhost(Ghost *ghost)
{
    VECTOR axis;
    VECTOR secondAxis;
    MATRIX matrix;
    MATRIX secondMatrix;
    s32 distance;
    s32 angle;

    ghost->targetWay.vx = ghost->target.vx - ghost->place.vx;
    ghost->targetWay.vy = ghost->target.vy - ghost->place.vy;
    ghost->targetWay.vz = ghost->target.vz - ghost->place.vz;
    distance = SquareRoot0(VectorNormal(&ghost->targetWay, &ghost->targetWay));
    if (distance <= ghost->nearEnough) {
        if (!(ghost->flags & GHOST_HAS_SECOND_TARGET)) {
            ghost->flags |= GHOST_ARRIVED;
        }
    } else {
        ghost->flags &= ~(GHOST_ARRIVED | GHOST_HAS_SECOND_TARGET);
    }
    ghost->distance = distance;
    if (ghost->flags & GHOST_STOPS_AT_TARGET && distance > ghost->speed) {
        distance = ghost->speed;
    }
    distance = ghost->speed;
    ghost->moved = distance;
    angle = AngleBetweenVectors(&ghost->way, &ghost->targetWay, &axis);
    ghost->targetAngle = angle;
    if (ghost->flags & GHOST_TURNS_SLOWLY && angle > ghost->turnLimit) {
        angle = ghost->turnLimit;
    }
    ghost->turned = angle;
    BuildAxisAngleMatrix(angle, &matrix, &axis);
    ApplyMatrixLV(&matrix, &ghost->way, &ghost->way);
    ghost->lastPlace = ghost->place;
    ghost->place.vx += distance * ghost->way.vx >> 12;
    ghost->place.vy += distance * ghost->way.vy >> 12;
    ghost->place.vz += distance * ghost->way.vz >> 12;
    if (ghost->flags & GHOST_KEEPS_AXIS) {
        angle = AngleBetweenVectors(&ghost->front, &ghost->way, &axis);
        BuildAxisAngleMatrix(angle, &ghost->matrix, &axis);
    } else {
        axis.vx = ghost->way.vx;
        axis.vy = 0;
        axis.vz = ghost->way.vz;
        VectorNormal(&axis, &axis);
        angle = AngleBetweenVectors(&ghost->front, &axis, &secondAxis);
        BuildAxisAngleMatrix(angle, &matrix, &secondAxis);
        angle = AngleBetweenVectors(&axis, &ghost->way, &secondAxis);
        BuildAxisAngleMatrix(angle, &secondMatrix, &secondAxis);
        MulMatrix0(&secondMatrix, &matrix, &ghost->matrix);
    }
}

/*
 * @routine m_satan 801B46C0 UpdateSatanSlamGhost
 * WHAT IT DOES: Shows one ghost with its trail.
 * HOW: Moves it and adds its new place to the trail. When it has arrived it goes on level towards its second target, which then rises a
 *      little in every frame. The model fades out from frame 43 and the trail grows darker with it. The trail is a row of sprites, each
 *      further on in its animation. Two records on its stack are never used.
 * Entry: nothing; the running task holds the size, the number of the plan and the number of the ghost. Exit: the packet pointer moves
 *        on.
 */
void UpdateSatanSlamGhost(void)
{
    SVECTOR unusedTurn;
    MATRIX matrix;
    VECTOR scale;
    VECTOR way;
    VECTOR unusedWay;
    SVECTOR place;
    ShownEffectTask *task;
    Ghost *ghost;
    GhostTrail *trail;
    ModelDrawRequest *request;
    u8 bright;
    s32 size;
    s32 n;
    s32 i;

    task = RUNNING_TASK;
    ghost = &satan_ghosts[task->stepC];
    trail = &satan_ghost_trails[task->stepC];
    if (!battle_paused) {
        MoveSatanSlamGhost(ghost);
        satan_trail_places[task->stepC][trail->next] = ghost->place;
        AddSatanSlamTrailPlace(trail, &satan_trail_places[task->stepC][trail->next]);
    }
    switch (task->valueC) {
    case 0:
        if (ghost->flags < 0) {
            ApplyMatrixSV(&satan_ground_space, &satan_ghost_plans[task->stepY].secondTarget, &place);
            place.vx += satan_ground_space.t[0];
            place.vy += satan_ground_space.t[1];
            place.vz += satan_ground_space.t[2];
            way.vx = place.vx - ghost->place.vx;
            way.vy = 0;
            way.vz = place.vz - ghost->place.vz;
            VectorNormal(&way, &way);
            i = GHOST_REACH;
            ghost->target.vx = ghost->place.vx + (i * way.vx >> 12);
            ghost->target.vy = ghost->place.vy;
            ghost->target.vz = ghost->place.vz + (i * way.vz >> 12);
            ghost->turnLimit = satan_ghost_plans[task->stepY].secondTurnLimit;
            ghost->flags |= GHOST_HAS_SECOND_TARGET;
            task->valueC = 1;
        }
        break;
    case 1:
        ghost->target.vy -= 5;
    }
    matrix = satan_ground_space;
    MulMatrix2(&ghost->matrix, &matrix);
    matrix.t[0] = ghost->place.vx;
    matrix.t[1] = ghost->place.vy;
    matrix.t[2] = ghost->place.vz;
    scale.vx = scale.vy = scale.vz = task->stepX;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = satan_ghost_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 43) {
        n = task->frame - 43;
        request->fade = n * 341;
        bright = 64 - n * 5;
    } else {
        request->fade = 0;
        bright = 64;
    }
    SetFarColor(0, 0, 0);
    satan_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, satan_packet_pointer);
    satan_trail_sprite.colour.r = satan_trail_sprite.colour.g = satan_trail_sprite.colour.b = bright;
    size = TRAIL_SPRITE_SIZE;
    n = trail->first;
    for (i = 0; i < trail->count; n++, i++) {
        if (n >= GHOST_TRAIL) {
            n = 0;
        }
        satan_trail_sprite.frame = i * 2;
        PlaceScaledBillboard(trail->places[n], size, -(size >> 4));
        satan_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&satan_trail_sprite, battle_frame->depths, 12, satan_packet_pointer);
    }
    if (task->frame >= 55) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_satan 801B4B98 StartSatanSlamGhosts
 * WHAT IT DOES: Lets the ghosts out of the ground, each at its frame.
 * HOW: A table holds their frames, places, targets and speeds, all measured from the ground's middle. A ghost that comes out gets a
 *      task of its own and the first place of its trail.
 * Entry: nothing. Exit: nothing.
 */
void StartSatanSlamGhosts(void)
{
    SVECTOR place;
    VECTOR way;
    ShownEffectTask *task;
    ShownEffectTask *ghostTask;
    s32 count;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame >= 0 && task->frame < 10) {
            count = satan_ghost_count;
            for (i = 0; i < GHOSTS; i++) {
                if (satan_ghost_plans[i].frame != task->frame) {
                    continue;
                }
                satan_ghost_plans[i].frame = -1;
                ghostTask = START_TASK(UpdateSatanSlamGhost);
                ghostTask->stepX = GHOST_SIZE;
                ghostTask->stepY = i;
                ghostTask->valueC = 0;
                ghostTask->stepC = count;
                satan_ghosts[count].flags |= GHOST_TURNS_SLOWLY;
                ApplyMatrixSV(&satan_ground_space, &satan_ghost_plans[i].start, &place);
                satan_ghosts[count].place.vx = place.vx + satan_ground_space.t[0];
                satan_ghosts[count].place.vy = place.vy + satan_ground_space.t[1];
                satan_ghosts[count].place.vz = place.vz + satan_ground_space.t[2];
                ApplyMatrixSV(&satan_ground_space, &satan_ghost_plans[i].target, &place);
                satan_ghosts[count].target.vx = place.vx + satan_ground_space.t[0];
                satan_ghosts[count].target.vy = place.vy + satan_ground_space.t[1];
                satan_ghosts[count].target.vz = place.vz + satan_ground_space.t[2];
                VectorNormal(&satan_ghost_plans[i].way, &way);
                ApplyMatrixLV(&satan_ground_space, &way, &satan_ghosts[count].way);
                satan_ghosts[count].turnLimit = satan_ghost_plans[i].turnLimit;
                satan_ghosts[count].speed = satan_ghost_plans[i].speed;
                satan_ghosts[count].nearEnough = GHOST_REACH;
                ApplyMatrixLV(&satan_ground_space, &satan_ghost_front, &satan_ghosts[count].front);
                satan_trail_places[count][0] = satan_ghosts[count].place;
                AddSatanSlamTrailPlace(&satan_ghost_trails[count], satan_trail_places[count]);
                count++;
            }
            satan_ghost_count = count;
        }
        if (task->frame >= 12) {
            task->state = -1;
        }
        task->frame++;
    }
}
