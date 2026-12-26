/* The drawing of the ground round the player, and the search for the place the player goes to. */
#include "world_sections.h"
#include "gte.h"
#include "world_gte.h"

/* The player's step is tried in two halves of eight directions, each a bit further to the left or to the right. A try
 * is five places: the middle, and one on each side. */
#define HALF_COUNT 2
#define TRY_COUNT 8
#define PLACE_COUNT 5
#define QUEUE_LENGTH 10
#define PATIENCE 8              /* frames without a way before the other half counts too */

#define TERRAIN_CLIFF 14

/* What is known of a place: Candidate.state. */
#define PLACE_WAITS 1
#define PLACE_HAS_GROUND 2
#define PLACE_HAS_NONE 3
#define PLACE_NOT_SEARCHED 4

typedef struct {
    VECTOR place;
    SVECTOR spot;               /* 10: the place inside its mesh */
    WorldMesh *mesh;            /* 18 */
    WorldTriangle *triangle;    /* 1C */
    s16 column, row;            /* 20: of the mesh */
    s16 state;                  /* 24 */
    s16 turn;                   /* 26: how far the direction is off */
    s16 floor;                  /* 28: the height of the ground */
    s16 terrain;                /* 2A */
    s32 unk2C;
} Candidate;

#define ALL_HAVE_GROUND(five) ((five)[0].state == PLACE_HAS_GROUND && (five)[1].state == PLACE_HAS_GROUND \
    && (five)[2].state == PLACE_HAS_GROUND && (five)[3].state == PLACE_HAS_GROUND && (five)[4].state == PLACE_HAS_GROUND)

extern VECTOR world_player_place;
extern s32 world_tries_half;
extern s32 world_frames_blocked;
extern WorldMesh *ready_meshes;
extern s32 chocobo_path_is_asked;
extern s32 world_ground_is_searched;
extern WorldMesh *world_player_mesh;
extern WorldTriangle *world_mesh_triangle;
extern s32 world_place_check;
extern s32 world_wide_tries;
extern WorldTriangle *world_player_triangle;

void ReadRotMatrix(MATRIX *);
void FindVisibleWorldMeshes(VECTOR *, s16, s32 (*)[5]);
s32 GetWorldMeshOffset(WorldMesh *, s16, s16, s16 *, s16 *);
Ground *GetPlayerGroundCache(void);
s32 GetActiveEntityModel(void);
s32 IsPlayerOnChocobo(void);
void EaseActiveTurnOffset(s16);
void SetPlayerGroundInfo(s16);
void MovePlayerEntitySmoothly(VECTOR *);
void RestorePlayerEntityPosition(void);
void HidePlayerEntity(void);
void ShowPlayerEntity(void);
void PlaceEntitiesOnMesh(WorldMesh *);
void StartChocoboPath(WorldMesh *, WorldTriangle *);
void SwingRopeBridge(s16, s16);
void BendWorldBlock(SVECTOR *, s32);
void ProjectWorldBlock(void);
void DrawWorldTriangles(WorldTriangle *, WorldTriangle *, SVECTOR *, POLY_GT3 *);

/*
 * @routine world 800A6C3C TestWorldProbes
 * WHAT IT DOES: Looks for ground at those of the tried places that lie in one mesh.
 * HOW: Goes through eight tries of five places. When GetWorldDismountStep gives 2 and IsPlayerOnChocobo agrees, the ground found
 *      must also be less than 200 above or below the player. It ends at once when all five of the first try have
 *      ground.
 * Entry: the mesh, the tries, and the mesh's column and row. Exit: the first place that waits for another mesh, or
 *        NULL.
 */
