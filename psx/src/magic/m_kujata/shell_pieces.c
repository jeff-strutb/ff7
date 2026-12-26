/* Drawing the shell round the summon as loose triangles. Each one is turned by one matrix for all of them, but moves on
 * its own. The matrices are put together with the geometry processor right in the loops. */
#include "kjata.h"

/* A textured triangle of a mesh. It names its corners by their distance in bytes from the first point. */
typedef struct {
    s16 points[3];              /* 00 */
    s16 shade;                  /* 06 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

/* Working memory for one triangle, in the fast RAM. */
typedef struct {
    SVECTOR corners[3];         /* 00: seen from the triangle's middle */
    u8 unk18[8];                /* 18 */
    volatile SVECTOR center;    /* 20 */
    MATRIX matrix;              /* 28 */
} PieceWork;

#define PIECE_WORK ((PieceWork *)0x1F800300)
#define LIGHTNING_PAGE 44               /* the texture page with the lightning, half clear */
#define LIGHTNING_PALETTE 0x78080000

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of
 * assembly is a statement of its own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_SetTurn(m) gte_Address12(m); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); GTE("ctc2 $14,$1"); \
    GTE("lw $13,8($12)"); GTE("lw $14,12($12)"); GTE("lw $15,16($12)"); \
    GTE("ctc2 $13,$2"); GTE("ctc2 $14,$3"); GTE("ctc2 $15,$4")
#define gte_SetPlace(m) gte_Address12(m); \
    GTE("lw $13,20($12)"); GTE("lw $14,24($12)"); GTE("ctc2 $13,$5"); GTE("lw $15,28($12)"); \
    GTE("ctc2 $14,$6"); GTE("ctc2 $15,$7")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_LoadColour(a) gte_Address12(a); GTE("lwc2 $6,0($12)")
#define gte_LoadFade(v) gte_Address12(v); GTE("mtc2 $12,$8")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreColour(a) gte_Address12(a); GTE("swc2 $22,0($12)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_FadeOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0780010")

/* One column of a matrix, or a matrix's place, through the matrix that is set. */
#define gte_LoadColumn(a) gte_Address12(a); \
    GTE("lhu $13,0($12)"); GTE("lhu $14,6($12)"); GTE("lhu $15,12($12)"); \
    GTE("mtc2 $13,$9"); GTE("mtc2 $14,$10"); GTE("mtc2 $15,$11")
#define gte_TurnColumn() GTE("nop"); GTE("nop"); GTE("cop2 0x049E012")
#define gte_StoreColumn(a) gte_Address12(a); \
    GTE("mfc2 $13,$9"); GTE("mfc2 $14,$10"); GTE("mfc2 $15,$11"); \
    GTE("sh $13,0($12)"); GTE("sh $14,6($12)"); GTE("sh $15,12($12)")
#define gte_LoadPlace(a) gte_Address12(a); \
    GTE("lhu $14,4($12)"); GTE("lhu $13,0($12)"); GTE("sll $14,$14,16"); GTE("or $13,$13,$14"); \
    GTE("mtc2 $13,$0"); GTE("lwc2 $1,8($12)")
#define gte_TurnAndMove() GTE("nop"); GTE("nop"); GTE("cop2 0x0480012")
#define gte_StorePlace(a) gte_Address12(a); \
    GTE("swc2 $9,0($12)"); GTE("swc2 $10,4($12)"); GTE("swc2 $11,8($12)")

/* result = parent * own, both the turn and the place. */
#define gte_CompMatrix(parent, own, result) \
    gte_SetTurn(parent); \
    gte_LoadColumn(&(own)->m[0][0]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][0]); \
    gte_LoadColumn(&(own)->m[0][1]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][1]); \
    gte_LoadColumn(&(own)->m[0][2]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][2]); \
    gte_SetPlace(parent); \
    gte_LoadPlace(&(own)->t[0]); gte_TurnAndMove(); gte_StorePlace(&(result)->t[0])

/* The face that is being drawn. */
#define TRIANGLE ((TexturedTriangle *)face)

/* The middle of a triangle, and its corners seen from there. */
#define TAKE_APART(work, a, b, c) \
    (work)->center.vx = ((a)->vx + (b)->vx + (c)->vx) / 3; \
    (work)->center.vy = ((a)->vy + (b)->vy + (c)->vy) / 3; \
    (work)->center.vz = ((a)->vz + (b)->vz + (c)->vz) / 3; \
    (work)->corners[0].vx = (a)->vx - (work)->center.vx; \
    (work)->corners[0].vy = (a)->vy - (work)->center.vy; \
    (work)->corners[0].vz = (a)->vz - (work)->center.vz; \
    (work)->corners[1].vx = (b)->vx - (work)->center.vx; \
    (work)->corners[1].vy = (b)->vy - (work)->center.vy; \
    (work)->corners[1].vz = (b)->vz - (work)->center.vz; \
    (work)->corners[2].vx = (c)->vx - (work)->center.vx; \
    (work)->corners[2].vy = (c)->vy - (work)->center.vy; \
    (work)->corners[2].vz = (c)->vz - (work)->center.vz

