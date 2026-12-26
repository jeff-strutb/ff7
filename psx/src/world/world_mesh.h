/* The ground of the world map as the search for it sees it: a mesh is a square of 0x2000 with its triangles. */
#ifndef WORLD_MESH_H
#define WORLD_MESH_H

#include "world_models.h"

typedef struct {
    u8 vertexA, vertexB, vertexC;
    u8 ground;                  /* 03: bits 0-4 the kind of ground, 5-7 the script of the ground */
    u8 unk04[7];
    u8 flags;                   /* 0B */
} WorldTriangle;

/* WorldTriangle.flags: the path of a chocobo has been over it. */
#define ON_PATH 0x40

typedef struct {
    s32 unk00;
    WorldTriangle *triangles;
    SVECTOR *vertices;
    s32 unk0C;
    s16 column, row;            /* 10: the place on the map */
    s16 triangleCount;          /* 14 */
    s16 unk16;
} WorldMesh;

/* Finds the ground below a place in a mesh. */
s32 FindWorldGround(WorldMesh *, SVECTOR *, Ground *, s16 *, WorldTriangle **, s16 *, s32);
/* Splits a place on the map into a place in a mesh and the mesh's column and row. */
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
void GetPlayerEntityPosition(VECTOR *);

#endif
