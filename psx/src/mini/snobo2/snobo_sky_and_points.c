/* The same code as mini/snobo/sky_and_points.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
#define LINK_PACKET(table, depth, packet) addPrim(&(table)[depth], packet)
extern u32 *saucer_order_table;
extern u32 *saucer_packet;
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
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
#define GTE_POINTER(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15")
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
#define gte_SetRot(r) gte_SetRotByOne(r)
#define gte_SetTrans(r) gte_SetTransByOne(r)
#define gte_LoadV0(r) { \
    GTE_POINTER(r); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
}
#define gte_StoreXY(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $14,0($12)"); \
}
#define gte_StoreDepth(r) { \
    GTE_POINTER(r); \
    GTE_STEP("mfc2 $13,$19"); \
    GTE_STEP("nop"); \
    GTE_STEP("sra $13,$13,2"); \
    GTE_STORE("sw $13,0($12)"); \
}
extern SVECTOR axis_ends[6];
extern u8 axis_colours[3][4];
typedef struct { s16 sin, cos; } TrigRow;
typedef struct { s32 x, y, z; } Place;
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
    u32 tag;
    u32 colour0;
    s32 xy0;
    u32 colour1;
    s32 xy1;
    u32 colour2;
    s32 xy2;
} ShadedTriangle;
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
extern s16 saucer_piece_in_part;
extern MATRIX saucer_view;
extern VECTOR saucer_piece_origin;
extern CoursePart *saucer_course_part;
extern void AddPrim(u32 *table, void *packet);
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
#define GTE_THREE(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")
#define TURN_MATRIX(by, to) TURN_MATRIX_BY_ONE(by, to)
#define gte_LoadV3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
    GTE_STEP("lwc2 $2,0($13)"); \
    GTE_STEP("lwc2 $3,4($13)"); \
    GTE_STEP("lwc2 $4,0($14)"); \
    GTE_STEP("lwc2 $5,4($14)"); \
}
#define gte_LoadLongV0(r) { \
    GTE_POINTER(r); \
    GTE_STEP("lhu $14,4($12)"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("sll $14,$14,16"); \
    GTE_STEP("or $13,$13,$14"); \
    GTE_STEP("mtc2 $13,$0"); \
    GTE_STEP("lwc2 $1,8($12)"); \
}
#define gte_StoreXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STORE("swc2 $12,0($12)"); \
    GTE_STORE("swc2 $13,0($13)"); \
    GTE_STORE("swc2 $14,0($14)"); \
}
#define gte_StoreLong(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $9,0($12)"); \
    GTE_STORE("swc2 $10,4($12)"); \
    GTE_STORE("swc2 $11,8($12)"); \
}
typedef struct {
    s32 piece;
    s32 unk04[15];
    MATRIX turn;
} MarkWork;
typedef struct {
    u32 tag;
    u32 colour;
    u32 xy;
    u32 size;
} FlatBox;
extern s32 GetGraphType(void);
extern void SetDrawMode(DR_MODE *packet, s32 dfe, s32 dtd, s32 page, RECT *window);
void ShadeSnowboardScreen(s32 shade, u32 *orderTable);
#define IS_NEW_CHIP (GetGraphType() == 1 || GetGraphType() == 2)
void FillSnowboardScreen(u32 colour, u32 *orderTable);

/*
 * @routine snobo2 800A68FC DrawMatrixAxes
 * WHAT IT DOES: Draws the three axes of a matrix as three lines, each in its own colour. Nothing is known to call it.
 * HOW: The ends of the lines are in axis_ends, the colours in axis_colours.
 * Entry: the matrix. Exit: three packets are linked in, before everything else.
 */
void DrawMatrixAxes(MATRIX *matrix)
{
    SVECTOR point;
    s32 depth;
    SVECTOR *end;
    LINE_F2 *line;
    u32 *table;
    s32 i;

    gte_SetRot(matrix);
    gte_SetTrans(matrix);
    line = (LINE_F2 *)saucer_packet;
    end = axis_ends;
    for (i = 0; i < 3; i++, line++) {
        setlen(line, 3);
        setcode(line, 0x40);
        line->r0 = axis_colours[i][0];
        line->g0 = axis_colours[i][1];
        line->b0 = axis_colours[i][2];
        point.vx = end->vx;
        point.vy = end->vy;
        point.vz = end->vz;
        end++;
        gte_LoadV0(&point);
        gte_rtps();
        gte_StoreXY(&line->x0);
        gte_StoreDepth(&depth);
        point.vx = end->vx;
        point.vy = end->vy;
        point.vz = end->vz;
        end++;
        gte_LoadV0(&point);
        gte_rtps();
        gte_StoreXY(&line->x1);
        gte_StoreDepth(&depth);
        table = saucer_order_table;
        LINK_PACKET(table, 0, line);
    }
    saucer_packet = (u32 *)line;
}

