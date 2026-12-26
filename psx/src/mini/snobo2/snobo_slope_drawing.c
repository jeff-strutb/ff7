/* The same code as mini/snobo/slope_drawing.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
typedef struct { s32 x, y, z; } Place;
typedef struct {
    s16 kind;                   /* 3: here the way parts in two */
    s16 slope;
    s16 bendCentre;             /* the sign gives the side a bend goes to, 0 is a straight piece */
    s16 bendAngle;
    SVECTOR corner[49];
    u32 colour[49];
    u8 face[72][4];             /* three corners of a triangle, then the kind of ground */
} CoursePiece;
typedef struct {
    s16 pieceCount;
    u8 isClosed;
    u8 before;                  /* the part before this one, 255 is none */
    u8 next;
    u8 otherNext;               /* the other way behind a parting */
    u8 *pieces;                 /* which piece each one is */
    u8 *pieceFlags;             /* 4: other sound, 0x80: end of the race */
    u8 *piecesAhead;            /* how many pieces are drawn before the rider */
    u32 *things;                /* up to four things standing on a piece, a byte each */
    s16 *angles;
    Place *places;
} CoursePart;
typedef struct {
    s16 part;
    s16 piece;
    s32 unk04;
    CoursePiece *coursePiece;
    MATRIX screen;
} DrawnPiece;
typedef struct {
    u8 isFlat;                  /* flat triangles in two colours instead of the shaded ones */
    u8 unk01;
    u8 hasParted;
    u8 clearedEachPart;
    s16 column;
    s16 unk06[3];
    u32 flatColour[2];
    s32 clip;
    Place origin;               /* place of the piece the rider is on */
    s16 piece;
    s16 part;
    s16 otherPart;              /* the other way behind a parting, still to be drawn */
    s16 unk2A[2];
    s16 left;                   /* how many pieces are still to be drawn */
    s16 leftAtParting;
    s16 riderPart;
    s16 riderPiece;
    s16 drawnCount;
    CoursePart *coursePart;
    CoursePiece *coursePiece;
    Place *place;
    MATRIX screen;              /* the piece's matrix */
    MATRIX turn;
    MATRIX view;
    u32 colour[49];
    u32 sideColour[13];         /* a parting's last row, with a corner put between each two */
    s32 xy[51];
    s32 sideXy[13];
    u32 depth[51];
    u32 sideDepth[13];
    u32 *orderTable;
    u32 *packet;
    SVECTOR point;
} SlopeWork;
extern DrawnPiece saucer_drawn_pieces[20];
void NoteDrawnPiece(SlopeWork *work);
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")
typedef struct { s16 sin, cos; } TrigRow;
#define SET_TURN(matrix, angle) { \
    s16 *entry = &(matrix)->m[0][0]; \
    s16 *row = &sin_cos_rows[(angle) & 0xFFF].sin; \
    s16 sine = *row; \
    s16 cosine = row[1]; \
    *entry = cosine; \
    entry[1] = 0; \
    entry[2] = sine; \
    entry[3] = 0; \
    entry[4] = 0x1000; \
    entry[5] = 0; \
    entry[6] = -sine; \
    entry[7] = 0; \
    entry[8] = cosine; \
}
extern TrigRow sin_cos_rows[];
extern CoursePiece saucer_course_pieces[];
void SetSlopePiece(SlopeWork *work);
#define GTE_STORE(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15", "memory")
#define gte_SetRotByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lw $13,0($12)"); \
    GTE_STEP("lw $14,4($12)"); \
    GTE_STEP("ctc2 $13,$0"); \
    GTE_STEP("ctc2 $14,$1"); \
    GTE_STEP("lw $13,8($12)"); \
    GTE_STEP("lw $14,12($12)"); \
    GTE_STEP("lw $15,16($12)"); \
    GTE_STEP("ctc2 $13,$2"); \
    GTE_STEP("ctc2 $14,$3"); \
    GTE_STEP("ctc2 $15,$4"); \
}
#define gte_SetTransByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lw $13,20($12)"); \
    GTE_STEP("lw $14,24($12)"); \
    GTE_STEP("ctc2 $13,$5"); \
    GTE_STEP("lw $15,28($12)"); \
    GTE_STEP("ctc2 $14,$6"); \
    GTE_STEP("ctc2 $15,$7"); \
}
#define gte_LoadColumnByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("lhu $14,6($12)"); \
    GTE_STEP("lhu $15,12($12)"); \
    GTE_STEP("mtc2 $13,$9"); \
    GTE_STEP("mtc2 $14,$10"); \
    GTE_STEP("mtc2 $15,$11"); \
}
#define gte_StoreColumnByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("mfc2 $13,$9"); \
    GTE_STEP("mfc2 $14,$10"); \
    GTE_STEP("mfc2 $15,$11"); \
    GTE_STORE("sh $13,0($12)"); \
    GTE_STORE("sh $14,6($12)"); \
    GTE_STORE("sh $15,12($12)"); \
}
#define TURN_MATRIX_BY_ONE(by, to) { \
    gte_LoadColumnByOne(&(by)->m[0][0]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][0]); \
    gte_LoadColumnByOne(&(by)->m[0][1]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][1]); \
    gte_LoadColumnByOne(&(by)->m[0][2]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][2]); \
}
#define GTE_POINTER(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15")
#define gte_SetRot(r) gte_SetRotByOne(r)
#define gte_SetTrans(r) gte_SetTransByOne(r)
#define TURN_MATRIX(by, to) TURN_MATRIX_BY_ONE(by, to)
#define gte_LoadLongV0(r) { \
    GTE_POINTER(r); \
    GTE_STEP("lhu $14,4($12)"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("sll $14,$14,16"); \
    GTE_STEP("or $13,$13,$14"); \
    GTE_STEP("mtc2 $13,$0"); \
    GTE_STEP("lwc2 $1,8($12)"); \
}
#define gte_StoreLong(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $9,0($12)"); \
    GTE_STORE("swc2 $10,4($12)"); \
    GTE_STORE("swc2 $11,8($12)"); \
}
s32 ProjectNextPiece(SlopeWork *work, s32 *xy, u32 *depth, u32 *colour);
void WidenForkRow(SlopeWork *work);
#define GTE_THREE(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")
#define gte_LoadV3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
    GTE_STEP("lwc2 $2,0($13)"); \
    GTE_STEP("lwc2 $3,4($13)"); \
    GTE_STEP("lwc2 $4,0($14)"); \
    GTE_STEP("lwc2 $5,4($14)"); \
}
#define gte_StoreXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STORE("swc2 $12,0($12)"); \
    GTE_STORE("swc2 $13,0($13)"); \
    GTE_STORE("swc2 $14,0($14)"); \
}
#define gte_StoreZ3(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $17,0($12)"); \
    GTE_STORE("swc2 $18,4($12)"); \
    GTE_STORE("swc2 $19,8($12)"); \
}
extern CoursePart saucer_course_parts[];
void ProjectFirstPiece(SlopeWork *work);
typedef union { s32 all; DVECTOR at; } ScreenWord;
typedef union { u32 all; CVECTOR rgb; } ColourWord;
extern s16 saucer_part_first_pieces[8];
extern s32 PlaceSlopePieceThings(s32 pieceInCourse);
void UpdatePieceActors(SlopeWork *work);

