/* The coloured trail behind a swung weapon or limb: the pieces it is made of, and the task that lays them. */
#include "battle_actions.h"

#define FLAT_CLEAR_QUAD 0x3A000000      /* the drawing command, in the byte above the colour */
#define CANNOT_BE_SHOWN 0x60000         /* a corner behind the camera or far out of the picture */

/* A line across the trail: a point on the bone and one further along it. */
typedef struct {
    SVECTOR a;                          /* 0x0 */
    SVECTOR b;                          /* 0x8 */
} TrailEdge;

/* A task that draws the trail between its edge and the next one. */
typedef struct TrailPiece {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    TrailEdge edge;                     /* 0x04 */
    s32 colour;                         /* 0x14 */
    s32 colourStep;                     /* 0x18 */
    struct TrailPiece *next;            /* 0x1C */
} TrailPiece;                           /* 0x20 bytes */

/* A task that lays the trail. */
typedef struct {
    s16 state;                          /* 0x00  0: with a rounded piece between two edges; -1 ends the task */
    s16 frame;                          /* 0x02 */
    MATRIX *bone;                       /* 0x04 */
    TrailPiece *lastPiece;              /* 0x08 */
    s32 colour;                         /* 0x0C */
    s32 colourStep;                     /* 0x10 */
    s16 length;                         /* 0x14 */
    s16 frames;                         /* 0x16 */
    s32 unk18[2];                       /* 0x18 */
} TrailTask;                            /* 0x20 bytes */

extern u8 battle_paused;
extern s32 trail_edge_turn;
extern TrailEdge trail_edges[];

/*
 * @routine battle 800D5AC0 DivideColourChannels
 * WHAT IT DOES: Divides a colour.
 * HOW: Red, green and blue each by the number, so the result is the step that takes the colour to nothing.
 * Entry: the colour, the number. Exit: the divided colour.
 */
s32 DivideColourChannels(s32 colour, s32 divisor)
{
    s32 blue;
    s32 green;
    s32 red;

    blue = (colour & 0xFF0000) / divisor;
    green = (colour & 0xFF00) / divisor;
    red = (colour & 0xFF) / divisor;
    return (blue & 0xFF0000) | (green & 0xFF00) | (red & 0xFF);
}

