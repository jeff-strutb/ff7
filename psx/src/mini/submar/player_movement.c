/* How the player's submarine moves, and what it runs into. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define SEA_EDGE 0x800000            /* half the sea's width */
#define NEAR_POINTS 12               /* the points on the submarine itself; those further ahead follow */
#define ALL_POINTS 18

/* A point that is tested for the ground, the mines and the end of the sea. */
typedef struct {
    VECTOR offset;                   /* from the submarine */
    s32 height;
    s32 cell;
    s32 warning;                     /* the bits it sets */
    s32 unk1C;
} TouchPoint;

/* What the tests keep in fast RAM. */
typedef struct {
    s32 x, y, z;
    s32 unk0C;
    SVECTOR right, up, direction;
    s32 speed;
    s32 warnings;
    TouchPoint points[ALL_POINTS];
} TouchWork;

#define TOUCH_WORK ((TouchWork *)0x1F800000)

/*
 * @routine submar 800A8124 GetPlayerSubAxes
 * WHAT IT DOES: Works out the three axes of the player's submarine from its angles.
 * HOW: The turn about z goes column by column through the turn about x, and the result through the turn about y. It
 *      stays in the geometry processor and in three registers from the first step to the last.
 * Entry: the angles, 4096 to a full turn. Exit: the axes, 4096 long.
 */
void GetPlayerSubAxes(SVECTOR *angles, SubAxes *axes)
{
    SVECTOR unused;
    SineCosine *turns;

    gte_ldfirstturn(TURN_INDEX(angles->vx));
    turns = sin_cos_rows;
    gte_splitturn();
    gte_setturnx();
    gte_getturn(WORD_OF(turns[TURN_INDEX(angles->vz)]));
    gte_ldturnz0();
    gte_rtv0();
    gte_ldturnz12();
    gte_getcolumn();
    gte_rtv1();
    gte_packcolumn();
    gte_ldcolumn0();
    gte_getcolumn();
    gte_rtv2();
    gte_packcolumn();
    gte_ldcolumn1();
    gte_getcolumn();
    gte_packcolumn();
    gte_ldcolumn2();
    gte_getturn(WORD_OF(turns[TURN_INDEX(angles->vy)]));
    gte_setturny();
    gte_rtv0();
    gte_getcolumn();
    gte_rtv1();
    gte_stcolumnsv_at(axes, 0);
    gte_getcolumn();
    gte_rtv2();
    gte_stcolumnsv_at(axes, 8);
    gte_getcolumn();
    gte_stcolumnsv_at(axes, 16);
}

/* The direction of two angles: tilt and heading. */
#define DIRECTION_OF(rot, way) \
    { \
        s32 pair; \
        s32 pitchSine; \
        s16 pitchCosine, headingSine, headingCosine; \
        \
        pair = SINE_COSINE((rot).vx); \
        pitchSine = pair & 0xFFFF; \
        pitchCosine = (u32)pair >> 16; \
        pair = SINE_COSINE((rot).vy); \
        headingSine = pair & 0xFFFF; \
        headingCosine = pair >> 16; \
        (way).vx = pitchCosine * headingSine >> 12; \
        (way).vy = -pitchSine; \
        (way).vz = pitchCosine * headingCosine >> 12; \
    }

/* Puts the light where the player's submarine is and turns it along its course. Gives back the direction. */
#define MOVE_LIGHT(wayX, wayY, wayZ) \
    do { \
        s32 x, y, z; \
        \
        y = player_sub.pos.vy; \
        x = player_sub.pos.vx; \
        z = player_sub.pos.vz; \
        sub_light.place.vx = x >> 12; \
        sub_light.place.vz = z >> 12; \
        sub_light.place.vy = y >> 12; \
        wayX = player_sub.courseDirection.vx; \
        wayY = player_sub.courseDirection.vy; \
        wayZ = player_sub.courseDirection.vz; \
        sub_light.direction.vx = wayX; \
        sub_light.direction.vy = wayY; \
        sub_light.direction.vz = wayZ; \
    } while (0)

