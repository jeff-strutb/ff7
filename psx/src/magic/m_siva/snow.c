/* Shiva: the snow that drifts through the scene, and what pushes it. */
#include "shiva.h"

/* SnowForce.kind */
#define NO_FORCE 0
#define PUSH_AWAY 1
#define PULL 2
#define WIND 3
#define SWIRL 4

#define FARTHEST_SNOW 20000

/* Two packets with their colours by the byte and their points as words. */
typedef struct {
    u32 tag;                    /* 00 */
    u8 r0, g0, b0, code;        /* 04 */
    u32 point0, point1, point2, point3;     /* 08 */
} PsxSnowDot;

typedef struct {
    u32 tag;                    /* 00 */
    u8 r0, g0, b0, code;        /* 04 */
    u32 point0;                 /* 08 */
    u8 r1, g1, b1, pad;         /* 0C */
    u32 point1;                 /* 10 */
} PsxSnowLine;

/*
 * @routine m_siva 801B1B5C PushShivaSnowflake
 * WHAT IT DOES: Pushes one flake of snow by all the forces of the moment.
 * HOW: Goes through the list of forces; a bit of the flake says for each whether it counts. The kinds are a blow that pushes away from a place and
 *      only in front of it, weaker with the distance; a pull to a place; a wind; and a swirl round an axis through a place.
 * Entry: the flake. Exit: its step.
 */
void PushShivaSnowflake(Snowflake *flake)
{
    SVECTOR *unit;
    VECTOR *way;
    VECTOR *axis;
    s32 length;
    s32 push;
    s32 i;

    unit = (SVECTOR *)FAST_RAM;
    way = (VECTOR *)(unit + 1);
    axis = way + 1;
    for (i = 0; shiva_snow_forces[i].kind != -1; i++) {
        if (flake->forces & 1 << i) {
            switch (shiva_snow_forces[i].kind) {
            case NO_FORCE:
                break;
            case PUSH_AWAY:
                way->vx = flake->place.vx - shiva_snow_forces[i].place.vx;
                way->vy = flake->place.vy - shiva_snow_forces[i].place.vy;
                way->vz = flake->place.vz - shiva_snow_forces[i].place.vz;
                while (abs(way->vx) > 0x7FFF || abs(way->vy) > 0x7FFF || abs(way->vz) > 0x7FFF) {
                    way->vx /= 2;
                    way->vy /= 2;
                    way->vz /= 2;
                }
                length = VectorNormalS(way, unit);
                if (length > 0) {
                    push = unit->vx * shiva_snow_forces[i].force.vx + unit->vy * shiva_snow_forces[i].force.vy + unit->vz * shiva_snow_forces[i].force.vz;
                    if (push > 0) {
                        push = (push >> 8) / SquareRoot0(length);
                        flake->step.vx += (shiva_snow_forces[i].force.vx + unit->vx) * push >> 10;
                        flake->step.vy += (shiva_snow_forces[i].force.vy + unit->vy) * push >> 10;
                        flake->step.vz += (shiva_snow_forces[i].force.vz + unit->vz) * push >> 10;
                    }
                }
                break;
            case PULL:
                way->vx = shiva_snow_forces[i].place.vx - flake->place.vx;
                way->vy = shiva_snow_forces[i].place.vy - flake->place.vy;
                way->vz = shiva_snow_forces[i].place.vz - flake->place.vz;
                VectorNormalS(way, unit);
                flake->step.vx += unit->vx * shiva_snow_forces[i].force.vx >> 12;
                flake->step.vy += unit->vy * shiva_snow_forces[i].force.vy >> 12;
                flake->step.vz += unit->vz * shiva_snow_forces[i].force.vz >> 12;
                break;
            case WIND:
                flake->step.vx += shiva_snow_forces[i].force.vx;
                flake->step.vy += shiva_snow_forces[i].force.vy;
                flake->step.vz += shiva_snow_forces[i].force.vz;
                break;
            case SWIRL:
                way->vx = shiva_snow_forces[i].place.vx - flake->place.vx;
                way->vy = shiva_snow_forces[i].place.vy - flake->place.vy;
                way->vz = shiva_snow_forces[i].place.vz - flake->place.vz;
                VectorNormal(way, way);
                axis->vx = shiva_snow_forces[i].force.vx;
                axis->vy = shiva_snow_forces[i].force.vy;
                axis->vz = shiva_snow_forces[i].force.vz;
                OuterProduct12(way, axis, way);
                flake->step.vx += way->vx >> 4;
                flake->step.vy += way->vy >> 4;
                flake->step.vz += way->vz >> 4;
                break;
            }
        }
    }
}

/*
 * @routine m_siva 801B2078 DrawShivaWhiteDot
 * WHAT IT DOES: Draws a white dot, half clear, two pixels wide. Nothing is known to call it.
 * HOW: A flat quad whose other corners are counted from the first.
 * Entry: the place; the matrix is set already. Exit: the battle's packet pointer.
 */
void DrawShivaWhiteDot(SVECTOR *place)
{
    PsxSnowDot *dot;
    s32 cue;
    s32 flag;
    s32 depth;

    dot = battle_packet_pointer;
    depth = RotTransPers(place, &dot->point0, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        SetPolyF4(dot);
        dot->r0 = 255;
        dot->g0 = 255;
        dot->b0 = 255;
        dot->code |= 2;
        dot->point1 = dot->point0 + 2;
        dot->point2 = dot->point0 + 0x20000;
        dot->point3 = dot->point0 + 0x20002;
        AddPrim(&battle_frame->depths[depth >> 2], dot++);
    }
    battle_packet_pointer = dot;
}

