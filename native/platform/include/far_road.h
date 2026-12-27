/* far_road.h: the motorcycle chase's road beyond the 80 pieces the game keeps (gfx/far_road.cpp).
 *
 * The original lays a piece at the far end for each one it passes, so whatever stands tall against the sky appears
 * there all at once. The course is known from the start, so the rest of it can be laid and drawn as well. The game's
 * own 80 pieces, by which it steers and lets things happen, stay as they are. */
#ifndef FF7_FAR_ROAD_H
#define FF7_FAR_ROAD_H

enum { FAR_ROAD_PIECE = 0x1000 };                /* a piece number from here on: twice the pieces from the oldest one, and 1 for the right wall */

/* The road behind the ring, on from the four corners of its last piece. */
void DrawFarRoad(struct HighwayDrawnRoad *road, int *corners);
#endif
