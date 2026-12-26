/* The search for the path of a chocobo: from triangle to triangle over the ground it can walk on. */
#include "chocobo_path.h"

extern PathStep *chocobo_walk_steps[3];
extern s32 chocobo_walk_marks[3];
extern s32 chocobo_walk_way;
extern s32 chocobo_walk_follow;

/* The kinds of ground a chocobo walks on, a bit for each. A script of 7 marks ground that is closed. */
#define CAN_WALK(triangle) \
    (!((triangle)->flags & ON_PATH) && ((triangle)->ground & 0xE0) != 0xE0 && (0x321B6F83 >> ((triangle)->ground & 0x1F)) & 1)

s32 GetBestPathEdge(PathStep *);

/*
 * @routine world 800B104C ResetChocoboPath
 * WHAT IT DOES: Sets the paths of chocobos up: there is none.
 * HOW: Clears the ends of the list, the state of the search and the three walkers.
 * Entry: nothing. Exit: nothing.
 */
void ResetChocoboPath(void)
{
    chocobo_path_last = chocobo_path_end = NULL;
    chocobo_path_crossing = 0;
    chocobo_path_meshes_end = NULL;
    world_path_triangle = NULL;
    chocobo_path_state = chocobo_walk_way = 0;
    chocobo_walk_steps[0] = chocobo_walk_steps[1] = chocobo_walk_steps[2] = NULL;
    chocobo_walk_follow = 0;
}

/*
 * @routine world 800B10AC ClearPathMarks
 * WHAT IT DOES: Gets a mesh ready for the search when it is new to it.
 * HOW: Looks for it in the list of meshes. A new one is added, error 71 after twenty, and the marks of older paths
 *      are taken off its triangles.
 * Entry: the mesh. Exit: nothing.
 */
void ClearPathMarks(WorldMesh *mesh)
{
    WorldMesh **known;
    WorldTriangle *triangle;

    if (mesh) {
        for (known = chocobo_path_meshes; known < chocobo_path_meshes_end && *known != mesh; known++) {
        }
        if (known >= chocobo_path_meshes_end) {
            if (chocobo_path_meshes_end >= &chocobo_path_meshes[20]) {
                ReportWorldError(71);
            }
            *chocobo_path_meshes_end++ = mesh;
            for (triangle = mesh->triangles; triangle < mesh->triangles + mesh->triangleCount; triangle++) {
                triangle->flags &= 0xFF & ~ON_PATH;
            }
        }
    }
}

/*
 * @routine world 800B11C4 CrossPathEdge
 * WHAT IT DOES: Takes the path over an edge of its last triangle.
 * HOW: Looks for another triangle of the mesh with the same two corners. A chocobo must be able to walk there, and
 *      the path must not have been there. When there is none and the edge lies on the rim of the mesh, the search
 *      has to go on in the next mesh: its place and the point where the edge is crossed are kept for ExtendChocoboPath.
 * Entry: the numbers of the two corners. Exit: 0 one triangle further, 1 no way, 2 on to the next mesh, 3 the path
 *        is full, with 40 triangles.
 */
