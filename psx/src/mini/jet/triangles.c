/* The coaster's triangles. The original routines are written by hand in the processor's own language; here they stand
 * in C with the macros of the geometry processor. */
#include "ff7.h"
#include "gte.h"
#include "coaster.h"
#include "coaster_gte.h"

/* puts a corner of a triangle on the screen and keeps how much of the distance's colour it takes */
#define PROJECT_CORNER(place) \
    gte_ldv0(place); \
    gte_rtps()
#define FAR_END 8                       /* a piece of the track reaches 8 places of the rail ahead */
#define TRACK_GREY 0x808080
#define TRACK_PALETTE 0x7801
#define TRACK_PAGE 0x2C
/* hangs a packet into the ordering table and goes to the next one, by its 24-bit address */
#define LINK_TRIANGLE(entry, packet) { \
    s32 before = *(entry); \
    s32 address = (s32)(packet) & 0xFFFFFF; \
    (packet)->tag = ((packet)->tag & 0xFF000000) | (before & 0xFFFFFF); \
    *(entry) = address | (before & 0xFF000000); \
    (packet) = (POLY_G3 *)(address + sizeof(POLY_G3)); \
}

/*
 * @behaves jet 800A83F0 CoasterProjectCorners
 * WHAT IT DOES: Puts the eight corners of a target on the screen.
 * HOW: Three at a time, twice, and then the last two together with the values behind them, which are not kept. The
 *      original is written by hand.
 * Entry: the corners, and where their places on the screen go. Exit: eight pairs of x and y.
 */
void CoasterProjectCorners(SVECTOR *corners, s32 *screen)
{
    gte_ldv3c(corners);
    gte_rtpt();
    gte_stsxy3(screen, screen + 1, screen + 2);
    corners += 3;
    screen += 3;
    gte_ldv3c(corners);
    gte_rtpt();
    gte_stsxy3(screen, screen + 1, screen + 2);
    corners += 3;
    screen += 3;
    gte_ldv3c(corners);
    gte_rtpt();
    gte_stsxy0(screen);
    gte_stsxy1(screen + 1);
}

/*
 * @behaves jet 800A84DC CoasterDrawModelTriangles
 * WHAT IT DOES: Draws the triangles of a model.
 * HOW: A triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
 *      that of the distance by the cue the processor worked out for the corner. The original is written
 *      by hand.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the request with the model, the next packet and the table. Exit: the next free packet.
 */
POLY_G3 *CoasterDrawModelTriangles(DrawRequest *request)
{
    Triangle *triangle;
    POLY_G3 *packet;
    u32 *ot;
    u32 *entry;
    s32 count;
    s32 cue0;
    s32 cue1;
    s32 clip;
    s32 depth;
    s32 colour;

    count = request->model->triangleCount;
    ot = request->ot;
    packet = request->packet;
    triangle = request->triangles;
    do {
        PROJECT_CORNER(&triangle->corner[0]);
        gte_KeepCue(cue0);
        PROJECT_CORNER(&triangle->corner[1]);
        gte_KeepCue(cue1);
        PROJECT_CORNER(&triangle->corner[2]);
        gte_nclip();
        gte_ReadClip(clip);
        gte_avsz3();
        if (clip >= 0) {
            gte_ReadDepth(depth);
            if (depth > 0) {
                gte_stsxy0(&packet->x0);
                if (depth <= 0x1000) {
                    gte_stsxy1(&packet->x1);
                    gte_stsxy2(&packet->x2);
                    gte_ldrgb(&triangle->colour[2]);
                    entry = &ot[depth];
                    gte_dpcs();
                    gte_lddp(cue1);
                    gte_ldrgb(&triangle->colour[1]);
                    gte_strgb(&packet->r2);
                    gte_dpcs();
                    gte_lddp(cue0);
                    gte_ldrgb(&triangle->colour[0]);
                    gte_strgb(&packet->r1);
                    gte_dpcs();
                    gte_ReadColour(colour);
                    *(s32 *)&packet->r0 = colour;
                    LINK_TRIANGLE(entry, packet);
                }
            }
        }
        triangle++;
        count--;
    } while (count != 0);
    return packet;
}

/*
 * @behaves jet 800A8604 CoasterDrawShotTriangles
 * WHAT IT DOES: Draws the triangles of the model that is shown over the picture.
 * HOW: A triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
 *      that of the distance by the cue the processor worked out for the corner. Its place in the
 *      table is a sixteenth of its depth. The original is written by hand.
 * Entry: the request with the model, the next packet and the table. Exit: the next free packet.
 */
