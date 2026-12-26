/* The chocobos that run along the path chocobo_path.c has found: one comes to the player, or one that was let go
 * runs away and is gone at the end. */
#include "chocobo_path.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* The model of each of the three walkers. */
#define WALKER_KIND(walker) (chocobo_walk_way == 3 ? 4 : (walker) == 1 ? 41 : (walker) == 2 ? 42 : 38)

/* What a walker does, chocobo_walk_marks. */
#define SEARCHES 1              /* has to choose the next triangle */
#define FORWARD 2               /* goes on from the start of the path, else back to it */
#define WAITS 4                 /* has just been put on the path */
#define WALKS 8

extern VECTOR chocobo_walk_aims[3];
extern PathStep *chocobo_walk_steps[3];
extern s32 chocobo_walk_marks[3];
extern s32 chocobo_walk_angles[3];
extern s32 chocobo_walk_distances[3];
extern s32 chocobo_walk_way;
extern s32 chocobo_walk_follow;

void SetWorldCameraMode(s32);
void SetWorldPlayerControl(s32, s32);
void SetForcedViewDistance(s32);
void SetForcedViewPitch(s32);
s32 HasActiveEntityRider(void);
void RemoveActiveWorldEntity(void);
void RemoveActiveEntityRider(void);
void MakeActiveEntityPlayer(void);
s32 GetActiveEntityModel(void);
void SetActiveEntityDirection(s16);
s32 SelectEntityByModel(s32);
void PlaceActiveEntity(VECTOR *);
void GetActiveEntityPosition(VECTOR *);
void MoveActiveEntity(s32, s32);
void CallEntityScript(s32, s32);
void CallWorldSystemScript(s32);
void RotateWorldOffset(SVECTOR *, s16);
void RunChocoboPathSearch(void);
void RequestWorldDismount(void);

/*
 * @routine world 800B2638 GetPathPointPlace
 * WHAT IT DOES: Gives the middle of a triangle of the path as a place on the map.
 * HOW: The mean of the three corners and the corner of the mesh. The height is 0.
 * Entry: the step of the path, and where to put the place. Exit: nothing.
 */
void GetPathPointPlace(PathStep *step, VECTOR *place)
{
    WorldTriangle *triangle;
    SVECTOR *vertices;

    if (place) {
        triangle = step->triangle;
        vertices = step->mesh->vertices;
        place->vx = (vertices[triangle->vertexA].vx + vertices[triangle->vertexB].vx + vertices[triangle->vertexC].vx) / 3
            + (step->mesh->column << 13);
        place->vy = 0;
        place->vz = (vertices[triangle->vertexA].vz + vertices[triangle->vertexB].vz + vertices[triangle->vertexC].vz) / 3
            + (step->mesh->row << 13);
    }
}

/*
 * @routine world 800B271C PlaceChocoboOnPath
 * WHAT IT DOES: Puts a chocobo on the path that was found.
 * HOW: The current model's kind says which of the three walkers it is: 41 the second, 42 the third, any other the
 *      first. In way 1 it starts at the far end and comes to the start. In way 2 it goes from the third triangle to
 *      the far end. In way 3 it goes there from the first, and a model of kind 4 is moved. Works only while a path
 *      is ready.
 * Entry: the way, 1 to 3. Exit: chocobo_walk_way.
 */
void PlaceChocoboOnPath(s32 way)
{
    VECTOR place;
    s32 kind;
    s32 walker;

    if (chocobo_path_state == 2) {
        kind = GetActiveEntityModel();
        walker = kind == 41 ? 1 : kind == 42 ? 2 : 0;
        switch (way) {
        case 1:
            chocobo_walk_steps[walker] = chocobo_path_end;
            chocobo_walk_marks[walker] = WAITS | SEARCHES;
            GetPathPointPlace(chocobo_walk_steps[walker], &place);
            PlaceActiveEntity(&place);
            break;
        case 2:
            chocobo_walk_steps[walker] = MIN(&chocobo_path[2], chocobo_path_end);
            chocobo_walk_marks[walker] = WAITS | FORWARD | SEARCHES;
            GetPathPointPlace(chocobo_walk_steps[walker], &place);
            PlaceActiveEntity(&place);
            break;
        case 3:
            chocobo_walk_steps[walker] = MIN(chocobo_path, chocobo_path_end);
            SelectEntityByModel(4);
            GetPathPointPlace(chocobo_walk_steps[walker], &place);
            PlaceActiveEntity(&place);
            chocobo_walk_marks[walker] = WAITS | FORWARD | SEARCHES;
            break;
        }
        chocobo_walk_way = way;
    }
}