/*
 * @routine m_kujata 801B1348 DrawKjataLightningShell
 * WHAT IT DOES: Draws the shell while the pieces of the lightning move into their places in it.
 * HOW: Each triangle goes from a place on the lightning to the triangle's own place, moved outwards. It is drawn
 *      with a piece of the lightning's texture, and once the fade begins with its own texture over it.
 * Entry: the model, the order table, the shift taken from 14 to make a depth coarser, the place for the packets, where
 *        the pieces come from, how far out they end, the cuts of the lightning's texture, how far they are, how far the
 *        lightning has faded, the matrix of the view and the shell's own. Exit: the place behind the last packet.
 */
void *DrawKjataLightningShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *from, SVECTOR *to, TriangleCut *cut,
    s16 part, s16 fade, MATRIX *view, MATRIX *own)
{
    s32 flag;
    s32 depth;
    u32 colour;
    PieceWork *work;
    MATRIX *matrix;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedTriangle *triangle;

    SetFarColor(0, 0, 0);
    work = PIECE_WORK;
    matrix = &work->matrix;
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
    for (i = 0; i < count;) {
        TAKE_APART(work, corner0, corner1, corner2);
        own->t[0] = (work->center.vx + to->vx) * part + from->vx * (0x1000 - part) >> 12;
        own->t[1] = (work->center.vy + to->vy) * part + from->vy * (0x1000 - part) >> 12;
        own->t[2] = (work->center.vz + to->vz) * part + from->vz * (0x1000 - part) >> 12;
        to++;
        from++;
        gte_CompMatrix(view, own, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        i++;
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->texturePage = LIGHTNING_PAGE;
            colour = 0x808080;
            gte_LoadColour(&colour);
            gte_LoadFade(fade);
            gte_FadeOne();
            gte_StoreColour(&colour);
            triangle->colour = colour | 0x26000000;
            triangle->uv0 = cut->uv[0] | LIGHTNING_PALETTE;
            triangle->uv1 = cut->uv[1];
            triangle->uv2 = cut->uv[2];
            triangle++;
            if (fade) {
                triangle->tag = 0x07000000;
                addPrim(&order[depth >> (14 - shift)], triangle);
                gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
                triangle->texturePage = texturePage;
                colour = TRIANGLE->shade;
                colour = colour << 8 | colour | colour << 16;
                gte_LoadColour(&colour);
                gte_LoadFade(0x1000 - fade);
                gte_FadeOne();
                gte_StoreColour(&colour);
                triangle->colour = colour | 0x26000000;
                triangle->uv0 = TRIANGLE->uv0;
                triangle->uv1 = TRIANGLE->uv1;
                triangle->uv2 = TRIANGLE->uv2;
                triangle++;
            }
        }
        face += sizeof(TexturedTriangle);
        cut++;
    }
    return triangle;
}

/*
 * @routine m_kujata 801B1AF4 DrawKjataClosingShell
 * WHAT IT DOES: Draws the shell while its pieces come together.
 * HOW: Each triangle stands apart from its place by a part of its own way out. It has its own texture, and the
 *      lightning's over it while the fade lasts.
 * Entry: the model, the order table, the shift taken from 14, the place for the packets, the ways out, the cuts of the
 *        lightning's texture, how far out they are, the fade, the matrix of the view and the shell's own.
 *        Exit: the place behind the last packet.
 */
