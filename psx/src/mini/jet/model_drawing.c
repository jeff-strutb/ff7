/* Drawing the coaster's models and its track. */
#include "ff7.h"
#include "gte.h"
#include "coaster.h"
#include "coaster_gte.h"

/* copies a node's matrix, value by value */
#define COPY_MATRIX(from, to) \
    (to)->m[0][0] = (from)->m[0][0]; \
    (to)->m[0][1] = (from)->m[0][1]; \
    (to)->m[0][2] = (from)->m[0][2]; \
    (to)->m[1][0] = (from)->m[1][0]; \
    (to)->m[1][1] = (from)->m[1][1]; \
    (to)->m[1][2] = (from)->m[1][2]; \
    (to)->m[2][0] = (from)->m[2][0]; \
    (to)->m[2][1] = (from)->m[2][1]; \
    (to)->m[2][2] = (from)->m[2][2]; \
    (to)->t[0] = (from)->t[0]; \
    (to)->t[1] = (from)->t[1]; \
    (to)->t[2] = (from)->t[2]

/*
 * @routine jet 800A0874 DrawCoasterTarget
 * WHAT IT DOES: Draws a target's model, and finds out whether the beams are on it.
 * HOW: The node's matrix goes through its parent's, then relative to the camera and into the view, and the model's
 *      triangles are drawn with it. The first six corners of the target are put on the screen, and the box around
 *      them is worked out. It is hit when the sight lies in that box, the target lies between the two side planes of
 *      the view and the beams are fired in this frame.
 * Entry: the display, the target's node, a value added to its place in the ordering table, a value not used and the
 *      target. Exit: the next packet stands in the display. The target's `hit` is set, but only when it is in view.
 */
void DrawCoasterTarget(Display *display, Node *node, s16 depth, s32 unused, Target *target)
{
    DrawRequest request;
    s16 x[8];
    s16 y[8];
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 i;

    COPY_MATRIX(&node->matrix, coaster_work_matrix);
    if (node->parent != &coaster_root_node) {
        CompMatrix(&node->parent->matrix, coaster_work_matrix, coaster_work_matrix);
    }
    coaster_work_matrix->t[0] -= coaster_camera.vx;
    coaster_work_matrix->t[1] -= coaster_camera.vy;
    coaster_work_matrix->t[2] -= coaster_camera.vz;
    PUT_IN_SPACE(&coaster_view, coaster_work_matrix, coaster_work_matrix);
    gte_SetRot(coaster_work_matrix);
    gte_SetTrans(coaster_work_matrix);
    request.triangles = node->model->triangles;
    request.packet = display->packets.g3;
    request.ot = &display->ot[depth];
    request.model = node->model;
    display->packets.g3 = CoasterDrawModelTriangles(&request);
    CoasterProjectCorners(target->corner, target->screen);
    y[0] = (u32)(target->screen[0] & 0xFFFF0000) >> 16;
    top = y[0];
    bottom = top;
    x[0] = target->screen[0] & 0xFFFF;
    left = x[0];
    right = left;
    for (i = 1; i < 6; i++) {
        y[i] = (u32)(target->screen[i] & 0xFFFF0000) >> 16;
        x[i] = target->screen[i] & 0xFFFF;
        if (left > x[i]) {
            left = x[i];
        }
        if (right < x[i]) {
            right = x[i];
        }
        if (top > y[i]) {
            top = y[i];
        }
        if (bottom < y[i]) {
            bottom = y[i];
        }
    }
    if (CoasterIsInView((VECTOR *)coaster_work_matrix->t) != 0) {
        target->motion.hit = 0;
        if (right > coaster_sight_x && left < coaster_sight_x && bottom > coaster_sight_y && top < coaster_sight_y
            && coaster_is_firing == 1) {
            target->motion.hit = 1;
        }
    }
}

/*
 * @routine jet 800A0D78 CoasterDrawCar
 * WHAT IT DOES: Draws the car the player sits in, and finds the places on the screen its beams come from.
 * HOW: The matrix is worked out as for a target. The car goes into the second ordering table, over the world. The
 *      first two triangles of model 79 are put on the screen: the second and third corner of each are the ends of
 *      the two guns.
 * Entry: the display, the car's node, its place in the table, a value not used and the target the car is.
 *      Exit: the next packet stands in the display, and the four points in coaster_left_gun_x to coaster_right_gun_end_y.
 */
