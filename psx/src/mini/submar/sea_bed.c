/* Drawing the bed of the sea: a grid of lines, filled with shaded triangles near the player. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define BED_TRIANGLES 1740
#define BED_LINES 4096
#define BED_COLOURS 17
/* What a turned point may have wrong and still be cut at the near edge: only its place on the screen. */
#define BED_ERRORS 0x7FF9EFFF

/* A corner of the grid. */
typedef struct {
    SVECTOR pos;
    s32 colour;
} BedCorner;

/* A packet of either kind. */
typedef union {
    LINE_F3 line;
    POLY_G3 triangle;
} BedPacket;

/* What the drawing keeps in fast RAM. */
typedef struct {
    s16 firstColumn, lastColumn;     /* the part of the grid that is filled */
    s16 firstRow, lastRow;
    s32 lineCode;                    /* the packets' code with the lines' colour, */
    s32 triangleCode;                /* and beside the triangles' */
    s32 flags;
    s32 unk14[3];
    s32 points[3];                   /* on the screen */
    s32 unk2C[5];
    u32 *order;
    POLY_G3 *triangles;              /* the next free packets */
    LINE_F3 *lines;
    s32 depth;
    s32 unk50[6];
    s32 near;                        /* what lies nearer is cut off */
    s32 unk6C;
    s32 colours[BED_COLOURS];        /* by the height */
    BedCorner corners[4];
    s32 unkE4[36];
    u16 heights[SEA_ROW];            /* of the row before */
    s32 hidden;                      /* a bit for each corner that is too near */
    s32 aloneDepth;                  /* the corner that is alone on its side of the edge, */
    s32 secondDepth, thirdDepth;     /* and the other two */
    s32 share;
    s32 unk208;
    s32 secondColour, thirdColour;
    s32 cutColour;
} BedWork;

#define BED_WORK ((BedWork *)0x1F800000)
#define CORNER_PLACE(number) ((s32)&((BedWork *)0)->corners[number])

extern s32 sea_bed_line_colour;
extern s32 sea_bed_colours[];
extern s32 sea_bed_triangles_used;
extern s32 sea_bed_lines_used;
extern LINE_F3 sea_bed_line_packets[][BED_LINES];
extern POLY_G3 sea_bed_triangle_packets[][BED_TRIANGLES];

extern void SeaBedTriangleDraw(BedCorner *first, BedCorner *second, BedCorner *third);
extern void SeaBedCutToOne(BedCorner *alone, BedCorner *second, BedCorner *third);
extern void SeaBedCutToTwo(BedCorner *alone, BedCorner *second, BedCorner *third);

#define LARGEST(largest, second, third) \
    if (largest < second) { \
        largest = second; \
    } \
    if (largest < third) { \
        largest = third; \
    }

/* A halfword of the work area, an instruction to a statement. What shows them in the original: they come in pairs, set by hand so that none
 * is used right after its load, and a signed one takes a single instruction where the compiler's own load behind an offset takes three. */
#define lh_at(value, base, at) __asm__ volatile("lh %0,%2(%1)" : "=r"(value) : "r"(base), "i"(at))
#define lhu_at(value, base, at) __asm__ volatile("lhu %0,%2(%1)" : "=r"(value) : "r"(base), "i"(at))
#define PLACE_OF(member) ((s32)&((BedWork *)0)->member)
#define gte_getsz3v(first, second, third) \
    do { \
        __asm__ volatile("mfc2 %0,$17" : "=r"(first)); \
        __asm__ volatile("mfc2 %0,$18" : "=r"(second)); \
        __asm__ volatile("mfc2 %0,$19" : "=r"(third)); \
    } while (0)

/* Triangles with a corner nearer than half the length of the view are cut. */
#define SET_NEAR(work, length) \
    do { \
        (work)->near = (length) / 2; \
    } while (0)

/* The code and the points of a line along two sides of a cell. */
#define SET_LINE(line, lineCode, first, second, third) \
    do { \
        s32 code = lineCode; \
        \
        WORD_OF((line)->x0) = first; \
        WORD_OF((line)->x1) = second; \
        WORD_OF((line)->x2) = third; \
        WORD_OF((line)->r0) = code; \
    } while (0)

/* The colours of two corners, by their height; both values hold first the height and then the colour. */
#define COLOUR_CORNERS(a, b, value0, value1) \
    lhu_at(value0, work, PLACE_OF(corners[a].pos.vy)); \
    lhu_at(value1, work, PLACE_OF(corners[b].pos.vy)); \
    value0 = work->colours[value0 / 64]; \
    value1 = work->colours[value1 / 64]; \
    work->corners[a].colour = value0; \
    work->corners[b].colour = value1

