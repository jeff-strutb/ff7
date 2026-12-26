/* The darkness that falls over Great Gospel: everything outside a ring on the ground gets darker until it is black, then the ring opens. */
#include "gospel.h"

#define RING_POINTS 32
#define SCREEN_WIDTH 320
#define SCREEN_BOTTOM 166               /* the battle's picture ends here; the windows are below */
#define HALF_CLEAR_FLAT 0x2A000000
#define HALF_CLEAR_SHADED 0x3A000000
#define PAGE_ADDS 0x20
#define PAGE_TAKES_AWAY 0x40

/* Working memory of the ring, in the fast RAM. */
typedef struct {
    SVECTOR inner[RING_POINTS]; /* 000 */
    SVECTOR outer[RING_POINTS]; /* 100 */
    VECTOR scale;               /* 200 */
    MATRIX matrix;              /* 210 */
    s32 depth;                  /* 230 */
    s32 cue;                    /* 234 */
    s32 flag;                   /* 238 */
} DarkRingWork;

extern MATRIX gospel_ring_place;
extern DarkRingWork *gospel_ring_work;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

/*
 * @routine m_gospel 801B1C6C DrawGreatGospelDarkRing
 * WHAT IT DOES: Darkens the picture outside a ring on the ground.
 * HOW: The colour is taken away from the picture. The ring has 32 points on an inner and an outer circle, 800 and 1000 wide before its size. Its far
 *      half gets stronger from the inner circle outwards: each piece is drawn at its own depth, and above it a flat piece goes up to the top of
 *      the screen. The near half goes down to the bottom of the picture in the same way, in front of all else. The first and the last piece
 *      of each half also fill the way to the side of the screen, with two flat pieces each. A packet that is put in later is drawn earlier,
 *      so the change to taking away stands behind the pieces here.
 * Entry: the colour, the size. Exit: the packet pointer moves on.
 */
