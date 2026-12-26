/* The dots and streaks of light that the tornado draws in. */
#include "tornado.h"

#define STEPS_A_FRAME 3
#define DOT_TRAIL 5
#define STREAK_TRAIL 8
#define LAST_AGE 50
#define NEAREST 400
#define STREAK_COLOUR 0x3A000000        /* black, and the code of a clear four cornered face with its own colours */

/*
 * @routine m_tornado 801B0020 NewTornadoDot
 * WHAT IT DOES: Finds a free entry for a new dot.
 * HOW: Takes the first one that is free and sets its state, its age and the place in its trail to 0.
 * Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
 */
WhirlingThing *NewTornadoDot(void)
{
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        if (tornado_dots[i].state == -1) {
            tornado_dots[i].state = 0;
            tornado_dots[i].age = 0;
            tornado_dots[i].trailIndex = 0;
            return &tornado_dots[i];
        }
    }
    return NULL;
}

/*
 * @routine m_tornado 801B0098 DrawTornadoDot
 * WHAT IT DOES: Moves one dot round the tornado and draws it with its trail.
 * HOW: Three steps are made in each frame. The nearer the dot is to the middle, the faster it turns and rises. It comes nearer by 100 less a
 *      sixteenth of its height, and high up it goes slowly outwards again; it never comes nearer than 400. Its last eight places are kept in
 *      a ring. Up to four of them are drawn as sprites that face the camera, the later ones brighter, all by the brightness of the spell. One that
 *      lies behind the camera or beyond 30000 is left out. The entry is free again after 51 frames.
 * Entry: the dot. Exit: the packet pointer moves on.
 */
void DrawTornadoDot(WhirlingThing *dot)
{
    SVECTOR *place;
    SVECTOR *turn;
    MATRIX *matrix;
    MATRIX *facing;
    s32 i;
    s32 count;
    s32 index;

    place = (SVECTOR *)0x1F800000;
    turn = (SVECTOR *)0x1F800008;
    matrix = (MATRIX *)0x1F800010;
    if (!battle_paused) {
        for (i = 0; i < STEPS_A_FRAME; i++) {
            dot->angle += 0x25000 / dot->radius;
            dot->height -= 15000 / (dot->radius - 300);
            dot->radius -= (dot->height >> 3 > -110 ? dot->height >> 4 : -110) + 100;
            if (dot->radius < NEAREST) {
                dot->radius = NEAREST;
            }
            place->vx = dot->radius;
            place->vy = dot->height;
            place->vz = 0;
            turn->vx = 0;
            turn->vz = 0;
            turn->vy = dot->angle;
            RotMatrixYXZ(turn, matrix);
            ApplyMatrixSV(matrix, place, place);
            dot->trail[dot->trailIndex].vx = place->vx + tornado_centre.vx;
            dot->trail[dot->trailIndex].vy = place->vy;
            dot->trail[dot->trailIndex].vz = place->vz + tornado_centre.vz;
            dot->trailIndex = (dot->trailIndex + 1) & (TRAIL_POINTS - 1);
        }
    }
    count = dot->age;
    if (count > DOT_TRAIL) {
        count = DOT_TRAIL;
    }
    index = (dot->trailIndex - count) & (TRAIL_POINTS - 1);
    for (i = 1; i < count; i++) {
        facing = PlaceScaledBillboard(&dot->trail[index], 0x1000, 0);
        if (facing->t[2] > 0 && facing->t[2] < 30000) {
            tornado_dot_request.colour.r = tornado_dot_request.colour.g = tornado_dot_request.colour.b = (u32)(i * 128 / DOT_TRAIL * tornado_brightness) >> 12;
            DRAW_SPRITE_RECT(&tornado_dot_request, tornado_packet);
        }
        index = (index + 1) & (TRAIL_POINTS - 1);
    }
    if (!battle_paused) {
        if (++dot->age > LAST_AGE) {
            dot->state = -1;
        }
    }
}

/*
 * @routine m_tornado 801B03AC DrawTornadoStreak
 * WHAT IT DOES: Moves one streak round the tornado and draws it as a band.
 * HOW: It moves in the same way as a dot. Up to seven faces join its last places, each 50 high. The band is black at its end, gets lighter along
 *      its length and is black again at its head. The entry is free again after 51 frames.
 * Entry: the streak. Exit: the packet pointer moves on.
 */
