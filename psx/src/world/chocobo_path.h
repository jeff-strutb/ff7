/* A path over the triangles of the ground, on which a chocobo that was let go runs away or comes back. */
#ifndef CHOCOBO_PATH_H
#define CHOCOBO_PATH_H

#include "world_mesh.h"

/* One triangle of the path. */
typedef struct {
    WorldMesh *mesh;
    WorldTriangle *triangle;
    u8 edges;                   /* the edges that were tried or crossed: 1 A to B, 2 B to C, 4 C to A */
} PathStep;

/* The gate of the farm, to which a path near it leads. */
#define FARM_X 0x3A681
#define FARM_Z 0x2195F

extern WorldTriangle *world_path_triangle;
extern PathStep chocobo_path[40];
extern PathStep *chocobo_path_last;
extern PathStep *chocobo_path_end;
extern WorldMesh *chocobo_path_meshes[20];
extern WorldMesh **chocobo_path_meshes_end;
extern s32 chocobo_path_crossing;
extern s16 chocobo_path_next_column;
extern s16 chocobo_path_next_row;
extern SVECTOR chocobo_path_entry;
extern s32 chocobo_path_state;
extern s32 chocobo_path_by_farm;

void ReportWorldError(s32);
s32 GetWorldViewAngle(void);
s16 GetAngleToWorldPoint(VECTOR *, VECTOR *);

#endif
