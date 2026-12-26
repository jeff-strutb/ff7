/* The snow that the snowboard throws up. */
#include "ff7.h"
#include "gte.h"
/* snobo.h promises a number from one routine of this file, which gives none. */
#define DrawSnowSpray func_800AAB88_in_snobo_h
#include "snobo.h"
#undef DrawSnowSpray
#include "snobo_gte_single.h"
#include "snobo_packets.h"

/* A puff of snow. */
typedef struct {
    s32 isUsed;
    SVECTOR place;              /* the fourth value says how far its lower edge lies below */
    SVECTOR movement;           /* per frame */
    s16 shade;
    s16 fading;                 /* what the shade loses in a frame */
    s16 halfWidth;
    s16 widthGrowth;
    s16 height;
    s16 heightGrowth;
} SnowPuff;

/* What drawing the puffs keeps in the fast RAM. */
typedef struct {
    s32 depth;
    DVECTOR point;
    s32 unk08[14];
    MATRIX view;
    MATRIX screen;
} PuffWork;

extern s16 snow_spray_step;
extern SnowPuff snow_puffs[8];
extern s16 next_snow_puff;

extern MATRIX *CompMatrix(MATRIX *first, MATRIX *second, MATRIX *to);

/*
 * @routine snobo 800AA66C ClearSnowPuffs
 * WHAT IT DOES: Takes all puffs of snow away.
 * HOW: Clears the mark of use of all eight puffs. The search for a free one begins at the first again.
 * Entry: nothing. Exit: nothing.
 */
s32 ClearSnowPuffs(void)
{
    SnowPuff *puff;
    s32 count;

    next_snow_puff = 0;
    puff = snow_puffs;
    count = 8;
    while (--count != -1) {
        puff->isUsed = 0;
        puff++;
    }
}

/*
 * @routine snobo 800AA69C AddSnowPuff
 * WHAT IT DOES: Makes a new puff of snow behind the rider, when he is not too slow.
 * HOW: Takes the next free one, or the last looked at when none is free. A rider who falls hard makes a brighter and
 *      higher one, a fast one a wider one that flies up quickly.
 * Entry: the rider. Exit: snow_puffs, next_snow_puff.
 */
s32 AddSnowPuff(Rider *rider)
{
    SnowPuff *puff;
    s32 index;
    s32 tries;
    s32 shade;

    if (rider->speed >= 128) {
        index = next_snow_puff;
        tries = 8;
        while (snow_puffs[index].isUsed != 0) {
            if (--tries == 0) {
                break;
            }
            index = index + 1 & 7;
        }
        puff = &snow_puffs[index];
        puff->isUsed = 1;
        next_snow_puff = index + 1 & 7;
        shade = (rider->fallStep >> 12) + 128;
        if (shade > 240) {
            shade = 240;
        }
        puff->shade = shade;
        puff->fading = 16;
        puff->halfWidth = 16;
        puff->widthGrowth = (rider->speed >> 8) + (rider->fallStep >> 16);
        puff->height = 16;
        puff->heightGrowth = (rider->speed >> 7) + (rider->fallStep >> 16);
        puff->movement.vx = -(rider->velocity.x >> 14);
        puff->movement.vy = -(rider->speed >> 7) * 3 / 2;
        puff->movement.vz = -(rider->velocity.z >> 14);
        puff->place.vx = 0;
        puff->place.vy = 0;
        puff->place.vz = 0;
        puff->place.pad = 8;
    }
}

/*
 * @routine snobo 800AA7FC DrawSnowPuffs
 * WHAT IT DOES: Draws the puffs of snow and moves them on. Nothing is known to call it.
 * HOW: Each is a square with a picture that faces the camera, 32 pixels wide at first. One that is dark or leaves the
 *      picture is given up.
 * Entry: the rider, the camera's matrix, the fast RAM, whether they move. Exit: the packets are linked in.
 */
