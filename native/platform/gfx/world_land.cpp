/* world_land.cpp: the whole ground of the world map.
 *
 * The original reads the map in blocks as the player goes, unpacks one mesh of it in a frame, and draws no more than the
 * 5 by 5 meshes around him. The world is made to look round: ground far away sinks, and the edge of the 25 lies about
 * where the sea goes down behind the horizon. But mountains stand higher than the sea, and so do coasts seen from the
 * airship: they came in as whole squares of 8192 units.
 *
 * Here all 36 by 28 meshes are unpacked before the map is first seen, and each one that can rise over the horizon is
 * drawn. So nothing is waited for, and what is far away comes up from behind the horizon as the original's curve has it. */
#include <math.h>
#include <string.h>

#include "game.h"
#include "gfx.h"
#include "world_land.h"

enum { COLUMNS = 36, ROWS = 28, WIDTH = 0x2000,  /* the meshes of the map, and how wide and deep one is */
       MESH = 0x1200, BLOCK = 0xb800,            /* bytes: the most of one mesh unpacked, and of 4 by 4 packed */
       POINTS = 122 };

/* It is no part of a quick save: it is read again when it is not there. The records point into it, so it lies in the
 * program and not in memory of its own (include/ref.h). */
static u8 s_data[ROWS][COLUMNS][MESH] __attribute__((aligned(4)));
static WorldMesh s_mesh[ROWS][COLUMNS];
static s16 s_top[ROWS][COLUMNS];                 /* the highest point of each */
static u8 s_drawn[ROWS][COLUMNS];
static int s_kind = -1, s_stage;
static int s_lowest;                             /* the level of the sea */

float worldSunk[POINTS];

static int apart(int a, int b) { return a > b ? a - b : b - a; }
static int around(int n, int count) { return ((n % count) + count) % count; }

/* the block of the file that lies at a column and row of the 9 by 7, as the game's ReadWorldBlock has it */
static int file_block(int column, int row, int kind, int stage)
{
    static const u8 changes[][3] = { { 50, 63, 1 }, { 41, 64, 2 }, { 42, 65, 2 }, { 60, 66, 3 }, { 47, 67, 4 }, { 48, 68, 4 } };
    int block = row * 9 + column;
    if (kind == 2)
        return around(row - 2, 4) * 3 + around(column - 3, 3);
    if (kind == 3)
        return around(column >= 4 ? column - 9 : column, 2) + around(row >= 3 ? row - 7 : row, 2) * 2;
    for (auto &c : changes)
        if (block == c[0] && stage >= c[2])
            return c[1];
    return block;
}

static void unpack(int column, int row, u8 *block)
{
    WorldMesh *mesh = &s_mesh[row][column];
    WorldMeshHeader *header = (WorldMeshHeader *)s_data[row][column];
    const u32 *starts = (const u32 *)block;
    UnpackWorldMesh(block + (starts[(row & 3) * 4 | (column & 3)] >> 2) * 4, (u8 *)header);
    memset(mesh, 0, sizeof *mesh);
    mesh->column = (s16)column;
    mesh->row = (s16)row;
    mesh->triangleCount = header->triangleCount;
    mesh->triangles = (WorldTriangle *)((u8 *)header + 4);
    mesh->vertices = (WorldVertex *)((u8 *)header + 4 + mesh->triangleCount * 12);
    mesh->normals = REF(mesh->vertices) + header->vertexCount * 8;
    ShrinkWorldTextureCorners(mesh->triangles, REF(mesh->triangles) + mesh->triangleCount * 12, 1);
    s_top[row][column] = -0x7fff;
    for (int i = 0; i < header->vertexCount; i++)
        if (mesh->vertices[i].y > s_top[row][column])
            s_top[row][column] = mesh->vertices[i].y;
}

