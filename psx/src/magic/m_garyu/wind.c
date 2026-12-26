/* The whirlwind of Finishing Touch: a tube of rings that sways, grows and runs to the targets, and the rocks it throws up. */
#include "finishing_touch.h"

#define ROCK_LIGHT 128
#define SWAY 512
#define COILS 8                         /* the texture is mirrored after half of them */

/* What the wind is drawn with, in the fast RAM. The two rows of points are used by turns. */
typedef struct {
    SVECTOR center;             /* 000 */
    u8 unk008[8];               /* 008 */
    SVECTOR rows[2][RING_POINTS];           /* 010 */
    s32 depth;                  /* 110 */
    s32 cue;                    /* 114 */
    s32 flag;                   /* 118 */
} WindDrawWork;

/* What the rings are shaped with, in the fast RAM. */
typedef struct {
    SVECTOR v;                  /* 00 */
    u8 unk08[0x10];             /* 08 */
    MATRIX matrix;              /* 18 */
} WindShapeWork;

extern s32 *finishing_touch_rock_models[];
extern s32 finishing_touch_wind_side;
extern WindDrawWork *finishing_touch_draw_work;
extern SVECTOR finishing_touch_sway;
extern SVECTOR finishing_touch_sway_angles;
extern WindShapeWork *finishing_touch_shape_work;
extern MATRIX finishing_touch_wind_matrix;
extern WindRing finishing_touch_wind_rings[WIND_RINGS];
extern POLY_FT4 finishing_touch_wind_quads[WIND_RINGS - 1][RING_POINTS][2];

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

/*
 * @routine m_garyu 801B00B0 UpdateFinishingTouchRock
 * WHAT IT DOES: Draws one rock the wind throws up and moves it on.
 * HOW: One of three models. It tumbles and rises faster and faster. It fades from frame 14 on and ends in frame 20.
 * Entry: nothing; the running drawing task is the rock: place and step.vy, its turns in valueC and valueD with their steps in stepC and stepD, its
 *        size in target and the model's number in otherActor. Exit: the packet pointer moves on.
 */
void UpdateFinishingTouchRock(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *rock;
    ModelDrawRequest *request;

    rock = &drawTasks[currentDrawTask];
    turn.vx = rock->valueC;
    turn.vy = 0;
    turn.vz = rock->valueD;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    scale.vx = scale.vy = scale.vz = rock->target;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = finishing_touch_rock_models[rock->otherActor];
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = ROCK_LIGHT;
    request->texturePage = 32;
    request->palette = 0;
    if (rock->frame >= 14) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = ROCK_LIGHT - (rock->frame - 14) * 21;
    }
    DRAW_MODEL(request, finishing_touch_packets);
    if (rock->frame >= 20) {
        rock->state = -1;
    }
    if (!battle_paused) {
        rock->place.vy += rock->step.vy;
        rock->step.vy += rock->step.vy >> 3;
        rock->valueC += rock->stepC;
        rock->valueD += rock->stepD;
        rock->frame++;
    }
}

/*
 * @routine m_garyu 801B02B0 PrepareFinishingTouchWind
 * WHAT IT DOES: Makes the wind's quads ready and puts its rings where they start.
 * HOW: Fills in all that does not change of 15 rows of 16 quads, for both pictures: the texture runs round the tube twice, to and fro, and once from
 *      top to bottom. The rings stand 0 to 10 units high with a radius of 600.
 * Entry: nothing. Exit: the quads and the rings.
 */
