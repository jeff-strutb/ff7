/* Places on the world map: in which mesh they lie, the edges of the map, and the middle of the view. */
#include "world_sections.h"

#define MAP_WIDTH 0x48000
#define MAP_DEPTH 0x38000

extern s32 world_view_glides;
extern s32 first_meshes_are_done;
extern VECTOR world_view_centre;

/*
 * @routine world 800A6884 GetWorldMeshPlace
 * WHAT IT DOES: Splits a place into the column and row of its mesh and the place inside the mesh.
 * HOW: A mesh is 0x2000 on a side. A column or row outside the map comes in again on the other side.
 * Entry: the place, and where the three answers go. Each of those may be NULL. Exit: the answers.
 */
void GetWorldMeshPlace(VECTOR *place, SVECTOR *spot, s16 *column, s16 *row)
{
    if (column != NULL) {
        *column = place->vx >> 13;
        if (*column < 0) {
            *column += MESH_COLUMNS;
        } else if (*column >= MESH_COLUMNS) {
            *column -= MESH_COLUMNS;
        }
    }
    if (row != NULL) {
        *row = place->vz >> 13;
        if (*row < 0) {
            *row += MESH_ROWS;
        } else if (*row >= MESH_ROWS) {
            *row -= MESH_ROWS;
        }
    }
    if (spot != NULL) {
        spot->vx = place->vx & (MESH_SIZE - 1);
        spot->vy = 0;
        spot->vz = place->vz & (MESH_SIZE - 1);
    }
}

/*
 * @routine world 800A692C WrapWorldPosition
 * WHAT IT DOES: Brings a place outside the map in again on the other side.
 * HOW: Adds or takes the width and the depth of the map, once.
 * Entry: the place or NULL. Exit: the place is on the map.
 */
void WrapWorldPosition(VECTOR *place)
{
    if (place != NULL) {
        if (place->vx >= MAP_WIDTH) {
            place->vx -= MAP_WIDTH;
        } else if (place->vx < 0) {
            place->vx += MAP_WIDTH;
        }
        if (place->vz >= MAP_DEPTH) {
            place->vz -= MAP_DEPTH;
        } else if (place->vz < 0) {
            place->vz += MAP_DEPTH;
        }
    }
}

/*
 * @routine world 800A6994 MoveWorldViewCentre
 * WHAT IT DOES: Moves the middle of the view towards a place.
 * HOW: Gliding takes it a quarter of the way in each call, the shorter way round the map, and ends when it is within
 *      10. Without gliding it is there at once. The middle stays where it is while nobody leads the
 *      camera.
 * Entry: the place, and 1 to begin to glide, 0 to go on as it was, below 0 to stop gliding. Exit: nothing.
 */
void MoveWorldViewCentre(VECTOR *place, s32 glide)
{
    s32 away;

    if (GetWorldCameraMode() != 2) {
        if (glide < 0) {
            world_view_glides = 0;
        } else if (first_meshes_are_done) {
            world_view_glides |= glide;
        }
        if (world_view_glides) {
            if (place->vx - world_view_centre.vx > MAP_WIDTH / 2) {
                world_view_centre.vx += MAP_WIDTH;
            } else if (place->vx - world_view_centre.vx < -MAP_WIDTH / 2) {
                world_view_centre.vx -= MAP_WIDTH;
            }
            if (place->vz - world_view_centre.vz > MAP_DEPTH / 2) {
                world_view_centre.vz += MAP_DEPTH;
            } else if (place->vz - world_view_centre.vz < -MAP_DEPTH / 2) {
                world_view_centre.vz -= MAP_DEPTH;
            }
            world_view_centre.vx = (world_view_centre.vx * 3 + place->vx) >> 2;
            world_view_centre.vz = (world_view_centre.vz * 3 + place->vz) >> 2;
            WrapWorldPosition(&world_view_centre);
            away = ABS(place->vx - world_view_centre.vx);
            world_view_glides = away + ABS(place->vz - world_view_centre.vz) > 10;
        } else {
            world_view_centre = *place;
        }
    }
}

/*
 * @routine world 800A6B8C GetWorldViewCentre
 * WHAT IT DOES: Gives the middle of the view.
 * HOW: Copies it.
 * Entry: where it goes, or NULL. Exit: nothing.
 */
void GetWorldViewCentre(VECTOR *place)
{
    if (place != NULL) {
        *place = world_view_centre;
    }
}

/*
 * @routine world 800A6BCC GetWorldViewCentreSpot
 * WHAT IT DOES: Gives the middle of the view as a place inside its mesh. Nothing is known to call it.
 * HOW: Through GetWorldMeshPlace.
 * Entry: where it goes, or NULL. Exit: nothing.
 */
void GetWorldViewCentreSpot(SVECTOR *spot)
{
    if (spot != NULL) {
        GetWorldMeshPlace(&world_view_centre, spot, NULL, NULL);
    }
}

/*
 * @routine world 800A6C00 SetWorldPointMatrixLed
 * WHAT IT DOES: Loads the view's matrix, moved to a place, unless nobody leads the camera. Nothing is known to
 *               call it.
 * HOW: Through SetWorldPointMatrix.
 * Entry: the point, seen from the middle of the view. Exit: nothing.
 */
void SetWorldPointMatrixLed(SVECTOR *spot)
{
    if (GetWorldCameraMode() != 2) {
        SetWorldPointMatrix(spot);
    }
}