Candidate *TestWorldProbes(WorldMesh *mesh, Candidate (*tries)[PLACE_COUNT], s16 column, s16 row)
{
    VECTOR player;
    Candidate *waiting;
    s32 kind;
    Ground *known;
    s32 is_good;
    Candidate *tried;
    s32 i;

    i = 0;
    waiting = NULL;
    GetPlayerEntityPosition(&player);
    known = GetPlayerGroundCache();
    kind = GetActiveEntityModel();
    if (GetWorldDismountStep() == 2 && IsPlayerOnChocobo()) {
        do {
            for (tried = tries[i]; tried < &tries[i][PLACE_COUNT]; tried++) {
                if (tried->state == PLACE_WAITS) {
                    if (tried->column == column && tried->row == row) {
                        tried->mesh = mesh;
                        tried->floor = player.vy;
                        if (FindWorldGround(mesh, &tried->spot, known, &tried->floor, &tried->triangle, &tried->terrain, kind)
                            && 200 > ABS(tried->floor - player.vy)) {
                            tried->state = PLACE_HAS_GROUND;
                        } else {
                            tried->state = PLACE_HAS_NONE;
                        }
                    } else if (waiting == NULL) {
                        waiting = tried;
                    }
                }
            }
            is_good = ALL_HAVE_GROUND(tries[i]);
            if (i == 0 && is_good) {
                break;
            }
            i++;
        } while (i < TRY_COUNT);
    } else {
        do {
            for (tried = tries[i]; tried < &tries[i][PLACE_COUNT]; tried++) {
                if (tried->state == PLACE_WAITS) {
                    if (tried->column == column && tried->row == row) {
                        tried->mesh = mesh;
                        tried->floor = player.vy;
                        if (FindWorldGround(mesh, &tried->spot, known, &tried->floor, &tried->triangle, &tried->terrain, kind)) {
                            tried->state = PLACE_HAS_GROUND;
                        } else {
                            tried->state = PLACE_HAS_NONE;
                        }
                    } else if (waiting == NULL) {
                        waiting = tried;
                    }
                }
            }
            is_good = ALL_HAVE_GROUND(tries[i]);
            if (i == 0 && is_good) {
                break;
            }
            i++;
        } while (i < TRY_COUNT);
    }
    return waiting;
}

/*
 * @routine world 800A6FC0 SetWorldProbe
 * WHAT IT DOES: Sets the five places of a try up.
 * HOW: Turns the step and adds it to where the player is, which the geometry processor does with the matrix's
 *      translation. The other four places lie to the west, east, north and south of that.
 * Entry: the five places, the step, the turn, and how far out the four lie. Exit: all five wait for their mesh.
 */
void SetWorldProbe(Candidate *five, SVECTOR *step, SVECTOR *turn, s32 side)
{
    MATRIX matrix;
    VECTOR place;

    RotMatrix(turn, &matrix);
    SetRotMatrix(&matrix);
    gte_LoadV0(step);
    gte_rt();
    gte_StoreVector(&place);
    five[0].place = place;
    GetWorldMeshPlace(&five[0].place, &five[0].spot, &five[0].column, &five[0].row);
    five[0].state = PLACE_WAITS;
    five[0].floor = 0;
    five[0].triangle = NULL;
    five[0].turn = turn->vy;
    five[1].place = place;
    five[1].place.vx -= side;
    GetWorldMeshPlace(&five[1].place, &five[1].spot, &five[1].column, &five[1].row);
    five[1].state = PLACE_WAITS;
    five[1].floor = 0;
    five[1].triangle = NULL;
    five[1].turn = turn->vy;
    five[2].place = place;
    five[2].place.vx += side;
    GetWorldMeshPlace(&five[2].place, &five[2].spot, &five[2].column, &five[2].row);
    five[2].state = PLACE_WAITS;
    five[2].floor = 0;
    five[2].triangle = NULL;
    five[2].turn = turn->vy;
    five[3].place = place;
    five[3].place.vz -= side;
    GetWorldMeshPlace(&five[3].place, &five[3].spot, &five[3].column, &five[3].row);
    five[3].state = PLACE_WAITS;
    five[3].floor = 0;
    five[3].triangle = NULL;
    five[3].turn = turn->vy;
    five[4].place = place;
    five[4].place.vz += side;
    GetWorldMeshPlace(&five[4].place, &five[4].spot, &five[4].column, &five[4].row);
    five[4].state = PLACE_WAITS;
    five[4].floor = 0;
    five[4].triangle = NULL;
    five[4].turn = turn->vy;
}

/*
 * @routine world 800A71E8 DrawWorldGround
 * WHAT IT DOES: Draws the meshes in view and finds the ground at the place the player goes to.
 * HOW: Makes two halves of eight tries. A list of up to 10 places starts with the first: the mesh of each is drawn,
 *      the tried places in it are searched, and one that lies in another mesh joins the list. The first try
 *      with ground at all five places is the player's new place. The other half counts only after 8 frames
 *      without a way, and is the first one from then on. After that the other meshes in view are drawn.
 *      Meshes that were drawn come to the front of the ready ones, so that they are kept.
 * Entry: where the player is, the place the meshes lie round, where the player wants to go, and the angle of the view.
 * Exit: nothing.
 */