void PrepareFinishingTouchWind(void)
{
    POLY_FT4 *quad;
    s32 n;
    s32 part;
    s32 ring;
    s32 i;
    s32 side;
    u8 left;
    u8 right;
    u8 upper;
    u8 lower;
    u16 palette;

    palette = 0x3FF0;
    for (ring = 0; ring < WIND_RINGS - 1; ring++) {
        n = ring;
        part = (n << 12) / 16;
        lower = 254 - (part * 254 >> 12);
        part = ((n + 1) << 12) / 16;
        upper = 254 - (part * 254 >> 12);
        for (i = 0; i < RING_POINTS; i++) {
            n = i % COILS;
            if (n < COILS / 2) {
                left = n * 16;
                right = left + 15;
            } else {
                n = COILS - n;
                left = n * 16 - 1;
                right = left - 15;
            }
            for (side = 0; side < 2; side++) {
                quad = &finishing_touch_wind_quads[ring][i][side];
                quad->tag = 0x9000000;
                setColour0(quad, 0x2E808080);
                quad->u0 = quad->u2 = left;
                quad->u1 = quad->u3 = right;
                quad->v0 = quad->v1 = upper;
                quad->v2 = quad->v3 = lower;
                quad->clut = palette;
                quad->tpage = 172;
            }
        }
    }
    for (ring = 0; ring < WIND_RINGS; ring++) {
        finishing_touch_wind_rings[ring].center.vx = 0;
        finishing_touch_wind_rings[ring].center.vy = ring * 10 / 15;
        finishing_touch_wind_rings[ring].center.vz = 0;
        finishing_touch_wind_rings[ring].radius = 600;
    }
}

/*
 * @routine m_garyu 801B0480 DrawFinishingTouchWind
 * WHAT IT DOES: Draws the wind.
 * HOW: Works out the 16 points of each ring from its centre and radius, each ring turned a little against the one before it. Between two rings lies a
 *      row of quads. The points of the last ring are kept, so each is worked out once. Quads come from one of two sets, by turns.
 * Entry: the turn of the first ring, the light. Exit: nothing.
 */
void DrawFinishingTouchWind(s32 angle, s32 light)
{
    s32 row;
    POLY_FT4 *quad;
    s32 colour;
    s32 i;
    s32 ring;
    s32 radius;

    colour = light | light << 8 | light << 16 | 0x2E000000;
    finishing_touch_draw_work->center = finishing_touch_wind_rings[0].center;
    radius = finishing_touch_wind_rings[0].radius;
    row = 0;
    for (ring = 0; ring < RING_POINTS; ring++) {
        finishing_touch_draw_work->rows[row][ring].vx = finishing_touch_draw_work->center.vx + (radius * rsin(ring * 256 + angle) >> 12);
        finishing_touch_draw_work->rows[row][ring].vy = finishing_touch_draw_work->center.vy;
        finishing_touch_draw_work->rows[row][ring].vz = finishing_touch_draw_work->center.vz + (radius * rcos(ring * 256 + angle) >> 12);
    }
    for (ring = 1; ring < WIND_RINGS; ring++) {
        finishing_touch_draw_work->center = finishing_touch_wind_rings[ring].center;
        radius = finishing_touch_wind_rings[ring].radius;
        row ^= 1;
        angle -= 64;
        for (i = 0; i < RING_POINTS; i++) {
            finishing_touch_draw_work->rows[row][i].vx = finishing_touch_draw_work->center.vx + (radius * rsin(i * 256 + angle) >> 12);
            finishing_touch_draw_work->rows[row][i].vy = finishing_touch_draw_work->center.vy;
            finishing_touch_draw_work->rows[row][i].vz = finishing_touch_draw_work->center.vz + (radius * rcos(i * 256 + angle) >> 12);
        }
        for (i = 0; i < RING_POINTS; i++) {
            quad = &finishing_touch_wind_quads[ring - 1][i][finishing_touch_wind_side];
            finishing_touch_draw_work->depth = RotAverage4(&finishing_touch_draw_work->rows[row][i], &finishing_touch_draw_work->rows[row][(i + 1) % RING_POINTS],
                                            &finishing_touch_draw_work->rows[row ^ 1][i], &finishing_touch_draw_work->rows[row ^ 1][(i + 1) % RING_POINTS],
                                            (u32 *)&quad->x0, (u32 *)&quad->x1, (u32 *)&quad->x2, (u32 *)&quad->x3,
                                            &finishing_touch_draw_work->cue, &finishing_touch_draw_work->flag);
            if (!(finishing_touch_draw_work->flag & TOO_FAR_OUT)) {
                setColour0(quad, colour);
                AddPrim(&battle_frame->depths[finishing_touch_draw_work->depth >> 2], quad);
            }
        }
    }
    finishing_touch_wind_side ^= 1;
}