/*
 * @routine submar 800A832C MovePlayerSub
 * WHAT IT DOES: Moves the player's submarine on by a frame, and lets it hit mines and its tubes load.
 * HOW: Its axes follow from its angles, and it goes along its direction. It stays where it is at the end of the sea
 *      and on the ground, where it lifts its bow; at the least depth it lowers it. The light goes with it. The
 *      ground is drawn around the point where the course meets the depth of 1040, or around the submarine when that
 *      is too far. A mine less than 64 below it blows up, costs 2048 of the hull and shakes the picture.
 * Entry: the player's submarine. Exit: the same; the light; the cell of the mine.
 */
void MovePlayerSub(void)
{
    s32 i;

    GetPlayerSubAxes(&player_sub.rot, (SubAxes *)&player_sub.right);
    DIRECTION_OF(player_sub.courseRot, player_sub.courseDirection);
    player_sub.warnings = 0;
    {
        s32 x, y, z;
        s32 speed;
        s32 ground;
        s32 floor;
        s32 index;

        x = player_sub.direction.vx;
        y = player_sub.direction.vy;
        z = player_sub.direction.vz;
        speed = player_sub.speed;
        x = (x * speed >> 12) + player_sub.pos.vx;
        y = (y * speed >> 12) + player_sub.pos.vy;
        z = (z * speed >> 12) + player_sub.pos.vz;
        index = (0x800 - (z >> 12)) / 64 * SEA_ROW + ((x >> 12) + 0x800) / 64;
        ground = sea_cells[index].ground << 12;
        floor = sub_stage.floor;
        if (x < -SEA_EDGE || x > SEA_EDGE || z < -SEA_EDGE || z > SEA_EDGE) {
            player_sub.warnings |= WARN_STUCK;
        } else if (y >= ground) {
            if (player_sub.rot.vx < 0) {
                if (player_sub.rot.vx <= -16) {
                    player_sub.rot.vx += 16;
                    player_sub.cameraRot.vx += 16;
                } else {
                    player_sub.rot.vx = 0;
                    player_sub.cameraRot.vx = player_sub.rot.vx;
                }
            }
            player_sub.warnings |= WARN_STUCK;
        } else if (y < floor) {
            if (player_sub.rot.vx > 0) {
                if (player_sub.rot.vx >= 16) {
                    player_sub.rot.vx -= 16;
                    player_sub.cameraRot.vx -= 16;
                } else {
                    player_sub.rot.vx = 0;
                    player_sub.cameraRot.vx = player_sub.rot.vx;
                }
            }
            player_sub.pos.vx = x;
            player_sub.pos.vy = floor;
            player_sub.pos.vz = z;
        } else {
            player_sub.pos.vx = x;
            player_sub.pos.vy = y;
            player_sub.pos.vz = z;
        }
    }
    {
        s16 lightX, lightY, lightZ;
        s32 x, y, z;
        s32 share;
        s32 column, row;

        MOVE_LIGHT(lightX, lightY, lightZ);
        x = lightX;
        y = lightY;
        z = lightZ;
        gte_ldir3(x, y, z);
        z = 0;
        x = z;
        y = (0x410000 - player_sub.pos.vy) >> 12;
        share = -player_sub.courseRot.vx % 0x1000;
        if (share > 0 && share < 0x400) {
            share = sin_cos_rows[TURN_INDEX(share)].sin;
            if (share != 0) {
                share = (0x410000 - player_sub.pos.vy) / share;
                if (share < 0x7FFF) {
                    gte_lddp(share);
                    gte_gpf12();
                    gte_nop();
                    gte_getflg(share);
                    gte_nop();
                    if (((u16)share >> 31) == 0) { /* always so: only 16 bits are left */
                        gte_getmac3(x, y, z);
                    }
                }
            }
        }
        x += player_sub.pos.vx >> 12;
        y += player_sub.pos.vy >> 12;
        z += player_sub.pos.vz >> 12;
        player_sub.ahead.vx = x;
        player_sub.ahead.vy = y;
        player_sub.ahead.vz = z;
        {
            s32 index;

            column = player_sub.pos.vx >> 12;
            row = player_sub.pos.vz >> 12;
            column = (column + 0x800) / 64;
            if (column < 0) {
                column = 0;
            }
            if (column >= SEA_ROW) {
                column = SEA_ROW - 1;
            }
            row = (0x800 - row) / 64;
            if (row < 0) {
                row = 0;
            }
            if (row >= SEA_ROW) {
                row = SEA_ROW - 1;
            }
            index = row * SEA_ROW + column;
            player_sub.cell = index;
            if ((sea_cells[index].flags & CELL_MINE) && !(sea_cells[index].flags & CELL_HIT)) {
                s32 below;

                below = (player_sub.pos.vy >> 12) - sea_cells[index].target;
                if (below > -64 && below < 0) {
                    sea_cells[index].flags |= CELL_HIT | 0x80;
                    SOUND_THREE(43, 64, 553);
                    player_sub.hull -= 0x800;
                    SHAKE_PICTURE(6);
                    RunSoundCommand();
                }
            }
        }
    }
    i = 0;
    do {
        u32 load;
        s32 count;

        load = player_sub.tubes[i];
        switch (load >> 16 << 16) {
        case 0:
            load = tube_load_time[0] | 0x10000;
            break;
        case 0x10000:
            count = load & 0xFFFF;
            count--;
            if (count <= 0) {
                load = 0x20000;
            } else {
                load = (count & 0xFFFF) | 0x10000;
            }
            break;
        }
        player_sub.tubes[i] = load;
    } while (++i < 4);
}

