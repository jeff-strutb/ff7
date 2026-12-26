/* How the field's models walk: directions, the triangles of the ground, and what stops them. */
#include "ff7.h"
#include "field_models.h"

/* Fast RAM while a model walks. The first part belongs to the search for the triangle. */
typedef struct {
    VECTOR edges[3];
    VECTOR point;               /* 0x30 */
} TriangleWork;

typedef struct {
    VECTOR edge;                /* 0x40  the way along what is in front */
    VECTOR edge_plus;           /* 0x50  the same, 32 steps to one side */
    VECTOR normal;              /* 0x60  the slope; also the way along what is on the other side */
    VECTOR next;                /* 0x70  where the step ends */
    VECTOR ahead;               /* 0x80  the point tested */
    VECTOR reach;               /* 0x90  from the step's end to that point */
} WalkWork;

#define TRIANGLE_WORK ((TriangleWork *)0x1F800000)
#define WALK_WORK ((WalkWork *)0x1F800040)

extern SinCos sine_table[];
extern s16 arctangent_table[];
extern FieldModel field_models[];
extern FieldState field_state;
extern SVECTOR *ground_corners;
extern s16 *ground_neighbours;
extern u16 blocked_triangle;
extern s16 blocked_side;
extern s16 player_model;
extern u8 playerSlideOff;
extern WatchLine watch_lines[];
extern FieldLines *field_lines;
extern s32 buttons_held;
extern ModelEntry *model_entries;
extern ModelSet *model_set;

s32 SquareRoot0(s32 square);
s32 SquareRoot12(s32 square);
void VectorNormal(VECTOR *from, VECTOR *to);
void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *to);
u8 TouchFieldLines(FieldModel *model, WatchLine *line, VECTOR *next);
void TouchFieldExits(FieldModel *model, Gateway *line, VECTOR *next);
void TouchBackgroundTriggers(FieldModel *model, LayerLine *line, VECTOR *next);
void TriangleSide(VECTOR *way, SVECTOR *end, SVECTOR *start);
s32 TriangleHeight(VECTOR *edge, VECTOR *other, VECTOR *point, SVECTOR *corner);
s32 TouchesOtherFieldModel(s16 who, VECTOR *point);

/*
 * @routine field 800A8600 FieldSine
 * WHAT IT DOES: Gives the sine of an angle.
 * HOW: Reads the table of 256 pairs.
 * Entry: the angle, 256 to the turn. Exit: the sine, 4096 is one.
 */
s16 FieldSine(u8 angle)
{
    return sine_table[angle].sin;
}

/*
 * @routine field 800A8620 FieldCosine
 * WHAT IT DOES: Gives the cosine of an angle.
 * HOW: Reads the table of 256 pairs.
 * Entry: the angle, 256 to the turn. Exit: the cosine, 4096 is one.
 */
s16 FieldCosine(u8 angle)
{
    return sine_table[angle].cos;
}

/*
 * @routine field 800A8640 GetFieldDirection
 * WHAT IT DOES: Gives the direction from one point to another, and how far apart they are.
 * HOW: Divides both sides by the distance, which gives 128 steps, and looks the shorter side up in a table of
 *      angles; the signs say which eighth of the circle it is. Points in one place divide by zero.
 * Entry: the two points, where the distance goes. Exit: the direction, 256 to the turn.
 */
u8 GetFieldDirection(VECTOR *from, VECTOR *to, s32 *distance)
{
    s32 dx, dy;
    u8 angle;

    dx = to->vx - from->vx;
    dy = to->vy - from->vy;
    *distance = dx * dx + dy * dy;
    *distance = SquareRoot0(*distance);
    dx = (dx << 12) / *distance / 32;
    dy = (dy << 12) / *distance / 32;
    if (dx * dx > dy * dy) {
        if (dx > 0) {
            if (dy > 0) {
                angle = arctangent_table[dy];
            } else {
                angle = 256 - arctangent_table[-dy];
            }
        } else if (dy > 0) {
            angle = 128 - arctangent_table[dy];
        } else {
            angle = arctangent_table[-dy] + 128;
        }
    } else if (dy > 0) {
        if (dx > 0) {
            angle = 64 - arctangent_table[dx];
        } else {
            angle = 128 - (64 - arctangent_table[-dx]);
        }
    } else if (dx > 0) {
        angle = 256 - (64 - arctangent_table[dx]);
    } else {
        angle = 64 - arctangent_table[-dx] + 128;
    }
    return angle - 192;
}