void *DrawKjataClosingShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way, TriangleCut *cut,
    s16 part, s16 fade, MATRIX *view, MATRIX *own)
{
    s32 flag;
    s32 depth;
    u32 colour;
    PieceWork *work;
    MATRIX *matrix;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedTriangle *triangle;

    SetFarColor(0, 0, 0);
    work = PIECE_WORK;
    matrix = &work->matrix;
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
    for (i = 0; i < count;) {
        TAKE_APART(work, corner0, corner1, corner2);
        own->t[0] = work->center.vx + (way->vx * part >> 12);
        own->t[1] = work->center.vy + (way->vy * part >> 12);
        own->t[2] = work->center.vz + (way->vz * part >> 12);
        way++;
        gte_CompMatrix(view, own, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        i++;
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->texturePage = texturePage;
            colour = TRIANGLE->shade;
            colour = colour | colour << 8 | colour << 16;
            gte_LoadColour(&colour);
            gte_LoadFade(fade);
            gte_FadeOne();
            gte_StoreColour(&colour);
            triangle->colour = colour | 0x26000000;
            triangle->uv0 = TRIANGLE->uv0;
            triangle->uv1 = TRIANGLE->uv1;
            triangle->uv2 = TRIANGLE->uv2;
            triangle++;
            if (fade) {
                triangle->tag = 0x07000000;
                addPrim(&order[depth >> (14 - shift)], triangle);
                gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
                triangle->texturePage = LIGHTNING_PAGE;
                colour = 0x808080;
                gte_LoadColour(&colour);
                gte_LoadFade(0x1000 - fade);
                gte_FadeOne();
                gte_StoreColour(&colour);
                triangle->colour = colour | 0x26000000;
                triangle->uv0 = cut->uv[0] | LIGHTNING_PALETTE;
                triangle->uv1 = cut->uv[1];
                triangle->uv2 = cut->uv[2];
                triangle++;
            }
        }
        face += sizeof(TexturedTriangle);
        cut++;
    }
    return triangle;
}

extern SpriteFrameRequest shell_burst_light_sprite;

/*
 * @routine m_kujata 801B2250 DrawKjataBurstingShell
 * WHAT IT DOES: Draws the shell while it bursts.
 * HOW: Each triangle flies out along its own way and fades. While it does, a light that grows sits on every second one.
 * Entry: the model, the order table, the shift taken from 14, the place for the packets, the ways out, how far out they
 *        are, the fade, the matrix of the view and the shell's own. Exit: the place behind the last packet.
 */
void *DrawKjataBurstingShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way,
    s16 part, s16 fade, MATRIX *view, MATRIX *own)
{
    s32 flag;
    s32 depth;
    u32 colour;
    PieceWork *work;
    MATRIX *matrix;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedTriangle *triangle;

    SetFarColor(0, 0, 0);
    work = PIECE_WORK;
    matrix = &work->matrix;
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        TAKE_APART(work, corner0, corner1, corner2);
        own->t[0] = work->center.vx + (way->vx * part >> 12);
        own->t[1] = work->center.vy + (way->vy * part >> 12);
        own->t[2] = work->center.vz + (way->vz * part >> 12);
        way++;
        gte_CompMatrix(view, own, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->texturePage = texturePage;
            colour = TRIANGLE->shade;
            colour = colour | colour << 8 | colour << 16;
            gte_LoadColour(&colour);
            gte_LoadFade(fade);
            gte_FadeOne();
            gte_StoreColour(&colour);
            triangle->colour = colour | 0x26000000;
            triangle->uv0 = TRIANGLE->uv0;
            triangle->uv1 = TRIANGLE->uv1;
            triangle->uv2 = TRIANGLE->uv2;
            triangle++;
            if (fade && !(i & 1)) {
                matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = fade * 2;
                matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] = 0;
                SetRotMatrix(matrix);
                triangle = DrawEffectSpriteFrame(&shell_burst_light_sprite, battle_frame->depths, 12, triangle);
            }
        }
        face += sizeof(TexturedTriangle);
    }
    return triangle;
}

/*
 * @routine m_kujata 801B292C DrawKjataGatheringLights
 * WHAT IT DOES: Draws a light at every second triangle of the shell while the burst pieces are drawn back.
 * HOW: The way out and the triangle's place shrink together, so all lights end in one point. The model itself is not
 *      drawn.
 * Entry: the model, the order table and the shift, both unused, the place for the packets, the ways out, how much of the
 *        distance is left, the matrix of the view, the shell's own, the light. Exit: the place behind the last packet.
 */
void *DrawKjataGatheringLights(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way,
    s16 part, MATRIX *view, MATRIX *own, SpriteFrameRequest *sprite)
{
    PieceWork *work;
    MATRIX *matrix;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;

    work = PIECE_WORK;
    matrix = &work->matrix;
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    for (i = 0; i < count; i += 2) {
        corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
        TAKE_APART(work, corner0, corner1, corner2);
        own->t[0] = (work->center.vx + way->vx) * part >> 12;
        own->t[1] = (work->center.vy + way->vy) * part >> 12;
        own->t[2] = (work->center.vz + way->vz) * part >> 12;
        way += 2;
        gte_CompMatrix(view, own, matrix);
        matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = 0x2000;
        matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] = 0;
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        packet = DrawEffectSpriteFrame(sprite, battle_frame->depths, 12, packet);
        face += 2 * sizeof(TexturedTriangle);
    }
    return packet;
}
