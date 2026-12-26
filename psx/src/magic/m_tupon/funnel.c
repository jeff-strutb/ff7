/* The summon Typhon: the whirlwind that stands over the targets, a funnel of textured bands around a line of rings. */
#include "typhon.h"

#define RINGS 16
#define BANDS (RINGS - 1)
#define SIDES 16                        /* the corners of a ring, and the faces of a band */
#define RISE_FRAMES 10                  /* how long it takes to become bright */

/* One ring of the funnel. */
typedef struct {
    SVECTOR place;              /* 00: its middle */
    SVECTOR drift;              /* 08: angles whose sines are the lean of the ring */
    s32 radius;                 /* 10 */
} FunnelRing;

/* Working memory for drawing the funnel, in the fast RAM. */
typedef struct {
    SVECTOR middle;             /* 000 */
    SVECTOR unk08;              /* 008 */
    SVECTOR rings[2][SIDES];    /* 010: the ring at hand and the one before, in turns */
    s32 depth;                  /* 110 */
    s32 cue;                    /* 114 */
    s32 flag;                   /* 118 */
} FunnelWork;

extern s32 typhon_funnel_packet_set;
extern FunnelWork *typhon_funnel_draw_work;
extern SVECTOR typhon_funnel_drift;
extern SVECTOR typhon_funnel_drift_course;
extern ModelWork *typhon_funnel_move_work;
extern FunnelRing typhon_funnel_rings[RINGS];
extern POLY_FT4 typhon_funnel_packets[BANDS][SIDES][2];

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);

/*
 * @routine m_tupon 801B3464 InitTyphonFunnelPackets
 * WHAT IT DOES: Sets up the drawing commands of the funnel and its rings.
 * HOW: The texture goes twice round each band, there and back in four faces each, so that it has no seam. Eight bands share the height of one
 *      texture; the upper seven take another part of the page and another palette. All that stays the same is written here once, for both sets of
 *      commands. The rings start one above the other, all 1000 wide.
 * Entry: nothing. Exit: the packets and the rings.
 */
void InitTyphonFunnelPackets(void)
{
    POLY_FT4 *packet;
    s32 step;
    u8 edge;
    u8 right;
    u8 left;
    s16 palette;
    s32 set;
    s32 side;
    s32 i;
    u8 leftEdge;
    s32 part;
    u8 top;
    u8 bottom;

    for (i = 0; i < BANDS; i++) {
        if (i < 8) {
            step = i;
            leftEdge = 0;
            palette = 0x3FB0;
        } else {
            step = i - 8;
            leftEdge = 64;
            palette = 0x3F70;
        }
        part = (step << 12) / 8;
        bottom = 252 - PART_OF(part, 125);
        part = (step + 1 << 12) / 8;
        top = 252 - PART_OF(part, 125);
        for (side = 0; side < SIDES; side++) {
            step = side % 8;
            if (step < 4) {
                left = leftEdge + step * 16;
                right = left + 15;
            } else {
                step = 8 - step;
                edge = step * 16 - 1;
                left = leftEdge + edge;
                right = left - 15;
            }
            for (set = 0; set < 2; set++) {
                packet = &typhon_funnel_packets[i][side][set];
                packet->tag = 0x09000000;
                setColour0(packet, 0x2E808080);
                packet->u0 = packet->u2 = left;
                packet->u1 = packet->u3 = right;
                packet->v0 = packet->v1 = top;
                packet->v2 = packet->v3 = bottom;
                packet->clut = palette;
                packet->tpage = 175;
            }
        }
    }
    for (i = 0; i < RINGS; i++) {
        typhon_funnel_rings[i].place.vx = 0;
        typhon_funnel_rings[i].place.vy = i * 1000 / 15;
        typhon_funnel_rings[i].place.vz = SCENE_DISTANCE;
        typhon_funnel_rings[i].radius = 1000;
    }
}

/*
 * @routine m_tupon 801B3668 DrawTyphonFunnel
 * WHAT IT DOES: Draws the funnel.
 * HOW: Works out the 16 corners of one ring after the other and draws a band between each and the one before. Only the last two rings are kept.
 *      Every ring is turned a little against the one below, so the bands wind round.
 * Entry: the angle of the lowest ring, the brightness. Exit: nothing; the two sets of packets change places.
 */