s32 CrossPathEdge(u8 from, u8 to)
{
    WorldTriangle *triangle;
    s32 edge;
    s32 result;
    s16 from_x, from_z, to_x, to_z;

    edge = 0;
    for (triangle = chocobo_path_last->mesh->triangles; triangle < chocobo_path_last->mesh->triangles + chocobo_path_last->mesh->triangleCount && !edge;
            triangle++) {
        if (triangle != chocobo_path_last->triangle) {
            if ((from == triangle->vertexA && to == triangle->vertexB) || (from == triangle->vertexB && to == triangle->vertexA)) {
                edge = 1;
            } else if ((from == triangle->vertexB && to == triangle->vertexC) || (from == triangle->vertexC && to == triangle->vertexB)) {
                edge = 2;
            } else if ((from == triangle->vertexC && to == triangle->vertexA) || (from == triangle->vertexA && to == triangle->vertexC)) {
                edge = 4;
            }
        }
    }
    triangle--;
    if (edge) {
        if (CAN_WALK(triangle)) {
            triangle->flags |= ON_PATH;
            chocobo_path_last++;
            if (chocobo_path_last < &chocobo_path[40]) {
                chocobo_path_last->mesh = chocobo_path_last[-1].mesh;
                chocobo_path_last->triangle = triangle;
                chocobo_path_last->edges = edge;
                result = 0;
            } else {
                result = 3;
            }
        } else {
            result = 1;
        }
    } else if (chocobo_path_last < &chocobo_path[39]) {
        from_x = chocobo_path_last->mesh->vertices[from].vx;
        from_z = chocobo_path_last->mesh->vertices[from].vz;
        to_x = chocobo_path_last->mesh->vertices[to].vx;
        to_z = chocobo_path_last->mesh->vertices[to].vz;
        chocobo_path_next_column = chocobo_path_last->mesh->column;
        chocobo_path_next_row = chocobo_path_last->mesh->row;
        chocobo_path_entry.vy = 0;
        result = 2;
        if (from_x < 10 && to_x < 10) {
            chocobo_path_next_column--;
            if (chocobo_path_next_column < 0) {
                chocobo_path_next_column = 35;
            }
            chocobo_path_entry.vx = 8182;
            chocobo_path_entry.vz = (from_z + to_z) >> 1;
            chocobo_path_crossing = 1;
        } else if (from_z < 10 && to_z < 10) {
            chocobo_path_next_row--;
            if (chocobo_path_next_row < 0) {
                chocobo_path_next_row = 27;
            }
            chocobo_path_entry.vx = (from_x + to_x) >> 1;
            chocobo_path_entry.vz = 8182;
            chocobo_path_crossing = 2;
        } else if (from_x > 8182 && to_x > 8182) {
            chocobo_path_next_column++;
            if (chocobo_path_next_column >= 36) {
                chocobo_path_next_column = 0;
            }
            chocobo_path_entry.vx = 10;
            chocobo_path_entry.vz = (from_z + to_z) >> 1;
            chocobo_path_crossing = 3;
        } else if (from_z > 8182 && to_z > 8182) {
            chocobo_path_next_row++;
            if (chocobo_path_next_row >= 28) {
                chocobo_path_next_row = 0;
            }
            chocobo_path_entry.vx = (from_x + to_x) >> 1;
            chocobo_path_entry.vz = 10;
            chocobo_path_crossing = 4;
        } else {
            result = 1;
        }
    } else {
        result = 3;
    }
    return result;
}

/* How far the middle of an edge is from a value on one axis. */
#define EDGE_AWAY(value, axis, a, b, cell) \
    ABS((value) - ((vertices[a].axis + vertices[b].axis) >> 1) - (chocobo_path_last->mesh->cell << 13))

/*
 * @routine world 800B1650 IsFirstEdgeBetter
 * WHAT IT DOES: Says which of two edges of the last triangle the path should cross.
 * HOW: Near the farm it is the edge with its middle nearer to the farm's gate, else the one farther from the player.
 *      Distances are those along x and z added.
 * Entry: three corners; the edges are the first to the second and the second to the third. Exit: 1 for the first edge,
 *        0 for the other.
 */
s32 IsFirstEdgeBetter(u8 first, u8 middle, u8 last)
{
    VECTOR place;
    SVECTOR *vertices;

    vertices = chocobo_path_last->mesh->vertices;
    if (chocobo_path_by_farm) {
        place.vx = FARM_X;
        place.vz = FARM_Z;
        return EDGE_AWAY(place.vx, vx, first, middle, column) + EDGE_AWAY(place.vz, vz, first, middle, row)
            < EDGE_AWAY(place.vx, vx, middle, last, column) + EDGE_AWAY(place.vz, vz, middle, last, row);
    }
    GetPlayerEntityPosition(&place);
    return EDGE_AWAY(place.vx, vx, first, middle, column) + EDGE_AWAY(place.vz, vz, first, middle, row)
        > EDGE_AWAY(place.vx, vx, middle, last, column) + EDGE_AWAY(place.vz, vz, middle, last, row);
}

/*
 * @routine world 800B190C SearchChocoboPath
 * WHAT IT DOES: One step of the search for the path.
 * HOW: The first triangle chooses its edge by the direction. Every other one was come into over one edge and tries the
 *      better of the other two, then the last; when all three have been tried the path goes back by one triangle.
 *      It ends when it is full, when it has come back before its start, when it leaves the meshes that are in memory, or
 *      when it comes to its last triangle again.
 * Entry: nothing. Exit: at the end chocobo_path_state is 2 with a path and 3 without; chocobo_path_end is its last triangle.
 */
