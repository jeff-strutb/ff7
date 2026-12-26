/* The three rope bridges, which swing when the player walks over them. */
#include "world_models.h"
#include "gte.h"
#include "world_gte.h"

typedef struct {
    s16 x, z;                   /* 00: the middle, in its mesh */
    s16 turn;                   /* 04: the way it lies */
    s16 swing;                  /* 06: how much it swings, 0 to 109 */
    s8 vertices[12];            /* 08: its corners in the mesh, -1 after the last */
} RopeBridge;

/* The corners of the mesh at hand lie in the fast RAM. */
#define MESH_VERTICES ((SVECTOR *)0x1F800000)

#define NOT_NEGATIVE(x) ((x) < 0 ? 0 : (x))

extern RopeBridge rope_bridges[3];
extern s32 rope_bridge_time;
extern s32 rope_bridge_shift_x;
extern s32 rope_bridge_shift_z;

s32 rsin(s32);
s32 rcos(s32);
void RotMatrix(SVECTOR *, MATRIX *);
void SetRotMatrix(MATRIX *);
void TransMatrix(MATRIX *, VECTOR *);
void SetTransMatrix(MATRIX *);
s32 PadReadInOwnOrder(void);
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
s32 GetWorldBridgeHold(void);
s32 GetPlayerTerrain(void);
void GetPlayerEntityPosition(VECTOR *);
void RotateWorldOffset(SVECTOR *, s16);
s16 GetWorldAngle(s32, s32);
void SetWorldVehicleSound(s32);

/*
 * @routine world 800B3300 SetRopeBridges
 * WHAT IT DOES: Puts back the state of the rope bridges from the save data.
 * HOW: The three lower bytes are how much each swings, the upper one is the time.
 * Entry: the packed state. Exit: the player is not moved by a bridge.
 */
void SetRopeBridges(u32 state)
{
    rope_bridges[0].swing = state & 0xFF;
    rope_bridges[1].swing = state >> 8 & 0xFF;
    rope_bridges[2].swing = state >> 16 & 0xFF;
    rope_bridge_time = state >> 24;
    rope_bridge_shift_x = rope_bridge_shift_z = 0;
}

/*
 * @routine world 800B3350 GetRopeBridges
 * WHAT IT DOES: Gives the state of the rope bridges for the save data.
 * HOW: Packs what SetRopeBridges takes apart.
 * Entry: nothing. Exit: the packed state.
 */
s32 GetRopeBridges(void)
{
    return rope_bridges[0].swing | rope_bridges[1].swing << 8 | rope_bridges[2].swing << 16 | rope_bridge_time << 24;
}

/*
 * @routine world 800B338C FindRopeBridge
 * WHAT IT DOES: Gives the rope bridge in a mesh.
 * HOW: Knows the three meshes: 5,18 and 4,17 and 4,14.
 * Entry: column and row of the mesh. Exit: the bridge, NULL for none.
 */
RopeBridge *FindRopeBridge(s16 column, s16 row)
{
    return column == 5 && row == 18 ? &rope_bridges[0]
        : column == 4 && row == 17 ? &rope_bridges[1]
        : column == 4 && row == 14 ? &rope_bridges[2] : NULL;
}

/*
 * @routine world 800B3418 SwingRopeBridge
 * WHAT IT DOES: Lets the rope bridge in a mesh swing and works out how the player on it is moved.
 * HOW: Turns the bridge's corners in the fast RAM about a line 20000 above them, by the sine of the time. While the
 *      player is held on a bridge he is pulled 40 to its middle. Else he goes sideways with it, the less the farther
 *      from the middle, and not at all beyond 3500.
 * Entry: column and row of the mesh whose corners are in the fast RAM. Exit: rope_bridge_shift_x and rope_bridge_shift_z, the step of
 *        the player in x and z.
 */
