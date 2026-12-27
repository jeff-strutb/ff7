/* world_land.h: the whole ground of the world map, seen as far as it rises over the horizon (gfx/world_land.cpp) */
#ifndef FF7_WORLD_LAND_H
#define FF7_WORLD_LAND_H
struct WorldMesh;
struct WorldProbe;

/* Reads and unpacks all of a map, unless it is there already. kind: 0 the overworld, 2 under water, 3 the snowfield;
 * stage: how many of the story's changes to the ground have come. */
void ReadWorldLand(int kind, int stage);
/* gives a mesh its triangles, points and normals, by its column and row */
void FillWorldMesh(WorldMesh *mesh);

/* While the ground is drawn: which meshes the game has drawn itself, then all others that can be seen.
 * column, row: the player's mesh; insideX, insideZ: the middle of the view, from the corner of that mesh. */
void BeginWorldLand(void);
void NoteWorldMeshDrawn(const WorldMesh *mesh);
void DrawFarWorldLand(int column, int row, int insideX, int insideZ);

/* as SetWorldPointMatrix, for a place at any distance */
void SetFarWorldPointMatrix(int x, int z);
/* A place at any distance in the space of the view; what the game's own way does with 16 bits. */
void TurnFarWorldPlace(int x, int y, int z, int *out);
/* How far the round world has sunk a point: depth in the view, and its column on the screen */
float GetWorldSink(float depth, int screenX, int curveStart);
/* whether a place on the map is less than 30000 from the middle of the view: what the game's 16 bits can hold */
int IsNearWorldView(int x, int z);
/* What stands on the ground is placed on the ground as it is, not as it has sunk */
void RaiseSunkWorldVertices(void);
void SinkWorldVertices(void);
extern float worldSunk[122];                     /* how far each point of the mesh now in work has sunk */
#endif
