/* The Midgar Zolom, the great snake that swims in the swamp by the chocobo farm. */
#include "world_mesh.h"
#include "gpu_values.h"

/* The corner of the snake's own map: places of it are counted from here. */
#define SWAMP_X 0x34000
#define SWAMP_Z 0x20000

/* Where the head was, one entry for each frame. */
typedef struct {
    u16 x, z;                   /* from the swamp's corner */
    s16 turn;
    s16 height;
} Trail;

extern s32 swamp_last_ground;
extern s32 swamp_last_kind;
extern Trail zolom_trail[48];
extern Trail *zolom_head;
extern POLY_FT4 zolom_polys[2][12];
extern s16 zolom_turn;
extern s16 zolom_turn_time;
extern s16 zolom_turn_step;
extern s32 zolom_has_ground;
extern s32 zolom_is_there;
extern s32 swamp_entry_side;
extern Ground zolom_kept_ground[6];

s32 GetWorldBufferIndex(void);
void GetWorldViewCentre(VECTOR *);
s32 IsWorldMeshLoaded(s16, s16);
s32 GetPlayerEntityModel(void);
s32 IsPlayerModelInMask(s32);
s32 IsPlayerOnChocobo(void);
s32 GetPlayerTerrain(void);
s32 GetHorizonDrop(s32, s32);
void CallWorldSystemScript(s32);
s32 GetWorldRandom(void);
void RotateWorldOffset(SVECTOR *, s16);
void DrawWorldGroundQuad(s16, s16, s16, s16, POLY_FT4 *, s16);

/* The picture of a piece: 7 down to 4 at one end, 3 in the middle, 3 down to 0 at the other end. */
#define PIECE(n) ((n) < 4 ? 7 - (n) : (n) >= 8 ? 11 - (n) : 3)

/*
 * @routine world 800B04AC InitMidgarZolom
 * WHAT IT DOES: Makes the twelve pieces of the snake for both picture buffers and sets it up.
 * HOW: Every piece is a texture of 16 by 16 at 224 down. The four at each end have pictures and colours of their
 *      own, those in the middle share one. The kept places on the ground are forgotten.
 * Entry: nothing. Exit: the snake is not there.
 */
void InitMidgarZolom(void)
{
    POLY_FT4 *poly;
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            poly = &zolom_polys[i][j];
            poly->r0 = poly->g0 = poly->b0 = 128;
            setPolyFT4(poly);
            poly->clut = GetClut(64, 481 + PIECE(j));
            poly->tpage = GetTPage(0, 0, 960, 0);
            poly->u0 = poly->u2 = PIECE(j) * 16;
            poly->v0 = poly->v1 = 224;
            poly->u1 = poly->u3 = poly->u0 + 15;
            poly->v2 = poly->v3 = poly->v0 + 15;
        }
    }
    zolom_turn_time = zolom_turn_step = 0;
    zolom_has_ground = zolom_is_there = swamp_entry_side = 0;
    for (i = 0; i < 6; i++) {
        zolom_kept_ground[i].triangle = NULL;
    }
}

/*
 * @routine world 800B0670 PlaceNewMidgarZolom
 * WHAT IT DOES: Puts the whole snake at one end of the swamp, the one away from the player.
 * HOW: Fills the 48 entries of its trail with one place, and lets it look to the side.
 * Entry: nothing. Exit: the trail is ready.
 */
void PlaceNewMidgarZolom(void)
{
    VECTOR place;
    Trail *entry;

    GetPlayerEntityPosition(&place);
    if (place.vz < 0x23A98) {
        for (entry = zolom_trail; entry < &zolom_trail[48]; entry++) {
            entry->x = 8200;
            entry->z = 25400;
            entry->turn = entry->height = 0;
        }
    } else {
        for (entry = zolom_trail; entry < &zolom_trail[48]; entry++) {
            entry->x = 7500;
            entry->z = 4600;
            entry->turn = entry->height = 0;
        }
    }
    zolom_turn = 0x400;
    zolom_head = zolom_trail;
}

/*
 * @routine world 800B075C StartMidgarZolom
 * WHAT IT DOES: Puts the snake into the swamp, unless it is there.
 * HOW: Calls PlaceNewMidgarZolom and sets the mark.
 * Entry: nothing. Exit: zolom_is_there.
 */