void DrawGreatGospelDarkRing(s32 colour, s32 size)
{
    POLY_G4 *packet;
    POLY_F4 *flat;
    u32 *order;
    u32 *front;
    s32 i;

    CompMatrix(&gospel_view_matrix, &gospel_ring_place, &gospel_ring_work->matrix);
    OrthonormalizeFromSecondColumn(&gospel_ring_work->matrix);
    gospel_ring_work->scale.vx = gospel_ring_work->scale.vy = gospel_ring_work->scale.vz = size;
    ScaleMatrix(&gospel_ring_work->matrix, &gospel_ring_work->scale);
    SetRotMatrix(&gospel_ring_work->matrix);
    SetTransMatrix(&gospel_ring_work->matrix);
    for (i = 0; i < RING_POINTS; i++) {
        gospel_ring_work->inner[i].vx = rcos(i * 0x1000 / RING_POINTS) * 800 >> 12;
        gospel_ring_work->inner[i].vy = 0;
        gospel_ring_work->inner[i].vz = rsin(i * 0x1000 / RING_POINTS) * 800 >> 12;
        gospel_ring_work->outer[i].vx = rcos(i * 0x1000 / RING_POINTS) * 1000 >> 12;
        gospel_ring_work->outer[i].vy = 0;
        gospel_ring_work->outer[i].vz = rsin(i * 0x1000 / RING_POINTS) * 1000 >> 12;
    }
    front = &battle_frame->depths[1];
    ChangeTexturePage(front, PAGE_ADDS);
    packet = gospel_packet_pointer;
    for (i = 0; i < RING_POINTS / 2; i++) {
        gospel_ring_work->depth = RotAverage4(&gospel_ring_work->outer[i], &gospel_ring_work->outer[i + 1], &gospel_ring_work->inner[i], &gospel_ring_work->inner[i + 1],
                                        (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3,
                                        &gospel_ring_work->cue, &gospel_ring_work->flag);
        if (!(gospel_ring_work->flag & TOO_FAR_OUT)) {
            order = &battle_frame->depths[gospel_ring_work->depth >> 2];
            ChangeTexturePage(order, PAGE_ADDS);
            packet->tag = 0x08000000;
            setColour0(packet, setColour1(packet, colour | HALF_CLEAR_SHADED));
            setColour2(packet, setColour3(packet, 0));
            AddPrim(order, packet);
            flat = (POLY_F4 *)(packet + 1);
            flat->tag = 0x05000000;
            setColour0(flat, colour | HALF_CLEAR_FLAT);
            flat->y0 = flat->y1 = 0;
            flat->x0 = flat->x2 = packet->x0;
            flat->x1 = flat->x3 = packet->x1;
            flat->y2 = packet->y0;
            flat->y3 = packet->y1;
            AddPrim(order, flat);
            ChangeTexturePage(order, PAGE_TAKES_AWAY);
            if (i == 0) {
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x1 = flat->x3 = SCREEN_WIDTH;
                flat->y0 = flat->y1 = 0;
                flat->x0 = flat->x2 = packet->x0;
                flat->y2 = flat->y3 = packet->y0;
                AddPrim(front, flat);
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x1 = flat->x3 = SCREEN_WIDTH;
                flat->x0 = packet->x0;
                flat->x2 = packet->x2;
                flat->y0 = flat->y1 = packet->y0;
                flat->y2 = flat->y3 = packet->y2;
                AddPrim(front, flat);
            } else if (i == RING_POINTS / 2 - 1) {
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x0 = flat->x2 = 0;
                flat->y0 = flat->y1 = 0;
                flat->x1 = flat->x3 = packet->x1;
                flat->y2 = flat->y3 = packet->y1;
                AddPrim(front, flat);
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x0 = flat->x2 = 0;
                flat->x1 = packet->x1;
                flat->x3 = packet->x3;
                flat->y0 = flat->y1 = packet->y1;
                flat->y2 = flat->y3 = packet->y3;
                AddPrim(front, flat);
            }
            packet = (POLY_G4 *)(flat + 1);
        }
    }
    for (i = RING_POINTS / 2; i < RING_POINTS; i++) {
        gospel_ring_work->depth = RotAverage4(&gospel_ring_work->inner[i], &gospel_ring_work->inner[(i + 1) % RING_POINTS],
                                        &gospel_ring_work->outer[i], &gospel_ring_work->outer[(i + 1) % RING_POINTS],
                                        (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3,
                                        &gospel_ring_work->cue, &gospel_ring_work->flag);
        if (!(gospel_ring_work->flag & TOO_FAR_OUT)) {
            packet->tag = 0x08000000;
            setColour0(packet, setColour1(packet, HALF_CLEAR_SHADED));
            setColour2(packet, setColour3(packet, colour));
            AddPrim(front, packet);
            flat = (POLY_F4 *)(packet + 1);
            flat->tag = 0x05000000;
            setColour0(flat, colour | HALF_CLEAR_FLAT);
            flat->y2 = flat->y3 = SCREEN_BOTTOM;
            flat->x0 = flat->x2 = packet->x2;
            flat->x1 = flat->x3 = packet->x3;
            flat->y0 = packet->y2;
            flat->y1 = packet->y3;
            AddPrim(front, flat);
            if (i == RING_POINTS / 2) {
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x0 = flat->x2 = 0;
                flat->x1 = packet->x0;
                flat->x3 = packet->x2;
                flat->y0 = flat->y1 = packet->y0;
                flat->y2 = flat->y3 = packet->y2;
                AddPrim(front, flat);
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x0 = flat->x2 = 0;
                flat->y2 = flat->y3 = SCREEN_BOTTOM;
                flat->x1 = flat->x3 = packet->x2;
                flat->y0 = flat->y1 = packet->y2;
                AddPrim(front, flat);
            } else if (i == RING_POINTS - 1) {
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x1 = flat->x3 = SCREEN_WIDTH;
                flat->x0 = packet->x1;
                flat->x2 = packet->x3;
                flat->y0 = flat->y1 = packet->y1;
                flat->y2 = flat->y3 = packet->y3;
                AddPrim(front, flat);
                flat++;
                flat->tag = 0x05000000;
                setColour0(flat, colour | HALF_CLEAR_FLAT);
                flat->x1 = flat->x3 = SCREEN_WIDTH;
                flat->y2 = flat->y3 = SCREEN_BOTTOM;
                flat->x0 = flat->x2 = packet->x3;
                flat->y0 = flat->y1 = packet->y3;
                AddPrim(front, flat);
            }
            packet = (POLY_G4 *)(flat + 1);
        }
    }
    ChangeTexturePage(front, PAGE_TAKES_AWAY);
    gospel_packet_pointer = packet;
}

/*
 * @routine m_gospel 801B22E8 RunGreatGospelUnusedLight
 * WHAT IT DOES: Runs the darkness round the ring.
 * HOW: It gets stronger for 25 frames, stays black for 10, and then the ring opens for 30 until nothing of the darkness is seen.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void RunGreatGospelUnusedLight(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 colour;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 25) {
        part = (frame << 12) / 25;
        colour = PART_OF(255, part);
        colour = colour | colour << 8 | colour << 16;
        size = 0xA00;
    } else {
        frame -= 25;
        if (frame < 10) {
            colour = 0xFFFFFF;
            size = 0xA00;
        } else {
            frame -= 10;
            if (frame < 30) {
                part = (frame << 12) / 30;
                colour = 0xFFFFFF;
                size = PART_OF(0x3E00, part) + 0xA00;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    DrawGreatGospelDarkRing(colour, size);
    if (!battle_paused) {
        task->frame++;
    }
}
