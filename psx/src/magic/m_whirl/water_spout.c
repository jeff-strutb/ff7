/* The water spout of Tornade Wave and Dragon Dance: the drops and streaks that whirl around the target. */
#include "../effect.h"

#define POINTS 8                        /* a power of two */
#define STEPS_A_FRAME 3
#define DROP_TAIL 5
#define STREAK_TAIL 8
#define LAST_AGE 50
#define NEAREST 400
#define STREAK_COLOUR 0x3A000000        /* black, and the code of a clear four cornered face with its own colours */

/* A drop or a streak, with its last points behind it. */
typedef struct {
    s16 state;                  /* 00: 0 in use, -1 free */
    s16 age;                    /* 02 */
    s16 radius;                 /* 04 */
    s16 height;                 /* 06: negative is up */
    s16 angle;                  /* 08 */
    s16 pointIndex;             /* 0A: which point is written next */
    SVECTOR points[POINTS];     /* 0C */
} WhirlingWater;

/* What a flat sprite is drawn with. */
typedef struct {
    s16 x, y;                   /* 00: of its corner */
    u8 u, v, w, h;              /* 04 */
    u8 r, g, b, code;           /* 08 */
    s16 page;                   /* 0C */
    s16 palette;                /* 0E */
} FlatSpriteRequest;

extern MATRIX battle_camera_matrix;