void StartMidgarZolom(void)
{
    if (!zolom_is_there) {
        PlaceNewMidgarZolom();
        zolom_is_there = 1;
    }
}

/*
 * @routine world 800B0794 IsMidgarZolomActive
 * WHAT IT DOES: Says whether the snake is there and the player is in or by the swamp.
 * HOW: Compares the player's place with a square of 0x10000.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsMidgarZolomActive(void)
{
    VECTOR place;

    GetPlayerEntityPosition(&place);
    return zolom_is_there && place.vx >= 0x30000 && place.vx < 0x40000 && place.vz >= 0x1C000 && place.vz < 0x2C000;
}

/*
 * @routine world 800B0800 GetSwampEntrySide
 * WHAT IT DOES: Gives the side from which the player came into the swamp.
 * HOW: Reads what UpdateMidgarZolom has kept.
 * Entry: nothing. Exit: 1 for the side of the greater x, else 0.
 */
s32 GetSwampEntrySide(void)
{
    return swamp_entry_side;
}

/*
 * @routine world 800B0810 MoveMidgarZolom
 * WHAT IT DOES: Moves the snake's head on by one step.
 * HOW: The step is 100 long. While the player is in the swamp, on foot or on a chocobo, the snake also tries a turn to
 *      either side, the wider the nearer the player is, and takes the way that ends nearest. Else it turns by a
 *      random amount that is chosen again from time to time. The new place is the next entry of the trail.
 * Entry: nothing. Exit: zolom_head and zolom_turn.
 */
void MoveMidgarZolom(void)
{
    SVECTOR step;
    VECTOR place;
    Trail *head;
    s16 distance;
    s16 other;
    s16 turn;

    step.vx = step.vy = 0;
    step.vz = 100;
    RotateWorldOffset(&step, zolom_turn);
    head = zolom_head + 1;
    if (head >= &zolom_trail[48]) {
        head = zolom_trail;
    }
    head->x = zolom_head->x + step.vx;
    head->z = zolom_head->z + step.vz;
    head->turn = zolom_turn;
    if ((IsPlayerModelInMask(7) || IsPlayerOnChocobo()) && GetPlayerTerrain() == 7) {
        GetPlayerEntityPosition(&place);
        place.vx -= SWAMP_X;
        place.vz -= SWAMP_Z;
        distance = ABS(head->x - place.vx) + ABS(head->z - place.vz);
        turn = distance > 300 ? 300000 / distance : 0;
        step.vx = step.vy = 0;
        step.vz = 100;
        RotateWorldOffset(&step, zolom_turn + turn);
        other = ABS(zolom_head->x + step.vx - place.vx) + ABS(zolom_head->z + step.vz - place.vz);
        if (other < distance) {
            head->x = zolom_head->x + step.vx;
            head->z = zolom_head->z + step.vz;
            head->turn = zolom_turn + turn;
        }
        step.vx = step.vy = 0;
        step.vz = 100;
        RotateWorldOffset(&step, zolom_turn - turn);
        other = ABS(zolom_head->x + step.vx - place.vx) + ABS(zolom_head->z + step.vz - place.vz);
        if (other < distance) {
            head->x = zolom_head->x + step.vx;
            head->z = zolom_head->z + step.vz;
            head->turn = zolom_turn - turn;
        }
        zolom_turn = head->turn;
    } else if (zolom_turn_time-- <= 0) {
        zolom_turn_time = (GetWorldRandom() + 64) >> 2;
        zolom_turn_step = (GetWorldRandom() - 128) >> 2;
    }
    zolom_head = head;
    zolom_turn += zolom_turn_step;
    if (zolom_turn < 0) {
        zolom_turn += 0x1000;
    } else if (zolom_turn >= 0x1000) {
        zolom_turn -= 0x1000;
    }
}

/*
 * @routine world 800B0BF4 DrawMidgarZolom
 * WHAT IT DOES: Draws the snake.
 * HOW: Its twelve pieces lie at every fourth entry of the trail, the head last. A piece is drawn when its mesh is in
 *      view and it is not farther than 30000 from the middle of the view.
 * Entry: nothing. Exit: nothing.
 */