void DrawSnowPuffs(Rider *rider, MATRIX *view, PuffWork *work, s32 moves)
{
    SnowPuff *puff;
    PictureSquare *packet;
    s32 count;

    work->view = *view;
    work->screen.m[0][0] = 0x1000;
    work->screen.m[0][1] = 0;
    work->screen.m[0][2] = 0;
    work->screen.m[1][0] = 0;
    work->screen.m[1][1] = 0x1000;
    work->screen.m[1][2] = 0;
    work->screen.m[2][0] = 0;
    work->screen.m[2][1] = 0;
    work->screen.m[2][2] = 0x1000;
    work->screen.t[0] = (rider->place.vx >> 12) - piece_origin.vx;
    work->screen.t[1] = (rider->place.vy >> 12) - piece_origin.vy;
    work->screen.t[2] = (rider->place.vz >> 12) - piece_origin.vz;
    CompMatrix(&work->view, &work->screen, &work->screen);
    SetRotMatrix(&work->screen);
    SetTransMatrix(&work->screen);
    packet = (PictureSquare *)snowboard_packet;
    puff = snow_puffs;
    count = 8;
    while (--count != -1) {
        if (puff->isUsed != 0) {
            s16 left;
            s16 right;
            s16 top;
            s16 bottom;
            s32 y;

            gte_LoadV0(&puff->place);
            gte_rtps();
            gte_StoreXY(&work->point);
            gte_StoreDepth(&work->depth);
            left = work->point.vx - puff->halfWidth;
            right = work->point.vx + puff->halfWidth;
            y = work->point.vy;
            bottom = y + puff->place.pad;
            top = bottom - puff->height;
            if (top < -120 || bottom > 120) {
                puff->isUsed = 0;
            } else {
                packet->xy0 = PACK_XY(left, top);
                packet->xy1 = PACK_XY(right, top);
                packet->xy2 = PACK_XY(left, bottom);
                packet->xy3 = PACK_XY(right, bottom);
                packet->tag = 0x09000000;
                SET_GREY(packet->colour, 0x2E, puff->shade);
                packet->picture0 = 0x78C08000;
                packet->picture1 = GET_PAGE(0, 1, 320, 256) << 16 | 0x801F;
                packet->picture2 = 0x8F00;
                packet->picture3 = 0x8F1F;
                LINK_PACKET(snowboard_order_table, 1, packet);
                packet++;
                if (moves != 0) {
                    puff->shade -= puff->fading;
                    if (puff->shade < 8) {
                        puff->isUsed = 0;
                    } else {
                        puff->place.vx += puff->movement.vx;
                        puff->place.vy += puff->movement.vy;
                        puff->place.vz += puff->movement.vz;
                        puff->halfWidth += puff->widthGrowth;
                        puff->height += puff->heightGrowth;
                        puff->place.pad += 4;
                    }
                }
            }
        }
        puff++;
    }
    snowboard_packet = (u32 *)packet;
}

/*
 * @routine snobo 800AAB88 DrawSnowSpray
 * WHAT IT DOES: Draws the snow that flies up at the rider's feet while he is on the ground.
 * HOW: A square with one of four pictures, which change every second frame. It is brighter at a higher speed. There is
 *      none on ground with bit 4.
 * Entry: the rider, the camera's matrix, the fast RAM, whether the race goes on. Exit: the packet is linked in.
 */
void DrawSnowSpray(Rider *rider, MATRIX *view, MathWork *work, s32 moves)
{
    PictureSquare *packet;
    u32 shade;
    s32 x;
    s32 y;                      /* on the screen, then in the picture */

    if (moves != 0) {
        snow_spray_step++;
    }
    if (rider->airFrames < 3 && !(ground_kind & 4)) {
        packet = (PictureSquare *)snowboard_packet;
        packet->tag = 0x09000000;
        shade = rider->speed >> 3;
        if (shade > 240) {
            shade = 240;
        }
        SET_GREY(packet->colour, 0x2E, shade);
        work->corner[0].vx = (rider->place.vx >> 12) - piece_origin.vx;
        work->corner[0].vy = (rider->place.vy >> 12) - piece_origin.vy;
        work->corner[0].vz = (rider->place.vz >> 12) - piece_origin.vz;
        ApplyMatrix(view, &work->corner[0], (VECTOR *)work->turn.t);
        work->turn.t[0] += view->t[0];
        work->turn.t[1] += view->t[1];
        work->turn.t[2] += view->t[2];
        SetTransMatrix(&work->turn);
        work->corner[0].vx = work->corner[0].vy = work->corner[0].vz = 0;
        gte_LoadV0(&work->corner[0]);
        gte_rtps();
        gte_StoreXY(&work->point);
        gte_StoreDepth(&work->depth);
        x = work->point.vx;
        y = work->point.vy;
        packet->xy0 = PACK_XY(x - 32, y - 40);
        packet->xy1 = PACK_XY(x + 32, y - 40);
        packet->xy2 = PACK_XY(x - 32, y + 24);
        packet->xy3 = PACK_XY(x + 32, y + 24);
        y = (snow_spray_step >> 1 & 3) * 32 + 128;
        packet->picture0 = (u16)(y << 8) | 0x78C00000;
        packet->picture1 = (u16)(y << 8) | (GET_PAGE(0, 1, 320, 256) << 16 | 31);
        packet->picture2 = (u16)((y + 31) << 8);
        packet->picture3 = (u16)((y + 31) << 8 | 31);
        AddPrim(snowboard_order_table + 1, packet);
        snowboard_packet = (u32 *)(packet + 1);
    }
}
