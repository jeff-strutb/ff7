/* Drawing the ground of the sea: the tops of the cells and the walls between them, lit by the player's light. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

/* The heights of a cell and of those beside it, and where the wall in hand ends. */
typedef struct {
    u16 height, nextRow, previous, next, previousRow;
    u16 wallTop;
} WallHeights;

/* What the drawing keeps in fast RAM. */
typedef struct {
    SVECTOR corners[4];
    s32 unk20[8];
    s32 points[4];                   /* on the screen */
    s32 unk50[4];
    s32 depths[2];
    s32 unk68[6];
    s32 facing;
    s32 unk84;
    s32 depth;
    s32 code;                        /* the packet's code beside its colour */
    s32 normal[2];
    s32 unk98[5];
    u16 left, front;
    SubLight light;
    WallHeights cell;
    s32 unkD8;
    u32 *order;
    s32 unkE0;
    s16 lastColumn, firstColumn;
    s16 lastRow, firstRow;
    s32 unkEC[2];
    s32 distance;
    s32 unkF8;
    u32 side;
    s32 hasWall;
    s32 colours[17];
} GroundWork;

/* Three registers of the geometry processor, an instruction to a statement. */
#define gte_ldbkdirv(r, g, b) \
    __asm__ volatile("ctc2 %0,$13" : : "r"(r)); \
    __asm__ volatile("ctc2 %0,$14" : : "r"(g)); \
    __asm__ volatile("ctc2 %0,$15" : : "r"(b))
#define gte_ldir3v(x, y, z) \
    __asm__ volatile("mtc2 %0,$9" : : "r"(x)); \
    __asm__ volatile("mtc2 %0,$10" : : "r"(y)); \
    __asm__ volatile("mtc2 %0,$11" : : "r"(z))
#define gte_ldlightcolv(r, g, b) \
    __asm__ volatile("ctc2 %0,$16" : : "r"(r)); \
    __asm__ volatile("ctc2 %0,$17" : : "r"(g)); \
    __asm__ volatile("ctc2 %0,$19" : : "r"(b))
#define gte_getmac3v(x, y, z) \
    __asm__ volatile("mfc2 %0,$25" : "=r"(x)); \
    __asm__ volatile("mfc2 %0,$26" : "=r"(y)); \
    __asm__ volatile("mfc2 %0,$27" : "=r"(z))

#define WORD_OF(member) (*(s32 *)&(member))
#define LINK_TO(entry) (((u32)(entry) << 8) >> 8)
/* The four corners of a cell's top. */
#define SET_TOP(work, left, right, height) \
    do { \
        (work)->corners[2].vx = (work)->corners[0].vx = (left); \
        (work)->corners[3].vx = (work)->corners[1].vx = (right); \
        (work)->corners[3].vy = (work)->corners[2].vy = (work)->corners[1].vy = (work)->corners[0].vy = (height); \
    } while (0)
/* An edge of the rectangle, kept inside the sea. */
#define SET_EDGE(edge, place) \
    { \
        s16 wanted = (place); \
        edge = wanted; \
        if (wanted >= SEA_ROW) { \
            edge = SEA_ROW - 1; \
        } \
        if (edge < 0) { \
            edge = 0; \
        } \
    }
/* Makes a square's leading bits even and shifts the square so that the tables of roots can be read. */
#define SCALE(sum, bits, shift) \
    bits = bits >> 1 << 1; \
    shift = (31 - bits) / 2; \
    if (bits == 32) { \
        sum = 0; \
    } \
    if (bits < 24) { \
        sum >>= 24 - bits; \
    } else { \
        sum <<= bits - 24; \
    }

/* Two registers from an offset, an instruction to a statement. */
#define gte_ldv0v_at(p, n) \
    __asm__ volatile("lwc2 $0,%1(%0)" : : "r"(p), "i"(n)); \
    __asm__ volatile("lwc2 $1,%1(%0)" : : "r"(p), "i"((n) + 4))
#define gte_ldv1v_at(p, n) \
    __asm__ volatile("lwc2 $2,%1(%0)" : : "r"(p), "i"(n)); \
    __asm__ volatile("lwc2 $3,%1(%0)" : : "r"(p), "i"((n) + 4))
#define gte_ldv2v_at(p, n) \
    __asm__ volatile("lwc2 $4,%1(%0)" : : "r"(p), "i"(n)); \
    __asm__ volatile("lwc2 $5,%1(%0)" : : "r"(p), "i"((n) + 4))