void CoasterDrawCar(Display *display, Node *node, s16 depth, s32 unused, Target *target)
{
    DrawRequest request;
    s16 x[8];
    s16 y[8];
    s32 points[6];

    COPY_MATRIX(&node->matrix, coaster_work_matrix);
    if (node->parent != &coaster_root_node) {
        CompMatrix(&node->parent->matrix, coaster_work_matrix, coaster_work_matrix);
    }
    coaster_work_matrix->t[0] -= coaster_camera.vx;
    coaster_work_matrix->t[1] -= coaster_camera.vy;
    coaster_work_matrix->t[2] -= coaster_camera.vz;
    PUT_IN_SPACE(&coaster_view, coaster_work_matrix, coaster_work_matrix);
    gte_SetRot(coaster_work_matrix);
    gte_SetTrans(coaster_work_matrix);
    request.triangles = node->model->triangles;
    request.packet = display->packets.g3;
    request.ot = &display->ot2[depth];
    request.model = node->model;
    display->packets.g3 = CoasterDrawModelTriangles(&request);
    ProjectCoasterTriangle(coaster_model_by_number[79]->triangles, points);
    coaster_left_gun_y = (u32)(points[1] & 0xFFFF0000) >> 16;
    coaster_left_gun_x = points[1] & 0xFFFF;
    coaster_left_gun_end_y = (u32)(points[2] & 0xFFFF0000) >> 16;
    coaster_left_gun_end_x = points[2] & 0xFFFF;
    ProjectCoasterTriangle(coaster_model_by_number[79]->triangles + 1, points);
    coaster_right_gun_y = (u32)(points[1] & 0xFFFF0000) >> 16;
    coaster_right_gun_x = points[1] & 0xFFFF;
    coaster_right_gun_end_y = (u32)(points[2] & 0xFFFF0000) >> 16;
    coaster_right_gun_end_x = points[2] & 0xFFFF;
}

/*
 * @routine jet 800A1198 CoasterDrawShotModel
 * WHAT IT DOES: Draws the model that turns on the screen after a target was shot, with the points it gave.
 * HOW: The node's matrix is used as it is, so the model stands before the camera wherever that is. The model goes into
 *      the second ordering table, by a sixteenth of its depth.
 * Entry: the display, the node, a value added to its place in the table and two values not used.
 *      Exit: the next packet stands in the display.
 */
void CoasterDrawShotModel(Display *display, Node *node, s16 depth, s32 unused, Target *target)
{
    DrawRequest request;

    COPY_MATRIX(&node->matrix, coaster_work_matrix);
    gte_SetRot(coaster_work_matrix);
    gte_SetTrans(coaster_work_matrix);
    request.triangles = node->model->triangles;
    request.packet = display->packets.g3;
    request.ot = &display->ot2[depth];
    request.model = node->model;
    display->packets.g3 = CoasterDrawShotTriangles(&request);
}

/*
 * @routine jet 800A12EC DrawCoasterScenery
 * WHAT IT DOES: Draws the triangles of the track and the land that belong to this part of the ride.
 * HOW: Follows the list of triangles from its first one. Each is drawn by itself.
 * Entry: nothing. Exit: the next packet stands in the display.
 */
void DrawCoasterScenery(void)
{
    POLY_G3 *packet;
    Triangle *triangles;
    u16 index;

    packet = coaster_display->packets.g3;
    triangles = coaster_land_triangles;
    if (coaster_listed_triangles != 0) {
        index = coaster_first_triangle;
        do {
            packet = CoasterDrawTriangle(&triangles[index], packet, coaster_display->ot, &triangles[index]);
            index = coaster_triangle_links[index].next;
        } while (index != 0xFFFF);
    }
    coaster_display->packets.g3 = packet;
}

/*
 * @routine jet 800A13AC DrawCoasterTrack
 * WHAT IT DOES: Draws the pieces of the track the car runs on.
 * HOW: Follows the list of pieces. A piece lies between two places of the left rail and the same two of the right one.
 * Entry: nothing; the list is not empty. Exit: the next packet stands in the display.
 */
void DrawCoasterTrack(void)
{
    u16 piece;
    POLY_FT4 *packet;

    piece = coaster_first_piece;
    packet = coaster_display->packets.ft4;
    do {
        packet = CoasterDrawTrackPiece(&coaster_left_rail[piece], packet, coaster_display->ot, &coaster_right_rail[piece]);
    } while ((piece = coaster_piece_links[piece].next) != 0xFFFF);
    coaster_display->packets.ft4 = packet;
}

/*
 * @routine jet 800A1450 CoasterSetTrackView
 * WHAT IT DOES: Sets the view for the track, which has no matrix of its own.
 * HOW: A matrix that turns nothing gets the camera's place with its sign changed, goes through the view's turn and is
 *      set for the geometry processor.
 * Entry: nothing. Exit: the matrix also stays in the fast RAM.
 */
void CoasterSetTrackView(void)
{
    coaster_plain_matrix->t[0] = -coaster_camera.vx;
    coaster_plain_matrix->t[1] = -coaster_camera.vy;
    coaster_plain_matrix->t[2] = -coaster_camera.vz;
    PUT_IN_SPACE(&coaster_view, coaster_plain_matrix, coaster_work_matrix);
    gte_SetRot(coaster_work_matrix);
    gte_SetTrans(coaster_work_matrix);
}