/*
 * @routine snobo2 800A6AD4 DrawMarkedTriangle
 * WHAT IT DOES: Draws a triangle of the piece the rider is on, in three pale colours. Nothing is known to
 *               call it.
 * HOW: The piece's matrix is made as for drawing the slope.
 * Entry: the fast RAM, the three corners. Exit: the packet is linked in near the front.
 */
void DrawMarkedTriangle(MarkWork *work, SVECTOR *corner)
{
    CoursePart *part;
    ShadedTriangle *packet;
    Place *place;
    s32 angle;

    part = saucer_course_part;
    work->piece = saucer_piece_in_part;
    angle = part->angles[work->piece];
    SET_TURN(&work->turn, angle);
    place = &part->places[work->piece];
    work->turn.t[0] = place->x - saucer_piece_origin.vx;
    work->turn.t[1] = place->y - saucer_piece_origin.vy;
    work->turn.t[2] = place->z - saucer_piece_origin.vz;
    gte_SetRot(&saucer_view);
    TURN_MATRIX(&work->turn, &work->turn);
    gte_SetTrans(&saucer_view);
    gte_LoadLongV0(work->turn.t);
    gte_rt();
    gte_StoreLong(work->turn.t);
    gte_SetRot(&work->turn);
    gte_SetTrans(&work->turn);
    packet = (ShadedTriangle *)saucer_packet;
    packet->tag = 0x06000000;
    packet->colour0 = 0x30F08080;
    packet->colour1 = 0x0080F080;
    packet->colour2 = 0x008080F0;
    gte_LoadV3(corner, corner + 1, corner + 2);
    gte_rtpt();
    gte_StoreXY3(&packet->xy0, &packet->xy1, &packet->xy2);
    AddPrim(&saucer_order_table[1], packet);
    saucer_packet = (u32 *)(packet + 1);
}

/*
 * @routine snobo2 800A7108 ShadeSnowboardScreen
 * WHAT IT DOES: Lays a grey over the whole picture that is added to it, which makes it lighter.
 * HOW: The grey is put into all three colours of a box of 320 by 240 pixels that mixes with what lies below. The
 *      packet that sets the mixing to adding is linked in after it and so is drawn before it; its bits depend on the
 *      graphics chip.
 * Entry: the grey, the place in the ordering table. Exit: the box and the packet with its mode are linked in.
 */
void ShadeSnowboardScreen(s32 shade, u32 *orderTable)
{
    FlatBox *box;
    DR_MODE *mode;

    shade |= shade << 16 | shade << 8;
    box = (FlatBox *)saucer_packet;
    box->tag = 0x03000000;
    box->colour = shade | 0x62000000;
    box->xy = 0xFF88FF60;
    box->size = 0x00F00140;
    AddPrim(orderTable, box);
    box++;
    mode = (DR_MODE *)box;
    SetDrawMode(mode, 1, 0, IS_NEW_CHIP ? 0x80 : 0x20, 0);
    AddPrim(orderTable, mode);
    saucer_packet = (u32 *)(mode + 1);
}

/*
 * @routine snobo2 800A71E0 FillSnowboardScreen
 * WHAT IT DOES: Fills the whole picture with a colour.
 * HOW: It is one box of 320 by 240 pixels, which covers what lies below. Of the colour only the lower three bytes are
 *      used.
 * Entry: the colour, the place in the ordering table. Exit: the box is linked in.
 */
void FillSnowboardScreen(u32 colour, u32 *orderTable)
{
    FlatBox *box;

    box = (FlatBox *)saucer_packet;
    box->tag = 0x03000000;
    box->colour = colour & 0xFFFFFF | 0x61000000;
    box->xy = 0xFF88FF60;
    box->size = 0x00F00140;
    AddPrim(orderTable, box);
    box++;
    saucer_packet = (u32 *)box;
}