void DrawTyphonFunnel(s32 angle, s32 brightness)
{
    s32 now;
    POLY_FT4 *packet;
    s32 colour;
    s32 side;
    s32 i;
    s32 radius;

    SetRotMatrix(&typhon_scene_view_matrix);
    SetTransMatrix(&typhon_scene_view_matrix);
    colour = brightness | brightness << 8 | brightness << 16 | 0x2E000000;
    now = 0;
    typhon_funnel_draw_work->middle = typhon_funnel_rings[0].place;
    radius = typhon_funnel_rings[0].radius;
    for (i = 0; i < SIDES; i++) {
        typhon_funnel_draw_work->rings[now][i].vx = typhon_funnel_draw_work->middle.vx + PART_OF(radius, rsin(i * 256 + angle));
        typhon_funnel_draw_work->rings[now][i].vy = typhon_funnel_draw_work->middle.vy;
        typhon_funnel_draw_work->rings[now][i].vz = typhon_funnel_draw_work->middle.vz + PART_OF(radius, rcos(i * 256 + angle));
    }
    for (i = 1; i < RINGS; i++) {
        typhon_funnel_draw_work->middle = typhon_funnel_rings[i].place;
        radius = typhon_funnel_rings[i].radius;
        now ^= 1;
        angle -= 64;
        for (side = 0; side < SIDES; side++) {
            typhon_funnel_draw_work->rings[now][side].vx = typhon_funnel_draw_work->middle.vx + PART_OF(radius, rsin(side * 256 + angle));
            typhon_funnel_draw_work->rings[now][side].vy = typhon_funnel_draw_work->middle.vy;
            typhon_funnel_draw_work->rings[now][side].vz = typhon_funnel_draw_work->middle.vz + PART_OF(radius, rcos(side * 256 + angle));
        }
        for (side = 0; side < SIDES; side++) {
            packet = &typhon_funnel_packets[i - 1][side][typhon_funnel_packet_set];
            typhon_funnel_draw_work->depth = RotAverage4(&typhon_funnel_draw_work->rings[now][side], &typhon_funnel_draw_work->rings[now][(side + 1) % SIDES],
                &typhon_funnel_draw_work->rings[now ^ 1][side], &typhon_funnel_draw_work->rings[now ^ 1][(side + 1) % SIDES],
                &packet->x0, &packet->x1, &packet->x2, &packet->x3, &typhon_funnel_draw_work->cue, &typhon_funnel_draw_work->flag);
            if (!(typhon_funnel_draw_work->flag & TOO_FAR_OUT)) {
                setColour0(packet, colour);
                AddPrim(&battle_frame->depths[typhon_funnel_draw_work->depth >> 2], packet);
            }
        }
    }
    typhon_funnel_packet_set ^= 1;
}

/*
 * @routine m_tupon 801B3A08 MoveTyphonFunnel
 * WHAT IT DOES: Lets the funnel sway and gives its rings their places and widths.
 * HOW: The angles of the lowest ring wander by chance. Every other ring takes over the angles of the one below, with a little chance added, so that a
 *      movement runs up the funnel. The sines of the angles are a turn; a way to the side that grows with the height is turned by it and
 *      added to the straight line. The width follows a sine, so the funnel is narrow at one height.
 * Entry: the height, the width, how far it sways, where the sine of the width starts. Exit: the rings.
 */