/*
 * @routine battle 800D5B6C DrawTrailPieceTask
 * WHAT IT DOES: A task that draws a piece of a trail and lets it fade.
 * HOW: The piece is a quad between its own edge and the next one, each in its own colour. In every picture the
 *      colour loses a step, and the first point moves an eighth of the way to the second, so the trail grows narrow.
 *      It ends when the colour is black.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void DrawTrailPieceTask(void)
{
    TrailPiece *piece;
    TrailPiece *next;
    POLY_G4 *quad;
    s32 cue;
    s32 flag;
    s32 depth;
    s32 colour;

    piece = (TrailPiece *)&drawTasks[currentDrawTask];
    next = piece->next;
    if (next != NULL) {
        quad = battle_packet_pointer;
        SetRotMatrix(&battle_camera_matrix.m);
        SetTransMatrix(&battle_camera_matrix.m);
        depth = RotAverage4(&piece->edge.a, &piece->edge.b, &next->edge.a, &next->edge.b, (s32 *)&quad->x0,
                            (s32 *)&quad->x1, (s32 *)&quad->x2, (s32 *)&quad->x3, &cue, &flag);
        if (!(flag & CANNOT_BE_SHOWN)) {
            quad->tag = 0x8000000;
            *(s32 *)&quad->r0 = *(s32 *)&quad->r1 = piece->colour;
            *(s32 *)&quad->r2 = *(s32 *)&quad->r3 = next->colour;
            AddPrim(&battle_frame->depths[depth >> 2], quad);
            battle_packet_pointer = quad + 1;
        }
    }
    if (!battle_paused) {
        if ((piece->colour & 0xFFFFFF) == 0) {
            piece->state = -1;
        }
        colour = piece->colour & 0xFFFFFF;
        colour -= piece->colourStep;
        if (colour < 0) {
            colour = 0;
        }
        piece->colour = colour | FLAT_CLEAR_QUAD;
        piece->edge.a.vx += (piece->edge.b.vx - piece->edge.a.vx) >> 3;
        piece->edge.a.vy += (piece->edge.b.vy - piece->edge.a.vy) >> 3;
        piece->edge.a.vz += (piece->edge.b.vz - piece->edge.a.vz) >> 3;
    }
}

/*
 * @routine battle 800D5D28 LeaveWeaponTrailTask
 * WHAT IT DOES: A task that lays the trail behind a bone: a new edge in every picture.
 * HOW: Takes the bone's place in the battle and a point along the bone. The last two edges are kept in turn; from
 *      the third picture on a piece is put between, a quarter of the way from the last edge to the new one, counted
 *      from the edge before the last, which rounds the trail. Each piece is told which one follows it.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void LeaveWeaponTrailTask(void)
{
    s32 flag;
    TrailTask *trail;
    TrailPiece *piece;
    MATRIX *m;
    VECTOR *along;
    TrailEdge *edge;

    m = (MATRIX *)0x1F800000;
    along = (VECTOR *)0x1F800020;
    edge = (TrailEdge *)0x1F800030;
    trail = (TrailTask *)&drawTasks[currentDrawTask];
    if (!battle_paused) {
        MakeMatrixRelative(&battle_camera_matrix.m, trail->bone, m);
        SetRotMatrix(m);
        SetTransMatrix(m);
        edge->a.vx = m->t[0];
        edge->a.vy = m->t[1];
        edge->a.vz = m->t[2];
        edge->b.vx = 0;
        edge->b.vy = 0;
        edge->b.vz = trail->length;
        RotTrans(&edge->b, along, &flag);
        edge->b.vx = along->vx;
        edge->b.vy = along->vy;
        edge->b.vz = along->vz;
        if (trail->state == 0 && trail->frame >= 2) {
            piece = (TrailPiece *)&drawTasks[StartDrawTask(DrawTrailPieceTask)];
            piece->edge.a.vx = (edge->a.vx - trail_edges[trail_edge_turn].a.vx) / 4 + trail_edges[trail_edge_turn ^ 1].a.vx;
            piece->edge.a.vy = (edge->a.vy - trail_edges[trail_edge_turn].a.vy) / 4 + trail_edges[trail_edge_turn ^ 1].a.vy;
            piece->edge.a.vz = (edge->a.vz - trail_edges[trail_edge_turn].a.vz) / 4 + trail_edges[trail_edge_turn ^ 1].a.vz;
            piece->edge.b.vx = (edge->b.vx - trail_edges[trail_edge_turn].b.vx) / 4 + trail_edges[trail_edge_turn ^ 1].b.vx;
            piece->edge.b.vy = (edge->b.vy - trail_edges[trail_edge_turn].b.vy) / 4 + trail_edges[trail_edge_turn ^ 1].b.vy;
            piece->edge.b.vz = (edge->b.vz - trail_edges[trail_edge_turn].b.vz) / 4 + trail_edges[trail_edge_turn ^ 1].b.vz;
            piece->colour = trail->colour;
            piece->colourStep = trail->colourStep;
            piece->next = NULL;
            if (trail->lastPiece != NULL) {
                trail->lastPiece->next = piece;
            }
            trail->lastPiece = piece;
        }
        piece = (TrailPiece *)&drawTasks[StartDrawTask(DrawTrailPieceTask)];
        piece->edge.a = edge->a;
        piece->edge.b = edge->b;
        trail_edges[trail_edge_turn].a = edge->a;
        trail_edges[trail_edge_turn].b = edge->b;
        piece->colour = trail->colour;
        piece->colourStep = trail->colourStep;
        piece->next = NULL;
        trail_edge_turn ^= 1;
        if (trail->lastPiece != NULL) {
            trail->lastPiece->next = piece;
        }
        trail->lastPiece = piece;
        trail->frame++;
        if (trail->frame >= trail->frames) {
            trail->state = -1;
        }
    }
}