/*
 * @routine m_siva 801B2150 DrawShivaLine
 * WHAT IT DOES: Draws a line, half clear, from white to grey. Nothing is known to call it.
 * HOW: The first place is brought to the screen twice, as the library takes three.
 * Entry: the two places; the matrix is set already. Exit: the battle's packet pointer.
 */
void DrawShivaLine(SVECTOR *from, SVECTOR *to)
{
    PsxSnowLine *line;
    s32 cue;
    s32 flag;
    s32 depth;

    line = battle_packet_pointer;
    depth = RotTransPers3(from, from, to, &line->point0, &line->point0, &line->point1, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        SetLineG2(line);
        line->r0 = 255;
        line->g0 = 255;
        line->b0 = 255;
        line->r1 = 128;
        line->g1 = 128;
        line->b1 = 128;
        line->code |= 2;
        AddPrim(&battle_frame->depths[depth >> 2], line++);
    }
    battle_packet_pointer = line;
}

/*
 * @routine m_siva 801B2224 DrawShivaSnow
 * WHAT IT DOES: Moves and draws all the snow of one frame.
 * HOW: Each flake is pushed, drawn by its own routine where it will be, and moved there. Its step loses a quarter in each frame. A flake goes when
 *      its frames are used up, when it is too far away or when it reaches the ground.
 * Entry: nothing. Exit: how many flakes there were.
 */
s32 DrawShivaSnow(void)
{
    SVECTOR *next;
    s32 count;
    s32 i;

    count = 0;
    next = (SVECTOR *)FAST_RAM;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < SNOWFLAKES; i++) {
        if (shiva_snowflakes[i].framesLeft) {
            if (!battle_paused) {
                PushShivaSnowflake(&shiva_snowflakes[i]);
            }
            next->vx = shiva_snowflakes[i].place.vx + shiva_snowflakes[i].step.vx;
            next->vy = shiva_snowflakes[i].place.vy + shiva_snowflakes[i].step.vy;
            next->vz = shiva_snowflakes[i].place.vz + shiva_snowflakes[i].step.vz;
            shiva_snowflakes[i].draw(next, &shiva_snowflakes[i].place, shiva_snowflakes[i].framesLeft);
            if (!battle_paused) {
                shiva_snowflakes[i].place = *next;
                shiva_snowflakes[i].step.vx -= shiva_snowflakes[i].step.vx >> 2;
                shiva_snowflakes[i].step.vy -= shiva_snowflakes[i].step.vy >> 2;
                shiva_snowflakes[i].step.vz -= shiva_snowflakes[i].step.vz >> 2;
                shiva_snowflakes[i].framesLeft--;
                if (shiva_snowflakes[i].place.vx > FARTHEST_SNOW || shiva_snowflakes[i].place.vx < -FARTHEST_SNOW ||
                    shiva_snowflakes[i].place.vz > FARTHEST_SNOW || shiva_snowflakes[i].place.vz < -FARTHEST_SNOW ||
                    shiva_snowflakes[i].place.vy > 0) {
                    shiva_snowflakes[i].framesLeft = 0;
                }
            }
            count++;
        }
    }
    return count;
}

/*
 * @routine m_siva 801B249C ClearShivaSnow
 * WHAT IT DOES: Takes all the snow away.
 * HOW: A flake without frames is a free place.
 * Entry: nothing. Exit: nothing.
 */
void ClearShivaSnow(void)
{
    s32 i;

    for (i = 0; i < SNOWFLAKES; i++) {
        shiva_snowflakes[i].framesLeft = 0;
    }
}

/*
 * @routine m_siva 801B24C0 AddShivaSnowflake
 * WHAT IT DOES: Adds one flake of snow.
 * HOW: It takes the first free place in the list. All forces count for it.
 * Entry: its place, its step, how many frames it stays. Exit: the flake, or 0 when the list is full.
 */
Snowflake *AddShivaSnowflake(SVECTOR *place, SVECTOR *step, s16 frames)
{
    s32 i;

    for (i = 0; i < SNOWFLAKES; i++) {
        if (!shiva_snowflakes[i].framesLeft) {
            shiva_snowflakes[i].place = *place;
            shiva_snowflakes[i].step = *step;
            shiva_snowflakes[i].forces = -1;
            shiva_snowflakes[i].framesLeft = frames;
            return &shiva_snowflakes[i];
        }
    }
    return 0;
}

/*
 * @routine m_siva 801B257C AddShivaSnowForce
 * WHAT IT DOES: Puts a new force into the first free place of the list in use. Nothing is known to call it.
 * HOW: Looks at five places; one of the kind 0 is free.
 * Entry: the kind. Exit: the force, or 0 when no place is free.
 */
SnowForce *AddShivaSnowForce(s32 kind)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (!shiva_snow_forces[i].kind) {
            shiva_snow_forces[i].kind = kind;
            shiva_snow_forces[i].alwaysZero = 0;
            return &shiva_snow_forces[i];
        }
    }
    return 0;
}