/*
 * @routine field 800A8858 AimFieldModelAtGoal
 * WHAT IT DOES: Turns a model toward the place a script sends it to, and says when it is there.
 * HOW: Compares squares of distances. Within one step it is put on the place itself.
 * Entry: the model, how much further off than its radius it may stop (0: go to the place).
 * Exit: 1 while it still has to walk, 0 when it has arrived.
 */
s32 AimFieldModelAtGoal(FieldModel *model, s16 reach)
{
    VECTOR from, to;
    s32 distance;
    s32 dx, dy, limit;

    from.vx = model->x >> 12;
    from.vy = model->y >> 12;
    to.vx = model->goal_x >> 12;
    to.vy = model->goal_y >> 12;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    distance = dx * dx + dy * dy;
    limit = (model->radius + reach) * (model->radius + reach) + 0x1000;
    if (reach != 0 && distance <= limit) {
        return 0;
    }
    limit = model->speed * model->speed >> 16;
    if (distance < limit || distance < 4) {
        model->x = model->goal_x;
        model->y = model->goal_y;
        return 0;
    }
    model->direction = GetFieldDirection(&from, &to, &distance) - model->turn_from;
    return 1;
}

/*
 * @routine field 800A8968 FollowWalkmeshToPoint
 * WHAT IT DOES: Finds the triangle of the ground a point lies on, going from triangle to triangle.
 * HOW: Tests the point against the three edges. Where it lies outside, it goes on in the neighbour there; no
 *      neighbour, or one that is locked, is a wall. Then the edge and its number are kept.
 * Entry: the triangle to start from, which is changed; the point, 20.12, which gets its height; the way the
 *        model goes; where the wall's direction goes.
 * Exit: 0 when there is no wall, else 8 or -8, the way to turn to slide along it.
 */
s32 FollowWalkmeshToPoint(u16 *triangle, VECTOR *point, VECTOR *way, VECTOR *wall)
{
    TriangleWork *work = TRIANGLE_WORK;
    s32 turn = 0;
    s32 side0, side1, side2;
    s16 next;

    work->point.vx = point->vx / 0x1000;
    work->point.vy = point->vy / 0x1000;
    work->point.vz = 0;
    blocked_triangle = 0xFFFF;
    while (1) {
        TriangleSide(&work->edges[0], &ground_corners[*triangle * 3 + 1], &ground_corners[*triangle * 3]);
        TriangleSide(&work->edges[1], &ground_corners[*triangle * 3 + 2], &ground_corners[*triangle * 3 + 1]);
        TriangleSide(&work->edges[2], &ground_corners[*triangle * 3], &ground_corners[*triangle * 3 + 2]);
        side0 = (work->point.vx - ground_corners[*triangle * 3].vx) * work->edges[0].vy
              - (work->point.vy - ground_corners[*triangle * 3].vy) * work->edges[0].vx;
        side1 = (work->point.vx - ground_corners[*triangle * 3 + 1].vx) * work->edges[1].vy
              - (work->point.vy - ground_corners[*triangle * 3 + 1].vy) * work->edges[1].vx;
        side2 = (work->point.vx - ground_corners[*triangle * 3 + 2].vx) * work->edges[2].vy
              - (work->point.vy - ground_corners[*triangle * 3 + 2].vy) * work->edges[2].vx;
        if (side0 >= 0 && side1 >= 0 && side2 >= 0) {
            break;
        }
        if (side0 < 0) {
            next = ground_neighbours[*triangle * 3];
            if (next >= 0 && !(field_state.triangle_locks[next >> 3] >> (next % 8) & 1)) {
                *triangle = next;
            } else {
                wall->vx = work->edges[0].vx;
                wall->vy = work->edges[0].vy;
                wall->vz = work->edges[0].vz;
                if (work->edges[0].vx * way->vx + work->edges[0].vy * way->vy >= 0) {
                    turn = 8;
                } else {
                    turn = -8;
                }
                blocked_triangle = *triangle;
                blocked_side = 0;
                break;
            }
        } else if (side1 < 0) {
            next = ground_neighbours[*triangle * 3 + 1];
            if (next >= 0 && !(field_state.triangle_locks[next >> 3] >> (next % 8) & 1)) {
                *triangle = next;
            } else {
                wall->vx = work->edges[1].vx;
                wall->vy = work->edges[1].vy;
                wall->vz = work->edges[1].vz;
                if (work->edges[1].vx * way->vx + work->edges[1].vy * way->vy >= 0) {
                    turn = 8;
                } else {
                    turn = -8;
                }
                blocked_triangle = *triangle;
                blocked_side = 1;
                break;
            }
        } else if (side2 < 0) {
            next = ground_neighbours[*triangle * 3 + 2];
            if (next >= 0 && !(field_state.triangle_locks[next >> 3] >> (next % 8) & 1)) {
                *triangle = next;
            } else {
                wall->vx = work->edges[2].vx;
                wall->vy = work->edges[2].vy;
                wall->vz = work->edges[2].vz;
                if (work->edges[2].vx * way->vx + work->edges[2].vy * way->vy >= 0) {
                    turn = 8;
                } else {
                    turn = -8;
                }
                blocked_triangle = *triangle;
                blocked_side = 2;
                break;
            }
        }
    }
    point->vz = TriangleHeight(&work->edges[0], &work->edges[1], &work->point, &ground_corners[*triangle * 3]);
    return turn;
}

