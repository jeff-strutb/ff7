/* snow_slope.cpp: the whole slope of the snowboard game, with what stands on it.
 *
 * The original draws 8 to 20 pieces from the rider on, and stops at the second parting of the way. Its walk goes on as
 * it was (DrawSlope), for the pieces it comes to are also what puts the moving things into play. What is seen is drawn
 * here: every piece of the course, always in the same order.
 *
 * The slope of the story runs 160,000 units down, and its end would hang in the air as a thread, for there is no
 * mountain around it. There the slope comes out of the white that lies under the mountains of the sky.
 *
 * A moving thing of a piece the walk has not come to yet is shown as it will stand there: its routine puts it into a
 * table of its own, which is thrown away again with all it did. */
#include "game.h"
#include <math.h>
#include <string.h>
#include "gfx.h"
#include "snow_slope.h"

enum { MOST_PIECES = 700, MOST_FORKS = 16, ACTORS = 32, ACTOR_SIZE = 144, MOST_MODELS = 1024 };
#define SEEN 620                                  /* 240 / tan(half of 56.15 degrees) is 450; a third more, for the corners */

typedef struct Piece {
    int part, piece, number;                     /* the number counts through the whole course */
    ref<DrawnShape> shape;
    float matrix[16];
} Piece;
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
static float s_mist;                             /* how deep in the mist the model stands that is drawn: 0 to 1 */
static float s_reach[MOST_MODELS];
static int s_reach_of;
static int s_is_ahead;                           /* a routine runs for a piece that is not reached yet */

extern "C" uint32_t os_rand_state(void);
extern "C" void os_rand_set(uint32_t seed);

int IsSnowboardAhead(void) { return s_is_ahead; }

/* ---- the mist ----------------------------------------------------------------------------------------- */
#define MIST_FROM 35000.0f
#define MIST_TO   65000.0f

static float mist(float depth)
{
    const float in = snowboardInStory == 1 ? (depth - MIST_FROM) / (MIST_TO - MIST_FROM) : 0;
    return in < 0 ? 0 : in > 1 ? 1 : in;
}

static int whiter(int colour, float by)
{
    u32 c = (u32)colour, out = c & 0xff000000;
    for (int shift = 0; shift < 24; shift += 8) {
        const float part = (float)(c >> shift & 0xff);
        out |= (u32)(part + (255 - part) * by + 0.5f) << shift;
    }
    return (int)out;
}

int SlopeMist(int colour) { return s_mist > 0 ? whiter(colour, s_mist) : colour; }

/* ---- the ground --------------------------------------------------------------------------------------- */
static float *corner(int number) { return (float *)((char *)s_work + 236 + number * 16); }

/* does any of a piece lie in the window, and not wholly in the mist */
static int in_sight(void)
{
    int inFront = 0, left = 0, right = 0, clear = 0;
    for (int i = 0; i < 49; i++) {
        const float *at = corner(i);
        if (at[3] < 64)
            continue;
        inFront++;
        clear += mist(at[3]) < 1;
        left += at[0] < gfx_view.x0 * at[3];
        right += at[0] > gfx_view.x1 * at[3];
    }
    return clear && (inFront < 49 || left < 49 && right < 49);
}

static void take_piece(SlopeWork *work, int part, int piece)
{
    work->part = (s16)part;
    work->piece = (s16)piece;
    work->coursePart = AT(DrawnCoursePart *, (REF(snowboard->courseParts) + part * 32));
    work->piecePlace = AT(DrawnPiecePlace *, (work->coursePart->piecePlaces + piece * 12));
    SetSlopePiece(work);
}

static void draw_piece(SlopeWork *work)
{
    Piece *p = &s_piece[s_pieces++];
    p->part = work->part;
    p->piece = work->piece;
    p->number = snowboard->firstPieces[work->part] + work->piece;
    p->shape = work->shape;
    memcpy(p->matrix, (char *)s_work + 108, sizeof p->matrix);
    if (in_sight()) {
        int *colours = (int *)((char *)s_work + 0x4ec), kept[49];
        memcpy(kept, colours, sizeof kept);      /* the next piece goes on from them */
        for (int i = 0; i < 49; i++) {
            const float in = mist(corner(i)[3]);
            if (in > 0)
                colours[i] = whiter(colours[i], in);
        }
        DrawSlopePiece(work);
        memcpy(colours, kept, sizeof kept);
    }
}

void DrawWholeSlope(void)
{
    SlopeWork *work = (SlopeWork *)s_work;
    int part = snowboard->partNumber, forks = 0, steps = 0;

    memset(s_work, 0, sizeof s_work);
    s_pieces = 0;
    work->isChecked = snowboard->isTimeAttack & slopeIsChecked;
    work->originX = snowboard->pieceX;
    work->originY = snowboard->pieceY;
    work->originZ = snowboard->pieceZ;
    for (; steps < 64; steps++) {                /* to the start of the course */
        const DrawnCoursePart *of = AT(DrawnCoursePart *, (REF(snowboard->courseParts) + part * 32));
        if (of->partBefore == 255)
            break;
        part = of->partBefore;
    }
    take_piece(work, part, 0);
    ProjectFirstPiece(work);
    draw_piece(work);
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
        draw_piece(work);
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

static void draw_model(const float *matrix, int model, int way, int value)
{
    const float middle[3] = { 0, 0, 0 }, scale = sqrtf(matrix[0] * matrix[0] + matrix[1] * matrix[1] + matrix[2] * matrix[2]);
    const float around = reach(model) * scale;
    float at[4], margin, smaller[16];

    (AT(Object *, snowboard->slopeDrawer))->SetSlopeMatrix(REF(matrix));
    (AT(Object *, snowboard->slopeDrawer))->ProjectSlopePoint(REF(middle), REF(at));
    if (at[3] + around < 64)
        return;
    s_mist = mist(at[3]);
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
    if (s_mist > 0 && way >= 2) {                /* a picture cannot turn white: it is a few dots there, and gets smaller */
        memcpy(smaller, matrix, sizeof smaller);
        for (int row = 0; row < 3; row++)
            for (int k = 0; k < 3; k++)
                smaller[row * 4 + k] *= 1 - s_mist;
        matrix = smaller;
    }
    (AT(Object *, snowboard->models))->DrawTmdPart(REF(matrix), model, way, value);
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
            draw_model(p->matrix, numbers & 0xff, 0, 0);
        return;
    }
    memcpy(matrix, p->matrix, sizeof matrix);
    for (int i = 0; i < 6; i++) {
        const PsxShortVector *at = AT(const PsxShortVector *, (REF(&*p->shape) + 8 + edgeThingCorners[i] * 8));
        float point[3] = { (float)at->x, (float)at->y, (float)at->z }, turned[3];
        RotateVector(REF(p->matrix), REF(point), REF(turned));
        for (int k = 0; k < 3; k++)
            matrix[12 + k] = p->matrix[12 + k] + turned[k];
        draw_model(matrix, snowboardInStory == 1 ? 231 : 175, 2, 0);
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
            draw_model(matrix, e->model, e->drawMode, e->drawValue);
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
