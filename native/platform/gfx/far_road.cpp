/* far_road.cpp: the motorcycle chase's road beyond the 80 pieces the game keeps (include/far_road.h). */
#include <string.h>

#include "game.h"
#include "far_road.h"

enum { RING = 80, PIECE = 176, MOST = 5200, OBJECTS = 1000, NODE = 120 };

/* What the game's routines point at has to lie in the program itself. All of this follows from the course alone and is
 * laid again whenever it is not that of the road that is driven on, so no quick save needs it. */
static int s_road[0x200 / 4], s_lines[0x500 / 4];
static int s_ring[RING * PIECE / 4];
static int s_pieces[MOST][PIECE / 4], s_nodes[OBJECTS][NODE / 4];
static int s_first[MOST + 1];                    /* the first object of each piece */
static int s_count;                              /* pieces up to the one from which the road is hidden */

/* the pieces laid so far are the game's count of them: it starts at 80 with the first 80 */
static int is_laid(const HighwayDrawnRoad *road)
{
    int last = highwayPieceCount - 1;
    if (!s_count || last < 0)
        return 0;
    if (last >= s_count)
        return 1;                                /* nothing is left to draw */
    return !memcmp(AT(char *, road->pieces) + last % RING * PIECE, s_pieces[last], 3 * sizeof(int));
}

static void lay(void)
{
    HighwayRoadStart *road = (HighwayRoadStart *)s_road;
    const HighwayCourseEntry *entry;
    int length = 0, objects = 0, n;

    memset(s_road, 0, sizeof s_road);
    memset(s_lines, 0, sizeof s_lines);
    memset(s_ring, 0, sizeof s_ring);
    road->pieces = REF(s_ring);
    road->lines = REF(s_lines);
    road->course = road->courseEntry = HighwayBlock(isHighwayMinigame ? 29 : 15);
    road->pictureLists = HighwayBlock(isHighwayMinigame ? 30 : 16);
    road->needsEntry = 1;
    ((Object *)s_lines)->StartHighwayLines();
    for (entry = AT(const HighwayCourseEntry *, road->course); REF(entry + 1) <= road->pictureLists; entry++)
        length += entry->pieceCount;
    for (n = 0; n < RING; n++)
        ((HighwayPieceWall *)((char *)s_ring + n * PIECE))->wallPicture = n % 8;
    for (n = 0; n < length && n < MOST && !road->hidesPieces; n++) {
        int at = road->nextPiece, *piece = s_ring + at * (PIECE / 4), i;
        ((Object *)s_road)->LayHighwayPiece();
        memcpy(s_pieces[n], piece, PIECE);
        s_first[n] = objects;
        for (i = 0; i < ((HighwayPieceObjects *)piece)->objectCount && objects < OBJECTS; i++)
            memcpy(s_nodes[objects++], AT(char *, *(int *)((char *)piece + i * 4 + 92)), NODE);
        road->nextPiece = at;
        ((Object *)s_road)->ClearHighwayPieceObjects();
        road->nextPiece = (at + 1) % RING;
    }
    s_first[n] = objects;
    s_count = n;
}

void DrawFarRoad(HighwayDrawnRoad *road, int *corners)
{
    /* four corners of three numbers each, as DrawHighwayRoadPieces has them: left, right, the tops of both walls */
    static int s_old[12], s_new[12];

    if (!is_laid(road))
        lay();
    memcpy(s_old, corners, sizeof s_old);
    for (int n = highwayPieceCount; n < s_count; n++) {
        HighwayDrawnPiece *piece = (HighwayDrawnPiece *)s_pieces[n];
        int name = FAR_ROAD_PIECE + (n - highwayPieceCount + RING - 1) * 2;
        ((Object *)piece)->HighwayPieceCorners((FloatVector *)s_new);
        (AT(Object *, road->roadPictures))->DrawHighwaySurface(piece->roadPicture, name, REF(s_new), REF(s_old), REF(s_new + 3), REF(s_old + 3), 0, 0);
        (AT(Object *, road->wallPictures))->DrawHighwaySurface(piece->wallPicture, name, REF(s_new), REF(s_new + 6), REF(s_old), REF(s_old + 6), 0, 0);
        (AT(Object *, road->wallPictures))->DrawHighwaySurface(piece->wallPicture, name + 1, REF(s_old + 3), REF(s_old + 9), REF(s_new + 3), REF(s_new + 9), 1, 0);
        for (int i = s_first[n]; i < s_first[n + 1]; i++)
            ((Object *)s_nodes[i])->DrawHighwayNode(0);
        memcpy(s_old, s_new, sizeof s_old);
    }
}