void ReadWorldLand(int kind, int stage)
{
    MemoryBlock *memory;
    WorldMesh *mesh;
    int column, row, isChange = s_kind == kind;
    if (s_kind == kind && (s_stage == stage || kind))
        return;
    memory = AllocateMemory(BLOCK, "world_land.cpp", __LINE__);
    if (!memory)
        return;
    s_lowest = 0;
    for (row = 0; row < ROWS; row += 4)
        for (column = 0; column < COLUMNS; column += 4) {
            const int block = file_block(column / 4, row / 4, kind, stage);
            if (isChange && block == file_block(column / 4, row / 4, kind, s_stage))
                continue;
            if (ReadWorldFile(GetWorldFilePath(0, kind), block * BLOCK, BLOCK, memory, 0))
                ReportWorldError(10);
            for (int i = 0; i < 16; i++) {
                unpack(column + (i & 3), row + (i >> 2), (u8 *)memory);
                if (isChange)
                    ForgetWorldMeshGround((s16)(column + (i & 3)), (s16)(row + (i >> 2)));
            }
        }
    FreeMemory(REF(memory), "world_land.cpp", __LINE__);
    s_kind = kind;
    s_stage = stage;
    if (kind == 2)                               /* there the ground is all below the sea */
        for (row = 0; row < ROWS; row++)
            for (column = 0; column < COLUMNS; column++)
                if (s_top[row][column] < s_lowest)
                    s_lowest = s_top[row][column];
    for (mesh = loadedWorldMeshes; mesh; mesh = AT(WorldMesh *, mesh->next))
        FillWorldMesh(mesh);
}

void FillWorldMesh(WorldMesh *mesh)
{
    const WorldMesh *from = &s_mesh[mesh->row][mesh->column];
    mesh->triangles = from->triangles;
    mesh->vertices = from->vertices;
    mesh->normals = from->normals;
    mesh->triangleCount = from->triangleCount;
}

/* ---- the round world ------------------------------------------------------------------------------- */
float GetWorldSink(float depth, int screenX, int curveStart)
{
    const int beyond = (RoundToNearest(depth) >> 2) - curveStart;
    const int side = apart(screenX, (worldScreenWidth >> 1) + worldScreenLeft);
    float sink;
    if (beyond <= 0)
        return 0;
    /* the horizon bends over a wide window as it did over the original picture, no further down */
    sink = (float)beyond * 0.015625f + (float)side * 0.03125f * (640 / (gfx_view.x1 - gfx_view.x0));
    return sink * sink;
}

void RaiseSunkWorldVertices(void)
{
    for (int i = 0; i < POINTS - 1; i++)
        worldVertices[i].y += worldSunk[i];
}

void SinkWorldVertices(void)
{
    for (int i = 0; i < POINTS - 1; i++)
        worldVertices[i].y -= worldSunk[i];
}

int IsNearWorldView(int x, int z)
{
    enum { NEAR = 30000 };
    const int across = around(x - worldViewCentreX, COLUMNS * WIDTH), down = around(z - worldViewCentreZ, ROWS * WIDTH);
    return (across < NEAR || across > COLUMNS * WIDTH - NEAR) && (down < NEAR || down > ROWS * WIDTH - NEAR);
}

void TurnFarWorldPlace(int x, int y, int z, int *out)
{
    const PsxTurnMatrix *turn = (const PsxTurnMatrix *)worldViewTurn;
    out[0] = (int)(((long long)turn->m00 * x + (long long)turn->m01 * y + (long long)turn->m02 * z) / 4096) + worldViewShiftX;
    out[1] = (int)(((long long)turn->m10 * x + (long long)turn->m11 * y + (long long)turn->m12 * z) / 4096) + worldViewShiftY;
    out[2] = (int)(((long long)turn->m20 * x + (long long)turn->m21 * y + (long long)turn->m22 * z) / 4096) + worldViewShiftZ;
}

void SetFarWorldPointMatrix(int x, int z)
{
    FRAME { SLOT int matrix[8]; SLOT int moved[4]; } L;
    TurnFarWorldPlace(x, -worldViewHeight, z, L.moved);
    PsxSetRotMatrix((PsxTurnMatrix *)worldViewTurn);
    PsxTransMatrix((PsxMatrixNode *)L.matrix, (EffectScratchWork *)L.moved);
    PsxSetTransMatrix((PsxMatrixNode *)L.matrix);
}

/* ---- what can be seen ------------------------------------------------------------------------------ */
/* How a height at a depth looks from the eye: more is higher on the screen, whatever the turn and pitch of the view. */
struct Sight { float eye, horizon, wide, high; int curve; };

static float slope(const Sight *s, float height, float depth, int side)
{
    return (height - GetWorldSink(depth, (worldScreenWidth >> 1) + worldScreenLeft + side, s->curve) - s->eye) / depth;
}