/*
 * @routine m_garyu 801B0808 ShapeFinishingTouchWind
 * WHAT IT DOES: Gives the wind its shape for this frame.
 * HOW: The lowest ring's sway changes at random. Every other ring takes over the sway of the one below it, a little changed, so it runs up through
 *      the tube. The sway puts a ring off the middle, more the higher it is. The radius gets smaller towards the middle of the height.
 * Entry: the wind's height, its radius, how far the highest ring is off the middle, the part of the radius left at the narrowest place. Exit: the
 *      rings.
 */
void ShapeFinishingTouchWind(s32 height, s32 radius, s32 reach, s32 narrow)
{
    s32 part;
    s32 j;
    s32 ring;
    s32 wave;

    for (ring = WIND_RINGS - 1; ring >= 0; ring--) {
        part = (ring << 12) / 15;
        if (ring > 0) {
            finishing_touch_wind_rings[ring].sway.vx = finishing_touch_wind_rings[ring - 1].sway.vx + (rand() % 32 - 16);
            finishing_touch_wind_rings[ring].sway.vy = finishing_touch_wind_rings[ring - 1].sway.vy + (rand() % 32 - 16);
            finishing_touch_wind_rings[ring].sway.vz = finishing_touch_wind_rings[ring - 1].sway.vz + (rand() % 32 - 16);
        } else {
            finishing_touch_wind_rings[ring].sway.vx = finishing_touch_sway.vx;
            finishing_touch_wind_rings[ring].sway.vy = finishing_touch_sway.vy;
            finishing_touch_wind_rings[ring].sway.vz = finishing_touch_sway.vz;
            finishing_touch_sway_angles.vx += rand() % 256 - 128;
            finishing_touch_sway_angles.vy += rand() % 256 - 128;
            finishing_touch_sway_angles.vz += rand() % 256 - 128;
            finishing_touch_sway.vx += rsin(finishing_touch_sway_angles.vx) * SWAY >> 12;
            finishing_touch_sway.vy += rsin(finishing_touch_sway_angles.vy) * SWAY >> 12;
            finishing_touch_sway.vz += rsin(finishing_touch_sway_angles.vz) * SWAY >> 12;
        }
        finishing_touch_shape_work->v.vx = rsin(finishing_touch_wind_rings[ring].sway.vx) * SWAY >> 12;
        finishing_touch_shape_work->v.vy = rsin(finishing_touch_wind_rings[ring].sway.vy) * SWAY >> 12;
        finishing_touch_shape_work->v.vz = rsin(finishing_touch_wind_rings[ring].sway.vz) * SWAY >> 12;
        RotMatrixYXZ(&finishing_touch_shape_work->v, &finishing_touch_shape_work->matrix);
        finishing_touch_shape_work->v.vx = reach * ((part * 0xE00 >> 12) + 0x200) >> 12;
        finishing_touch_shape_work->v.vy = 0;
        finishing_touch_shape_work->v.vz = 0;
        ApplyMatrixSV(&finishing_touch_shape_work->matrix, &finishing_touch_shape_work->v, &finishing_touch_shape_work->v);
        finishing_touch_wind_rings[ring].center.vx = finishing_touch_shape_work->v.vx;
        finishing_touch_wind_rings[ring].center.vy = -(height * part >> 12) + (finishing_touch_shape_work->v.vy >> 4);
        finishing_touch_wind_rings[ring].center.vz = finishing_touch_shape_work->v.vz;
        wave = rsin(part * 0x800 >> 12);
        for (j = 0; j < 1; j++) {
            wave = rsin(wave / 4);
        }
        finishing_touch_wind_rings[ring].radius = radius * (0x1000 - ((0x1000 - narrow) * wave >> 12)) >> 12;
    }
}