void MoveTyphonFunnel(s32 height, s32 width, s32 sway, s32 phase)
{
    s32 part;
    s32 j;
    s32 i;
    s32 wave;

    for (i = BANDS; i >= 0; i--) {
        part = (i << 12) / BANDS;
        if (i > 0) {
            typhon_funnel_rings[i].drift.vx = typhon_funnel_rings[i - 1].drift.vx + (rand() % 32 - 16);
            typhon_funnel_rings[i].drift.vy = typhon_funnel_rings[i - 1].drift.vy + (rand() % 32 - 16);
            typhon_funnel_rings[i].drift.vz = typhon_funnel_rings[i - 1].drift.vz + (rand() % 32 - 16);
        } else {
            typhon_funnel_rings[i].drift.vx = typhon_funnel_drift.vx;
            typhon_funnel_rings[i].drift.vy = typhon_funnel_drift.vy;
            typhon_funnel_rings[i].drift.vz = typhon_funnel_drift.vz;
            typhon_funnel_drift_course.vx += rand() % 256 - 128;
            typhon_funnel_drift_course.vy += rand() % 256 - 128;
            typhon_funnel_drift_course.vz += rand() % 256 - 128;
            typhon_funnel_drift.vx += PART_OF(rsin(typhon_funnel_drift_course.vx), 512);
            typhon_funnel_drift.vy += PART_OF(rsin(typhon_funnel_drift_course.vy), 512);
            typhon_funnel_drift.vz += PART_OF(rsin(typhon_funnel_drift_course.vz), 512);
        }
        typhon_funnel_move_work->turn.vx = PART_OF(rsin(typhon_funnel_rings[i].drift.vx), 512);
        typhon_funnel_move_work->turn.vy = PART_OF(rsin(typhon_funnel_rings[i].drift.vy), 512);
        typhon_funnel_move_work->turn.vz = PART_OF(rsin(typhon_funnel_rings[i].drift.vz), 512);
        RotMatrixYXZ(&typhon_funnel_move_work->turn, &typhon_funnel_move_work->matrix);
        typhon_funnel_move_work->turn.vx = PART_OF(sway, PART_OF(part, 0xE00) + 0x200);
        typhon_funnel_move_work->turn.vy = 0;
        typhon_funnel_move_work->turn.vz = 0;
        ApplyMatrixSV(&typhon_funnel_move_work->matrix, &typhon_funnel_move_work->turn, &typhon_funnel_move_work->turn);
        typhon_funnel_rings[i].place.vx = typhon_funnel_move_work->turn.vx;
        typhon_funnel_rings[i].place.vy = -PART_OF(height, part) + (typhon_funnel_move_work->turn.vy >> 4);
        typhon_funnel_rings[i].place.vz = typhon_funnel_move_work->turn.vz + SCENE_DISTANCE;
        wave = rsin(PART_OF(part, 0x800) + phase);
        for (j = 0; j < 1; j++) {
            wave = rsin(wave / 4);
        }
        typhon_funnel_rings[i].radius = PART_OF(width, 0x1000 - PART_OF(wave, 0x800));
    }
}

/*
 * @routine m_tupon 801B3E90 RunTyphonFunnel
 * WHAT IT DOES: Runs the whirlwind from its rise to its end.
 * HOW: It becomes bright in ten frames and grows to its full height, width and sway in 50. It stays for 120 frames and fades in 15.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunTyphonFunnel(void)
{
    s32 height;
    s32 sway;
    s32 eased;
    s32 j;
    s32 part;
    s32 phase;
    s32 brightness;
    MovingEffectTask *task;
    s32 frame;
    s32 width;

    task = &effect_tasks[current_effect_task];
    if (!task->frame && !battle_paused) {
        InitTyphonFunnelPackets();
    }
    if (task->frame < RISE_FRAMES) {
        brightness = task->frame * 128 / RISE_FRAMES;
    } else {
        brightness = 128;
    }
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 50) {
            part = (frame << 12) / 50;
            height = PART_OF(part, 19000) + 1000;
            width = PART_OF(part, 3000) + 1000;
            sway = PART_OF(part, 900) + 100;
            eased = 0x1000 - part;
            for (j = 0; j < 1; j++) {
                eased = rsin(eased / 4);
            }
            eased = 0x1000 - eased;
            part = PART_OF(eased, 0x1000);
            phase = PART_OF(part, -0x800) + 0x800;
        } else {
            frame -= 50;
            if (frame < 120) {
                height = 20000;
                width = 4000;
                sway = 1000;
                phase = 0;
            } else {
                frame -= 120;
                if (frame >= 15) {
                    task->state = -1;
                    return;
                }
                part = (frame << 12) / 15;
                brightness = PART_OF(part, -128) + 128;
                height = 20000;
                width = 4000;
                sway = 1000;
                phase = 0;
            }
        }
        MoveTyphonFunnel(height, width, sway, phase);
    }
    DrawTyphonFunnel(task->frame * 128, brightness);
    if (!battle_paused) {
        task->frame++;
    }
}