static Sight look(void)
{
    const PsxTurnMatrix *turn = (const PsxTurnMatrix *)worldViewTurn;
    const int half = (int)((gfx_view.x1 - gfx_view.x0) / 2);
    Sight s;
    float best = -1e9f;
    s.curve = GetWorldCurveStart();
    /* the eye is where the view's space has its 0: the shift turned back, y alone */
    s.eye = (float)worldViewHeight - ((float)turn->m01 * worldViewShiftX + (float)turn->m11 * worldViewShiftY + (float)turn->m21 * worldViewShiftZ) / 4096;
    /* The sea goes on everywhere, so it hides all that lies below its own highest line. It is taken at the window's sides,
     * where it is lowest. */
    for (float depth = 1000; depth < 120000; depth += 1000) {
        const float now = slope(&s, (float)s_lowest, depth, half);
        best = now > best ? now : best;
    }
    s.horizon = best;
    s.wide = (gfx_view.x1 - gfx_view.x0) / 4 / (float)worldLensDistance;      /* the lens counts in 320 to a picture */
    s.high = (gfx_view.y1 - gfx_view.y0) / 2 / (float)worldLensDistance;      /* the middle of the picture is moved about */
    return s;
}

/* whether any of a mesh may be seen; x and z: its corner from the middle of the view */
static int in_sight(const Sight *s, int x, int z, int top)
{
    enum { ROUND = 5800 };                       /* from the middle to a corner */
    const float across = ROUND + 2100;           /* with half of the greatest height */
    int at[3];
    TurnFarWorldPlace(x + WIDTH / 2, top / 2 - worldViewHeight, z + WIDTH / 2, at);
    if (at[2] + across < 500)
        return 0;
    if (fabsf((float)at[0]) - across * sqrtf(1 + s->wide * s->wide) > s->wide * (float)at[2])
        return 0;
    if (at[2] - ROUND < 4 * s->curve)            /* nothing sinks so near */
        return 1;
    return slope(s, (float)top, (float)(at[2] - ROUND), 0) >= s->horizon - 0.01f || slope(s, (float)top, (float)(at[2] + ROUND), 0) >= s->horizon - 0.01f;
}

/* ---- drawing ------------------------------------------------------------------------------------------ */
void BeginWorldLand(void) { memset(s_drawn, 0, sizeof s_drawn); }

void NoteWorldMeshDrawn(const WorldMesh *mesh) { s_drawn[mesh->row][mesh->column] = 1; }

static int has_entity(int column, int row)
{
    for (WorldEntity *e = worldEntityList; e; e = AT(WorldEntity *, e->next))
        if (e != playerWorldEntity && e->x >> 13 == column && e->z >> 13 == row)
            return 1;
    /* The snake of the swamp swims only where it finds its ground. Without it it lies in a heap below, and is there all
     * at once when the player comes near. */
    return IsMidgarZolomActive() && midgarZolomNow->x + 0x34000 >> 13 == column && midgarZolomNow->z + 0x20000 >> 13 == row;
}

void DrawFarWorldLand(int column, int row, int insideX, int insideZ)
{
    const Sight s = look();
    const int isBlocked = worldViewBlocked;      /* only ground near the player lifts the view */
    for (int down = -ROWS / 2; down < ROWS / 2; down++)
        for (int across = -COLUMNS / 2; across < COLUMNS / 2; across++) {
            const int c = around(column + across, COLUMNS), r = around(row + down, ROWS);
            const int x = across * WIDTH - insideX, z = down * WIDTH - insideZ;
            WorldMesh *mesh = &s_mesh[r][c];
            int isSeen, hasEntity;
            if (s_drawn[r][c])
                continue;
            isSeen = in_sight(&s, x, z, s_top[r][c]);
            hasEntity = has_entity(c, r);        /* one in the air is seen before the ground below it */
            if (!isSeen && !hasEntity)
                continue;
            SetFarWorldPointMatrix(x, z);
            TurnWorldMeshVertices(mesh->vertices, s.curve);
            if (hasEntity) {
                PlaceEntitiesOnMesh(mesh);
                SetFarWorldPointMatrix(x, z);
            }
            if (isSeen) {
                ProjectWorldMeshVertices();
                DrawWorldMeshTriangles(mesh->triangles, REF(mesh->triangles) + mesh->triangleCount * 12, mesh->normals, 0);
            }
        }
    worldViewBlocked = isBlocked;
}