void DrawMidgarZolom(void)
{
    VECTOR view;
    POLY_FT4 *poly;
    Trail *entry;
    s32 buffer;
    s32 centre;
    s32 away;

    buffer = GetWorldBufferIndex();
    GetWorldViewCentre(&view);
    entry = zolom_head - 1;
    if (entry < zolom_trail) {
        entry = &zolom_trail[47];
    }
    for (poly = zolom_polys[buffer]; poly < zolom_polys[buffer] + 12; poly++) {
        entry += 4;
        if (entry >= &zolom_trail[48]) {
            entry -= 48;
        }
        if (IsWorldMeshLoaded((entry->x >> 13) + 26, (entry->z >> 13) + 16)) {
            centre = view.vx - SWAMP_X;
            away = entry->x - centre;
            if (away < -30000 || away > 30000) {
                continue;
            }
            poly->pad1 = away;
            centre = view.vz - SWAMP_Z;
            away = entry->z - centre;
            if (away < -30000 || away > 30000) {
                continue;
            }
            poly->pad2 = away;
            DrawWorldGroundQuad(300, 300, entry->height - GetHorizonDrop(poly->pad1, poly->pad2) * 4, entry->turn + 0x800, poly, 0);
        }
    }
}

/*
 * @routine world 800B0D98 PlaceMidgarZolom
 * WHAT IT DOES: Finds the ground below the snake's head, when it is in the mesh at hand.
 * HOW: Brings the head's place to a mesh and a place in it, and has the height written to the trail. Without ground
 *      there the height is 0.
 * Entry: the mesh. Exit: zolom_has_ground says whether there is ground.
 */
void PlaceMidgarZolom(WorldMesh *mesh)
{
    VECTOR place;
    SVECTOR spot;
    s16 column;
    s16 row;

    if (IsMidgarZolomActive()) {
        place.vx = zolom_head->x + SWAMP_X;
        place.vz = zolom_head->z + SWAMP_Z;
        GetWorldMeshPlace(&place, &spot, &column, &row);
        if (column == mesh->column && row == mesh->row) {
            zolom_has_ground = FindWorldGround(mesh, &spot, zolom_kept_ground, &zolom_head->height, NULL, NULL, 100);
            if (!zolom_has_ground) {
                zolom_head->height = 0;
            }
        }
    }
}

/*
 * @routine world 800B0E84 UpdateMidgarZolom
 * WHAT IT DOES: One frame of the snake: it swims, bites or turns back, and is drawn.
 * HOW: When the last frame found no ground below its head, it is pulled a little to the middle of the swamp and turned
 *      round. Within 200 of a player on foot or on a chocobo it starts script 7 of the map and is gone. Besides that
 *      it keeps the ground and the model of the player: when the player comes from other ground to ground 7, the
 *      side is kept.
 * Entry: nothing. Exit: swamp_entry_side.
 */
void UpdateMidgarZolom(void)
{
    VECTOR place;
    s32 ground;
    s32 kind;

    GetPlayerEntityPosition(&place);
    if (IsMidgarZolomActive()) {
        if (!zolom_has_ground) {
            zolom_head->x = (zolom_head->x * 63 + 10000) >> 6;
            zolom_head->z = (zolom_head->z * 63 + 15000) >> 6;
            zolom_turn = zolom_head->turn + 0x800;
        }
        zolom_has_ground = 0;
        if (ABS(place.vx - zolom_head->x - SWAMP_X) + ABS(place.vz - zolom_head->z - SWAMP_Z) > 200
            || (!IsPlayerModelInMask(7) && !IsPlayerOnChocobo())) {
            MoveMidgarZolom();
        } else {
            CallWorldSystemScript(7);
            zolom_is_there = 0;
        }
        DrawMidgarZolom();
    }
    ground = GetPlayerTerrain() & 0x1F;
    kind = GetPlayerEntityModel();
    if (kind != swamp_last_kind) {
        ground = swamp_last_ground;
    }
    swamp_last_kind = kind;
    if (ground == 7 && !swamp_last_ground) {
        swamp_entry_side = place.vx > 0x36000;
    }
    swamp_last_ground = ground;
}
