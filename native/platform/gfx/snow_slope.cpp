/* snow_slope.cpp: the whole slope of the snowboard game, with what stands on it.
 *
 * The original draws 8 to 20 pieces from the rider on, and stops at the second parting of the way. Its walk goes on as
 * it was (DrawSlope), for the pieces it comes to are also what puts the moving things into play. What is seen is drawn
 * here: every piece of the course, always in the same order.
 *
 * The slope of the story runs 160,000 units down, and its end would hang in the air as a thread, for there is no
 * mountain around it; so would the other courses of the Gold Saucer. Far parts fade into what lies behind them, by how deep they stand in the picture and by
 * how many pieces there are to ride until they come. A way that was not taken fades soon after the parting.
 *
 * A moving thing of a piece the walk has not come to yet is shown as it will stand there: its routine puts it into a
 * table of its own, which is thrown away again with all it did. */
#include "game.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "dev.h"
#include "os.h"
#include "snow_slope.h"

enum { MOST_PIECES = 700, MOST_FORKS = 16, ACTORS = 32, ACTOR_SIZE = 144, MOST_MODELS = 1024 };
#define SEEN 620                                  /* 240 / tan(half of 56.15 degrees) is 450; a third more, for the corners */

typedef struct Piece {
    int part, piece, number;                     /* the number counts through the whole course */
    ref<DrawnShape> shape;
    float matrix[16];
    float along;                                 /* how many pieces lie between the rider and this one */
} Piece;
typedef struct Faint {                           /* faces one can see through: a piece, or what stands on it */
    float along;
    int first, count, order;                     /* corners of s_corner */
    uint64_t object;
} Faint;
typedef struct Fork {
    int part;
    float corners[7][4];
    int colours[7];
} Fork;

/* All of it is made anew in every step. The game's own work area is as large. */
static int s_work[0x600 / 4], s_actor_work[0x600 / 4];
static Piece s_piece[MOST_PIECES];
static int s_pieces;
static Fork s_fork[MOST_FORKS];
static u8 s_kept[ACTORS * ACTOR_SIZE];
static float s_mist;                             /* how far the model that is drawn has faded: 0 to 1 */
static float s_reach[MOST_MODELS];
static int s_reach_of;
static gfx_vtx *s_corner;
static int s_corners, s_corner_room;
static Faint s_faint[MOST_PIECES * 2];
static int s_faints;
static int s_is_ahead;                           /* a routine runs for a piece that is not reached yet */

extern "C" uint32_t os_rand_state(void);
extern "C" void os_rand_set(uint32_t seed);

int IsSnowboardAhead(void) { return s_is_ahead; }

extern unsigned slopeFace;                       /* the name of the face that is drawn: tmd.cpp */

/* ---- what is far away --------------------------------------------------------------------------------- */
#define MIST_FROM 35000.0f                       /* the depth in the picture */
#define MIST_TO   65000.0f
#define RIDE_FROM 70.0f                          /* pieces to ride */
#define RIDE_TO   120.0f
#define NOT_TAKEN 8                              /* a way that was not taken goes away so much faster */
#define BEHIND    7                              /* what lies behind too: from below only slivers of it would be seen */

static float part_of(float value, float from, float to)
{
    const float in = (value - from) / (to - from);
    return in < 0 ? 0 : in > 1 ? 1 : in;
}

static float faded(float depth, float along)
{
    const float a = part_of(depth, MIST_FROM, MIST_TO), b = part_of(along, RIDE_FROM, RIDE_TO);
    return a > b ? a : b;
}

static DrawnCoursePart *part_at(int part) { return AT(DrawnCoursePart *, (REF(snowboard->courseParts) + part * 32)); }

/* pieces from the start of the course to the start of this part */
static int pieces_before(int part)
{
    int n = 0;
    for (int steps = 0; steps < 64 && part_at(part)->partBefore != 255; steps++) {
        part = part_at(part)->partBefore;
        n += part_at(part)->pieceCount;
    }
    return n;
}

static int leads_to(int part, int to)
{
    for (int steps = 0; steps < 64; steps++) {
        if (to == part)
            return 1;
        if (part_at(to)->partBefore == 255)
            break;
        to = part_at(to)->partBefore;
    }
    return 0;
}