/*
 * @routine world 800B28CC EndChocoboWalk
 * WHAT IT DOES: Ends the walk of a chocobo that has come to the end of its path.
 * HOW: In way 3 it is removed. In way 1 its rider becomes the player's, or, when it carries nobody, script 5 of its
 *      kind starts. In way 2 it is removed with the one it carries.
 * Entry: the walker. Exit: nothing.
 */
void EndChocoboWalk(s32 walker)
{
    SelectEntityByModel(WALKER_KIND(walker));
    switch (chocobo_walk_way) {
    case 3:
        RemoveActiveWorldEntity();
        chocobo_walk_way = 0;
        break;
    case 1:
        if (HasActiveEntityRider()) {
            MakeActiveEntityPlayer();
            RequestWorldDismount();
        } else {
            CallEntityScript(GetActiveEntityModel(), 5);
        }
        break;
    case 2:
        RemoveActiveEntityRider();
        RemoveActiveWorldEntity();
        break;
    }
}

/*
 * @routine world 800B29CC MoveChocobosOnPath
 * WHAT IT DOES: Moves the chocobos on their path by one frame.
 * HOW: Each goes 120 straight to its aim. When the distance to the aim grows again, it takes the next triangle of the
 *      path; the aim is halfway between the middles of this one and the one after. At either end of the path the walk
 *      is over, and near the farm also within 2000 of its gate. After way 2 the player gets the control and the view
 *      back.
 * Entry: nothing. Exit: nothing.
 */
void MoveChocobosOnPath(void)
{
    SVECTOR step;
    VECTOR place;
    VECTOR next;
    s32 distance;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (chocobo_walk_marks[i]) {
            SelectEntityByModel(WALKER_KIND(i));
            GetActiveEntityPosition(&place);
            if (chocobo_walk_marks[i] & WAITS) {
                if (!place.vx && !place.vz) {
                    GetPathPointPlace(chocobo_walk_steps[i], &place);
                    PlaceActiveEntity(&place);
                } else {
                    chocobo_walk_marks[i] += 4;
                }
            } else if (chocobo_walk_marks[i] & WALKS) {
                if (chocobo_walk_marks[i] & SEARCHES) {
                    chocobo_walk_marks[i] &= ~SEARCHES;
                    chocobo_walk_steps[i] += (chocobo_walk_marks[i] & FORWARD) - 1;
                    GetPathPointPlace(chocobo_walk_steps[i], &chocobo_walk_aims[i]);
                    if (chocobo_walk_steps[i] > chocobo_path && chocobo_walk_steps[i] < chocobo_path_end) {
                        GetPathPointPlace(chocobo_walk_steps[i] + (chocobo_walk_marks[i] & FORWARD) - 1, &next);
                        chocobo_walk_aims[i].vx = (next.vx + chocobo_walk_aims[i].vx) >> 1;
                        chocobo_walk_aims[i].vz = (next.vz + chocobo_walk_aims[i].vz) >> 1;
                    }
                    chocobo_walk_angles[i] = GetAngleToWorldPoint(&place, &chocobo_walk_aims[i]);
                    chocobo_walk_distances[i] = 32767;
                }
                step.vx = step.vy = 0;
                step.vz = 120;
                SetActiveEntityDirection(chocobo_walk_angles[i]);
                RotateWorldOffset(&step, chocobo_walk_angles[i]);
                MoveActiveEntity(step.vx, step.vz);
                distance = ABS(place.vx - chocobo_walk_aims[i].vx) + ABS(place.vz - chocobo_walk_aims[i].vz);
                if (distance > chocobo_walk_distances[i]) {
                    chocobo_walk_marks[i] = chocobo_walk_marks[i] & FORWARD
                        ? (chocobo_walk_steps[i] >= chocobo_path_end ? 0 : chocobo_walk_marks[i] | SEARCHES)
                        : (chocobo_walk_steps[i] <= chocobo_path + i + (i > 0) ? 0 : chocobo_walk_marks[i] | SEARCHES);
                }
                chocobo_walk_distances[i] = distance;
                if (chocobo_path_by_farm) {
                    if (ABS(place.vx - FARM_X) + ABS(place.vz - FARM_Z) < 2000) {
                        chocobo_walk_marks[i] = 0;
                    }
                }
                if (!chocobo_walk_marks[i]) {
                    EndChocoboWalk(i);
                    if (chocobo_walk_way == 2 && (i == 2 || (i == 1 && !SelectEntityByModel(42)))) {
                        SetWorldCameraMode(0);
                        SetWorldPlayerControl(1, 5);
                    }
                }
            }
        }
    }
}

