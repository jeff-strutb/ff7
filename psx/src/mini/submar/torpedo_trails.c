/* Drawing the torpedoes: each is a strip of light along its trail. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define TRAIL_ENDS 6                 /* the torpedo and the five points of its trail */
#define TRAIL_PACKETS 165            /* five for each of 33 torpedoes */

/* What the drawing keeps in fast RAM. */
typedef struct {
    SVECTOR corners[TRAIL_ENDS][2];
    s32 firstPoints[3];              /* on the screen: three of the strip's corners, */
    s32 nextPoints[3];               /* and the three that follow them */
    u32 *order;
    s32 firstDepth, nextDepth;
    s32 firstFlags, nextFlags;
    s32 code;                        /* the packets' code beside their colour */
    s32 unk90;
    POLY_G4 *packet;
    s32 *shades;
    s32 colours[5][4];               /* by the torpedo's state; only the first of each four is used */
    s32 shadeTable[TRAIL_ENDS];      /* the colours along the trail */
    SVECTOR width;                   /* half the strip's width */
} TrailWork;

#define TRAIL_WORK ((TrailWork *)0x1F800000)

extern s32 torpedo_trail_colours[];
extern s32 torpedo_trail_shades[];
extern POLY_G4 torpedo_trail_packets[][TRAIL_PACKETS];

/* Two corners, to either side of a place. */
#define SET_ENDS(ends, x, y, z, w, h, d) \
    (ends)[0].vx = (x) + (w); \
    (ends)[0].vy = (y) + (h); \
    (ends)[0].vz = (z) + (d); \
    (ends)[1].vx = (x) - (w); \
    (ends)[1].vy = (y) - (h); \
    (ends)[1].vz = (z) - (d)

/* The flags and the largest depth of the three corners just turned. */
#define KEEP_POINTS(points, flags, depth) \
    { \
        s32 flag; \
        s32 far, second, third; \
        \
        gte_getflg(flag); \
        gte_stsxy0_m((points)[0]); \
        gte_stsxy1_m((points)[1]); \
        gte_stsxy2_m((points)[2]); \
        flags = flag; \
        gte_getsz3(far, second, third); \
        if (far < second) { \
            far = second; \
        } \
        if (far < third) { \
            far = third; \
        } \
        far /= 4; \
        depth = far; \
    }

/* A piece of the strip between two ends of the trail. */
#define ADD_PIECE(depth, end, a, b, c, d) \
    { \
        POLY_G4 *packet; \
        s32 *shade; \
        s32 colour; \
        s32 left, right; \
        u32 *entry; \
        \
        packet = work->packet; \
        left = a; \
        shade = work->shades; \
        right = b; \
        colour = shade[end] | work->code; \
        WORD_OF(packet->x0) = left; \
        WORD_OF(packet->x1) = right; \
        WORD_OF(packet->r0) = colour; \
        WORD_OF(packet->r1) = colour; \
        colour = shade[(end) + 1]; \
        left = c; \
        right = d; \
        WORD_OF(packet->r2) = colour; \
        WORD_OF(packet->x2) = left; \
        WORD_OF(packet->r3) = colour; \
        WORD_OF(packet->x3) = right; \
        entry = &work->order[depth]; \
        packet->tag = LINK_TO(*entry) | 0x8000000; \
        *entry = LINK_TO(packet); \
        packet++; \
        work->packet = packet; \
    }

/*
 * @routine submar 800AA714 DrawTorpedoes
 * WHAT IT DOES: Draws the torpedoes with their trails.
 * HOW: Two corners lie to either side of the torpedo and of each of the five points of its trail, a 1024th of its
 *      axis to the right away. The twelve corners are turned three at a time, and five shaded pieces join them. The
 *      state of the torpedo gives the colour of the first two ends; from there the trail fades. A piece is left out
 *      when one of its corners is out of range. Both tables are copied with one entry more than they have.
 * Entry: the torpedoes. Exit: the packets in the order table.
 */