/* where the rider is, in pieces from the start of the course, and how far on the one under the rider */
static float rider_place(void)
{
    const int part = snowboard->partNumber, piece = snowboard->pieceInCourse - snowboard->firstPieces[part];
    float on = 0;
    if (piece >= 0 && part_at(part)->pieceCount > 1) {
        const DrawnPiecePlace *p = AT(DrawnPiecePlace *, (part_at(part)->piecePlaces + piece * 12));
        const DrawnPiecePlace *q = piece + 1 < part_at(part)->pieceCount ? p : p - 1;   /* the last goes on as the one before */
        const float x = (float)(q[1].x - q->x), y = (float)(q[1].y - q->y), z = (float)(q[1].z - q->z);
        const float all = x * x + y * y + z * z;
        if (all > 0)
            on = ((snowboard->riderX / 4096 - (float)p->x) * x + (snowboard->riderY / 4096 - (float)p->y) * y
                  + (snowboard->riderZ / 4096 - (float)p->z) * z) / all;
        on = on < 0 ? 0 : on > 1 ? 1 : on;
    }
    return (float)(pieces_before(part) + piece) + on;
}

/* how many pieces lie between the rider and this one, along the course */
static float along(float rider, int part, int piece)
{
    const int mine = snowboard->partNumber;
    const float there = (float)(pieces_before(part) + piece);
    int common = part;
    if (leads_to(part, mine) || leads_to(mine, part))
        return there < rider ? (rider - there) * BEHIND : there - rider;
    for (int steps = 0; steps < 64 && !leads_to(common, mine); steps++)
        common = part_at(common)->partBefore;
    const float parting = (float)(pieces_before(common) + part_at(common)->pieceCount);
    return there - parting + (rider - parting) * NOT_TAKEN;
}

/* ---- faces one can see through ------------------------------------------------------------------------ */
static void begin_faint(float how_far, uint64_t object)
{
    Faint *f = &s_faint[s_faints];
    f->along = how_far;
    f->first = s_corners;
    f->count = 0;
    f->order = s_faints;
    f->object = object;
}

static void end_faint(void)
{
    s_faint[s_faints].count = s_corners - s_faint[s_faints].first;
    if (s_faint[s_faints].count)
        s_faints++;
}

/* a corner is x, y, z, w before the division; colours are as the screen wants them; gone: 0 to 1 for each corner */
static void add_faint(const float *const at[3], const int colour[3], const float gone[3])
{
    if (at[0][3] < 64 || at[1][3] < 64 || at[2][3] < 64)
        return;
    if (s_corners + 3 > s_corner_room) {
        s_corner_room = s_corner_room ? s_corner_room * 2 : 3 * 4096;
        s_corner = (gfx_vtx *)realloc(s_corner, (size_t)s_corner_room * sizeof *s_corner);
        if (!s_corner)
            ff7_die("out of memory for %d corners", s_corner_room);
    }
    for (int i = 0; i < 3; i++) {
        gfx_vtx *v = &s_corner[s_corners++];
        v->x = at[i][0];
        v->y = at[i][1];
        v->z = at[i][2];
        v->w = at[i][3];
        v->u = v->v = 0;
        v->argb = ((u32)colour[i] & 0xffffff) | (u32)((1 - gone[i]) * 255 + 0.5f) << 24;
        v->spec = i ? 0 : slopeFace;
    }
}

/* a face of a model whose faces come one by one; 0 when it is to be drawn as ever */
int DrawFaintTriangle(int first, int second, int third, int firstColour, int secondColour, int thirdColour)
{
    if (s_mist <= 0)
        return 0;
    const float *const at[3] = { AT(float *, first), AT(float *, second), AT(float *, third) };
    const int colour[3] = { firstColour, secondColour, thirdColour };
    const float gone[3] = { s_mist, s_mist, s_mist };
    add_faint(at, colour, gone);
    return 1;
}

static int farther(const void *a, const void *b)
{
    const Faint *x = (const Faint *)a, *y = (const Faint *)b;
    return x->along > y->along ? -1 : x->along < y->along ? 1 : x->order - y->order;
}