/*
 * @routine world 800B2E90 UpdateChocoboPath
 * WHAT IT DOES: One frame of the chocobos that walk by themselves.
 * HOW: Does a step of the search for the path. When AwaitChocoboPath has asked for it, the end of the search gives the
 *      player the control back without a path, or starts script 8 of the map with one. A chocobo that was let go is put
 *      on the path as soon as the search has ended. Then all walk on.
 * Entry: nothing. Exit: nothing.
 */
void UpdateChocoboPath(void)
{
    RunChocoboPathSearch();
    if (chocobo_walk_follow) {
        if (chocobo_path_state == 3) {
            chocobo_walk_follow = 0;
            chocobo_path_state = 0;
            SetWorldPlayerControl(1, 5);
        } else if (chocobo_path_state == 2) {
            SetWorldCameraMode(1);
            SetForcedViewDistance(6000);
            SetForcedViewPitch(1500);
            CallWorldSystemScript(8);
            chocobo_walk_follow = 0;
        }
    }
    if (chocobo_walk_way == 3 && (chocobo_path_state == 2 || chocobo_path_state == 3) && !chocobo_walk_marks[0] && !chocobo_walk_marks[1]) {
        PlaceChocoboOnPath(3);
    }
    MoveChocobosOnPath();
}

/*
 * @routine world 800B2F94 SetChocoboPathStep
 * WHAT IT DOES: Sets the way the chocobos walk the path.
 * HOW: Keeps it for EndChocoboWalk, MoveChocobosOnPath and UpdateChocoboPath; see PlaceChocoboOnPath.
 * Entry: the way, 0 to 3. Exit: chocobo_walk_way.
 */
void SetChocoboPathStep(s32 way)
{
    chocobo_walk_way = way;
}

/*
 * @routine world 800B2FA4 GetChocoboPathResult
 * WHAT IT DOES: Tells how the search for the path ended.
 * HOW: Looks at the state of the search.
 * Entry: nothing. Exit: 1 with a path, -1 without one, 0 when it has not ended.
 */
s32 GetChocoboPathResult(void)
{
    return chocobo_path_state == 2 ? 1 : chocobo_path_state == 3 ? -1 : 0;
}

/*
 * @routine world 800B2FD0 IsChocoboWalking
 * WHAT IT DOES: Tells whether a chocobo is on its way along the path.
 * HOW: Looks at the three walkers.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsChocoboWalking(void)
{
    return chocobo_walk_marks[0] || chocobo_walk_marks[1] || chocobo_walk_marks[2];
}

/*
 * @routine world 800B3018 AwaitChocoboPath
 * WHAT IT DOES: Has the end of the search for the path start what follows it.
 * HOW: Sets the mark UpdateChocoboPath looks at. An old result is forgotten; a search that runs goes on. Nothing is known
 *      to reach it.
 * Entry: nothing. Exit: chocobo_walk_follow.
 */
void AwaitChocoboPath(void)
{
    chocobo_walk_follow = 1;
    if (chocobo_path_state != 1) {
        chocobo_path_state = 0;
    }
}