/* Moves the four corners on by a cell; the row's heights take the new one. */
#define NEXT_CELL() \
    { \
        s32 far, near; \
        \
        far = WORD_OF(work->corners[1].pos.vx); \
        near = WORD_OF(work->corners[3].pos.vx); \
        WORD_OF(work->corners[0].pos.vx) = far; \
        far <<= 16;                  /* the lower half is x */ \
        far >>= 16; \
        far += 64; \
        WORD_OF(work->corners[2].pos.vx) = near; \
        near <<= 16; \
        near >>= 16; \
        work->corners[1].pos.vx = far; \
        work->corners[1].pos.vy = height[1]; \
        near += 64; \
        work->corners[3].pos.vx = near; \
        height[1] = work->corners[3].pos.vy = cell[1].ground; \
        cell++; \
        height++; \
    }

/*
 * @routine submar 800AC2FC SeaBedDraw
 * WHAT IT DOES: Draws the bed of the sea.
 * HOW: The corners of the grid are 64 apart, with the usual height of the cells. The heights of the row before stay
 *      in fast RAM. Each cell has a line along two of its sides. In the part around the point ahead of the player
 *      two triangles fill it, whose corners take their colours from a table by their height. A triangle with a
 *      corner out of range goes to the routine that cuts it. The triangles are half transparent once the stage ends.
 * Entry: the camera's matrix is set; the cells. Exit: the packets in the order table; how much of the two lists of
 *      packets was used.
 */