/* All of them, the farthest first, over the ground and the models that were just drawn. */
void DrawFaintSlope(void)
{
    const gfx_state kept = gfx_st;
    qsort(s_faint, (size_t)s_faints, sizeof *s_faint, farther);
    gfx_st.texture = 0;
    gfx_st.blend = 1;
    gfx_st.src = GFX_SRC_ALPHA;
    gfx_st.dst = GFX_INV_SRC_ALPHA;
    gfx_st.ztest = gfx_st.zwrite = 1;
    gfx_st.atest = 0;
    for (int i = 0; i < s_faints; i++) {
        gfx_call c;
        memset(&c, 0, sizeof c);
        c.object = s_faint[i].object;
        c.prim = GFX_TRIANGLES;
        c.v = s_corner + s_faint[i].first;
        c.nv = s_faint[i].count;
        c.item = 3;
        gfx_draw(&c);
    }
    gfx_st = kept;
    s_faints = s_corners = 0;
}

/* ---- the ground --------------------------------------------------------------------------------------- */
static float *corner(int number) { return (float *)((char *)s_work + 236 + number * 16); }

/* does any of a piece lie in the window, and has not faded */
static int in_sight(float how_far)
{
    int inFront = 0, left = 0, right = 0, clear = 0;
    for (int i = 0; i < 49; i++) {
        const float *at = corner(i);
        if (at[3] < 64)
            continue;
        inFront++;
        clear += faded(at[3], how_far) < 1;
        left += at[0] < gfx_view.x0 * at[3];
        right += at[0] > gfx_view.x1 * at[3];
    }
    return clear && (inFront < 49 || (left < 49 && right < 49));
}

static void take_piece(SlopeWork *work, int part, int piece)
{
    work->part = (s16)part;
    work->piece = (s16)piece;
    work->coursePart = AT(DrawnCoursePart *, (REF(snowboard->courseParts) + part * 32));
    work->piecePlace = AT(DrawnPiecePlace *, (work->coursePart->piecePlaces + piece * 12));
    SetSlopePiece(work);
}

static void faint_face(const Piece *p, int face, const int number[3], const int colour[3])
{
    const float *at[3];
    float gone[3];
    for (int k = 0; k < 3; k++) {
        at[k] = corner(number[k]);
        gone[k] = faded(at[k][3], p->along);
    }
    slopeFace = GFX_FACE | (unsigned)face;
    add_faint(at, colour, gone);
}

static int swapped(int colour)                   /* red and blue changed over */
{
    const u32 c = (u32)colour;
    return (int)((c & 0xff0000) >> 16 | (c & 0xff00) | (c & 0xff) << 16);
}

/* as DrawSlopePiece does it */
static void draw_faint_piece(const SlopeWork *work, const Piece *p)
{
    begin_faint(p->along, 0x510be000u + (uint64_t)p->number * 2);
    if (!work->isChecked) {
        const int *faces = AT(const int *, (REF(&*p->shape) + 596)), *colours = (int *)((char *)s_work + 0x4ec);
        for (int i = 0; i < 72; i++) {
            const int number[3] = { faces[i] & 0xff, faces[i] >> 8 & 0xff, faces[i] >> 16 & 0xff };
            const int colour[3] = { swapped(colours[number[0]]), swapped(colours[number[1]]), swapped(colours[number[2]]) };
            faint_face(p, p->number * 72 + i, number, colour);
        }
    } else
        for (int i = 0; i < 42; i++) {
            const int c = swapped(i & 1 ? checkColours[p->part].odd : checkColours[p->part].even), colour[3] = { c, c, c };
            const int one[3] = { i, i + 7, i + 1 }, other[3] = { i + 8, i + 1, i + 7 };
            if (i % 7 == 6)
                continue;
            faint_face(p, p->number * 72 + i, one, colour);
            faint_face(p, (p->number * 72 + i) ^ 0x800000, other, colour);
        }
    end_faint();
}

static void draw_piece(SlopeWork *work, float rider)
{
    Piece *p = &s_piece[s_pieces++];
    int faint = 0;
    p->part = work->part;
    p->piece = work->piece;
    p->number = snowboard->firstPieces[work->part] + work->piece;
    p->shape = work->shape;
    p->along = along(rider, work->part, work->piece);
    memcpy(p->matrix, (char *)s_work + 108, sizeof p->matrix);
    if (!in_sight(p->along))
        return;
    for (int i = 0; i < 49 && !faint; i++)
        faint = faded(corner(i)[3], p->along) > 0;
    if (faint)
        draw_faint_piece(work, p);
    else
        DrawSlopePiece(work);
}