extern FlatSpriteRequest water_spout_drop_request;
extern SVECTOR water_spout_centre;
extern s32 water_spout_brightness;
extern void *water_spout_packet_pointer;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern void *DrawEffectSprite(FlatSpriteRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_whirl 801B0098 RunWaterSpoutDrop
 * WHAT IT DOES: Moves one drop around the target and draws it with its tail.
 * HOW: Three steps are made each frame. In each step the angle grows faster the closer the drop is to the middle, it rises faster the closer it is,
 *      and it comes 100 units closer less a sixteenth of its height; high up it goes slowly outward again. It never comes closer than 400 units. The
 *      last eight points are kept in a ring. Up to four of them are drawn as squares that face the camera, the later ones brighter, all dimmed by the
 *      brightness of the attack. The drop is freed after 50 frames.
 * Entry: the drop. Exit: the packet pointer moves on. Uses the fast RAM.
 */
void RunWaterSpoutDrop(WhirlingWater *drop)
{
    SVECTOR *place;
    SVECTOR *turn;
    MATRIX *matrix;
    s32 i;
    s32 count;
    s32 index;

    place = (SVECTOR *)0x1F800000;
    turn = (SVECTOR *)0x1F800008;
    matrix = (MATRIX *)0x1F800010;
    if (!battle_paused) {
        for (i = 0; i < STEPS_A_FRAME; i++) {
            drop->angle += 0x25000 / drop->radius;
            drop->height -= 15000 / (drop->radius - 300);
            drop->radius -= (drop->height >> 3 > -110 ? drop->height >> 4 : -110) + 100;
            if (drop->radius < NEAREST) {
                drop->radius = NEAREST;
            }
            place->vx = drop->radius;
            place->vy = drop->height;
            place->vz = 0;
            turn->vx = 0;
            turn->vz = 0;
            turn->vy = drop->angle;
            RotMatrixYXZ(turn, matrix);
            ApplyMatrixSV(matrix, place, place);
            drop->points[drop->pointIndex].vx = place->vx + water_spout_centre.vx;
            drop->points[drop->pointIndex].vy = place->vy;
            drop->points[drop->pointIndex].vz = place->vz + water_spout_centre.vz;
            drop->pointIndex = (drop->pointIndex + 1) & (POINTS - 1);
        }
    }
    count = drop->age;
    if (count > DROP_TAIL) {
        count = DROP_TAIL;
    }
    index = (drop->pointIndex - count) & (POINTS - 1);
    for (i = 1; i < count; i++) {
        PlaceScaledBillboard(&drop->points[index], 0x1000, 0);
        water_spout_drop_request.r = water_spout_drop_request.g = water_spout_drop_request.b = (u32)(i * 128 / DROP_TAIL * water_spout_brightness) >> 12;
        water_spout_packet_pointer = DrawEffectSprite(&water_spout_drop_request, battle_frame->depths, 12, water_spout_packet_pointer);
        index = (index + 1) & (POINTS - 1);
    }
    if (!battle_paused) {
        if (++drop->age > LAST_AGE) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_whirl 801B0398 RunWaterSpoutStreak
 * WHAT IT DOES: Moves one streak around the target and draws it as a band.
 * HOW: It moves in the same way as a drop. Up to seven faces join its last points, each 50 units high. The band is black at its end, gets lighter
 *      along its length and is black again at its head. The streak is freed after 50 frames.
 * Entry: the streak. Exit: the packet pointer moves on. Uses the fast RAM.
 */
void RunWaterSpoutStreak(WhirlingWater *streak)
{
    SVECTOR *place;
    SVECTOR *turn;
    SVECTOR *top;
    SVECTOR *bottom;
    SVECTOR *nextTop;
    SVECTOR *nextBottom;
    MATRIX *matrix;
    s32 cue;
    s32 flag;
    s32 i;
    s32 count;
    s32 index;
    s32 next;
    s32 depth;
    s32 shade;
    u32 colour;
    POLY_G4 *quad;

    colour = STREAK_COLOUR;
    place = (SVECTOR *)0x1F800000;
    turn = (SVECTOR *)0x1F800008;
    top = (SVECTOR *)0x1F800010;
    bottom = (SVECTOR *)0x1F800018;
    nextTop = (SVECTOR *)0x1F800020;
    nextBottom = (SVECTOR *)0x1F800028;
    matrix = (MATRIX *)0x1F800030;
    if (!battle_paused) {
        for (i = 0; i < STEPS_A_FRAME; i++) {
            streak->angle += 0x25000 / streak->radius;
            streak->height -= 15000 / (streak->radius - 300);
            streak->radius -= (streak->height >> 3 > -110 ? streak->height >> 4 : -110) + 100;
            if (streak->radius < NEAREST) {
                streak->radius = NEAREST;
            }
            place->vx = streak->radius;
            place->vy = streak->height;
            place->vz = 0;
            turn->vx = 0;
            turn->vz = 0;
            turn->vy = streak->angle;
            RotMatrixYXZ(turn, matrix);
            ApplyMatrixSV(matrix, place, place);
            streak->points[streak->pointIndex].vx = place->vx + water_spout_centre.vx;
            streak->points[streak->pointIndex].vy = place->vy;
            streak->points[streak->pointIndex].vz = place->vz + water_spout_centre.vz;
            streak->pointIndex = (streak->pointIndex + 1) & (POINTS - 1);
        }
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    count = streak->age;
    if (count > STREAK_TAIL) {
        count = STREAK_TAIL;
    }
    index = (streak->pointIndex - count) & (POINTS - 1);
    for (i = 1; i < count; i++) {
        top->vx = bottom->vx = streak->points[index].vx;
        top->vy = streak->points[index].vy - 25;
        bottom->vy = streak->points[index].vy + 25;
        top->vz = bottom->vz = streak->points[index].vz;
        next = (index + 1) & (POINTS - 1);
        nextTop->vx = nextBottom->vx = streak->points[next].vx;
        nextTop->vy = streak->points[next].vy - 25;
        nextBottom->vy = streak->points[next].vy + 25;
        nextTop->vz = nextBottom->vz = streak->points[next].vz;
        quad = water_spout_packet_pointer;
        depth = RotAverage4(top, bottom, nextTop, nextBottom, &quad->x0, &quad->x1, &quad->x2, &quad->x3, &cue, &flag);
        if (!(flag & TOO_FAR_OUT)) {
            quad->tag = 0x08000000;
            setColour1(quad, colour);
            setColour0(quad, colour);
            if (i == count - 1) {
                colour = STREAK_COLOUR;
            } else {
                shade = water_spout_brightness * 16 >> 12;
                colour += shade << 16 | shade << 8 | shade;
            }
            setColour3(quad, colour);
            setColour2(quad, colour);
            AddPrim(&battle_frame->depths[depth >> 2], quad);
            water_spout_packet_pointer = quad + 1;
        }
        index = next;
    }
    if (!battle_paused) {
        if (++streak->age > LAST_AGE) {
            streak->state = -1;
        }
    }
}