POLY_G3 *CoasterDrawShotTriangles(DrawRequest *request)
{
    Triangle *triangle;
    POLY_G3 *packet;
    u32 *ot;
    u32 *entry;
    s32 count;
    s32 cue0;
    s32 cue1;
    s32 clip;
    s32 depth;
    s32 colour;

    count = request->model->triangleCount;
    ot = request->ot;
    packet = request->packet;
    triangle = request->triangles;
    do {
        PROJECT_CORNER(&triangle->corner[0]);
        gte_KeepCue(cue0);
        PROJECT_CORNER(&triangle->corner[1]);
        gte_KeepCue(cue1);
        PROJECT_CORNER(&triangle->corner[2]);
        gte_nclip();
        gte_ReadClip(clip);
        gte_avsz3();
        if (clip >= 0) {
            gte_ReadDepth(depth);
            depth = (u32)depth >> 4;
            if (depth > 0 && depth <= 0x1000) {
                gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
                gte_ldrgb(&triangle->colour[2]);
                entry = &ot[depth];
                gte_dpcs();
                gte_lddp(cue1);
                gte_ldrgb(&triangle->colour[1]);
                gte_strgb(&packet->r2);
                gte_dpcs();
                gte_lddp(cue0);
                gte_ldrgb(&triangle->colour[0]);
                gte_strgb(&packet->r1);
                gte_dpcs();
                gte_ReadColour(colour);
                *(s32 *)&packet->r0 = colour;
                LINK_TRIANGLE(entry, packet);
            }
        }
        triangle++;
        count--;
    } while (count != 0);
    return packet;
}

/*
 * @behaves jet 800A8734 CoasterDrawTriangle
 * WHAT IT DOES: Draws one triangle of the track or the land.
 * HOW: As CoasterDrawModelTriangles does with each triangle of a model, but only up to a depth of 4000. The original is written by
 *      hand.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the triangle, the packet, the ordering table, and the triangle once more, which is not used. Exit: the next
 *      free packet, which is the same one when nothing was drawn.
 */
POLY_G3 *CoasterDrawTriangle(Triangle *triangle, POLY_G3 *packet, u32 *ot, Triangle *same)
{
    u32 *entry;
    s32 cue0;
    s32 cue1;
    s32 clip;
    s32 depth;
    s32 colour;

    PROJECT_CORNER(&triangle->corner[0]);
    gte_KeepCue(cue0);
    PROJECT_CORNER(&triangle->corner[1]);
    gte_KeepCue(cue1);
    PROJECT_CORNER(&triangle->corner[2]);
    gte_nclip();
    gte_ReadClip(clip);
    gte_avsz3();
    if (clip >= 0) {
        gte_ReadDepth(depth);
        if (depth > 0) {
            gte_stsxy0(&packet->x0);
            if (depth <= 4000) {
                gte_stsxy1(&packet->x1);
                gte_stsxy2(&packet->x2);
                gte_ldrgb(&triangle->colour[2]);
                entry = &ot[depth];
                gte_dpcs();
                gte_ldrgb(&triangle->colour[1]);
                gte_strgb(&packet->r2);
                gte_lddp(cue1);
                gte_dpcs();
                gte_ldrgb(&triangle->colour[0]);
                gte_strgb(&packet->r1);
                gte_lddp(cue0);
                gte_dpcs();
                gte_ReadColour(colour);
                *(s32 *)&packet->r0 = colour;
                LINK_TRIANGLE(entry, packet);
            }
        }
    }
    return packet;
}

/*
 * @behaves jet 800A882C CoasterDrawTrackPiece
 * WHAT IT DOES: Draws one piece of the track between two places of the left and the right rail.
 * HOW: It reaches 8 places ahead, and its right side is taken one place further on than its left. Three corners go through the geometry processor
 *      together, the fourth after them. A piece at a depth of 0 or beyond 4000 is left out. Its grey is mixed with the colour of the distance. The
 *      picture is always the same, 32 by 32 texels. The original is written by hand.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the left rail's place, the packet, the ordering table, the right rail's place. Exit: the next free packet, which is the same one when
 *      nothing was drawn.
 */
POLY_FT4 *CoasterDrawTrackPiece(SVECTOR *left, POLY_FT4 *packet, u32 *ot, SVECTOR *right)
{
    u32 *entry;
    s32 depth;
    s32 before;
    s32 address;

    gte_ldv3(&left[0], &right[1], &left[FAR_END]);
    gte_rtpt();
    gte_avsz3();
    gte_ReadDepth(depth);
    if (depth <= 0) {
        return packet;
    }
    gte_stsxy0(&packet->x0);
    if (depth <= 4000) {
        gte_stsxy1(&packet->x1);
        gte_stsxy2(&packet->x2);
        PROJECT_CORNER(&right[FAR_END + 1]);
        gte_stsxy(&packet->x3);
        gte_PutColour(TRACK_GREY);
        entry = &ot[depth];
        gte_dpcs();
        gte_strgb(&packet->r0);
        packet->code = 0x2C;
        *(s32 *)&packet->u0 = TRACK_PALETTE << 16;
        *(s32 *)&packet->u1 = TRACK_PAGE << 16 | 31;
        *(s32 *)&packet->u2 = 31 << 8;
        *(s32 *)&packet->u3 = 31 << 8 | 31;
        before = *entry;
        address = (s32)packet & 0xFFFFFF;
        packet->tag = (packet->tag & 0xFF000000) | (before & 0xFFFFFF);
        *entry = address | (before & 0xFF000000);
        packet = (POLY_FT4 *)(address + sizeof(POLY_FT4));
    }
    return packet;
}