void DrawWholeSlope(void)
{
    SlopeWork *work = (SlopeWork *)s_work;
    int part = snowboard->partNumber, forks = 0, steps = 0;
    const float rider = rider_place();

    memset(s_work, 0, sizeof s_work);
    s_pieces = s_faints = s_corners = 0;
    work->isChecked = snowboard->isTimeAttack & slopeIsChecked;
    work->originX = snowboard->pieceX;
    work->originY = snowboard->pieceY;
    work->originZ = snowboard->pieceZ;
    for (; steps < 64; steps++) {                /* to the start of the course */
        if (part_at(part)->partBefore == 255)
            break;
        part = part_at(part)->partBefore;
    }
    take_piece(work, part, 0);
    ProjectFirstPiece(work);
    draw_piece(work, rider);
    while (s_pieces < MOST_PIECES) {
        if (work->shape->kind == 3) {            /* the first way goes on, the second waits */
            const int first = work->coursePart->firstWay, second = work->coursePart->secondWay;
            if (second && forks < MOST_FORKS) {
                Fork *f = &s_fork[forks++];
                f->part = second;
                memcpy(f->corners, (char *)s_work + 0x47c, sizeof f->corners);
                memcpy(f->colours, (char *)s_work + 0x5c8, sizeof f->colours);
            }
            take_piece(work, first, 0);
            ProjectNextPiece(work, REF(s_work) + 0x41c, (int *)((char *)s_work + 0x5b0));
        } else if (work->piece + 1 < work->coursePart->pieceCount) {
            take_piece(work, work->part, work->piece + 1);
            ProjectNextPiece(work, REF(s_work) + 908, (int *)((char *)s_work + 0x594));
        } else if (forks) {
            const Fork *f = &s_fork[--forks];
            take_piece(work, f->part, 0);
            ProjectNextPiece(work, REF(f->corners), (int *)f->colours);
        } else
            break;
        draw_piece(work, rider);
    }
}

/* ---- what stands on it -------------------------------------------------------------------------------- */
static float reach(int model)                    /* how far the corners of a model lie from its middle at most */
{
    const ModelsPartSource *from = AT(ModelsPartSource *, snowboard->models);
    if (s_reach_of != from->modelFile + from->partCount) {
        s_reach_of = from->modelFile + from->partCount;
        memset(s_reach, 0, sizeof s_reach);
    }
    if (model < 0 || model >= from->partCount || model >= MOST_MODELS)
        return 0;
    if (!s_reach[model]) {
        const TmdPart *part = AT(const TmdPart *, (from->modelFile + model * 28 + 12));
        const TmdCorner *at = part->corners;
        float most = 1;
        for (int i = 0; i < part->cornerCount; i++) {
            const float x = (float)at[i].x, y = (float)at[i].y, z = (float)at[i].z, far2 = x * x + y * y + z * z;
            most = far2 > most ? far2 : most;
        }
        s_reach[model] = sqrtf(most);
    }
    return s_reach[model];
}

static void draw_model(const Piece *on, const float *matrix, int model, int way, int value)
{
    const float middle[3] = { 0, 0, 0 }, scale = sqrtf(matrix[0] * matrix[0] + matrix[1] * matrix[1] + matrix[2] * matrix[2]);
    const float around = reach(model) * scale;
    float at[4], margin, smaller[16];

    (AT(Object *, snowboard->slopeDrawer))->SetSlopeMatrix(REF(matrix));
    (AT(Object *, snowboard->slopeDrawer))->ProjectSlopePoint(REF(middle), REF(at));
    if (at[3] + around < 64)
        return;
    s_mist = faded(at[3], on->along);
    if (s_mist >= 1) {
        s_mist = 0;
        return;
    }
    if (at[3] - around > 64) {                   /* a unit at the depth 1 is SEEN wide */
        margin = around * SEEN / (at[3] - around);
        if (margin < 0.25f || at[0] / at[3] + margin < gfx_view.x0 || at[0] / at[3] - margin > gfx_view.x1
            || at[1] / at[3] + margin < gfx_view.y0 || at[1] / at[3] - margin > gfx_view.y1)
            goto done;
    }
    if (s_mist > 0 && way >= 2) {                /* a picture gets smaller instead: it is a few dots there */
        memcpy(smaller, matrix, sizeof smaller);
        for (int row = 0; row < 3; row++)
            for (int k = 0; k < 3; k++)
                smaller[row * 4 + k] *= 1 - s_mist;
        matrix = smaller;
    }
    if (s_mist > 0 && way < 2 && s_faints < MOST_PIECES * 2)
        begin_faint(on->along - 0.5f, 0x510be001u + (uint64_t)on->number * 2);
    (AT(Object *, snowboard->models))->DrawTmdPart(REF(matrix), model, way, value);
    if (s_mist > 0 && way < 2 && s_faints < MOST_PIECES * 2)
        end_faint();
done:
    s_mist = 0;
}