void SearchChocoboPath(void)
{
    WorldTriangle *triangle;
    s32 edge;
    s32 result;

    result = 1;
    if (chocobo_path_last && !chocobo_path_crossing && (!world_path_triangle || chocobo_path_by_farm)) {
        triangle = chocobo_path_last->triangle;
        world_path_triangle = triangle;
        switch (chocobo_path_last->edges & 7) {
        case 0:
            edge = GetBestPathEdge(chocobo_path_last);
            chocobo_path_last->edges |= edge;
            switch (edge) {
            case 1:
                result = CrossPathEdge(triangle->vertexA, triangle->vertexB);
                break;
            case 2:
                result = CrossPathEdge(triangle->vertexB, triangle->vertexC);
                break;
            case 4:
                result = CrossPathEdge(triangle->vertexC, triangle->vertexA);
                break;
            }
            break;
        case 6:
            chocobo_path_last->edges = 7;
            result = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            break;
        case 5:
            chocobo_path_last->edges = 7;
            result = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            break;
        case 3:
            chocobo_path_last->edges = 7;
            result = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            break;
        case 4:
            if (IsFirstEdgeBetter(triangle->vertexA, triangle->vertexB, triangle->vertexC)) {
                chocobo_path_last->edges = 5;
                result = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            } else {
                chocobo_path_last->edges = 6;
                result = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            }
            break;
        case 1:
            if (IsFirstEdgeBetter(triangle->vertexB, triangle->vertexC, triangle->vertexA)) {
                chocobo_path_last->edges = 3;
                result = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            } else {
                chocobo_path_last->edges = 5;
                result = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            }
            break;
        case 2:
            if (IsFirstEdgeBetter(triangle->vertexC, triangle->vertexA, triangle->vertexB)) {
                chocobo_path_last->edges = 6;
                result = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            } else {
                chocobo_path_last->edges = 3;
                result = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            }
            break;
        case 7:
            chocobo_path_last--;
            if (chocobo_path_last < chocobo_path) {
                result = 4;
            }
            break;
        }
    } else if (chocobo_path_crossing < 0) {
        chocobo_path_crossing = 0;
        chocobo_path_last--;
        if (chocobo_path_last < chocobo_path) {
            result = 4;
        }
    } else {
        chocobo_path_crossing = 0;
        if (chocobo_path_last) {
            result = 3;
        }
    }
    if (result == 3 || result == 4) {
        chocobo_path_end = chocobo_path_last;
        chocobo_path_last = NULL;
        if (chocobo_path_end >= &chocobo_path[40]) {
            chocobo_path_end--;
        }
        chocobo_path_state = result == 3 ? 2 : 3;
    }
}

/*
 * @routine world 800B1C80 ExtendChocoboPath
 * WHAT IT DOES: Continues the path of triangles in the next mesh.
 * HOW: Does so when the mesh at hand is the one CrossPathEdge has asked for. Finds the triangle at the point where the
 *      path comes in, and the edge of it that lies on the rim. Where a chocobo cannot walk, the path has to go back.
 *      Error 72 when no edge lies on the rim, 73 when the path is full.
 * Entry: the mesh. Exit: chocobo_path_crossing is 0 when the path goes on, -1 when it goes back.
 */
void ExtendChocoboPath(WorldMesh *mesh)
{
    s16 height;
    WorldTriangle *triangle;
    s32 edge;

    if (chocobo_path_crossing && mesh && chocobo_path_next_column == mesh->column && chocobo_path_next_row == mesh->row) {
        ClearPathMarks(mesh);
        if (FindWorldGround(mesh, &chocobo_path_entry, NULL, &height, &triangle, NULL, 0) && CAN_WALK(triangle)) {
            chocobo_path_last++;
            if (chocobo_path_last < &chocobo_path[40]) {
                edge = 0;
                switch (chocobo_path_crossing) {
                case 1:
                    if (mesh->vertices[triangle->vertexA].vx > 8182 && mesh->vertices[triangle->vertexB].vx > 8182) {
                        edge = 1;
                    } else if (mesh->vertices[triangle->vertexB].vx > 8182 && mesh->vertices[triangle->vertexC].vx > 8182) {
                        edge = 2;
                    } else if (mesh->vertices[triangle->vertexC].vx > 8182 && mesh->vertices[triangle->vertexA].vx > 8182) {
                        edge = 4;
                    }
                    break;
                case 2:
                    if (mesh->vertices[triangle->vertexA].vz > 8182 && mesh->vertices[triangle->vertexB].vz > 8182) {
                        edge = 1;
                    } else if (mesh->vertices[triangle->vertexB].vz > 8182 && mesh->vertices[triangle->vertexC].vz > 8182) {
                        edge = 2;
                    } else if (mesh->vertices[triangle->vertexC].vz > 8182 && mesh->vertices[triangle->vertexA].vz > 8182) {
                        edge = 4;
                    }
                    break;
                case 3:
                    if (mesh->vertices[triangle->vertexA].vx < 10 && mesh->vertices[triangle->vertexB].vx < 10) {
                        edge = 1;
                    } else if (mesh->vertices[triangle->vertexB].vx < 10 && mesh->vertices[triangle->vertexC].vx < 10) {
                        edge = 2;
                    } else if (mesh->vertices[triangle->vertexC].vx < 10 && mesh->vertices[triangle->vertexA].vx < 10) {
                        edge = 4;
                    }
                    break;
                case 4:
                    if (mesh->vertices[triangle->vertexA].vz < 10 && mesh->vertices[triangle->vertexB].vz < 10) {
                        edge = 1;
                    } else if (mesh->vertices[triangle->vertexB].vz < 10 && mesh->vertices[triangle->vertexC].vz < 10) {
                        edge = 2;
                    } else if (mesh->vertices[triangle->vertexC].vz < 10 && mesh->vertices[triangle->vertexA].vz < 10) {
                        edge = 4;
                    }
                    break;
                }
                if (!edge) {
                    ReportWorldError(72);
                }
                chocobo_path_last->mesh = mesh;
                chocobo_path_last->triangle = triangle;
                chocobo_path_last->edges = edge;
                chocobo_path_crossing = 0;
            } else {
                ReportWorldError(73);
            }
        } else {
            chocobo_path_crossing = -1;
        }
    }
}