void SeaBedDraw(void)
{
    BedWork *work;
    s32 buffer;
    s16 column, row;
    u32 x, z;
    SeaCell *cell;
    u16 *height;

    work = BED_WORK;
    {
        s32 buffer;

        buffer = sub_draw_buffer;
        work->triangles = sea_bed_triangle_packets[buffer];
        work->lines = sea_bed_line_packets[buffer];
        work->order = sub_order_tables[buffer];
    }
    work->lineCode = sea_bed_line_colour | 0x4A000000;
    work->triangleCode = sub_sea_see_through != 0 ? 0x32000000 : 0x30000000;
    row = (0x7E0 - player_sub.ahead.vz) / 64;
    column = (player_sub.ahead.vx + 0x7E0) / 64;
    if ((work->firstRow = row + sea_first_row) >= SEA_ROW) {
        work->firstRow = SEA_ROW - 1;
    }
    if (work->firstRow < 0) {
        work->firstRow = 0;
    }
    if ((work->lastRow = row + sea_last_row) >= SEA_ROW) {
        work->lastRow = SEA_ROW - 1;
    }
    if (work->lastRow < 0) {
        work->lastRow = 0;
    }
    if ((work->firstColumn = column + sea_first_column) >= SEA_ROW) {
        work->firstColumn = SEA_ROW;
    }
    if (work->firstColumn < 0) {
        work->firstColumn = 0;
    }
    if ((work->lastColumn = column + sea_last_column) >= SEA_ROW) {
        work->lastColumn = SEA_ROW;
    }
    if (work->lastColumn < 0) {
        work->lastColumn = 0;
    }
    {
        s32 i;

        for (i = 0; i < BED_COLOURS; i++) {
            work->colours[i] = sea_bed_colours[i];
        }
    }
    {
        s32 i;

        for (i = 0; i < SEA_ROW; i++) {
            work->heights[i] = sea_cells[i].ground;
        }
    }
    SET_NEAR(work, sub_view_length);
    z = 1;
    cell = &sea_cells[SEA_ROW];
    work->corners[1].pos.vz = work->corners[0].pos.vz = 0x7E0;
    work->corners[3].pos.vz = work->corners[2].pos.vz = 0x7A0;
    do {
        u16 first, second;

        height = &work->heights[1];
        x = 1;
        work->corners[2].pos.vx = work->corners[0].pos.vx = -0x7E0;
        work->corners[3].pos.vx = work->corners[1].pos.vx = -0x7A0;
        first = work->heights[0];
        second = work->heights[1];
        work->corners[0].pos.vy = first;
        work->corners[1].pos.vy = second;
        first = cell[0].ground;
        second = cell[1].ground;
        work->corners[2].pos.vy = first;
        work->heights[0] = first;
        work->corners[3].pos.vy = second;
        work->heights[1] = second;
        cell++;
        do {
            u32 firstRow, lastRow;

            gte_ldv0_at(work, CORNER_PLACE(0));
            gte_ldv1_at(work, CORNER_PLACE(1));
            gte_ldv2_at(work, CORNER_PLACE(2));
            lh_at(firstRow, work, PLACE_OF(firstRow));
            lh_at(lastRow, work, PLACE_OF(lastRow));
            if (z >= firstRow && z <= lastRow) {
                u32 firstColumn, lastColumn;

                lh_at(firstColumn, work, PLACE_OF(firstColumn));
                lh_at(lastColumn, work, PLACE_OF(lastColumn));
                if (x >= firstColumn && x <= lastColumn) {
                    LINE_F3 *line;
                    s32 flags;
                    s32 depth, middle, last;
                    s32 point0, point1, point2;
                    s32 facing;
                    u32 corner0, corner1;    /* a height, then its colour */

                    gte_rtpt_b();
                    COLOUR_CORNERS(0, 1, corner0, corner1);
                    COLOUR_CORNERS(2, 3, corner0, corner1);
                    gte_getflg(flags);
                    gte_getsz3v(depth, middle, last);
                    gte_getsxy3(point0, point1, point2);
                    gte_nclip_b();
                    line = work->lines;
                    work->flags = flags;
                    WORD_OF(line->r0) = work->lineCode;
                    WORD_OF(line->x0) = point2;
                    WORD_OF(line->x1) = point0;
                    WORD_OF(line->x2) = point1;
                    work->points[0] = point0;
                    gte_getopz(facing);
                    gte_nop();
                    if (facing > 0) {
                        LARGEST(depth, middle, last);
                        depth >>= 2;
                        work->depth = depth;
                        line->pad = LINE_END;
                        if (depth >= ORDER_ENTRIES) {
                            goto next;
                        }
                        work->points[1] = point1;
                        work->points[2] = point2;
                        if (work->flags >= 0) {
                            u32 *entry;
                            BedPacket *packet;
                            s32 value0, value1, value2;

                            entry = &work->order[work->depth];
                            packet = (BedPacket *)work->lines;
                            packet->line.tag = LINK_TO(*entry) | 0x5000000;
                            *entry = LINK_TO(packet);
                            packet = (BedPacket *)(&packet->line + 1);
                            work->lines = &packet->line;
                            packet = (BedPacket *)work->triangles;
                            value0 = work->triangleCode;
                            value1 = work->corners[0].colour;
                            value2 = work->corners[1].colour;
                            value0 |= value1;
                            value1 = work->points[0];
                            WORD_OF(packet->triangle.r0) = value0;
                            WORD_OF(packet->triangle.r1) = value2;
                            WORD_OF(packet->triangle.x0) = value1;
                            value0 = work->points[1];
                            value1 = work->corners[2].colour;
                            value2 = work->points[2];
                            WORD_OF(packet->triangle.x1) = value0;
                            WORD_OF(packet->triangle.r2) = value1;
                            WORD_OF(packet->triangle.x2) = value2;
                            packet->triangle.tag = LINK_TO(*entry) | 0x6000000;
                            *entry = LINK_TO(packet);
                            packet = (BedPacket *)(&packet->triangle + 1);
                            work->triangles = &packet->triangle;
                        } else {
                            SeaBedTriangleDraw(&work->corners[0], &work->corners[1], &work->corners[2]);
                        }
                    }
                    SeaBedTriangleDraw(&work->corners[1], &work->corners[3], &work->corners[2]);
                next:
                    NEXT_CELL();
                    continue;
                }
            }
            {
                LINE_F3 *line;
                s32 value;           /* the flags, a depth, then the side it shows */

                gte_rtpt_b();
                NEXT_CELL();
                gte_getflg(value);
                line = work->lines;
                if (value >= 0) {
                    s32 depth, third;
                    s32 point0, point1, point2;

                    gte_getsxy3(point0, point1, point2);
                    gte_getsz3v(depth, value, third);
                    gte_nclip_b();
                    SET_LINE(line, work->lineCode, point2, point0, point1);
                    LARGEST(depth, value, third);
                    depth >>= 2;
                    if (depth < ORDER_ENTRIES) {
                        gte_getopz(value);
                        line->pad = LINE_END;
                        if (value > 0) {
                            u32 *entry;

                            entry = &work->order[depth];
                            line->tag = LINK_TO(*entry) | 0x5000000;
                            *entry = LINK_TO(line);
                            line++;
                            work->lines = line;
                        }
                    }
                }
            }
        } while (++x < SEA_ROW);
        work->corners[1].pos.vz = work->corners[0].pos.vz = work->corners[0].pos.vz - 64;
        work->corners[3].pos.vz = work->corners[2].pos.vz = work->corners[2].pos.vz - 64;
    } while (++z < SEA_ROW);
    buffer = sub_draw_buffer;
    sea_bed_triangles_used = ((u32)work->triangles - (u32)sea_bed_triangle_packets - buffer * sizeof(sea_bed_triangle_packets[0])) / sizeof(POLY_G3);
    sea_bed_lines_used = (u32)work->lines - (u32)sea_bed_line_packets - buffer * sizeof(sea_bed_line_packets[0]);
}