/*
 * @routine snobo2 800A3674 NoteDrawnPiece
 * WHAT IT DOES: Puts the present piece on the list of the pieces drawn in this frame, with its matrix.
 * HOW: The entry gets the numbers of part and piece, the address of the piece's corners and the matrix it was drawn
 *      with. The place in the list is the count of pieces drawn so far; no limit is looked at.
 * Entry: the slope's values. Exit: saucer_drawn_pieces is one longer.
 */
void NoteDrawnPiece(SlopeWork *work)
{
    DrawnPiece *drawn;

    drawn = &saucer_drawn_pieces[work->drawnCount];
    drawn->part = work->part;
    drawn->piece = work->piece;
    drawn->coursePiece = work->coursePiece;
    drawn->screen = work->screen;
    work->drawnCount++;
}

/*
 * @routine snobo2 800A370C SetSlopePiece
 * WHAT IT DOES: Gets a piece of the course ready to be drawn: its matrix, and where its corners lie.
 * HOW: The piece's own turn about the upright axis and its place, measured from the rider's piece, are put into the
 *      view's matrix. The result stays set in the geometry processor.
 * Entry: the slope's values with part, piece and place. Exit: screen and coursePiece.
 */
void SetSlopePiece(SlopeWork *work)
{
    s32 angle;

    angle = work->coursePart->angles[work->piece];
    SET_TURN(&work->turn, angle);
    work->turn.t[0] = work->place->x - work->origin.x;
    work->turn.t[1] = work->place->y - work->origin.y;
    work->turn.t[2] = work->place->z - work->origin.z;
    gte_SetRot(&work->view);
    TURN_MATRIX(&work->turn, &work->screen);
    gte_SetTrans(&work->view);
    gte_LoadLongV0(work->turn.t);
    gte_rt();
    gte_StoreLong(work->screen.t);
    gte_SetRot(&work->screen);
    gte_SetTrans(&work->screen);
    work->coursePiece = &saucer_course_pieces[work->coursePart->pieces[work->piece]];
}

/*
 * @routine snobo2 800A39AC ProjectNextPiece
 * WHAT IT DOES: Works out the corners of a piece on the screen, when a piece before it was drawn already.
 * HOW: The first row is taken over from that piece, which closes the seam. The other 42 corners go through the
 *      geometry processor, three at a time. Their colours are copied.
 * Entry: the slope's values; places, depths and colours of the row to take over. Exit: 0, always.
 */
