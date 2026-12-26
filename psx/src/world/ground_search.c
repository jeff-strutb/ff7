/* The search for the ground below a place of the world map, and which kinds of ground a model may stand on. */
#include "world_map.h"

/* Bits 5 to 7 of a ground word: the script that runs when the player comes there. 7 stands for none to land on. */
#define GROUND_KIND(ground) ((ground) & 0x1F)
#define GROUND_SCRIPT(ground) ((ground) & 0xE0)

/* A ground word is made of two bytes of a triangle. */
#define GROUND_OF(triangle) ((triangle)->ground | (triangle)->flags << 8)

/* How many triangles a model keeps from its last searches. */
#define KNOWN 6

/* The kinds of ground each model may go to, one bit for each. */
#define ON_BRIDGE 0x20006000
#define ON_FOOT 0x721B6F83
#define BY_CAR 0x331B6F13
#define ON_CHOCOBO 0x321B6F83
#define TO_LAND 0x021B6F83
#define BY_PLANE_LOW 0x70
#define BY_PLANE_OUT 0x20800
#define BY_SUBMARINE 0x04048008
#define KIND_8 0x04040008

#define SPOT ((SVECTOR *)0x1F8003F8)

extern s32 chocobo_ground_bits[];

s32 HasPlayerEntityFreeHeight(void);
s32 GetTriangleHeight(WorldTriangle *, SVECTOR *, s32 *);

/*
 * @routine world 800A1710 CanModelStandOnGround
 * WHAT IT DOES: Says whether a model of a kind may stand on a ground.
 * HOW: Each kind has a word with a bit for every kind of ground. On ground 13 and 14 the player's own model may
 *      go only to 13, 14 and 29. While the player gets off, the words are those of the place to stand on, and
 *      ground with script 7 is refused for most. A model in the air may be anywhere unless it lands.
 * Entry: the ground word and the kind of model. Exit: 1 or 0.
 */
s32 CanModelStandOnGround(s32 ground, u8 kind)
{
    s32 is_open;
    s32 on_bridge;

    is_open = GROUND_SCRIPT(ground) != 0xE0;
    on_bridge = (GetPlayerTerrain() == 13 || GetPlayerTerrain() == 14) && GetPlayerEntityModel() == kind;
    switch (kind) {
    case 0:
    case 1:
    case 2:
        return (on_bridge ? ON_BRIDGE : ON_FOOT) >> GROUND_KIND(ground) & 1;
    case 4:
        if (GetWorldDismountStep() == 2) {
            return (on_bridge ? ON_BRIDGE : ON_CHOCOBO) >> GROUND_KIND(ground) & 1 && is_open;
        }
        return (on_bridge ? ON_BRIDGE : ON_CHOCOBO) >> GROUND_KIND(ground) & 1;
    case 19:
        if (GetWorldDismountStep() == 2) {
            return (on_bridge ? ON_BRIDGE : ON_CHOCOBO) >> GROUND_KIND(ground) & 1 && is_open;
        }
        return (on_bridge ? ON_BRIDGE : chocobo_ground_bits[GetWorldChocoboColour()]) >> GROUND_KIND(ground) & 1;
    case 3:
        if (GetWorldDismountStep() == 2) {
            return TO_LAND >> GROUND_KIND(ground) & 1 && is_open;
        }
        return world_lift_direction >= 0 ? 1 : !GROUND_KIND(ground);
    case 5:
        if (HasPlayerEntityFreeHeight()) {
            if (GetWorldDismountStep() == 2) {
                return BY_PLANE_LOW >> GROUND_KIND(ground) & 1;
            }
            return world_lift_direction >= 0 ? 1 : BY_PLANE_LOW >> GROUND_KIND(ground) & 1;
        }
        if (GetWorldDismountStep() == 2) {
            return BY_PLANE_OUT >> GROUND_KIND(ground) & 1;
        }
        return BY_PLANE_LOW >> GROUND_KIND(ground) & 1;
    case 6:
        if (GetWorldDismountStep() == 2) {
            return TO_LAND >> GROUND_KIND(ground) & 1 && is_open;
        }
        return BY_CAR >> GROUND_KIND(ground) & 1;
    case 13:
        if (GetWorldDismountStep() == 2) {
            return TO_LAND >> GROUND_KIND(ground) & 1 && is_open;
        }
        return BY_SUBMARINE >> GROUND_KIND(ground) & 1;
    case 8:
        return KIND_8 >> GROUND_KIND(ground) & 1;
    case 100:
        return GROUND_KIND(ground) == 7;
    default:
        return 1;
    }
}

/*
 * @routine world 800A19FC FindWorldGround
 * WHAT IT DOES: Finds the triangle below a place in a mesh that a model may stand on.
 * HOW: Tries the triangles the model stood on last, then all of the mesh. Of several, one above the other, the
 *      one nearest to the height given is taken; for kinds 3 and 5 and under water the one with the lowest
 *      number for its height. A triangle found new goes to the front of the ones the model keeps. If the model may not stand
 *      there, none is found.
 * Entry: the mesh, the place in it, the triangles kept or NULL, the height, where the triangle and the ground
 *      word go or NULL, and the kind of the model.
 * Exit: 1 when there is such ground; then the height is that of the ground.
 */
s32 FindWorldGround(WorldMesh *mesh, SVECTOR *place, Ground *known, s16 *height, WorldTriangle **out, s16 *terrain,
    u8 kind)
{
    s32 y;
    SVECTOR *spot;
    Ground *entry;
    WorldTriangle *triangle;
    WorldTriangle *best;
    s32 start;
    s32 nearest;
    s32 away;
    s32 found;
    s32 ground;
    s32 best_ground;
    s32 best_y;

    spot = SPOT;
    *spot = *place;
    start = *height;
    nearest = 0x7FFFFFFF;
    found = 0;
    best = NULL;
    if (known != NULL) {
        for (entry = known; entry < known + KNOWN && found <= 0; entry++) {
            if (entry->triangle != NULL && entry->block_x == mesh->column && entry->block_z == mesh->row
                && GetTriangleHeight(entry->triangle, spot, &y)) {
                best_ground = GROUND_OF((WorldTriangle *)entry->triangle);
                best_y = y;
                found = -1;
                if (CanModelStandOnGround(best_ground, kind)) {
                    best = entry->triangle;
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        for (triangle = mesh->triangles; triangle < mesh->triangles + mesh->triangleCount; triangle++) {
            if (GetTriangleHeight(triangle, spot, &y)) {
                ground = GROUND_OF(triangle);
                away = kind != 3 && kind != 5 && world_map_kind != MAP_UNDERWATER ? ABS(y - start) : y;
                if (away < nearest) {
                    found++;
                    nearest = away;
                    best = triangle;
                    best_ground = ground;
                    best_y = y;
                }
            }
        }
        if (found != 0) {
            if (known != NULL && best != NULL) {
                for (entry = known + KNOWN - 2; entry >= known; entry--) {
                    entry[1] = entry[0];
                }
                known->triangle = best;
                known->block_x = mesh->column;
                known->block_z = mesh->row;
            }
            if (!CanModelStandOnGround(best_ground, kind)) {
                best = NULL;
                found = 0;
            }
        }
    }
    if (terrain != NULL) {
        *terrain = best_ground;
    }
    if (height != NULL) {
        *height = best_y;
    }
    if (out != NULL) {
        *out = best;
    }
    return found > 0;
}