void DrawWorldGround(VECTOR *from, VECTOR *place, VECTOR *to, s16 turn)
{
    Candidate tries[HALF_COUNT][TRY_COUNT][PLACE_COUNT];
    Candidate *queue[QUEUE_LENGTH];
    SVECTOR step;
    SVECTOR angles;
    SVECTOR corner;
    SVECTOR spot;
    SVECTOR view_spot;
    VECTOR view;
    MATRIX matrix;
    s32 in_view[5][5];
    s16 home_column;
    s16 home_row;
    s16 column;
    s16 row;
    s16 x;
    s16 z;
    VECTOR *found;
    WorldMesh *first;
    WorldMesh *last;
    WorldMesh *before;
    WorldMesh *mesh;
    Candidate (*five)[PLACE_COUNT];
    Candidate *tried;
    Candidate **next;
    Candidate **queue_end;
    Candidate **entry;
    s32 way;
    s32 wider;

    found = NULL;
    first = NULL;
    last = NULL;
    world_ground_is_searched = 0;
    step.vy = 0;
    way = to->vx - from->vx;
    if (way < -0x24000) {
        way += 0x48000;
    } else if (way >= 0x24000) {
        way -= 0x48000;
    }
    step.vx = way;
    way = to->vz - from->vz;
    if (way < -0x1C000) {
        way += 0x38000;
    } else if (way >= 0x1C000) {
        way -= 0x38000;
    }
    step.vz = way;
    TransMatrix(&matrix, from);
    angles.vx = angles.vz = 0;
    GetWorldMeshPlace(place, &spot, &home_column, &home_row);
    MoveWorldViewCentre(place, 0);
    GetWorldViewCentre(&view);
    GetWorldMeshPlace(&view, &view_spot, &column, &row);
    if (column - home_column > MESH_COLUMNS / 2) {
        column -= MESH_COLUMNS;
    } else if (column - home_column < -MESH_COLUMNS / 2) {
        column += MESH_COLUMNS;
    }
    if (row - home_row > MESH_ROWS / 2) {
        row -= MESH_ROWS;
    } else if (row - home_row < -MESH_ROWS / 2) {
        row += MESH_ROWS;
    }
    if (column > home_column) {
        view_spot.vx += MESH_SIZE;
    } else if (column < home_column) {
        view_spot.vx -= MESH_SIZE;
    }
    if (row > home_row) {
        view_spot.vz += MESH_SIZE;
    } else if (row < home_row) {
        view_spot.vz -= MESH_SIZE;
    }
    angles.vy = 0;
    SetTransMatrix(&matrix);
    way = GetPlayerEntityModel() == 5 ? 350 : 200;
    wider = 1280 << (world_place_check == 1 || world_wide_tries) >> 3;
    for (five = tries[0]; five < &tries[0][TRY_COUNT]; five++) {
        SetWorldProbe(*five, &step, &angles, way);
        angles.vy += wider;
    }
    angles.vy = 0;
    for (five = tries[1]; five < &tries[1][TRY_COUNT]; five++) {
        SetWorldProbe(*five, &step, &angles, way);
        angles.vy -= wider;
    }
    queue[0] = tries[0][0];
    queue_end = &queue[1];
    next = queue;
    while (next < queue_end) {
        column = (*next)->column;
        row = (*next)->row;
        if (next == queue) {
            ShowPlayerEntity();
        }
        next++;
        before = NULL;
        for (mesh = ready_meshes; mesh != NULL && (mesh->column != column || mesh->row != row); mesh = mesh->next) {
            before = mesh;
        }
        if (mesh == NULL) {
            HidePlayerEntity();
            goto no_mesh;
        }
        if (before != NULL) {
            before->next = mesh->next;
        } else {
            ready_meshes = mesh->next;
        }
        mesh->next = NULL;
        if (first == NULL) {
            last = first = mesh;
        }
        if (last == NULL) {
            ReportWorldError(17);
        }
        last->next = mesh;
        last = mesh;
        GetWorldMeshOffset(mesh, home_column, home_row, &x, &z);
        corner.vx = (x << 13) - view_spot.vx;
        corner.vy = -view_spot.vy;
        corner.vz = (z << 13) - view_spot.vz;
        SetWorldPointMatrix(&corner);
        BendWorldBlock(mesh->vertices, GetWorldCurveStart());
        ReadRotMatrix(&matrix);
        if (next == &queue[1]) {
            SwingRopeBridge(home_column, home_row);
        }
        tried = TestWorldProbes(mesh, tries[world_tries_half], column, row);
        if (tried != NULL) {
            for (entry = next; entry < queue_end && ((*entry)->column != tried->column || (*entry)->row != tried->row); entry++) {
            }
            if (entry >= queue_end) {
                if (queue_end < &queue[QUEUE_LENGTH]) {
                    *queue_end++ = tried;
                } else {
                    ReportWorldError(20);
                }
            }
        }
        tried = TestWorldProbes(mesh, tries[!world_tries_half], column, row);
        if (tried != NULL) {
            for (entry = next; entry < queue_end && ((*entry)->column != tried->column || (*entry)->row != tried->row); entry++) {
            }
            if (entry >= queue_end) {
                if (queue_end < &queue[QUEUE_LENGTH]) {
                    *queue_end++ = tried;
                } else {
                    ReportWorldError(21);
                }
            }
        }
        for (five = tries[0]; five < &tries[1][TRY_COUNT]; five++) {
            for (tried = *five; tried < *five + PLACE_COUNT; tried++) {
                if (tried->column == column && tried->row == row && tried->state == PLACE_WAITS) {
                    tried->state = PLACE_NOT_SEARCHED;
                }
            }
        }
        SetRotMatrix(&matrix);
        PlaceEntitiesOnMesh(mesh);
        SetWorldPointMatrix(&corner);
        ProjectWorldBlock();
        DrawWorldTriangles(mesh->triangles, mesh->triangles + mesh->triangleCount, mesh->normals,
            AllocWorldPrims(mesh->triangleCount));
    }
    for (five = tries[world_tries_half]; five < &tries[world_tries_half][TRY_COUNT] && !ALL_HAVE_GROUND(*five); five++) {
    }
    if (five < &tries[world_tries_half][TRY_COUNT]) {
        world_player_place = (*five)->place;
        world_player_place.vy = (*five)->floor;
        SetPlayerGroundInfo((*five)->terrain);
        MovePlayerEntitySmoothly(&world_player_place);
        found = &world_player_place;
        if (chocobo_path_is_asked) {
            chocobo_path_is_asked = 0;
            StartChocoboPath((*five)->mesh, (*five)->triangle);
        }
        world_player_mesh = (*five)->mesh;
        world_mesh_triangle = (*five)->triangle;
        world_player_triangle = (*five)->triangle;
        EaseActiveTurnOffset((*five)->turn);
    } else if (world_frames_blocked >= PATIENCE) {
        for (five = tries[!world_tries_half]; five < &tries[!world_tries_half][TRY_COUNT] && !ALL_HAVE_GROUND(*five); five++) {
        }
        if (five < &tries[!world_tries_half][TRY_COUNT]) {
            world_player_place = (*five)->place;
            world_player_place.vy = (*five)->floor;
            SetPlayerGroundInfo((*five)->terrain);
            MovePlayerEntitySmoothly(&world_player_place);
            found = &world_player_place;
            if (chocobo_path_is_asked) {
                chocobo_path_is_asked = 0;
                StartChocoboPath((*five)->mesh, (*five)->triangle);
            }
            world_player_mesh = (*five)->mesh;
            world_mesh_triangle = (*five)->triangle;
            world_player_triangle = (*five)->triangle;
            EaseActiveTurnOffset((*five)->turn);
            world_tries_half = !world_tries_half;
            world_frames_blocked = 0;
        }
    }
    world_ground_is_searched = 1;
    if (found != NULL && world_place_check) {
        world_place_check = 0;
    } else if (found == NULL && world_place_check == 2) {
        world_place_check = 1;
    }
    world_wide_tries -= world_wide_tries > 0;
no_mesh:
    if (found == NULL) {
        RestorePlayerEntityPosition();
        if (GetPlayerTerrain() == TERRAIN_CLIFF) {
            world_wide_tries = 5;
        }
    }
    world_frames_blocked++;
    GetWorldMeshPlace(place, &spot, &column, &row);
    FindVisibleWorldMeshes(place, turn, in_view);
    before = NULL;
    mesh = ready_meshes;
    while (mesh != NULL) {
        if (GetWorldMeshOffset(mesh, column, row, &x, &z) && in_view[z + 2][x + 2]) {
            corner.vx = (x << 13) - view_spot.vx;
            corner.vy = -view_spot.vy;
            corner.vz = (z << 13) - view_spot.vz;
            SetWorldPointMatrix(&corner);
            BendWorldBlock(mesh->vertices, GetWorldCurveStart());
            PlaceEntitiesOnMesh(mesh);
            SetWorldPointMatrix(&corner);
            ProjectWorldBlock();
            DrawWorldTriangles(mesh->triangles, mesh->triangles + mesh->triangleCount, mesh->normals,
                AllocWorldPrims(mesh->triangleCount));
            if (before != NULL) {
                before->next = mesh->next;
            } else {
                ready_meshes = mesh->next;
            }
            mesh->next = NULL;
            if (first == NULL) {
                last = first = mesh;
            }
            if (last == NULL) {
                ReportWorldError(19);
            }
            last->next = mesh;
            last = mesh;
            mesh = before != NULL ? before->next : ready_meshes;
        } else {
            before = mesh;
            mesh = mesh->next;
        }
    }
    if (first != NULL && last != NULL) {
        last->next = ready_meshes;
        ready_meshes = first;
    }
}