#define KEEP_DEPTHS(alone, second, third) \
    do { \
        work->aloneDepth = alone; \
        work->secondDepth = second; \
        work->thirdDepth = third; \
    } while (0)

/* Puts a triangle whose colours and points are set into the order table. */
#define LINK_TRIANGLE(work, triangle) \
    entry = &(work)->order[(work)->depth]; \
    (triangle)->tag = LINK_TO(*entry) | 0x6000000; \
    *entry = LINK_TO(triangle)

/*
 * @routine submar 800ACA40 SeaBedTriangleDraw
 * WHAT IT DOES: Draws a triangle of the bed of the sea, and cuts it where it comes too near to the eye.
 * HOW: Each corner nearer than half the length of the view sets a bit. With none the triangle is drawn as it is. With
 *      one or two, the corner that is alone on its side of the edge goes first to one of the two routines that cut.
 *      Left out are triangles that have all corners too near, are turned away, too deep or out of range otherwise.
 * Entry: the corners. Exit: the packets in the order table.
 */
void SeaBedTriangleDraw(BedCorner *first, BedCorner *second, BedCorner *third)
{
    BedWork *work;
    s32 flags;
    s32 thirdDepth, secondDepth, firstDepth;
    s32 near;
    s32 hidden;
    s32 depth;
    s32 facing;

    gte_ldv3(&first->pos, &second->pos, &third->pos);
    work = BED_WORK;
    gte_rtpt_b();
    {
        POLY_G3 *triangle;
        s32 colour, next;

        triangle = work->triangles;
        colour = work->triangleCode | first->colour;
        next = second->colour;
        WORD_OF(triangle->r0) = colour;
        colour = third->colour;
        WORD_OF(triangle->r1) = next;
        WORD_OF(triangle->r2) = colour;
    }
    gte_getflg(flags);
    gte_getsz3(firstDepth, secondDepth, thirdDepth);
    gte_nclip_b();
    if (flags < 0 && (flags & BED_ERRORS)) {
        return;
    }
    near = work->near;
    hidden = firstDepth < near;
    if (secondDepth < near) {
        hidden |= 2;
    }
    if (thirdDepth < near) {
        hidden |= 4;
    }
    if (hidden == 7) {
        return;
    }
    depth = firstDepth;
    LARGEST(depth, secondDepth, thirdDepth);
    depth >>= 2;
    work->depth = depth;
    if (depth >= ORDER_ENTRIES) {
        return;
    }
    work->hidden = hidden;
    switch (hidden) {
    case 0:
        break;
    case 3:
    case 4:
        KEEP_DEPTHS(thirdDepth, firstDepth, secondDepth);
        break;
    case 2:
    case 5:
        KEEP_DEPTHS(secondDepth, thirdDepth, firstDepth);
        break;
    case 1:
    case 6:
        KEEP_DEPTHS(firstDepth, secondDepth, thirdDepth);
        break;
    case 7:
        return;
    }
    gte_getopz(facing);
    gte_nop();
    if (facing <= 0) {
        return;
    }
    switch (work->hidden) {
    case 0: {
        POLY_G3 *triangle;
        u32 *entry;
        s32 point0, point1, point2;

        triangle = work->triangles;
        gte_getsxy3(point0, point1, point2);
        WORD_OF(triangle->x0) = point0;
        WORD_OF(triangle->x1) = point1;
        WORD_OF(triangle->x2) = point2;
        LINK_TRIANGLE(work, triangle);
        triangle++;
        work->triangles = triangle;
        break;
    }
    case 1:
        SeaBedCutToTwo(first, second, third);
        break;
    case 2:
        SeaBedCutToTwo(second, third, first);
        break;
    case 3:
        SeaBedCutToOne(third, first, second);
        break;
    case 4:
        SeaBedCutToTwo(third, first, second);
        break;
    case 5:
        SeaBedCutToOne(second, third, first);
        break;
    case 6:
        SeaBedCutToOne(first, second, third);
        break;
    case 7:
        break;
    }
}

