/* The crater that opens under the summon: its walls, the tube of light in it and the bits of ground that fly up. */
#include "knights.h"

#define RINGS 16                        /* from the middle to the rim */
#define SIDES 32                        /* around it */
#define RING_WIDTH 288
#define RIM 4560                        /* how far the last ring's outer corners are from the middle */
#define TEXTURE_MIDDLE 0x60
#define GROUND_PAGE 333
#define BIT_PAGE 301
#define TUBE_HEIGHT 8000
#define GROUND_HALF 0x1200              /* half the width of the ground that is on the picture */

/* A word of four corners' colours is kept in each corner of a drawing command. */
#define BRIGHT 0x3C808080
#define DARK 0x3C202020

/* One face of the crater, drawn with one of two packets in turn. */
typedef struct {
    SVECTOR *corners[4];        /* 00 */
    POLY_GT4 quads[2];          /* 10 */
} CraterPiece;

typedef struct {
    SVECTOR corners[RINGS + 1][SIDES];  /* 00000 */
    CraterPiece pieces[RINGS][SIDES];   /* 01100 */
    u32 colours[RINGS + 1];             /* 10100 */
} Crater;

typedef struct {
    SVECTOR corners[3];         /* 00: a slice of the black pit */
    s32 depth;                  /* 18 */
    s32 fade;                   /* 1C */
    s32 flag;                   /* 20 */
} CraterWork;

typedef struct {
    SVECTOR turn;               /* 00 */
    MATRIX matrix;              /* 08 */
    MATRIX placed;              /* 28 */
} TubeWork;

typedef struct {
    s32 depth;                  /* 00 */
    s32 fade;                   /* 04 */
    s32 flag;                   /* 08 */
} PointWork;

typedef struct {
    s16 size;                   /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 unk14[10];
    u8 u, v;                    /* 1E: its place on the picture of the ground */
} GroundBitTask;

extern Crater *crater;
extern s32 crater_side;
extern CraterWork *crater_work;
extern ModelDrawRequest tube_request;
extern MATRIX tube_stretch;
extern TubeWork *tube_work;
extern PointWork *ground_bit_work;
extern s32 ground_bits_sum;

extern s32 RotTransPers(SVECTOR *place, u32 *point, s32 *cue, s32 *flag);

/*
 * @routine m_knights 801B33E0 BuildKnightsCrater
 * WHAT IT DOES: Builds the crater, still flat.
 * HOW: Sixteen rings of 32 quads share their corners. Each quad has two packets, whose texture places are taken from a round picture: every
 *      ring is six dots wide and the last one ends at 95. The outermost ring is dark. The corners then get their places on
 *      circles that lie 288 apart.
 * Entry: nothing. Exit: the crater's pieces, corners and colours.
 */