void SwingRopeBridge(s16 column, s16 row)
{
    SVECTOR angles;
    SVECTOR spot;
    VECTOR moved;
    VECTOR sideways;
    MATRIX matrix;
    RopeBridge *bridge;
    SVECTOR *corner;
    s8 *vertex;
    s32 phase;
    s32 swing;

    bridge = FindRopeBridge(column, row);
    if (bridge && bridge->swing) {
        phase = rope_bridge_time * 64 & 0xFFF;
        rope_bridge_time++;
        angles.vx = 0;
        angles.vy = bridge->turn;
        angles.vz = bridge->swing * rsin(phase) >> 17;
        RotMatrix(&angles, &matrix);
        SetRotMatrix(&matrix);
        moved.vx = moved.vz = 0;
        moved.vy = 20000;
        TransMatrix(&matrix, &moved);
        SetTransMatrix(&matrix);
        for (vertex = bridge->vertices; vertex < bridge->vertices + 12 && *vertex >= 0; vertex++) {
            corner = &MESH_VERTICES[*vertex];
            spot.vx = 0;
            spot.vy = corner->vy - 20000;
            spot.vz = 0;
            gte_LoadV0(&spot);
            gte_rt();
            gte_StoreVector(&moved);
            corner->vx += moved.vx;
            corner->vy = moved.vy;
            corner->vz += moved.vz;
        }
        GetPlayerEntityPosition(&moved);
        GetWorldMeshPlace(&moved, &spot, NULL, NULL);
        if (GetWorldBridgeHold()) {
            SVECTOR pull = { 0, 0, 40, 0 };

            RotateWorldOffset(&pull, GetWorldAngle(bridge->x - spot.vx, bridge->z - spot.vz));
            rope_bridge_shift_x = pull.vx;
            rope_bridge_shift_z = pull.vz;
        } else {
            swing = bridge->swing * NOT_NEGATIVE(3500 - ABS(spot.vx - bridge->x) - ABS(spot.vz - bridge->z)) >> 12;
            angles.vx = 0;
            angles.vy = bridge->turn;
            angles.vz = swing * rcos(phase) >> 16;
            RotMatrix(&angles, &matrix);
            SetRotMatrix(&matrix);
            spot.vx = 0;
            spot.vy = moved.vy - 20000;
            spot.vz = 0;
            gte_LoadV0(&spot);
            gte_rt();
            gte_StoreVector(&sideways);
            rope_bridge_shift_x = sideways.vx >> 4;
            rope_bridge_shift_z = sideways.vz >> 4;
        }
    } else {
        rope_bridge_shift_x = rope_bridge_shift_z = 0;
    }
}

/*
 * @routine world 800B37E0 AddRopeBridgePush
 * WHAT IT DOES: Adds the movement of the rope bridge to a step of the player.
 * HOW: Adds what SwingRopeBridge has worked out. Either pointer may be NULL.
 * Entry: the step in x and in z. Exit: both are changed.
 */
void AddRopeBridgePush(s32 *x, s32 *z)
{
    if (x) {
        *x += rope_bridge_shift_x;
    }
    if (z) {
        *z += rope_bridge_shift_z;
    }
}

/*
 * @routine world 800B3828 UpdateRopeBridges
 * WHAT IT DOES: One frame of the strength with which the rope bridges swing.
 * HOW: While the player is on ground 14 and holds a direction key, the bridge below him gets 10 more, up to 100, and
 *      its sound is wanted. All bridges lose 1. One that comes to 1 gives its sound back.
 * Entry: nothing. Exit: nothing.
 */
void UpdateRopeBridges(void)
{
    VECTOR place;
    s16 column;
    s16 row;
    RopeBridge *bridge;

    if (GetPlayerTerrain() == 14 && PadReadInOwnOrder() & 0xF000) {
        GetPlayerEntityPosition(&place);
        GetWorldMeshPlace(&place, NULL, &column, &row);
        bridge = FindRopeBridge(column, row);
        if (bridge && bridge->swing < 100) {
            bridge->swing += 10;
        }
        SetWorldVehicleSound(203);
    }
    for (bridge = rope_bridges; bridge < rope_bridges + 3; bridge++) {
        bridge->swing -= bridge->swing > 0;
        if (bridge->swing == 1) {
            SetWorldVehicleSound(-203);
        }
    }
}