/* The point between two corners at the share that is set: first the way to it, then the point. */
#define START_BETWEEN(from, to, x, y, z, fromX, fromY, fromZ) \
    x = (to)->pos.vx; \
    y = (to)->pos.vy; \
    fromX = (from)->pos.vx; \
    z = (to)->pos.vz; \
    fromY = (from)->pos.vy; \
    fromZ = (from)->pos.vz; \
    x -= fromX; \
    y -= fromY; \
    z -= fromZ; \
    gte_ldir3(x, y, z); \
    gte_gpf12()
#define END_BETWEEN(x, y, z, fromX, fromY, fromZ) \
    gte_getir3(x, y, z); \
    x += fromX; \
    y += fromY; \
    z += fromZ

/* Mixes a colour with the one the geometry processor holds, by the share that is set. */
extern __inline__ void MixWithFarColour(s32 colour)
{
    gte_ldrgbv(colour);
    gte_dpcs();
}

/* Mixes a colour with another by the share that is set. */
#define MIX_COLOURS(colour, other, red, green, blue) \
    red = ((other) & 0xFF) << 4; \
    green = (u32)(other) >> 4 & 0xFF0; \
    blue = (u32)(other) >> 12 & 0xFF0; \
    gte_ldfcdir(red, green, blue); \
    MixWithFarColour(colour)

/*
 * @routine submar 800ACCA8 SeaBedCutToOne
 * WHAT IT DOES: Draws what is left of a triangle of which only one corner is far enough from the eye.
 * HOW: The two sides that begin at that corner are cut where they reach the near edge, by the depths. The colours of
 *      the new corners are mixed with the same shares.
 * Entry: the corner that stays, the two others; their depths in fast RAM. Exit: one packet in the order table.
 */
void SeaBedCutToOne(BedCorner *alone, BedCorner *second, BedCorner *third)
{
    s32 depth;
    s32 inside;
    s32 share;
    s32 x, y, z;
    s32 colour;
    POLY_G3 *triangle;
    u32 *entry;

    depth = BED_WORK->aloneDepth;
    inside = (depth - BED_WORK->near) << 12;
    share = inside / (depth - BED_WORK->secondDepth);
    if ((u32)share > 4096) {
        return;
    }
    gte_lddp(share);
    {
        s32 fromX, fromY, fromZ;

        START_BETWEEN(alone, second, x, y, z, fromX, fromY, fromZ);
        END_BETWEEN(x, y, z, fromX, fromY, fromZ);
    }
    x = (y << 16) | (x & 0xFFFF);
    gte_ldVXY1(x);
    gte_ldVZ1(z);
    colour = second->colour;
    MIX_COLOURS(alone->colour, colour, x, y, z);
    gte_getrgb(colour);
    share = inside / (depth - BED_WORK->thirdDepth);
    BED_WORK->secondColour = colour;
    if ((u32)share > 4096) {
        return;
    }
    gte_lddp(share);
    {
        s32 fromX, fromY, fromZ;

        START_BETWEEN(alone, third, x, y, z, fromX, fromY, fromZ);
        END_BETWEEN(x, y, z, fromX, fromY, fromZ);
    }
    x = (y << 16) | (x & 0xFFFF);
    gte_ldVXY2(x);
    gte_ldVZ2(z);
    z = third->colour;
    MIX_COLOURS(alone->colour, z, x, y, z);
    gte_ldv0(&alone->pos);
    gte_getrgb(z);
    gte_nop();
    BED_WORK->thirdColour = z;
    gte_rtpt_b();
    triangle = BED_WORK->triangles;
    y = BED_WORK->triangleCode | alone->colour;
    WORD_OF(triangle->r0) = y;
    WORD_OF(triangle->r1) = colour;
    WORD_OF(triangle->r2) = z;
    {
        s32 point1, point2;

        gte_getsxy3(y, point1, point2);
        WORD_OF(triangle->x0) = y;
        WORD_OF(triangle->x1) = point1;
        WORD_OF(triangle->x2) = point2;
    }
    LINK_TRIANGLE(BED_WORK, triangle);
    triangle++;
    BED_WORK->triangles = triangle;
}