void DrawTornadoStreak(WhirlingThing *streak)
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

    place = (SVECTOR *)0x1F800000;
    turn = (SVECTOR *)0x1F800008;
    top = (SVECTOR *)0x1F800010;
    bottom = (SVECTOR *)0x1F800018;
    nextTop = (SVECTOR *)0x1F800020;
    nextBottom = (SVECTOR *)0x1F800028;
    matrix = (MATRIX *)0x1F800030;
    colour = STREAK_COLOUR;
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
            streak->trail[streak->trailIndex].vx = place->vx + tornado_centre.vx;
            streak->trail[streak->trailIndex].vy = place->vy;
            streak->trail[streak->trailIndex].vz = place->vz + tornado_centre.vz;
            streak->trailIndex = (streak->trailIndex + 1) & (TRAIL_POINTS - 1);
        }
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    count = streak->age;
    if (count > STREAK_TRAIL) {
        count = STREAK_TRAIL;
    }
    index = (streak->trailIndex - count) & (TRAIL_POINTS - 1);
    for (i = 1; i < count; i++) {
        top->vx = bottom->vx = streak->trail[index].vx;
        top->vy = streak->trail[index].vy - 25;
        bottom->vy = streak->trail[index].vy + 25;
        top->vz = bottom->vz = streak->trail[index].vz;
        next = (index + 1) & (TRAIL_POINTS - 1);
        nextTop->vx = nextBottom->vx = streak->trail[next].vx;
        nextTop->vy = streak->trail[next].vy - 25;
        nextBottom->vy = streak->trail[next].vy + 25;
        nextTop->vz = nextBottom->vz = streak->trail[next].vz;
        quad = tornado_packet;
        depth = RotAverage4(top, bottom, nextTop, nextBottom, &quad->x0, &quad->x1, &quad->x2, &quad->x3, &cue, &flag);
        if (!(flag & TOO_FAR_OUT)) {
            quad->tag = 0x08000000;
            setColour1(quad, colour);
            setColour0(quad, colour);
            if (i == count - 1) {
                colour = STREAK_COLOUR;
            } else {
                shade = tornado_brightness * 16 >> 12;
                colour += shade << 16 | shade << 8 | shade;
            }
            setColour3(quad, colour);
            setColour2(quad, colour);
            AddPrim(&battle_frame->depths[depth >> 2], quad);
            tornado_packet = quad + 1;
        }
        index = next;
    }
    if (!battle_paused) {
        if (++streak->age > LAST_AGE) {
            streak->state = -1;
        }
    }
}

/*
 * @routine m_tornado 801B07E0 NewTornadoStreak
 * WHAT IT DOES: Finds a free entry for a new streak.
 * HOW: Takes the first one that is free and sets its state, its age and the place in its trail to 0.
 * Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
 */
WhirlingThing *NewTornadoStreak(void)
{
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        if (tornado_streaks[i].state == -1) {
            tornado_streaks[i].state = 0;
            tornado_streaks[i].age = 0;
            tornado_streaks[i].trailIndex = 0;
            return &tornado_streaks[i];
        }
    }
    return NULL;
}

/*
 * @routine m_tornado 801B0858 RunTornadoDots
 * WHAT IT DOES: Runs all the dots.
 * HOW: Moves and draws each one in use. With 1 in its state the task ends when no dot is left.
 * Entry: nothing. Exit: nothing.
 */
void RunTornadoDots(void)
{
    ShownEffectTask *task;
    s32 used;
    s32 i;

    task = RUNNING_TASK;
    used = 0;
    for (i = 0; i < MOST_WHIRLING; i++) {
        if (tornado_dots[i].state != -1) {
            DrawTornadoDot(&tornado_dots[i]);
            used++;
        }
    }
    if (task->state == 1 && !used) {
        task->state = -1;
    }
}

/*
 * @routine m_tornado 801B0924 RunTornadoStreaks
 * WHAT IT DOES: Runs all the streaks, and counts the frames.
 * HOW: Moves and draws each one in use. With 1 in its state the task ends when no streak is left.
 * Entry: nothing. Exit: the count goes on; nothing is known to read it.
 */
void RunTornadoStreaks(void)
{
    ShownEffectTask *task;
    s32 used;
    s32 i;

    task = RUNNING_TASK;
    used = 0;
    for (i = 0; i < MOST_WHIRLING; i++) {
        if (tornado_streaks[i].state != -1) {
            DrawTornadoStreak(&tornado_streaks[i]);
            used++;
        }
    }
    if (task->state == 1 && !used) {
        task->state = -1;
    }
    if (!battle_paused) {
        tornado_streak_frames++;
    }
}