/*
 * @routine world 800B21E4 StartChocoboPath
 * WHAT IT DOES: Starts the search for the path of a chocobo.
 * HOW: Only when no search runs. The path begins with the triangle given. The search is told whether the farm is near.
 * Entry: the mesh and the triangle in it. Exit: chocobo_path_state is 1 while the search runs.
 */
void StartChocoboPath(WorldMesh *mesh, WorldTriangle *triangle)
{
    VECTOR place;

    if (!chocobo_path_state || chocobo_path_state == 2 || chocobo_path_state == 3) {
        chocobo_path_last = chocobo_path;
        chocobo_path_last->mesh = mesh;
        chocobo_path_last->triangle = triangle;
        chocobo_path_last->edges = 0;
        chocobo_path_end = NULL;
        chocobo_path_crossing = 0;
        chocobo_path_meshes_end = chocobo_path_meshes;
        ClearPathMarks(mesh);
        if (triangle) {
            triangle->flags |= ON_PATH;
        }
        world_path_triangle = NULL;
        chocobo_path_state = 1;
        GetPlayerEntityPosition(&place);
        chocobo_path_by_farm = place.vx >= 0x36000 && place.vx < 0x40000 && place.vz >= 0x1C000 && place.vz < 0x26000;
    }
}

/*
 * @routine world 800B2304 GetBestPathEdge
 * WHAT IT DOES: Chooses the edge over which the path leaves its first triangle.
 * HOW: Takes the one whose middle, seen from the middle of the triangle, lies nearest to a direction: near the farm
 *      the one to its gate, else the way the view looks.
 * Entry: the first step of the path. Exit: the edge, 1, 2 or 4.
 */
s32 GetBestPathEdge(PathStep *step)
{
    VECTOR centre;
    VECTOR middle;
    VECTOR place;
    SVECTOR *vertices;
    WorldTriangle *triangle;
    s32 way;
    s32 best;
    s32 angle;
    s32 edge;

    triangle = step->triangle;
    vertices = step->mesh->vertices;
    edge = 1;
    way = GetWorldViewAngle();
    centre.vx = (vertices[triangle->vertexA].vx + vertices[triangle->vertexB].vx + vertices[triangle->vertexC].vx) / 3;
    centre.vz = (vertices[triangle->vertexA].vz + vertices[triangle->vertexB].vz + vertices[triangle->vertexC].vz) / 3;
    if (chocobo_path_by_farm) {
        place.vx = centre.vx + (step->mesh->column << 13);
        place.vz = centre.vz + (step->mesh->row << 13);
        middle.vx = FARM_X;
        middle.vz = FARM_Z;
        way = GetAngleToWorldPoint(&place, &middle);
    } else {
        way = GetWorldViewAngle();
    }
    middle.vx = (vertices[triangle->vertexA].vx + vertices[triangle->vertexB].vx) >> 1;
    middle.vz = (vertices[triangle->vertexA].vz + vertices[triangle->vertexB].vz) >> 1;
    best = (GetAngleToWorldPoint(&centre, &middle) - way) & 0xFFF;
    if (best >= 0x800) {
        best = 0x1000 - best;
    }
    middle.vx = (vertices[triangle->vertexB].vx + vertices[triangle->vertexC].vx) >> 1;
    middle.vz = (vertices[triangle->vertexB].vz + vertices[triangle->vertexC].vz) >> 1;
    angle = (GetAngleToWorldPoint(&centre, &middle) - way) & 0xFFF;
    if (angle >= 0x800) {
        angle = 0x1000 - angle;
    }
    if (best > angle) {
        best = angle;
        edge = 2;
    }
    middle.vx = (vertices[triangle->vertexC].vx + vertices[triangle->vertexA].vx) >> 1;
    middle.vz = (vertices[triangle->vertexC].vz + vertices[triangle->vertexA].vz) >> 1;
    angle = (GetAngleToWorldPoint(&centre, &middle) - way) & 0xFFF;
    if (angle >= 0x800) {
        angle = 0x1000 - angle;
    }
    if (best > angle) {
        edge = 4;
    }
    return edge;
}