#define SET_OFFSET(point, a, b, c) \
    (point).offset.vx = (a); \
    (point).offset.vy = (b); \
    (point).offset.vz = (c)

/*
 * @routine submar 800A8944 PlayerSubTouch
 * WHAT IT DOES: Finds what the player's submarine touches and what lies ahead of it, for the warnings.
 * HOW: Twelve points lie around the submarine, 64 to 128 away; each looks for a mine less than 64 below it and for
 *      the ground. Six lie ahead, three of them 32 away and three as far as one frame's way: in the middle, to the
 *      right and to the left. They warn of the ground and of the sea's end. When the submarine goes backwards they
 *      lie behind it.
 * Entry: the player's submarine. Exit: its warnings.
 */
void PlayerSubTouch(void)
{
    TouchWork *work;
    TouchPoint *point;
    s32 x, y, z;
    s32 sideX, sideY, sideZ;
    s32 first, second;

    work = TOUCH_WORK;
    first = player_sub.pos.vx;
    second = player_sub.pos.vy;
    work->x = first;
    work->y = second;
    first = player_sub.pos.vz;
    work->z = first;
    first = WORD_OF(player_sub.right.vx);
    second = WORD_OF(player_sub.right.vz);
    WORD_OF(work->right.vx) = first;
    WORD_OF(work->right.vz) = second;
    first = WORD_OF(player_sub.up.vx);
    second = WORD_OF(player_sub.up.vz);
    WORD_OF(work->up.vx) = first;
    WORD_OF(work->up.vz) = second;
    first = WORD_OF(player_sub.direction.vx);
    second = WORD_OF(player_sub.direction.vz);
    WORD_OF(work->direction.vx) = first;
    WORD_OF(work->direction.vz) = second;
    work->speed = player_sub.speed;
    work->warnings = 0;
    x = work->direction.vx;
    y = work->direction.vy;
    z = work->direction.vz;
    sideX = work->up.vx;
    sideY = work->up.vy;
    sideZ = work->up.vz;
    SET_OFFSET(work->points[0], x + sideX, y + sideY, z + sideZ);
    SET_OFFSET(work->points[1], x - sideX, y - sideY, z - sideZ);
    SET_OFFSET(work->points[2], -x - sideX, -y - sideY, -z - sideZ);
    SET_OFFSET(work->points[3], -x + sideX, -y + sideY, -z + sideZ);
    SET_OFFSET(work->points[4], x, y, z);
    SET_OFFSET(work->points[5], x * 2, y * 2, z * 2);
    SET_OFFSET(work->points[6], -x, -y, -z);
    SET_OFFSET(work->points[7], -x * 2, -y * 2, -z * 2);
    sideX = work->right.vx;
    sideY = work->right.vy;
    sideZ = work->right.vz;
    SET_OFFSET(work->points[8], x + sideX, y + sideY, z + sideZ);
    SET_OFFSET(work->points[9], x - sideX, y - sideY, z - sideZ);
    SET_OFFSET(work->points[10], -x + sideX, -y + sideY, -z + sideZ);
    SET_OFFSET(work->points[11], -x - sideX, -y - sideY, -z - sideZ);
    if (work->speed >= 0) {
        SET_OFFSET(work->points[12], x * 32, y * 32, z * 32);
        SET_OFFSET(work->points[13], (x + sideX) * 32, (y + sideY) * 32, (z + sideZ) * 32);
        SET_OFFSET(work->points[14], (x - sideX) * 32, (y - sideY) * 32, (z - sideZ) * 32);
    } else {
        SET_OFFSET(work->points[12], -(x * 32), -(y * 32), -(z * 32));
        SET_OFFSET(work->points[13], -((x + sideX) * 32), -((y + sideY) * 32), -((z + sideZ) * 32));
        SET_OFFSET(work->points[14], -((x - sideX) * 32), -((y - sideY) * 32), -((z - sideZ) * 32));
    }
    {
        s32 speed;

        speed = player_sub.speed;
        SET_OFFSET(work->points[15], x * speed >> 12, y * speed >> 12, z * speed >> 12);
        SET_OFFSET(work->points[16], (x + sideX) * speed >> 12, (y + sideY) * speed >> 12, (z + sideZ) * speed >> 12);
        SET_OFFSET(work->points[17], (x - sideX) * speed >> 12, (y - sideY) * speed >> 12, (z - sideZ) * speed >> 12);
    }
    work->points[0].warning = work->points[1].warning = work->points[2].warning = work->points[3].warning =
        WARN_MINE;
    work->points[4].warning = work->points[5].warning = work->points[6].warning = work->points[7].warning =
        work->points[8].warning = work->points[9].warning = work->points[10].warning = work->points[11].warning =
        WARN_MINE | WARN_GROUND;
    work->points[15].warning = work->points[12].warning = WARN_AHEAD;
    work->points[16].warning = work->points[13].warning = WARN_RIGHT;
    work->points[17].warning = work->points[14].warning = WARN_LEFT;
    point = &work->points[0];
    do {
        s32 column, row;

        column = (point->offset.vx * 64 + work->x) >> 12;
        row = (point->offset.vz * 64 + work->z) >> 12;
        column = (column + 0x800) / 64;
        column = column < 0 ? 0 : column;
        column = column > SEA_ROW - 1 ? SEA_ROW - 1 : column;
        row = (0x800 - row) / 64;
        row = row < 0 ? 0 : row;
        row = row > SEA_ROW - 1 ? SEA_ROW - 1 : row;
        point->cell = row * SEA_ROW + column;
        point->height = (point->offset.vy * 64 + work->y) >> 12;
        point++;
    } while (point <= &work->points[NEAR_POINTS - 1]);
    point = &work->points[0];
    do {
        if ((sea_cells[point->cell].flags & CELL_MINE) && (sea_cells[point->cell].flags & CELL_MOVES) &&
            !(sea_cells[point->cell].flags & CELL_HIT)) {
            s32 below;

            below = point->height - sea_cells[point->cell].target;
            if (below > -64 && below < 0) {
                work->warnings |= point->warning & WARN_MINE;
            }
        }
        if (point->height > sea_cells[point->cell].ground) {
            work->warnings |= point->warning & WARN_GROUND;
        }
        point++;
    } while (point <= &work->points[NEAR_POINTS - 1]);
    point = &work->points[NEAR_POINTS];
    do {
        s32 column, row;
        s32 ground;

        column = (point->offset.vx + work->x) >> 12;
        row = (point->offset.vz + work->z) >> 12;
        column = (column + 0x800) / 64;
        if (column < 0) {
            work->warnings |= point->warning;
            column = 0;
        }
        if (column >= SEA_ROW) {
            work->warnings |= point->warning;
            column = SEA_ROW - 1;
        }
        row = (0x800 - row) / 64;
        if (row < 0) {
            work->warnings |= point->warning;
            row = 0;
        }
        if (row >= SEA_ROW) {
            work->warnings |= point->warning;
            row = SEA_ROW - 1;
        }
        point->cell = row * SEA_ROW + column;
        point->height = (point->offset.vy + work->y) >> 12;
        ground = sea_cells[point->cell].ground;
        if (point->height > ground && work->y >> 12 > ground) {
            work->warnings |= point->warning;
        }
        point++;
    } while (point <= &work->points[ALL_POINTS - 1]);
    player_sub.warnings |= work->warnings;
}