/*
 * @routine field 800A8DF4 TriangleSide
 * WHAT IT DOES: Gives the way from one corner of a triangle to another.
 * HOW: Subtracts part by part.
 * Entry: where the result goes, the end, the start. Exit: nothing.
 */
void TriangleSide(VECTOR *way, SVECTOR *end, SVECTOR *start)
{
    way->vx = end->vx - start->vx;
    way->vy = end->vy - start->vy;
    way->vz = end->vz - start->vz;
}

/*
 * @routine field 800A8E34 TriangleHeight
 * WHAT IT DOES: Gives the height of a triangle under a point.
 * HOW: The product of two edges is upright on the triangle; the plane through its first corner gives the height.
 *      The first edge is overwritten with that corner.
 * Entry: two edges, the point, the first corner. Exit: the height.
 */
s32 TriangleHeight(VECTOR *edge, VECTOR *other, VECTOR *point, SVECTOR *corner)
{
    VECTOR up;

    up.vx = -edge->vy * other->vz + other->vy * edge->vz;
    up.vy = -edge->vz * other->vx + edge->vx * other->vz;
    up.vz = -edge->vx * other->vy + other->vx * edge->vy;
    edge->vx = corner->vx;
    edge->vy = corner->vy;
    edge->vz = corner->vz;
    return (up.vx * edge->vx + up.vy * edge->vy + up.vz * edge->vz - up.vx * point->vx - up.vy * point->vy) / up.vz;
}

/*
 * @routine field 800A8F88 StepFieldModel
 * WHAT IT DOES: Moves one model a step the way it faces, unless something is in the way.
 * HOW: Takes the slope of the triangle it stands on, so that a step on a slope is shorter, and tries the step
 *      straight on and 32 steps of angle to both sides. When only one side is blocked it turns the model by 8
 *      and tries again, up to 16 times, twice for the player while playerSlideOff is 1. For the player it also
 *      tests the lines, the gateways and the lines that switch layers.
 * Entry: the model's number. Exit: 1 when it moved, else 0; the model's place and direction are changed.
 */