/* the things of a piece: up to four by its number, or a tree at each of six corners of its edges */
static void draw_things(const Piece *p)
{
    u32 numbers = (u32)*(int *)(AT(char *, *(int *)((char *)snowboard->courseParts + p->part * 32 + 20)) + p->piece * 4);
    float matrix[16];

    if (numbers) {
        for (; numbers; numbers >>= 8)
            draw_model(p, p->matrix, numbers & 0xff, 0, 0);
        return;
    }
    memcpy(matrix, p->matrix, sizeof matrix);
    for (int i = 0; i < 6; i++) {
        const PsxShortVector *at = AT(const PsxShortVector *, (REF(&*p->shape) + 8 + edgeThingCorners[i] * 8));
        float point[3] = { (float)at->x, (float)at->y, (float)at->z }, turned[3];
        RotateVector(REF(p->matrix), REF(point), REF(turned));
        for (int k = 0; k < 3; k++)
            matrix[12 + k] = p->matrix[12 + k] + turned[k];
        draw_model(p, matrix, snowboardInStory == 1 ? 231 : 175, 2, 0);
    }
}

/* the moving things of the pieces that are not reached yet */
static void draw_actors_ahead(void)
{
    const int inStory = snowboardInStory == 1;
    u8 *actors = inStory ? (u8 *)storyActors : (u8 *)slopeActors;
    const int slot = inStory ? storyActorSlot : slopeActorSlot, moving = snowboard->isMoving, listed = slopeThingCount;
    const uint32_t seed = os_rand_state();
    SlopeActorWork *work = (SlopeActorWork *)s_actor_work;

    memcpy(s_kept, actors, sizeof s_kept);
    memset(s_actor_work, 0, sizeof s_actor_work);
    s_is_ahead = 1;
    for (int i = 0; i < s_pieces; i++) {
        const int number = s_piece[i].number;
        if (number <= snowboard->pieceInCourse || (inStory ? storyPiecesReached[number] : slopePiecesReached[number])
            || !(inStory ? storyPieceRoutines[number] : slopePieceRoutines[number]))
            continue;
        memset(actors, 0, sizeof s_kept);
        (AT(int (*)(int, int), inStory ? storyPieceRoutines[number] : slopePieceRoutines[number]))(number, 1);
        work->viewX = snowboard->pieceX;
        work->viewY = snowboard->pieceY;
        work->viewZ = snowboard->pieceZ;
        snowboard->isMoving = 1;                 /* the first step decides what is hidden at first */
        DrawSlopeActors((SlopeWork *)s_actor_work);
        snowboard->isMoving = moving;
        for (int k = listed; k < slopeThingCount; k++) {
            const SlopeThingEntry *e = (SlopeThingEntry *)slopeThings + k;
            const float *matrix = (const float *)((SlopeThingEntry *)slopeThings + (e->matrixKind ? k - 1 : k));
            draw_model(&s_piece[i], matrix, e->model, e->drawMode, e->drawValue);
        }
        slopeThingCount = listed;
    }
    s_is_ahead = 0;
    memcpy(actors, s_kept, sizeof s_kept);
    if (inStory)
        storyActorSlot = slot;
    else
        slopeActorSlot = slot;
    os_rand_set(seed);
}

void DrawWholeSlopeThings(void)
{
    if (!s_pieces)
        return;
    for (int i = 0; i < s_pieces; i++)
        draw_things(&s_piece[i]);
    draw_actors_ahead();
    s_pieces = 0;
}
