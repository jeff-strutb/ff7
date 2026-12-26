/* Draws the road of the motorcycle chase with its walls. */
#include "ff7.h"
#include "highway.h"
#include "highway_gte.h"

/* the point in the middle of two others */
#define MIDDLE(out, a, b) \
    (out)->vx = ((a)->vx + (b)->vx) >> 1; \
    (out)->vy = ((a)->vy + (b)->vy) >> 1; \
    (out)->vz = ((a)->vz + (b)->vz) >> 1

/* seen from the camera: puts a road piece's place there, joins it with the camera and makes the edge's four points */
#define SET_UP_EDGE(piece) \
    (piece)->matrix.t[0] = (piece)->pos.vx - chase_camera_pos.vx; \
    (piece)->matrix.t[1] = (piece)->pos.vy - chase_camera_pos.vy; \
    (piece)->matrix.t[2] = (piece)->pos.vz - chase_camera_pos.vz; \
    gte_JoinMatrix(chase_camera, &(piece)->matrix, chase_work_matrix); \
    gte_UseRotation(chase_work_matrix); \
    gte_UsePlace(chase_work_matrix); \
    corner = (piece)->corners; \
    chase_camera->corners[0].vx = -((piece)->width >> 1); \
    chase_camera->corners[1].vx = (piece)->width >> 1; \
    chase_camera->corners[2].vx = -((piece)->width >> 1) - 30; \
    chase_camera->corners[3].vx = ((piece)->width >> 1) + 30; \
    plain = chase_camera->corners

/* the number of the piece before another one */
#define STEP_BACK(before, n) \
    do { \
        before = (n) - 1; \
        if (before < 0) { \
            before += ROAD_PIECES; \
        } \
    } while (0)

/* the parts of a polygon; the picture's words and the points are written whole */
#define SET_COLOUR() \
    *(u32 *)&poly->r0 = color

#define SET_PICTURE(picture) \
    *(u32 *)&poly->u0 = (picture)[0]; \
    *(u32 *)&poly->u1 = (picture)[1]; \
    *(u32 *)&poly->u2 = (picture)[2]; \
    *(u32 *)&poly->u3 = (picture)[3]

#define SET_POINTS(a, b, c, d) \
    *(s32 *)&poly->x0 = (a); \
    *(s32 *)&poly->x1 = (b); \
    *(s32 *)&poly->x2 = (c); \
    *(s32 *)&poly->x3 = (d)

#define SET_QUAD(picture, a, b, c, d) \
    SET_COLOUR(); \
    SET_PICTURE(picture); \
    SET_POINTS(a, b, c, d)

#define SET_PART(picture, a, b, c, d) \
    SET_PICTURE(picture); \
    SET_POINTS(a, b, c, d); \
    SET_COLOUR()

/* a wall of a piece that is far away, in one quad */
#define SET_FAR_WALL(a, b, c, d) \
    do { \
        SET_QUAD(wall, a, b, c, d); \
    } while (0)

#define LINK_QUAD(ot) \
    addPrim(ot, poly); \
    poly++

/*
 * @routine highway 800A057C DrawChaseRoad
 * WHAT IT DOES: draws the road with its two walls and the things beside it, from the piece the chase is on to the
 *               79th after it.
 * HOW: each piece is the strip between its own far edge and the last piece's. An edge has four points: the
 *      road's left and right side and 30 further out, where the walls stand. They are projected, and the colour gets
 *      darker with the distance. A piece is drawn if one of its outer corners is in the picture, if its left corner is
 *      nearer than 1000 or if the piece before it was drawn.
 *      The nearer a piece, the more it is split, since the processor bends pictures on large polygons:
 *      beyond a depth of 1000 the road is one quad and each wall one, from 300 on the road is two, and nearer it is
 *      eight and each wall two, upper and lower half. The new corners lie in the middle of others.
 *      The road goes 85 or 170 places further back in the drawing order than its depth says, the walls as far as
 *      left_wall_order and right_wall_order say.
 *      Pieces with the tunnel's mark are left out: the tunnel is a model.
 *      A slip: the right wall's depth compares the left wall's points and then takes the right wall's.
 * Entry: frame = the frame that is being made. Exit: polygons and objects are in its drawing order; the camera
 *        places and corners of the pieces are renewed.
 */