/*
 * @routine m_garyu 801B0C9C UpdateFinishingTouchWind
 * WHAT IT DOES: Runs the wind.
 * HOW: Four parts with their own size: it rises where the sword was (17 frames), runs to the targets (10), grows (22) and sinks (17). It fades in
 *      over 10 frames and out from frame 54 on. From frame 32 to 54 it throws up three rocks a frame, but not when more than 50 drawing tasks are at
 *      work. While the battle is paused it is drawn but does not change.
 * Entry: nothing; the running drawing task holds the place and the step. Exit: the wind's place and radius for the dust.
 */
void UpdateFinishingTouchWind(void)
{
    MATRIX view;
    MovingEffectTask *wind;
    MovingEffectTask *rock;
    s32 height;
    s32 radius;
    s32 reach;
    s32 narrow;
    s32 light;
    s32 frame;
    s32 part;
    s32 angle;
    s32 distance;
    s32 i;

    wind = &drawTasks[currentDrawTask];
    if (!wind->frame && !battle_paused) {
        PrepareFinishingTouchWind();
    }
    if (wind->frame < 10) {
        light = wind->frame * 128 / 10;
    } else if (wind->frame >= 54) {
        light = 128 - (wind->frame - 54) * 128 / 12;
    } else {
        light = 128;
    }
    if (!battle_paused) {
        frame = wind->frame;
        if (frame < 17) {
            part = (frame << 12) / 17;
            height = (part * 790 >> 12) + 10;
            radius = (part * 500 >> 12) + 600;
            reach = (part * 200 >> 12) + 50;
            narrow = 0xE00;
        } else {
            frame -= 17;
            if (frame < 10) {
                wind->place.vx += wind->step.vx;
                wind->place.vz += wind->step.vz;
                wind->step.vx -= wind->step.vx >> 3;
                wind->step.vz -= wind->step.vz >> 3;
                part = (frame << 12) / 10;
                height = (part * 1800 >> 12) + 800;
                radius = (part * 1000 >> 12) + 1100;
                reach = (part * 250 >> 12) + 250;
                narrow = (part * -0x500 >> 12) + 0xE00;
            } else {
                frame -= 10;
                if (frame < 22) {
                    part = (frame << 12) / 22;
                    height = (part * 6400 >> 12) + 2600;
                    radius = (part * 2000 >> 12) + 2100;
                    reach = (part * 1200 >> 12) + 500;
                    narrow = (part * -0x3E0 >> 12) + 0x900;
                } else {
                    frame -= 22;
                    if (frame < 17) {
                        part = (frame << 12) / 17;
                        height = (part * -4000 >> 12) + 9000;
                        radius = (part * -2300 >> 12) + 4100;
                        reach = (part * -800 >> 12) + 1700;
                        narrow = (part * 0x400 >> 12) + 0x520;
                    } else {
                        wind->state = -1;
                        return;
                    }
                }
            }
        }
        ShapeFinishingTouchWind(height, radius, reach, narrow);
    }
    finishing_touch_wind_matrix.t[0] = wind->place.vx;
    finishing_touch_wind_matrix.t[2] = wind->place.vz;
    CompMatrix(&battle_camera_matrix, &finishing_touch_wind_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DrawFinishingTouchWind(wind->frame * 128, light);
    finishing_touch_wind_place = wind->place;
    finishing_touch_wind_place.pad = radius;
    if (!battle_paused) {
        if (wind->frame >= 32 && wind->frame <= 54) {
            for (i = 0; i < 3; i++) {
                if (drawTaskCount > 50) {
                    break;
                }
                rock = &drawTasks[StartDrawTask(UpdateFinishingTouchRock)];
                angle = rand() % 0x1000;
                distance = (radius >> 1) + rand() % (radius >> 1);  /* worked out but not used */
                rock->place.vx = wind->place.vx + (rcos(angle) * radius >> 12);
                rock->place.vy = wind->place.vy;
                rock->place.vz = wind->place.vz - (rsin(angle) * radius >> 12);
                rock->step.vy = -(rand() % 108 + 38);
                rock->valueC = rock->valueD = 0;
                rock->stepC = rand() % 230 + 64;
                rock->stepD = rand() % 180 + 48;
                rock->target = rand() % 0x580 + 0x260;
                rock->otherActor = rock->target % 3;
            }
        }
        wind->frame++;
    }
}
