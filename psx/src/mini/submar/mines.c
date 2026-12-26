/* The mines: the list of their places, and their picture when the ring of the sonar passes over them. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define MINE_POINTS 6
#define MINE_FACES 8
#define MINE_PACKETS 4000            /* faces of 500 mines */

/* The place of a mine. */
typedef struct {
    s16 x, y, z;
    s16 cell;
} MinePlace;

/* What the drawing keeps in fast RAM. */
typedef struct {
    s32 unk00[8];
    u32 *order;
    MinePlace *mine;
    SVECTOR *points;
    u32 *faces;
    s32 minesLeft;
    u32 face;
    s32 code;                        /* the packets' code beside their colour */
    s32 unk3C;
    s32 playerX, playerY, playerZ;
    s32 ringRadius;
    s32 ringWidth;
    s32 distance;
    s32 range;
    s32 shade;                       /* 4096 is the full colour */
    SVECTOR pointTable[MINE_POINTS];
    u32 faceTable[MINE_FACES];
} MineWork;

#define MINE_WORK ((MineWork *)0x1F800000)
#define SHADE_PLACE ((s32)&((MineWork *)0)->shade)

extern s32 mine_points[];
extern u32 mine_faces[];
extern s32 mine_colours[];
extern MinePlace mine_places[];
extern POLY_F3 mine_packets[][MINE_PACKETS];

/*
 * @routine submar 800AB484 SeaMinesList
 * WHAT IT DOES: Makes a list of the places of the mines.
 * HOW: Goes through the cells of the sea and notes the middle of each that holds a mine, 32 above its height. It
 *      stops one mine later than the number asks for.
 * Entry: the number of mines. Exit: mine_places.
 */
void SeaMinesList(s32 count)
{
    s32 i;
    s32 found;

    i = 0;
    found = 0;
    do {
        SeaCell *cell;

        cell = &sea_cells[i];
        if (cell->flags & CELL_MINE) {
            s32 row;

            row = i / SEA_ROW;
            mine_places[found].x = (i - row * SEA_ROW) * 64 - 0x7E0;
            mine_places[found].y = cell->target - 32;
            mine_places[found].z = 0x7E0 - row * 64;
            mine_places[found].cell = i;
            found++;
            if (found > count) {
                break;
            }
        }
        i++;
    } while (i < SEA_CELLS);
}

/* A point of a mine, brought to the mine's place. */
#define PLACE_POINT(number) \
    x = points[number].vx + mineX; \
    y = points[number].vy + mineY; \
    z = points[number].vz + mineZ; \
    x = (x & 0xFFFF) | (y << 16)

/*
 * @routine submar 800AB518 SeaMinesDraw
 * WHAT IT DOES: Lets the ring of the sonar grow, and draws the mines it passes over.
 * HOW: The ring grows by a step with each frame until it is out of range. A mine shows while the ring lies over it,
 *      weaker the farther it is and the farther the ring has gone on; then its cell is marked, so the player can hit
 *      it. A mine that was hit fades by its own count. Each is a body of eight faces around six points. The first
 *      face that is out of range ends the mine.
 * Entry: the mines, the sonar, the player's place. Exit: the packets in the order table; the ring.
 */