s32 ProjectNextPiece(SlopeWork *work, s32 *xy, u32 *depth, u32 *colour)
{
    s32 *toXy;
    u32 *toDepth;
    u32 *toColour;
    SVECTOR *corner;
    u32 *own;
    s32 count;

    toXy = work->xy;
    toDepth = work->depth;
    toColour = work->colour;
    count = 7;
    while (--count != -1) {
        *toXy++ = *xy++;
        *toDepth++ = *depth++;
        *toColour++ = *colour++;
    }
    corner = &work->coursePiece->corner[7];
    count = 42;
    while (count > 0) {
        gte_LoadV3(corner, corner + 1, corner + 2);
        gte_rtpt();
        gte_StoreXY3(toXy, toXy + 1, toXy + 2);
        gte_StoreZ3(toDepth);
        count -= 3;
        corner += 3;
        toXy += 3;
        toDepth += 3;
    }
    count = 42;
    own = &work->coursePiece->colour[7];
    while (--count != -1) {
        *toColour++ = *own++;
    }
    if (work->coursePiece->kind == 3) {
        WidenForkRow(work);
    }
    return 0;
}

/*
 * @routine snobo2 800A4180 ProjectFirstPiece
 * WHAT IT DOES: Works out the corners of the first piece that is drawn.
 * HOW: All 49 go through the geometry processor, three at a time. The colours of the first row are those of the last
 *      row of the piece before, which may be the last one of the part before; the very first piece has its own.
 * Entry: the slope's values. Exit: corners, depths and colours are in the fast RAM.
 */
void ProjectFirstPiece(SlopeWork *work)
{
    s32 *toXy;
    u32 *toDepth;
    SVECTOR *corner;
    u32 *toColour;
    u32 *colour;
    CoursePart *other;
    s32 before;
    s32 part;
    s32 left;
    s32 count;

    toXy = work->xy;
    toDepth = work->depth;
    corner = work->coursePiece->corner;
    left = 49;
    while (left > 0) {
        gte_LoadV3(corner, corner + 1, corner + 2);
        gte_rtpt();
        gte_StoreXY3(toXy, toXy + 1, toXy + 2);
        gte_StoreZ3(toDepth);
        left -= 3;
        corner += 3;
        toXy += 3;
        toDepth += 3;
    }
    before = work->piece - 1;
    if (before < 0) {
        part = work->coursePart->before;
        if (part == 255) {
            colour = work->coursePiece->colour;
        } else {
            other = &saucer_course_parts[part];
            colour = &saucer_course_pieces[other->pieces[other->pieceCount - 1]].colour[42];
        }
    } else {
        colour = &saucer_course_pieces[work->coursePart->pieces[before]].colour[42];
    }
    toColour = work->colour;
    count = 7;
    while (--count != -1) {
        *toColour++ = *colour++;
    }
    count = 42;
    colour = &work->coursePiece->colour[7];
    while (--count != -1) {
        *toColour++ = *colour++;
    }
    if (work->coursePiece->kind == 3) {
        WidenForkRow(work);
    }
}

/*
 * @routine snobo2 800A4338 WidenForkRow
 * WHAT IT DOES: Makes the first rows of the two ways behind a parting.
 * HOW: Puts a corner halfway between each two of the piece's last row, for its place on the screen, its depth and its
 *      colour. That gives 13 corners, seven for each way with the middle one shared.
 * Entry: the slope's values. Exit: sideXy, sideDepth and sideColour.
 */
void WidenForkRow(SlopeWork *work)
{
    s32 to;
    s32 from;

    to = 0;
    for (from = 42; from < 48; from++) {
        s32 first;
        s32 second;
        ScreenWord middle;
        u32 firstDepth;
        u32 secondDepth;
        u32 firstColour;
        u32 secondColour;
        ColourWord mixed;

        first = work->xy[from];
        second = work->xy[from + 1];
        work->sideXy[to] = first;
        middle.at.vx = (s16)first + (s16)second >> 1;
        middle.at.vy = (first >> 16) + (second >> 16) >> 1;
        work->sideXy[to + 1] = middle.all;
        firstDepth = work->depth[from];
        secondDepth = work->depth[from + 1];
        work->sideDepth[to] = firstDepth;
        work->sideDepth[to + 1] = firstDepth + secondDepth >> 1;
        firstColour = work->colour[from];
        secondColour = work->colour[from + 1];
        mixed.rgb.r = (u8)firstColour + (u8)secondColour >> 1;
        mixed.rgb.g = (u8)(firstColour >> 8) + (u8)(secondColour >> 8) >> 1;
        mixed.rgb.b = (u8)(firstColour >> 16) + (u8)(secondColour >> 16) >> 1;
        mixed.rgb.cd = firstColour >> 24;
        work->sideColour[to] = firstColour;
        work->sideColour[to + 1] = mixed.all;
        to += 2;
    }
    work->sideXy[to] = work->xy[from];
    work->sideDepth[to] = work->depth[from];
    work->sideColour[to] = work->colour[from];
}

/*
 * @routine snobo2 800A47D0 UpdatePieceActors
 * WHAT IT DOES: Moves the living things on the pieces drawn in this frame.
 * HOW: Hands the number of each piece within the whole course to their routine.
 * Entry: the slope's values. Exit: nothing.
 */
void UpdatePieceActors(SlopeWork *work)
{
    DrawnPiece *drawn;
    s16 count;

    drawn = saucer_drawn_pieces;
    count = work->drawnCount;
    while (--count != -1) {
        PlaceSlopePieceThings(saucer_part_first_pieces[drawn->part] + drawn->piece);
        drawn++;
    }
}