/* The colour toward which the next colour is mixed. */
#define MIX_TOWARD(value) \
    { \
        u32 mixed; \
        s32 part; \
        \
        mixed = value; \
        part = (mixed & 0xFF) << 4; \
        gte_ldfcr(part); \
        part = mixed >> 4 & 0xFF0; \
        gte_ldfcg(part); \
        mixed >>= 12; \
        part = mixed & 0xFF0; \
        gte_ldfcb(part); \
    }

/*
 * @routine submar 800ACF6C SeaBedCutToTwo
 * WHAT IT DOES: Draws what is left of a triangle of which one corner is too near to the eye.
 * HOW: The two sides that end at that corner are cut at the near edge, by the depths. What is left has four corners
 *      and is drawn as two triangles. The colours of the new corners are mixed with the same shares.
 * Entry: the corner that is cut off, the two others; their depths in fast RAM. Exit: the packets in the order table.
 */
void SeaBedCutToTwo(BedCorner *alone, BedCorner *second, BedCorner *third)
{
    POLY_G3 *triangle;
    u32 *entry;
    s32 *kept;
    s32 first, last;
    u32 value;                       /* the second point, then a colour */

    {
        s32 depth;
        s32 share;

        depth = BED_WORK->secondDepth;
        share = ((depth - BED_WORK->near) << 12) / (depth - BED_WORK->aloneDepth);
        if ((u32)share > 4096) {
            return;
        }
        gte_lddp(share);
        kept = &BED_WORK->share;
        *kept = share;
    }
    {
        s32 x, y, z;
        s32 fromX, fromY, fromZ;

        START_BETWEEN(second, alone, x, y, z, fromX, fromY, fromZ);
        gte_ldv1(&second->pos);
        gte_ldv2(&third->pos);
        END_BETWEEN(x, y, z, fromX, fromY, fromZ);
        x = (x & 0xFFFF) | (y << 16);
        gte_ldVXY0(x);
        gte_ldVZ0(z);
    }
    gte_rtpt();
    triangle = BED_WORK->triangles;
    MIX_TOWARD(alone->colour);
    gte_getsxy3(first, value, last);
    WORD_OF(triangle->x0) = first;
    WORD_OF(triangle->x1) = value;
    WORD_OF(triangle->x2) = last;
    {
        s32 colour;

        colour = second->colour;
        gte_ldrgbv(colour);
        WORD_OF(triangle->r1) = colour;
    }
    gte_lddp(*kept);
    gte_dpcs();
    WORD_OF(triangle->r2) = third->colour;
    {
        s32 colour;

        gte_getrgb(colour);
        BED_WORK->cutColour = colour;
        WORD_OF(triangle->r0) = BED_WORK->triangleCode | LINK_TO(colour);
    }
    LINK_TRIANGLE(BED_WORK, triangle);
    triangle++;
    {
        s32 depth;
        s32 share;

        depth = BED_WORK->thirdDepth;
        share = ((depth - BED_WORK->near) << 12) / (depth - BED_WORK->aloneDepth);
        BED_WORK->triangles = triangle;
        if ((u32)share > 4096) {
            return;
        }
        gte_lddp(share);
        *kept = share;
    }
    {
        s32 x, y, z;
        s32 fromX, fromY, fromZ;

        START_BETWEEN(third, alone, x, y, z, fromX, fromY, fromZ);
        END_BETWEEN(x, y, z, fromX, fromY, fromZ);
        x = (x & 0xFFFF) | (y << 16);
        gte_ldVXY2(x);
        gte_ldVZ2(z);
    }
    gte_ldv1(&third->pos);
    gte_rtpt();
    MIX_TOWARD(alone->colour);
    gte_getsxy3(first, value, last);
    WORD_OF(triangle->x0) = first;
    WORD_OF(triangle->x1) = value;
    WORD_OF(triangle->x2) = last;
    value = third->colour;
    gte_ldrgbv(value);
    WORD_OF(triangle->r1) = value;
    gte_lddp(*kept);
    gte_dpcs();
    value = BED_WORK->cutColour;
    value <<= 8;                     /* takes its code off */
    value >>= 8;
    WORD_OF(triangle->r0) = BED_WORK->triangleCode | value;
    gte_getrgb(value);
    gte_nop();
    WORD_OF(triangle->r2) = value;
    LINK_TRIANGLE(BED_WORK, triangle);
    BED_WORK->triangles = triangle + 1;
}