void BuildKnightsCrater(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 inner;                  /* the ring's inner edge: first in the texture, then in the place */
    s32 outer;
    s32 angle;
    s32 nextAngle;
    CraterPiece *piece;

    for (i = 0; i < RINGS; i++) {
        inner = i * 6;
        outer = inner + 6;
        if (outer >= TEXTURE_MIDDLE) {
            outer = TEXTURE_MIDDLE - 1;
        }
        for (j = 0; j < SIDES; j++) {
            piece = &crater->pieces[i][j];
            piece->corners[0] = &crater->corners[i][j];
            piece->corners[1] = &crater->corners[i][(j + 1) % SIDES];
            piece->corners[2] = &crater->corners[i + 1][j];
            piece->corners[3] = &crater->corners[i + 1][(j + 1) % SIDES];
            angle = j * 0x80;
            nextAngle = (j + 1) * 0x80;
            for (k = 0; k < 2; k++) {
                piece->quads[k].tag = 0x0C000000;
                piece->quads[k].u0 = (inner * rsin(angle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].v0 = (inner * rcos(angle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].u1 = (inner * rsin(nextAngle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].v1 = (inner * rcos(nextAngle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].u2 = (outer * rsin(angle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].v2 = (outer * rcos(angle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].u3 = (outer * rsin(nextAngle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].v3 = (outer * rcos(nextAngle) >> 12) + TEXTURE_MIDDLE;
                piece->quads[k].tpage = GROUND_PAGE;
                if (i < RINGS - 1) {
                    setColour0(&piece->quads[k], BRIGHT);
                    setColour1(&piece->quads[k], BRIGHT);
                    setColour2(&piece->quads[k], BRIGHT);
                    setColour3(&piece->quads[k], BRIGHT);
                } else {
                    setColour0(&piece->quads[k], DARK);
                    setColour1(&piece->quads[k], DARK);
                    setColour2(&piece->quads[k], DARK);
                    setColour3(&piece->quads[k], DARK);
                }
            }
        }
    }
    for (i = 0; i < RINGS + 1; i++) {
        inner = i < RINGS ? i * RING_WIDTH : RIM;
        for (j = 0; j < SIDES; j++) {
            angle = j * 0x80;
            crater->corners[i][j].vx = inner * rsin(angle) >> 12;
            crater->corners[i][j].vy = 0;
            crater->corners[i][j].vz = -inner * rcos(angle) >> 12;
        }
        crater->colours[i] = BRIGHT;
    }
}

/*
 * @routine m_knights 801B3748 SetKnightsCrater
 * WHAT IT DOES: Gives the crater its depth and its shades.
 * HOW: The middle lies deepest and the walls rise along a curve to the rim, which stays as it is. The shade goes from the one for the
 *      middle to the one for the rim, but the less so the flatter the crater still is; 2500 deep it goes all the way.
 * Entry: the depth, the grey for the middle, the grey for the rim. Exit: the heights and colours of the first sixteen rings.
 */
void SetKnightsCrater(s32 depth, s32 middleShade, s32 rimShade)
{
    s32 i;
    s32 j;
    s32 risen;
    s32 share;
    s32 shade;

    share = (depth << 12) / 2500;
    for (i = 0; i < RINGS; i++) {
        risen = (i << 12) / (RINGS - 1);
        risen = EaseKnightsShare(risen, -0x3FF);
        for (j = 0; j < SIDES; j++) {
            crater->corners[i][j].vy = depth * (0x1000 - risen) >> 12;
        }
        shade = middleShade + ((rimShade - middleShade) * (share * risen >> 12) >> 12);
        crater->colours[i] = shade | 0x3C000000 | shade << 8 | shade << 16;
    }
}

/*
 * @routine m_knights 801B3890 RunKnightsCrater
 * WHAT IT DOES: Runs the crater: it opens, grows deeper and dark, and ends as a black pit.
 * HOW: The first frame takes the picture of the ground and builds the crater. It sinks to 1000 in ten frames and to 1500 in the
 *      next thirty, and is drawn in that time. A fan of 32 black triangles takes its place for thirty frames. The task then waits for
 *      forty frames without drawing.
 * Entry: nothing; the running task counts the frames. Exit: the packets are in the order list for what lies under the ground.
 */
void RunKnightsCrater(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 i;
    s32 j;
    CraterPiece *piece;
    PsxFlatTriangle *triangle;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        PhotographKnightsGround();
        BuildKnightsCrater();
        task->frame++;
    } else {
        frame = task->frame;
        if (frame < 40) {
            if (frame < 10) {
                part = (frame << 12) / 10;
                if (!battle_paused) {
                    part = EaseKnightsShare(part, 0x2FF);
                    SetKnightsCrater(BETWEEN(0, 1000, part), BETWEEN(0x80, 0x60, part), BETWEEN(0x80, 0x20, part));
                }
            } else {
                part = ((frame - 10) << 12) / 30;
                if (!battle_paused) {
                    part = EaseKnightsShare(part, 0);
                    SetKnightsCrater(BETWEEN(1000, 1500, part), BETWEEN(0x60, 0, part), BETWEEN(0x20, 0, part));
                }
            }
            SetRotMatrix(&knights_view);
            SetTransMatrix(&knights_view);
            for (i = 0; i < RINGS; i++) {
                for (j = 0; j < SIDES; j++) {
                    piece = &crater->pieces[i][j];
                    crater_work->depth = RotAverage4(piece->corners[0], piece->corners[1], piece->corners[2], piece->corners[3],
                        (u32 *)&piece->quads[crater_side].x0, (u32 *)&piece->quads[crater_side].x1, (u32 *)&piece->quads[crater_side].x2, (u32 *)&piece->quads[crater_side].x3,
                        &crater_work->fade, &crater_work->flag);
                    if (!(crater_work->flag & TOO_FAR_OUT)) {
                        setColour0(&piece->quads[crater_side], setColour1(&piece->quads[crater_side], crater->colours[i]));
                        setColour2(&piece->quads[crater_side], setColour3(&piece->quads[crater_side], crater->colours[i + 1]));
                        AddPrim(UNDER_GROUND, &piece->quads[crater_side]);
                    }
                }
            }
            crater_side ^= 1;
        } else {
            frame -= 40;
            if (frame < 30) {
                triangle = battle_packet_pointer;
                crater_work->corners[0].vx = crater_work->corners[0].vy = crater_work->corners[0].vz = crater_work->corners[1].vy = crater_work->corners[2].vy = 0;
                SetRotMatrix(&knights_view);
                SetTransMatrix(&knights_view);
                for (i = 0; i < SIDES; i++) {
                    crater_work->corners[1].vx = rsin(i * 0x80) * RIM >> 12;
                    crater_work->corners[1].vz = rcos(i * 0x80) * RIM >> 12;
                    crater_work->corners[2].vx = rsin((i + 1) * 0x80) * RIM >> 12;
                    crater_work->corners[2].vz = rcos((i + 1) * 0x80) * RIM >> 12;
                    RotTransPers3(&crater_work->corners[0], &crater_work->corners[1], &crater_work->corners[2],
                        &triangle->point0, &triangle->point1, &triangle->point2, &crater_work->fade, &crater_work->flag);
                    if (!(crater_work->flag & TOO_FAR_OUT)) {
                        triangle->tag = 0x04000000;
                        triangle->colour = 0x20000000;
                        AddPrim(UNDER_GROUND, triangle);
                        triangle++;
                    }
                }
                battle_packet_pointer = triangle;
            } else {
                frame -= 10;
                if (frame >= 30) {
                    frame -= 30;
                    if (frame >= 30) {
                        task->state = -1;
                        return;
                    }
                }
            }
        }
        if (!battle_paused) {
            task->frame++;
        }
    }
}

/*
 * @routine m_knights 801B3DB0 RunKnightsTube
 * WHAT IT DOES: Runs the tube of light over the crater.
 * HOW: It turns all the time. For thirty frames it grows to its height. Then three tubes, one above the other and every second one with its
 *      texture turned over, move down through the ground by 500 in each frame, and fade away in the last ten of 28 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnightsTube(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 sink;
    s32 flip;
    s32 i;
    u32 *order;                 /* never set; the routine that gets it does not use it */

    task = &effect_tasks[current_effect_task];
    SetFarColor(0, 0, 0);
    frame = task->frame;
    if (frame < 30) {
        tube_work->turn.vx = tube_work->turn.vz = 0;
        tube_work->turn.vy = task->frame * 0x20;
        RotMatrixYXZ(&tube_work->turn, &tube_work->placed);
        tube_work->placed.t[0] = tube_work->placed.t[1] = tube_work->placed.t[2] = 0;
        CompMatrix(&knights_view, &tube_work->placed, &tube_work->placed);
        tube_stretch.m[1][1] = (frame << 12) / 30 * 0x2000 >> 12;
        CompMatrix(&tube_work->placed, &tube_stretch, &tube_work->matrix);
        SetRotMatrix(&tube_work->matrix);
        SetTransMatrix(&tube_work->matrix);
        battle_packet_pointer = DrawEffectModel(&tube_request, battle_frame->depths, 12, battle_packet_pointer);
    } else {
        frame -= 30;
        if (frame < 28) {
            tube_work->turn.vx = tube_work->turn.vz = 0;
            tube_work->turn.vy = task->frame * 0x20;
            RotMatrixYXZ(&tube_work->turn, &tube_work->placed);
            tube_work->placed.t[0] = tube_work->placed.t[1] = tube_work->placed.t[2] = 0;
            CompMatrix(&knights_view, &tube_work->placed, &tube_work->placed);
            if (frame >= 18) {
                frame -= 18;
                tube_request.fade = (frame << 12) / 10;
                SetFarColor(0, 0, 0);
            }
            sink = 2 * TUBE_HEIGHT - task->frame * 500 % (2 * TUBE_HEIGHT);
            if (sink >= TUBE_HEIGHT) {
                sink -= TUBE_HEIGHT;
                flip = 1;
            } else {
                flip = 0;
            }
            tube_stretch.m[1][1] = 0x1000;
            CompMatrix(&tube_work->placed, &tube_stretch, &tube_work->matrix);
            SetRotMatrix(&tube_work->matrix);
            SetTransMatrix(&tube_work->matrix);
            for (i = 0; i < 3; i++) {
                battle_packet_pointer = DrawKnightsTube(&tube_request, order, 0, battle_packet_pointer, sink, flip);
                sink -= TUBE_HEIGHT;
                flip ^= 1;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801B40F4 GetKnightsCraterDepth
 * WHAT IT DOES: Gives how deep the crater is at a distance from its middle.
 * HOW: Finds the ring and goes straight from its inner to its outer height. Beyond the last ring it is 0.
 * Entry: the distance. Exit: the height, which grows downwards.
 */
s32 GetKnightsCraterDepth(s32 distance)
{
    s32 ring;
    s32 part;
    s32 height;

    distance = distance / (RING_WIDTH / 6);
    ring = distance / 6;
    if (ring >= RINGS) {
        height = 0;
    } else {
        height = crater->corners[ring][0].vy + ((crater->corners[ring + 1][0].vy - crater->corners[ring][0].vy) * ((((distance % 6) * 4096)) / 6) >> 12);
    }
    return height;
}

/*
 * @routine m_knights 801B4198 RunKnightsGroundBit
 * WHAT IT DOES: Runs a bit of ground that flies up out of the crater.
 * HOW: A square of one or two dots with the same dots of the ground's picture on it. It is solid for five frames and fades for
 *      five more. Its step shrinks to 13 sixteenths in each frame.
 * Entry: nothing; the running task holds the bit. Exit: the packet pointer moves on.
 */
void RunKnightsGroundBit(void)
{
    GroundBitTask *task;
    POLY_FT4 *quad;
    s32 frame;
    s32 shade;
    s32 size;
    s16 x;
    s16 y;
    u8 u;
    u8 v;

    task = (GroundBitTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    quad = battle_packet_pointer;
    if (frame < 5) {
        setColour0(quad, 0x2C808080);
    } else {
        frame -= 5;
        if (frame < 5) {
            shade = (0x1000 - (frame << 12) / 5) * 0x80 >> 12;
            setColour0(quad, shade | 0x2E000000 | shade << 8 | shade << 16);
        } else {
            task->size = -1;
            return;
        }
    }
    SetRotMatrix(&knights_view);
    SetTransMatrix(&knights_view);
    ground_bit_work->depth = RotTransPers(&task->place, (u32 *)&quad->x0, &ground_bit_work->fade, &ground_bit_work->flag);
    if (!(ground_bit_work->flag & TOO_FAR_OUT)) {
        size = task->size;
        quad->tag = 0x09000000;
        x = quad->x0;
        y = quad->y0;
        quad->x2 = x;
        quad->x1 = quad->x3 = x + size;
        quad->y1 = y;
        quad->y2 = quad->y3 = y + size;
        u = task->u;
        quad->u0 = quad->u2 = u;
        quad->u1 = quad->u3 = u + size;
        v = task->v;
        quad->v0 = quad->v1 = v;
        quad->v2 = quad->v3 = v + size;
        quad->tpage = BIT_PAGE;
        AddPrim(&battle_frame->depths[ground_bit_work->depth >> 2], quad);
        battle_packet_pointer = quad + 1;
    }
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vx = task->step.vx * 13 >> 4;
        task->step.vy = task->step.vy * 13 >> 4;
        task->step.vz = task->step.vz * 13 >> 4;
    }
}

/*
 * @routine m_knights 801B440C StartKnightsGroundBits
 * WHAT IT DOES: Sends bits of ground up out of the crater.
 * HOW: Seven in each of the first ten frames, then fewer and fewer over thirty. A bit starts between 2304 and 4608 from the middle, on the
 *      crater's wall, and moves outwards and up. The place on the picture is worked out from this task's own place, not from
 *      the bit's, so all bits show the same dots.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartKnightsGroundBits(void)
{
    MovingEffectTask *task;
    GroundBitTask *bit;
    s32 frame;
    s32 due;
    s32 angle;
    s32 distance;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 10) {
            due = 0x700;
        } else {
            frame -= 10;
            if (frame >= 30) {
                task->state = -1;
                return;
            }
            due = (0x1000 - (frame << 12) / 30) * 0x700 >> 12;
        }
        ground_bits_sum = due + ground_bits_sum;
        while (due >= 0x100) {
            due -= 0x100;
            bit = (GroundBitTask *)&effect_tasks[StartEffectTask(RunKnightsGroundBit)];
            bit->size = (rand() & 1) + 1;
            angle = rand() & 0x7FF;
            distance = (EaseKnightsShare(rand() & 0xFFF, 0x1FF) * 0x800 >> 12) + 0x800;
            distance = distance * 0x1200 >> 12;
            bit->place.vx = rsin(angle) * distance >> 12;
            bit->place.vy = GetKnightsCraterDepth(distance);
            bit->place.vz = rcos(angle) * distance >> 12;
            bit->step.vx = bit->place.vx * 0x40 >> 12;
            bit->step.vy = -(rand() % 100 + 200);
            bit->step.vz = bit->place.vz * 0x40 >> 12;
            bit->u = (task->place.vx + GROUND_HALF) * 189 / (2 * GROUND_HALF);
            bit->v = (task->place.vz + GROUND_HALF) * 189 / (2 * GROUND_HALF);
        }
        task->frame++;
    }
}