void SeaMinesDraw(void)
{
    MineWork *work;
    POLY_F3 *packet;
    s32 *from;
    s32 *to;
    u32 i;

    work = MINE_WORK;
    work->order = sub_order_tables[sub_draw_buffer];
    work->minesLeft = sub_stage.mineCount;
    work->playerX = player_sub.pos.vx >> 12;
    work->playerY = player_sub.pos.vy >> 12;
    work->playerZ = player_sub.pos.vz >> 12;
    work->mine = mine_places;
    work->points = work->pointTable;
    work->faces = work->faceTable;
    work->ringWidth = sonar_ring_width;
    work->range = sonar_range;
    work->ringRadius = 1;
    packet = mine_packets[sub_draw_buffer];
    if (sonar_ring_active != 0) {
        s32 radius;

        radius = sonar_ring_radius + sonar_ring_step;
        if (radius > work->range + work->ringWidth) {
            radius = 1;
            sonar_ring_active = 0;
        }
        sonar_ring_radius = radius;
        work->ringRadius = sonar_ring_radius;
    }
    from = mine_points;
    i = 0;
    to = (s32 *)work->points;
    work->code = 0x22000000;
    do {
        *to++ = *from++;
    } while (++i < MINE_POINTS * 2);
    {
        s32 *from;
        s32 *to;
        u32 i;

        from = (s32 *)mine_faces;
        to = (s32 *)work->faces;
        i = 0;
        do {
            *to++ = *from++;
        } while (++i < MINE_FACES);
    }
    do {
        s32 mineX, mineY, mineZ;
        s32 playerX, playerY, playerZ;
        s32 wayX, wayY, wayZ;
        MinePlace *mine;
        SeaCell *cell;

        mine = work->mine;
        playerX = work->playerX;
        playerY = work->playerY;
        playerZ = work->playerZ;
        mineX = mine->x;
        mineY = mine->y;
        mineZ = mine->z;
        wayX = mineX - playerX;
        wayY = mineY - playerY;
        wayZ = mineZ - playerZ;
        gte_ldir3v(wayX, wayY, wayZ);
        gte_sqr0();
        cell = &sea_cells[mine->cell];
        if (!(cell->flags & CELL_MINE)) {
            continue;
        }
        if (cell->flags & CELL_HIT) {
            work->distance = 0;
            work->shade = (cell->flags & 0xFF) << 5;
        } else {
            s32 sum;
            s32 bits, shift;         /* first the second and the third square */
            s32 distance;
            s32 shade;

            gte_getmac3(sum, bits, shift);
            sum += bits;
            sum += shift;
            gte_ldlzc(sum);
            gte_nop();
            gte_nop();
            gte_getlzc(bits);
            SCALE_SQUARE(sum, bits, shift);
            sum = sub_root_table[sum - 64] << shift >> 12;
            work->distance = sum;
            if (sum >= work->range) {
                continue;
            }
            shade = work->ringRadius - sum;
            if (shade < 0) {
                continue;
            }
            if (shade > work->ringWidth) {
                continue;
            }
            sea_cells[work->mine->cell].flags |= CELL_MOVES;
            distance = work->distance;
            shade = ((work->range - distance) << 12) / work->range;
            shade = shade * (work->ringWidth - (work->ringRadius - distance)) / work->ringWidth;
            work->shade = shade;
        }
        work->face = 0;
        do {
            u32 face;
            SVECTOR *points;
            s32 x, y, z;
            s32 flags;
            s32 facing;
            s32 depth;

            face = work->faces[work->face];
            points = work->points;
            x = points[face & 0xFF].vx;
            y = points[face & 0xFF].vy;
            z = points[face & 0xFF].vz;
            x += mineX;
            y += mineY;
            z += mineZ;
            x = (x & 0xFFFF) | (y << 16);
            gte_ldVXY0(x);
            gte_ldVZ0(z);
            PLACE_POINT(face >> 8 & 0xFF);
            gte_ldVXY1(x);
            gte_ldVZ1(z);
            PLACE_POINT(face >> 16 & 0xFF);
            gte_ldVXY2(x);
            gte_ldVZ2(z);
            gte_rtpt();
            gte_ldrgbv(work->code | mine_colours[work->face]);
            gte_lddp_0();
            gte_ldir1_at(work, SHADE_PLACE);
            gte_ldir2_at(work, SHADE_PLACE);
            gte_ldir3_at(work, SHADE_PLACE);
            gte_getflg(flags);
            gte_nclip_b();
            if (flags < 0) {
                break;
            }
            gte_stsxy0_at(packet, 8);
            gte_stsxy1_at(packet, 12);
            gte_stsxy2_at(packet, 16);
            gte_getopz(facing);
            gte_avsz3_b();
            if (facing > 0) {
                gte_getotz(depth);
                gte_dpcl_b();
                if (depth < ORDER_ENTRIES) {
                    u32 *entry;

                    entry = &work->order[depth];
                    packet->tag = LINK_TO(*entry) | 0x4000000;
                    *entry = LINK_TO(packet);
                    packet++;
                    gte_strgb_at(packet, -16);
                }
            }
        } while (++work->face < MINE_FACES);
    } while (work->mine++, --work->minesLeft != 0);
}