/* A halfword of the work area, an instruction to a statement. What shows them in the original: they are set by hand between the
 * sums so that none is used right after its load, and each takes one instruction where the compiler's own load behind an offset
 * takes three. */
#define lh_at(value, base, at) __asm__ volatile("lh %0,%2(%1)" : "=r"(value) : "r"(base), "i"(at))
#define PLACE_OF(member) ((s32)&((GroundWork *)0)->member)
/* A register's copy as an instruction of its own. What shows it in the original: the compiler puts its own copy at the end of the
 * routine into the branch that passes over the second loop, and there it did not. The words do not show how it was written. */
#define MOVE_TO(to, from) __asm__ volatile("move %0,%1" : "=r"(to) : "r"(from))

/*
 * @routine submar 800A1F9C SeaGroundDraw
 * WHAT IT DOES: Draws the ground of the sea around the player.
 * HOW: Only the cells in a rectangle ahead of the player are gone through, and of those only the ones that are not
 *      at their usual height. The first pass draws their tops. The second draws the walls toward those of the four
 *      cells beside them that lie deeper, in pieces of 64. A piece is lit by the player's light: the share follows
 *      from the angle to the light's direction and from the distance, and what lies out of its range is left out.
 * Entry: the camera's matrix is set; the cells, the light. Exit: the packet after the last one.
 */