void DrawTorpedoes(void)
{
    TrailWork *work;
    s32 *from;
    s32 *to;
    u32 i;

    work = TRAIL_WORK;
    from = torpedo_trail_colours;
    to = work->colours[0];
    i = 0;
    work->code = 0x3A000000;
    work->packet = torpedo_trail_packets[sub_draw_buffer[0]];
    work->order = sub_order_tables[sub_draw_buffer[0]];
    do {
        *to++ = *from++;
    } while (i++ < 20);
    {
        s32 *from;
        s32 *to;

        from = torpedo_trail_shades;
        to = work->shadeTable;
        i = 0;
        do {
            *to++ = *from++;
        } while (i++ < 6);
    }
    work->shades = work->shadeTable;
    gte_SetRotMatrix(&sub_camera_matrix);
    gte_SetTransMatrix(&sub_camera_matrix);
    for (i = 0; i < TORPEDOES; i++) {
        Torpedo *torpedo;
        s32 state;

        state = torpedoes[i].state;
        if (state == TORPEDO_FREE) {
            continue;
        }
        if (state == TORPEDO_HOMES) {
            work->shades[1] = work->shades[0] = work->colours[0][0];
        } else if (state == TORPEDO_ASTRAY) {
            work->shades[1] = work->shades[0] = work->colours[1][0];
        } else if (state == TORPEDO_HIT) {
            work->shades[1] = work->shades[0] = work->colours[3][0];
        } else if (state == TORPEDO_IN_GROUND) {
            work->shades[1] = work->shades[0] = work->colours[4][0];
        } else {
            work->shades[1] = work->shades[0] = work->colours[2][0];
        }
        {
            u32 offset;

            offset = i * sizeof(Torpedo);
            torpedo = (Torpedo *)(offset + (u32)torpedoes);
        }
        {
            SVECTOR *place;
            s32 w, h, d;
            s32 x, y, z;

            w = torpedo->right.vx >> 10;
            h = torpedo->right.vy >> 10;
            d = torpedo->right.vz >> 10;
            work->width.vx = w;
            work->width.vy = h;
            work->width.vz = d;
            place = torpedo->trailPoints[0];
            x = torpedo->pos.vx;
            y = torpedo->pos.vy;
            z = torpedo->pos.vz;
            x >>= 12;
            y >>= 12;
            z >>= 12;
            SET_ENDS(work->corners[0], x, y, z, w, h, d);
            x = place->vx;
            y = place->vy;
            z = place->vz;
            SET_ENDS(work->corners[1], x, y, z, w, h, d);
            gte_ldv3c(work->corners[0]);
            place = torpedo->trailPoints[1];
            gte_rtpt_b();
            x = place->vx;
            y = place->vy;
            z = place->vz;
            place = torpedo->trailPoints[2];
            SET_ENDS(work->corners[2], x, y, z, w, h, d);
            x = place->vx;
            y = place->vy;
            z = place->vz;
            SET_ENDS(work->corners[3], x, y, z, w, h, d);
        }
        KEEP_POINTS(work->firstPoints, work->firstFlags, work->firstDepth);
        gte_ldv3c(&work->corners[1][1]);
        {
            SVECTOR *place;
            s32 w, h, d;
            s32 x, y, z;

            place = torpedo->trailPoints[3];
            gte_rtpt_b();
            w = work->width.vx;
            h = work->width.vy;
            d = work->width.vz;
            x = place->vx;
            y = place->vy;
            z = place->vz;
            place = torpedo->trailPoints[4];
            SET_ENDS(work->corners[4], x, y, z, w, h, d);
            x = place->vx;
            y = place->vy;
            z = place->vz;
            SET_ENDS(work->corners[5], x, y, z, w, h, d);
        }
        KEEP_POINTS(work->nextPoints, work->nextFlags, work->nextDepth);
        gte_ldv3c(work->corners[3]);
        gte_rtpt();
        if (work->firstFlags >= 0 && work->firstDepth < ORDER_ENTRIES) {
            ADD_PIECE(work->firstDepth, 0, work->firstPoints[0], work->firstPoints[1], work->firstPoints[2],
                work->nextPoints[0]);
        }
        if (work->nextFlags >= 0 && work->firstDepth < ORDER_ENTRIES) {
            ADD_PIECE(work->firstDepth, 1, work->firstPoints[2], work->nextPoints[0], work->nextPoints[1],
                work->nextPoints[2]);
        }
        KEEP_POINTS(work->firstPoints, work->firstFlags, work->firstDepth);
        gte_ldv3c(&work->corners[4][1]);
        gte_rtpt();
        if (work->nextFlags >= 0 && work->firstFlags >= 0 && work->nextDepth < ORDER_ENTRIES) {
            ADD_PIECE(work->nextDepth, 2, work->nextPoints[1], work->nextPoints[2], work->firstPoints[0],
                work->firstPoints[1]);
        }
        KEEP_POINTS(work->nextPoints, work->nextFlags, work->nextDepth);
        if (work->firstFlags >= 0 && work->firstDepth < ORDER_ENTRIES) {
            ADD_PIECE(work->firstDepth, 3, work->firstPoints[0], work->firstPoints[1], work->firstPoints[2],
                work->nextPoints[0]);
        }
        if (work->nextFlags >= 0 && work->nextDepth < ORDER_ENTRIES) {
            ADD_PIECE(work->nextDepth, 4, work->firstPoints[2], work->nextPoints[0], work->nextPoints[1],
                work->nextPoints[2]);
        }
    }
}