s32 StepFieldModel(s16 who)
{
    WalkWork *work = WALK_WORK;
    u16 triangle;
    u32 tries;
    s32 front, plus, minus, hit_plus, wall, hit, hit_minus;
    s32 slope_x, slope_y;

    triangle = field_models[who].triangle;
    work->edge.vx = ground_corners[triangle * 3 + 1].vx - ground_corners[triangle * 3].vx;
    work->edge.vy = ground_corners[triangle * 3 + 1].vy - ground_corners[triangle * 3].vy;
    work->edge.vz = ground_corners[triangle * 3 + 1].vz - ground_corners[triangle * 3].vz;
    work->edge_plus.vx = ground_corners[triangle * 3 + 2].vx - ground_corners[triangle * 3 + 1].vx;
    work->edge_plus.vy = ground_corners[triangle * 3 + 2].vy - ground_corners[triangle * 3 + 1].vy;
    work->edge_plus.vz = ground_corners[triangle * 3 + 2].vz - ground_corners[triangle * 3 + 1].vz;
    OuterProduct0(&work->edge, &work->edge_plus, &work->normal);
    work->normal.vx /= 256;
    work->normal.vy /= 256;
    work->normal.vz /= 256;
    VectorNormal(&work->normal, &work->normal);
    work->normal.vx = (work->normal.vz << 12)
                    / SquareRoot12(work->normal.vx * work->normal.vx / 0x1000 + work->normal.vz * work->normal.vz / 0x1000);
    work->normal.vy = (work->normal.vz << 12)
                    / SquareRoot12(work->normal.vy * work->normal.vy / 0x1000 + work->normal.vz * work->normal.vz / 0x1000);
    if (work->normal.vx > 0x1000) {
        work->normal.vx = 0x1000;
    }
    if (work->normal.vx < -0x1000) {
        work->normal.vx = -0x1000;
    }
    if (work->normal.vy > 0x1000) {
        work->normal.vy = 0x1000;
    }
    if (work->normal.vy < -0x1000) {
        work->normal.vy = -0x1000;
    }
    if (work->normal.vz > 0x1000) {
        work->normal.vz = 0x1000;
    }
    if (work->normal.vz < -0x1000) {
        work->normal.vz = -0x1000;
    }
    slope_x = work->normal.vx;
    if (slope_x < 0) {
        slope_x = -slope_x;
    }
    slope_y = work->normal.vy;
    if (slope_y < 0) {
        slope_y = -slope_y;
    }
    tries = 0;
    while (1) {
        tries++;
        if (who == player_model && playerSlideOff == 1) {
            if (tries > 2) {
                playerSlideOff = 0;
                break;
            }
        } else if (tries > 16) {
            break;
        }
        work->next.vx = FieldSine(field_models[who].direction) * slope_x / 0x1000;
        work->next.vy = -(FieldCosine(field_models[who].direction) * slope_y) / 0x1000;
        work->next.vx = field_models[who].speed * work->next.vx / 256;
        work->next.vy = field_models[who].speed * work->next.vy / 256;
        work->next.vx = field_models[who].x + work->next.vx;
        work->next.vy = field_models[who].y + work->next.vy;
        work->next.vz = field_models[who].z;

        work->reach.vx = FieldSine(field_models[who].direction + 32) * field_models[who].radius;
        work->reach.vy = -FieldCosine(field_models[who].direction + 32) * field_models[who].radius;
        work->ahead.vx = work->next.vx + work->reach.vx;
        work->ahead.vy = work->next.vy + work->reach.vy;
        work->ahead.vz = work->next.vz;
        plus = FollowWalkmeshToPoint(&triangle, &work->ahead, &work->reach, &work->edge_plus);
        if (TouchesOtherFieldModel(who, &work->ahead)) {
            hit_plus = 1;
        } else {
            hit_plus = 0;
        }

        triangle = field_models[who].triangle;
        work->reach.vx = FieldSine(field_models[who].direction - 32) * field_models[who].radius;
        work->reach.vy = -FieldCosine(field_models[who].direction - 32) * field_models[who].radius;
        work->ahead.vx = work->next.vx + work->reach.vx;
        work->ahead.vy = work->next.vy + work->reach.vy;
        work->ahead.vz = work->next.vz;
        minus = FollowWalkmeshToPoint(&triangle, &work->ahead, &work->reach, &work->normal);
        if (TouchesOtherFieldModel(who, &work->ahead)) {
            hit_minus = 1;
        } else {
            hit_minus = 0;
        }

        triangle = field_models[who].triangle;
        work->reach.vx = FieldSine(field_models[who].direction) * field_models[who].radius;
        work->reach.vy = -FieldCosine(field_models[who].direction) * field_models[who].radius;
        work->ahead.vx = work->next.vx + work->reach.vx;
        work->ahead.vy = work->next.vy + work->reach.vy;
        work->ahead.vz = work->next.vz;
        front = FollowWalkmeshToPoint(&triangle, &work->ahead, &work->reach, &work->edge);
        if (TouchesOtherFieldModel(who, &work->ahead) && front == 0) {
            hit = 8;
        } else {
            hit = 0;
        }

        if (front == 0 && plus == 0 && minus == 0 && hit == 0 && hit_plus == 0 && hit_minus == 0) {
            break;
        }
        if (who == player_model && field_state.player_locked == 0) {
            if (hit != 0 || hit_plus != 0 || hit_minus != 0) {
                break;
            }
        } else if (front != 0 && plus == 0 && minus == 0) {
            field_models[who].direction -= front;
        } else if (hit != 0 && hit_plus == 0 && hit_minus == 0) {
            field_models[who].direction -= hit;
        }
        if (plus != 0 && minus != 0) {
            break;
        }
        if (plus != 0 || hit_plus != 0) {
            field_models[who].direction -= 8;
        } else if (minus != 0 || hit_minus != 0) {
            field_models[who].direction += 8;
        }
    }
    wall = FollowWalkmeshToPoint(&field_models[who].triangle, &work->next, &work->reach, &work->edge);
    if (who == player_model && field_state.player_locked == 0) {
        playerSlideOff = TouchFieldLines(&field_models[who], watch_lines, &work->next);
        if (field_state.gateways_off == 0) {
            TouchFieldExits(&field_models[who], field_lines->gateways, &work->next);
        }
        TouchBackgroundTriggers(&field_models[who], field_lines->layers, &work->next);
    }
    if (front == 0 && plus == 0 && minus == 0 && hit == 0 && hit_plus == 0 && hit_minus == 0 && wall == 0) {
        field_models[who].x = work->next.vx;
        field_models[who].y = work->next.vy;
        field_models[who].z = work->next.vz << 12;
        if (field_models[who].scripted == 0 && who == player_model) {
            field_models[who].animation_speed = 16;
            if (buttons_held & 0x40) {
                field_models[who].animation = model_set->models[model_entries[who].model].animations > field_state.run_animation
                                          ? field_state.run_animation : 0;
            } else {
                field_models[who].animation = model_set->models[model_entries[who].model].animations > field_state.walk_animation
                                          ? field_state.walk_animation : 0;
            }
        }
        return 1;
    }
    return 0;
}

/*
 * @routine field 800A9B64 TouchesOtherFieldModel
 * WHAT IT DOES: Says whether another model stands where a model wants to go.
 * HOW: Looks at every solid model within 127 of its height and compares the square of the distance with that
 *      of the half sum of both radii. The ones the player bumps into are marked.
 * Entry: the model's number, the point, 20.12 but for its height. Exit: 1 when one is in the way, else 0.
 */
s32 TouchesOtherFieldModel(s16 who, VECTOR *point)
{
    s32 hit = 0;
    s32 radius = field_models[who].radius;
    s32 height, dx, dy, near;
    s16 i;

    for (i = 0; i < field_state.model_count; i++) {
        if (i != who && field_models[i].not_solid == 0) {
            height = (field_models[i].z >> 12) - point->vz;
            if (height > -127 && height < 128) {
                near = (radius + field_models[i].radius) >> 1;
                near *= near;
                dx = (field_models[i].x - point->vx) >> 12;
                dy = (field_models[i].y - point->vy) >> 12;
                if (near > dx * dx + dy * dy) {
                    if (who == player_model) {
                        field_models[i].touched = 1;
                    }
                    hit = 1;
                }
            }
        }
    }
    return hit;
}