POLY_F4 *SeaGroundDraw(void)
{
    GroundWork *work;
    POLY_F4 *packet;
    SeaCell *cell;
    u32 *order;
    s32 row;
    s32 column;
    s16 centreRow;
    s16 centreColumn;
    s32 i;
    u32 height;
    u32 step;
    s32 value;

    work = (GroundWork *)0x1F800000;
    value = sub_draw_buffer;
    work->order = sub_order_tables[value];
    packet = (POLY_F4 *)sea_ground_packets[value];
    WORD_OF(work->light.place.vx) = WORD_OF(sub_light.place.vx);
    WORD_OF(work->light.place.vz) = WORD_OF(sub_light.place.vz);
    WORD_OF(work->light.direction.vx) = WORD_OF(sub_light.direction.vx);
    WORD_OF(work->light.direction.vz) = WORD_OF(sub_light.direction.vz);
    WORD_OF(work->light.r) = WORD_OF(sub_light.r);
    work->light.range = sub_light.range;
    work->light.limit = sub_light.limit;
    work->code = 0x2A000000;
    for (i = 0; i < 17; i++) {
        work->colours[i] = sea_ground_colours[i];
    }
    work->normal[0] = 4096 << 16;
    work->normal[1] = 0;
    centreRow = (0x800 - player_sub.ahead.vz) / 64;
    centreColumn = (player_sub.ahead.vx + 0x800) / 64;
    SET_EDGE(work->lastRow, centreRow + sea_last_row);
    SET_EDGE(work->firstRow, centreRow + sea_first_row);
    SET_EDGE(work->lastColumn, centreColumn + sea_last_column);
    SET_EDGE(work->firstColumn, centreColumn + sea_first_column);
    {
        s32 red, green, blue;

        blue = 0;
        green = 0;
        red = 0;
        gte_ldbkdirv(red, green, blue);
    }
    for (row = work->lastRow; row >= work->firstRow; row--) {
        s32 near, far;

        near = 0x800 - row * 64;
        far = near - 64;
        work->corners[1].vz = work->corners[0].vz = near;
        work->corners[3].vz = work->corners[2].vz = far;
        for (column = work->lastColumn; column >= work->firstColumn; column--) {
            s32 index;
            s32 x, y, z;
            s32 sum;
            s32 bits, shift;
            s32 inverse;
            s32 distance;

            cell = &sea_cells[row * SEA_ROW + column];
            if ((work->cell.height = cell->height) == cell->ground) {
                continue;
            }
            index = cell->target;
            gte_ldrgbv(work->code | work->colours[index / 64]);
            SET_TOP(work, column * 64 - 0x800, column * 64 - 0x800 + 64, work->cell.height);
            lh_at(x, work, PLACE_OF(corners[0].vx));
            lh_at(y, work, PLACE_OF(corners[0].vy));
            lh_at(z, work, PLACE_OF(corners[0].vz));
            x -= work->light.place.vx;
            x += 32;
            y -= work->light.place.vy;
            z -= work->light.place.vz;
            z -= 32;
            gte_ldir3v(x, y, z);
            gte_sqr0();
            gte_nop();
            gte_getmac3v(sum, shift, bits);
            sum += shift;
            sum += bits;
            gte_ldlzc(sum);
            gte_ldir3v(x, y, z);
            gte_getlzc(bits);
            SCALE(sum, bits, shift);
            inverse = sub_inverse_root_table[sum - 64];
            gte_lddp(inverse);
            sum = sub_root_table[sum - 64] << shift >> 12;
            distance = sum;
            work->distance = sum;
            sum = shift;
            if (work->light.range >= distance) {
                s32 flags;

                gte_gpf0_b();
                gte_ldv3c(work->corners);
                gte_getmac3v(x, y, z);
                gte_rtpt_b();
                x = x >> sum & 0xFFFF;
                x |= y >> sum << 16;
                z = z >> sum & 0xFFFF;
                gte_ldL11L12(x);
                gte_ldL13L21(z);
                gte_getflg(flags);
                gte_stsxy0_at(packet, 8);
                gte_stsxy1_at(packet, 12);
                gte_stsxy2_at(packet, 16);
                gte_nclip_b();
                if (flags >= 0) {
                    s32 facing;

                    gte_ldv0v_at(work, PLACE_OF(corners[3]));
                    gte_ldv1v_at(&work->light.direction, 0);
                    gte_getopz(facing);
                    gte_nop();
                    gte_rtps_b();
                    if (facing > 0) {
                        s32 farFlags;

                        gte_ldlightcol_0();
                        gte_getflg(farFlags);
                        gte_stsxy2_at(packet, 20);
                        if (farFlags >= 0) {
                            s32 depth;

                            gte_avsz4_b();
                            gte_ldv0v_at(work, PLACE_OF(normal));
                            gte_getotz(depth);
                            gte_stotz_at(work, PLACE_OF(depth));
                            if (depth < ORDER_ENTRIES) {
                                s32 r, g, b;
                                s32 limit, share, cosine;

                                gte_llv1_b();
                                share = 0;
                                r = work->light.r;
                                g = work->light.g;
                                b = work->light.b;
                                gte_getmac1(cosine);
                                limit = work->light.limit;
                                if (cosine >= limit) {
                                    share = (cosine - limit) * 128 / (4096 - limit);
                                    gte_nop();
                                    if (share > 128) {
                                        share = 128;
                                    }
                                    share = sub_light_shares[share] * (work->light.range - work->distance) /
                                        work->light.range;
                                }
                                gte_nop();
                                if (share > 0) {
                                    gte_ldir3v(r, g, b);
                                    gte_lddp(share);
                                    gte_gpf0();
                                    gte_nop();
                                    gte_getmac3v(r, g, b);
                                    r >>= 8;
                                    g >>= 8;
                                    g <<= 16;
                                    b >>= 8;
                                    gte_ldlightcolv(r, g, b);
                                }
                                gte_nccs();
                                order = work->order;
                                order += work->depth;
                                packet->tag = LINK_TO(*order) | 0x5000000;
                                *order = LINK_TO(packet);
                                packet++;
                                gte_strgb_at(packet, -20);
                            }
                        }
                    }
                }
            }
        }
    }
    for (row = work->lastRow; row >= work->firstRow; row--) {
        work->front = 0x800 - row * 64;
        for (column = work->lastColumn; column >= work->firstColumn; column--) {
            s32 red, green, blue;
            u32 colour;

            cell = &sea_cells[row * SEA_ROW + column];
            WORD_OF(work->cell.height) = WORD_OF(cell->height);
            WORD_OF(work->cell.previous) = WORD_OF(cell->previous);
            WORD_OF(work->cell.previousRow) = WORD_OF(cell->previousRow);
            if ((work->cell.height = cell->height) != cell->ground) {
                colour = cell->target >> 6;
                colour = work->code | work->colours[colour];
                gte_ldrgbv(colour);
                red = 0;
                green = 0;
                blue = 0;
                gte_ldbkdirv(red, green, blue);
                work->left = column * 64 - 0x800;
                work->side = 0;
                do {
                    work->hasWall = 0;
                    switch (work->side++) {
                    case 0: {
                        u16 top;
                        u16 left, right, near;

                        top = work->cell.nextRow;
                        if (top > work->cell.height) {
                            left = work->left;
                            work->cell.wallTop = top;
                            work->normal[0] = 0;
                            work->normal[1] = 4096;
                            work->hasWall = 1;
                            right = left + 64;
                            near = work->front - 64;
                            work->corners[2].vx = work->corners[0].vx = left;
                            work->corners[3].vx = work->corners[1].vx = right;
                            work->corners[3].vz = work->corners[2].vz =
                                work->corners[1].vz = work->corners[0].vz = near;
                        }
                        break;
                    }
                    case 1: {
                        u16 top;
                        u16 left, right, near;

                        top = work->cell.previousRow;
                        if (top > work->cell.height) {
                            work->normal[1] = -4096 & 0xFFFF;
                            left = work->left;
                            near = work->front;
                            work->cell.wallTop = top;
                            work->normal[0] = 0;
                            work->hasWall = 1;
                            right = left + 64;
                            work->corners[3].vx = work->corners[1].vx = left;
                            work->corners[2].vx = work->corners[0].vx = right;
                            work->corners[3].vz = work->corners[2].vz =
                                work->corners[1].vz = work->corners[0].vz = near;
                        }
                        break;
                    }
                    case 2: {
                        u16 top;
                        u16 left, near, far;

                        top = work->cell.previous;
                        if (top > work->cell.height) {
                            near = work->front;
                            work->cell.wallTop = top;
                            left = work->left;
                            work->normal[0] = 4096;
                            work->normal[1] = 0;
                            work->hasWall = 1;
                            far = near - 64;
                            work->corners[3].vx = work->corners[2].vx =
                                work->corners[1].vx = work->corners[0].vx = left;
                            work->corners[2].vz = work->corners[0].vz = near;
                            work->corners[3].vz = work->corners[1].vz = far;
                        }
                        break;
                    }
                    case 3: {
                        u16 top;
                        u16 right, near, far;

                        top = work->cell.next;
                        if (top > work->cell.height) {
                            work->normal[0] = -4096 & 0xFFFF;
                            right = work->left + 64;
                            work->cell.wallTop = top;
                            near = work->front;
                            work->normal[1] = 0;
                            work->hasWall = 1;
                            far = near - 64;
                            work->corners[3].vx = work->corners[2].vx =
                                work->corners[1].vx = work->corners[0].vx = right;
                            work->corners[3].vz = work->corners[1].vz = near;
                            work->corners[2].vz = work->corners[0].vz = far;
                        }
                        break;
                    }
                    }
                    if (work->hasWall != 0) {
                        height = work->cell.height;
                        work->corners[1].vy = work->corners[0].vy = height;
                        gte_ldv0v_at(work, PLACE_OF(corners[0]));
                        gte_ldv1v_at(work, PLACE_OF(corners[1]));
                        gte_rtpt();
                        step = 64 - (height & 0x3F);
                        if (height + step > work->cell.wallTop) {
                            step = work->cell.wallTop - height;
                        }
                        work->corners[2].vy = height;
                        work->corners[1].vy = work->corners[0].vy = height + step;
                        gte_stsxy0_at(work, PLACE_OF(points[0]));
                        gte_stsxy1_at(work, PLACE_OF(points[1]));
                        gte_stsz1_at(work, PLACE_OF(depths[0]));
                        gte_stsz2_at(work, PLACE_OF(depths[1]));
                        do {
                            s32 x, y, z;
                            s32 sum;
                            s32 bits, shift;
                            s32 inverse;

                            lh_at(x, work, PLACE_OF(corners[0].vx));
                            lh_at(value, work, PLACE_OF(corners[1].vx));
                            lh_at(y, work, PLACE_OF(corners[0].vy));
                            x += value;
                            lh_at(value, work, PLACE_OF(corners[2].vy));
                            x /= 2;
                            lh_at(z, work, PLACE_OF(corners[0].vz));
                            y += value;
                            lh_at(value, work, PLACE_OF(corners[1].vz));
                            y /= 2;
                            z += value;
                            z /= 2;
                            x -= work->light.place.vx;
                            y -= work->light.place.vy;
                            z -= work->light.place.vz;
                            gte_ldir3v(x, y, z);
                            gte_ldv0v_at(work, PLACE_OF(corners[0]));
                            gte_sqr0_b();
                            gte_ldv1v_at(work, PLACE_OF(corners[1]));
                            gte_ldv2v_at(work, PLACE_OF(corners[1]));
                            gte_nop();
                            gte_getmac3v(sum, shift, bits);
                            sum += shift;
                            sum += bits;
                            gte_ldlzc(sum);
                            gte_ldir3v(x, y, z);
                            gte_getlzc(bits);
                            SCALE(sum, bits, shift);
                            inverse = sub_inverse_root_table[sum - 64];
                            gte_lddp(inverse);
                            gte_gpf0();
                            sum = sub_root_table[sum - 64] << shift >> 12;
                            work->distance = sum;
                            if (work->light.range < sum) {
                                height += step;
                                step = work->cell.wallTop - height;
                                if (step > 64) {
                                    step = 64;
                                }
                            } else {
                                s32 first, next;

                                gte_getmac3v(x, y, z);
                                gte_rtpt_b();
                                x = x >> shift & 0xFFFF;
                                x |= y >> shift << 16;
                                z = z >> shift & 0xFFFF;
                                gte_ldL11L12(x);
                                gte_ldL13L21(z);
                                height += step;
                                first = work->depths[0];
                                next = work->depths[1];
                                step = work->cell.wallTop - height;
                                if (step > 64) {
                                    step = 64;
                                }
                                work->corners[2].vy = height;
                                work->corners[1].vy = work->corners[0].vy = height + step;
                                gte_getflg(value);
                                gte_stsxy0_at(work, PLACE_OF(points[2]));
                                gte_stsxy1_at(work, PLACE_OF(points[3]));
                                gte_ldsz03(first, next);
                                gte_stsz1_at(work, PLACE_OF(depths[0]));
                                gte_stsz2_at(work, PLACE_OF(depths[1]));
                                gte_avsz4_b();
                                first = work->points[0];
                                next = work->points[1];
                                work->points[0] = work->points[2];
                                work->points[1] = work->points[3];
                                if (value >= 0) {
                                    gte_nop();
                                    gte_ldsxy1v(first);
                                    gte_getotz(value);
                                    gte_nop();
                                    if (value < ORDER_ENTRIES) {
                                        s32 facing;

                                        work->depth = value;
                                        gte_nclip_b();
                                        WORD_OF(packet->x0) = first;
                                        WORD_OF(packet->x1) = next;
                                        WORD_OF(packet->x2) = work->points[2];
                                        WORD_OF(packet->x3) = work->points[3];
                                        gte_stopz_at(work, PLACE_OF(facing));
                                        gte_ldsxy2v(next);
                                        gte_nclip();
                                        gte_nop();
                                        gte_ldv1v_at(&work->light.direction, 0);
                                        gte_getopz(facing);
                                        gte_nop();
                                        if (work->facing < 0 || facing > 0) {
                                            s32 r, g, b;
                                            s32 cosine, limit, share;

                                            share = 0;
                                            gte_llv1();
                                            r = work->light.r;
                                            g = work->light.g;
                                            b = work->light.b;
                                            gte_ldv0v_at(work, PLACE_OF(normal));
                                            gte_ldlightcol_0();
                                            gte_getmac1(cosine);
                                            limit = work->light.limit;
                                            if (cosine >= limit) {
                                                share = (cosine - limit) * 128 / (4096 - limit);
                                                gte_nop();
                                                if (share > 128) {
                                                    share = 128;
                                                }
                                                share = sub_light_shares[share] * (sub_light.range - work->distance) /
                                                    work->light.range;
                                            }
                                            gte_nop();
                                            if (share > 0) {
                                                gte_ldir3v(r, g, b);
                                                gte_lddp(share);
                                                gte_gpf0();
                                                gte_getmac3v(r, g, b);
                                                r >>= 8;
                                                g >>= 8;
                                                g <<= 16;
                                                b >>= 8;
                                                gte_ldlightcolv(r, g, b);
                                            }
                                            gte_nccs();
                                            order = work->order;
                                            order += work->depth;
                                            packet->tag = LINK_TO(*order) | 0x5000000;
                                            *order = LINK_TO(packet);
                                            packet++;
                                            gte_strgb_at(packet, -20);
                                        }
                                    }
                                }
                            }
                        } while (height < work->cell.wallTop);
                    }
                } while (work->side < 4);
            }
        }
    }
    {
        POLY_F4 *end;

        MOVE_TO(end, packet);
        return end;
    }
}