void DrawChaseRoad(Frame *frame)
{
    s32 unused[32];
    RoadPiece *piece;
    RoadPiece *road;
    POLY_FT4 *poly;
    SVECTOR *corner;
    SVECTOR *plain;
    SVECTOR *here;
    SVECTOR *last;
    s32 *xy;
    RoadEdge *near;
    RoadEdge *far;
    u32 *picture;
    u32 *wall;
    u32 *wallTop;
    u32 *wallFoot;
    u32 *ot;
    u32 color;
    s32 i, j, n, k;
    s32 before;
    s32 further;
    s32 depth;
    s32 z;
    s32 number;
    s32 seenLeft, seenRight;
    s32 drawn;
    s32 follows;

    poly = frame->packets.ft4;
    drawn = 0;
    piece = &road_pieces[road_pieces_passed % ROAD_PIECES];
    SET_UP_EDGE(piece);
    for (j = 0; j < 4; j++, plain++, corner++) {
        near = &chase_work_ram->near;
        gte_ReadV0(plain);
        gte_Project();
        gte_WriteXY(&near->xy[j]);
        gte_WriteDepth(&near->z[j]);
        gte_WriteShort(corner);
    }
    for (i = 1; i < ROAD_PIECES; i++) {
        n = (i + road_pieces_passed) % ROAD_PIECES;
        piece = &road_pieces[n];
        if (road_pieces[n].pictures[9]) {
            continue;
        }
        SET_UP_EDGE(piece);
        for (j = 0; j < 4; j++, plain++, corner++) {
            far = &chase_work_ram->far;
            gte_ReadV0(plain);
            gte_Project();
            gte_WriteXY(&far->xy[j]);
            gte_WriteDepth(&far->z[j]);
            gte_WriteShort(corner);
        }
        color = 128 - (far->z[0] >> 5);
        road = &road_pieces[n];
        color = color + (color << 8) + (color << 16) + 0x2C000000;
        for (k = 0; k < road->thingCount; k++) {
            DrawChaseObject(frame, road->things[k], 200, 0);
        }
        seenLeft = IsShortPointInChaseView(&road->corners[2]);
        seenRight = IsShortPointInChaseView(&road->corners[3]);
        if (SquareRoot0(road->corners[0].vx * road->corners[0].vx + road->corners[0].vy * road->corners[0].vy + road->corners[0].vz * road->corners[0].vz) < 1000) {
            seenRight = 1;
        }
        follows = i - 1 == drawn;
        if (seenLeft | seenRight | follows) {
            picture = (u32 *)&road_pictures[road_pieces[n].pictures[0]];
            wall = (u32 *)&wall_pictures[road_pieces[n].pictures[3]];
            wallTop = (u32 *)&wall_upper_pictures[road_pieces[n].pictures[3]];
            wallFoot = (u32 *)&wall_lower_pictures[road_pieces[n].pictures[3]];
            depth = (far->z[0] + far->z[1]) >> 1;
            if (depth > 1000) {
                u32 *place;

                z = near->z[0];
                if (z < near->z[1]) {
                    z = near->z[1];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                if (z < far->z[1]) {
                    z = far->z[1];
                }
                place = &frame->mainOt[z];
                if (z < 0x1000 - 85) {
                    SET_QUAD(picture, chase_work_ram->near.xy[0], chase_work_ram->near.xy[1], chase_work_ram->far.xy[0], chase_work_ram->far.xy[1]);
                    LINK_QUAD(place + 85);
                }
                z = near->z[2];
                if (z < near->z[0]) {
                    z = near->z[0];
                }
                if (z < far->z[2]) {
                    z = far->z[2];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                further = left_wall_order;
                if (z < 0x1000 - further) {
                    SET_FAR_WALL(chase_work_ram->near.xy[2], chase_work_ram->far.xy[2], chase_work_ram->near.xy[0], chase_work_ram->far.xy[0]);
                    LINK_QUAD(&frame->mainOt[z] + further);
                }
                z = near->z[3];
                if (z < near->z[1]) {
                    z = near->z[1];
                }
                if (z < far->z[3]) {
                    z = far->z[3];
                }
                if (z < far->z[1]) {
                    z = far->z[1];
                }
                further = right_wall_order;
                if (z < 0x1000 - further) {
                    SET_FAR_WALL(chase_work_ram->near.xy[3], chase_work_ram->far.xy[3], chase_work_ram->near.xy[1], chase_work_ram->far.xy[1]);
                    LINK_QUAD(&frame->mainOt[z] + further);
                }
            } else if (depth < 300) {
                gte_UseRotation(&unit_matrix);
                gte_UsePlace(&unit_matrix);
                STEP_BACK(before, n);
                z = near->z[0];
                if (z < near->z[1]) {
                    z = near->z[1];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                if (z < far->z[1]) {
                    z = far->z[1];
                }
                z += 85;
                ot = &frame->mainOt[z] + 85;
                if (z - 85 > 40) {
                    last = road_pieces[before].corners;
                    here = road_pieces[n].corners;
                    MIDDLE(split_points[0], &last[1], &last[0]);
                    MIDDLE(split_points[1], &last[0], &here[0]);
                    MIDDLE(split_points[2], &last[1], &here[1]);
                    MIDDLE(split_points[3], split_points[1], split_points[2]);
                    MIDDLE(split_points[4], split_points[0], &last[0]);
                    MIDDLE(split_points[5], split_points[0], &last[1]);
                    MIDDLE(split_points[6], split_points[1], split_points[3]);
                    MIDDLE(split_points[7], split_points[2], split_points[3]);
                    MIDDLE(split_points[8], &here[1], &here[0]);
                    MIDDLE(split_points[9], &here[1], split_points[8]);
                    MIDDLE(split_points[10], &here[0], split_points[8]);
                    corner = chase_work_ram->mids;
                    xy = chase_work_ram->midXy;
                    for (j = 0; j < 11; j++, xy++, corner++) {
                        gte_ReadV0(corner);
                        gte_Project();
                        gte_WriteXY(xy);
                    }
                    number = road->pictures[0] << 3;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, chase_work_ram->near.xy[0], *split_points_xy[4], *split_points_xy[1], *split_points_xy[6]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[4], *split_points_xy[0], *split_points_xy[6], *split_points_xy[3]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[0], *split_points_xy[5], *split_points_xy[3], *split_points_xy[7]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PICTURE(picture);
                    SET_COLOUR();
                    SET_POINTS(*split_points_xy[5], chase_work_ram->near.xy[1], *split_points_xy[7], *split_points_xy[2]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[1], *split_points_xy[6], chase_work_ram->far.xy[0], *split_points_xy[10]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[6], *split_points_xy[3], *split_points_xy[10], *split_points_xy[8]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[3], *split_points_xy[7], *split_points_xy[8], *split_points_xy[9]);
                    LINK_QUAD(ot);
                    number++;
                    picture = (u32 *)&road_part_pictures[number];
                    SET_PART(picture, *split_points_xy[7], *split_points_xy[2], *split_points_xy[9], chase_work_ram->far.xy[1]);
                    LINK_QUAD(ot);
                }
                z = near->z[2];
                if (z < near->z[0]) {
                    z = near->z[0];
                }
                if (z < far->z[2]) {
                    z = far->z[2];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                if (z > 70) {
                    last = road_pieces[before].corners;
                    here = road_pieces[n].corners;
                    MIDDLE(split_points[0], &last[0], &last[2]);
                    MIDDLE(split_points[1], &here[0], &here[2]);
                    corner = chase_work_ram->mids;
                    xy = chase_work_ram->midXy;
                    for (j = 0; j < 2; j++, xy++, corner++) {
                        gte_ReadV0(corner);
                        gte_Project();
                        gte_WriteXY(xy);
                    }
                    SET_QUAD(wallTop, chase_work_ram->near.xy[2], chase_work_ram->far.xy[2], *split_points_xy[0], *split_points_xy[1]);
                    LINK_QUAD(&frame->mainOt[z] + left_wall_order);
                    SET_QUAD(wallFoot, *split_points_xy[0], *split_points_xy[1], chase_work_ram->near.xy[0], chase_work_ram->far.xy[0]);
                    LINK_QUAD(&frame->mainOt[z] + left_wall_order);
                }
                z = near->z[3];
                if (z < near->z[0]) {
                    z = near->z[1];
                }
                if (z < far->z[2]) {
                    z = far->z[3];
                }
                if (z < far->z[0]) {
                    z = far->z[1];
                }
                if (z > 70) {
                    SVECTOR *back = road_pieces[before].corners;
                    SVECTOR *front = road_pieces[n].corners;

                    MIDDLE(split_points[0], &back[1], &back[3]);
                    MIDDLE(split_points[1], &front[1], &front[3]);
                    corner = chase_work_ram->mids;
                    xy = chase_work_ram->midXy;
                    for (j = 0; j < 2; j++, xy++, corner++) {
                        gte_ReadV0(corner);
                        gte_Project();
                        gte_WriteXY(xy);
                    }
                    SET_QUAD(wallTop, chase_work_ram->near.xy[3], chase_work_ram->far.xy[3], *split_points_xy[0], *split_points_xy[1]);
                    LINK_QUAD(&frame->mainOt[z] + right_wall_order);
                    SET_QUAD(wallFoot, *split_points_xy[0], *split_points_xy[1], chase_work_ram->near.xy[1], chase_work_ram->far.xy[1]);
                    LINK_QUAD(&frame->mainOt[z] + right_wall_order);
                }
            } else {
                gte_UseRotation(&unit_matrix);
                gte_UsePlace(&unit_matrix);
                STEP_BACK(before, n);
                z = near->z[0];
                if (z < near->z[1]) {
                    z = near->z[1];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                if (z < far->z[1]) {
                    z = far->z[1];
                }
                ot = &frame->mainOt[z] + 170;
                last = road_pieces[before].corners;
                here = road_pieces[n].corners;
                MIDDLE(split_points[0], &last[1], &last[0]);
                MIDDLE(split_points[1], &here[0], &here[1]);
                corner = chase_work_ram->mids;
                xy = chase_work_ram->midXy;
                for (j = 0; j < 2; j++, xy++, corner++) {
                    gte_ReadV0(corner);
                    gte_Project();
                    gte_WriteXY(xy);
                }
                number = road->pictures[0] << 1;
                picture = (u32 *)&road_half_pictures[number];
                SET_PART(picture, chase_work_ram->near.xy[0], *split_points_xy[0], chase_work_ram->far.xy[0], *split_points_xy[1]);
                LINK_QUAD(ot);
                number++;
                picture = (u32 *)&road_half_pictures[number];
                SET_PART(picture, *split_points_xy[0], chase_work_ram->near.xy[1], *split_points_xy[1], chase_work_ram->far.xy[1]);
                LINK_QUAD(ot);
                z = near->z[2];
                if (z < near->z[0]) {
                    z = near->z[0];
                }
                if (z < far->z[2]) {
                    z = far->z[2];
                }
                if (z < far->z[0]) {
                    z = far->z[0];
                }
                further = left_wall_order;
                if (z < 0x1000 - further) {
                    SET_QUAD(wall, chase_work_ram->near.xy[2], chase_work_ram->far.xy[2], chase_work_ram->near.xy[0], chase_work_ram->far.xy[0]);
                    LINK_QUAD(&frame->mainOt[z] + further);
                }
                z = near->z[3];
                if (z < near->z[1]) {
                    z = near->z[1];
                }
                if (z < far->z[3]) {
                    z = far->z[3];
                }
                if (z < far->z[1]) {
                    z = far->z[1];
                }
                further = right_wall_order;
                if (z < 0x1000 - further) {
                    SET_QUAD(wall, chase_work_ram->near.xy[3], chase_work_ram->far.xy[3], chase_work_ram->near.xy[1], chase_work_ram->far.xy[1]);
                    LINK_QUAD(&frame->mainOt[z] + further);
                }
            }
        }
        if (seenLeft | seenRight) {
            drawn = i;
        }
        near->xy[0] = far->xy[0];
        near->xy[1] = far->xy[1];
        near->xy[2] = far->xy[2];
        near->xy[3] = far->xy[3];
        near->z[0] = far->z[0];
        near->z[1] = far->z[1];
        near->z[2] = far->z[2];
        near->z[3] = far->z[3];
    }
    frame->packets.ft4 = poly;
}
