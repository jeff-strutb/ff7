/* The triangles the barrier breaks into: how each begins, and how they are moved and drawn. */
#include "breaking_barrier.h"
#include "gte.h"

#define DEPTH_BITS 14

/* A column of a matrix into the geometry processor's short vector, and its result back into one. */
#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
/* A vector of long numbers as the first corner. */
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")
/* Three colours, the last one also as the colour whose kind goes into the results. */
#define gte_ldrgb3c(a, b, c) __asm__ volatile("lwc2 $20,0(%0);lwc2 $21,0(%1);lwc2 $22,0(%2);lwc2 $6,0(%2)" : : "r"(a), "r"(b), "r"(c))

/* The product of two matrices, worked out in place of a call. */
#define gte_CompMatrix(a, b, result) \
    gte_SetRotMatrix(a); \
    gte_ldclmv(b); \
    gte_rtir(); \
    gte_stclmv(result); \
    gte_ldclmv((u8 *)(b) + 2); \
    gte_rtir(); \
    gte_stclmv((u8 *)(result) + 2); \
    gte_ldclmv((u8 *)(b) + 4); \
    gte_rtir(); \
    gte_stclmv((u8 *)(result) + 4); \
    gte_SetTransMatrix(a); \
    gte_ldlv0((u8 *)(b) + 0x14); \
    gte_rt(); \
    gte_stlvl((u8 *)(result) + 0x14)

void BuildDeBarrierPieceTurn(SVECTOR *turn, MATRIX *matrix, VECTOR *scale);

/*
 * @routine m_debaria 801B0054 BreakDeBarrierTriangles
 * WHAT IT DOES: Readies a loose piece for every triangle of the barrier's model.
 * HOW: A piece remembers the middle of its triangle. The farther that is from the model's middle along z, the sooner the piece breaks off and
 *      the faster it falls. It gets a random tumble round x and z.
 * Entry: the working memory with the set and its next piece, the model's points, the list of triangles with their number in front.
 * Exit: the address after the list; the next piece moves on.
 */
BarrierTriangle *BreakDeBarrierTriangles(BarrierWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 set;
    s32 i;
    s32 piece;
    s32 x;
    s32 y;
    s32 z;
    s32 r;
    s32 divisor;
    SVECTOR *corner;
    BarrierTriangle *triangle;

    count = *list;
    piece = work->piece;
    set = work->set;
    triangle = (BarrierTriangle *)(list + 1);
    divisor = 25000;
    for (i = 0; i < count; i++) {
        corner = (SVECTOR *)(points + triangle->corners[0]);
        x = corner->vx;
        y = corner->vy;
        z = corner->vz;
        corner = (SVECTOR *)(points + triangle->corners[1]);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        corner = (SVECTOR *)(points + triangle->corners[2]);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        debarrier_pieces[set][piece].middle.vx = x;
        debarrier_pieces[set][piece].middle.vy = y;
        debarrier_pieces[set][piece].middle.vz = z;
        z = z * z / divisor;
        debarrier_pieces[set][piece].middle.pad = 10 - z;
        debarrier_pieces[set][piece].turn.vx = debarrier_pieces[set][piece].turn.vy = debarrier_pieces[set][piece].turn.vz = debarrier_pieces[set][piece].turn.pad = 0;
        r = rand();
        if (r & 0x800) {
            debarrier_pieces[set][piece].turnStepX = (r & 7) * 12;
        } else {
            debarrier_pieces[set][piece].turnStepX = -((r & 7) * 12);
        }
        debarrier_pieces[set][piece].fall = 0;
        if (r & 0x204080) {
            debarrier_pieces[set][piece].turnStepZ = (r >> 3 & 7) * 12;
        } else {
            debarrier_pieces[set][piece].turnStepZ = -((r >> 3 & 7) * 12);
        }
        debarrier_pieces[set][piece].fallStep = (z + 8) * ((r & 3) + 8);
        piece++;
        triangle++;
    }
    work->piece = piece;
    return triangle;
}

/*
 * @routine m_debaria 801B036C DrawDeBarrierTriangles
 * WHAT IT DOES: Draws and moves the triangles that have broken off.
 * HOW: Each one tumbles round its own middle and moves along z. A table tells how far its colours have gone to the far colour. It is gone after
 *      18 frames. While the battle stands still nothing moves.
 * Entry: the working memory, the model's points, the list of triangles with their number in front, the barrier's frame.
 * Exit: the address after the list; the packets are added and the packet pointer and the next piece move on.
 */
BarrierTriangle *DrawDeBarrierTriangles(BarrierWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 count;
    s32 set;
    s32 i;
    s32 piece;
    s32 shift;
    s32 fade;
    BarrierTriangle *triangle;
    POLY_G3 *packet;

    triangle = (BarrierTriangle *)(list + 1);
    piece = work->piece;
    packet = work->packet;
    count = *list;
    shift = DEPTH_BITS - work->shift;
    set = work->set;
    for (i = 0; i < count; i++, piece++, triangle++) {
        if (debarrier_pieces[set][piece].turn.pad < PIECE_FRAMES && debarrier_pieces[set][piece].middle.pad < frame) {
            work->middle = debarrier_pieces[set][piece].middle;
            work->corner0 = *(SVECTOR *)(points + triangle->corners[0]);
            work->corner0.vx -= work->middle.vx;
            work->corner0.vy -= work->middle.vy;
            work->corner0.vz -= work->middle.vz;
            work->corner1 = *(SVECTOR *)(points + triangle->corners[1]);
            work->corner1.vx -= work->middle.vx;
            work->corner1.vy -= work->middle.vy;
            work->corner1.vz -= work->middle.vz;
            work->corner2 = *(SVECTOR *)(points + triangle->corners[2]);
            work->corner2.vx -= work->middle.vx;
            work->corner2.vy -= work->middle.vy;
            work->corner2.vz -= work->middle.vz;
            work->pieceMatrix.t[0] = work->middle.vx;
            work->pieceMatrix.t[1] = work->middle.vy;
            work->pieceMatrix.t[2] = work->middle.vz;
            if (debarrier_pieces[set][piece].middle.pad < frame) {
                work->pieceMatrix.t[2] += debarrier_pieces[set][piece].fall;
                if (!battle_paused) {
                    debarrier_pieces[set][piece].turn.vx += debarrier_pieces[set][piece].turnStepX;
                    debarrier_pieces[set][piece].turn.vz += debarrier_pieces[set][piece].turnStepZ;
                    debarrier_pieces[set][piece].fall += debarrier_pieces[set][piece].fallStep;
                    debarrier_pieces[set][piece].turn.pad++;
                }
            }
            BuildDeBarrierPieceTurn(&debarrier_pieces[set][piece].turn, &work->pieceMatrix, &work->scale);
            gte_CompMatrix(&work->barrierMatrix, &work->pieceMatrix, &work->pieceMatrix);
            gte_SetRotMatrix(&work->pieceMatrix);
            gte_SetTransMatrix(&work->pieceMatrix);
            gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
            gte_rtpt();
            setPolyG3(packet);
            fade = debarrier_piece_fades[debarrier_pieces[set][piece].turn.pad];
            gte_nclip();
            gte_stopz(&work->facing);
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            gte_ldrgb3c(&triangle->colours[0], &triangle->colours[1], &triangle->colours[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&packet->r0, &packet->r1, &packet->r2);
            setcode(packet, 0x32);
            addPrim(work->order + (work->depth >> shift), packet);
            packet++;
        }
    }
    work->piece = piece;
    work->packet = packet;
    return triangle;
}

/*
 * @routine m_debaria 801B0B58 BuildDeBarrierPieceTurn
 * WHAT IT DOES: Makes the matrix of a piece's turn round all three axes.
 * HOW: The sines and cosines are multiplied out by hand. The scale is handed over but not used.
 * Entry: the turn, the matrix to fill, a scale. Exit: the matrix's nine numbers.
 */
void BuildDeBarrierPieceTurn(SVECTOR *turn, MATRIX *matrix, VECTOR *scale)
{
    s32 cosX;
    s32 cosY;
    s32 cosZ;
    s32 sinX;
    s32 sinY;
    s32 sinZ;
    s32 back;
    s32 cosZback;
    s32 sinZback;

    cosX = DeBarrierCosine(turn->vx);
    cosY = DeBarrierCosine(turn->vy);
    cosZ = DeBarrierCosine(turn->vz);
    sinX = DeBarrierSine(turn->vx);
    sinY = DeBarrierSine(turn->vy);
    sinZ = DeBarrierSine(turn->vz);
    back = -sinY;
    cosZback = cosZ * back >> 12;
    sinZback = sinZ * back >> 12;
    matrix->m[0][2] = sinY;
    matrix->m[0][0] = cosZ * cosY >> 12;
    matrix->m[1][0] = (sinZ * cosX >> 12) - (cosZback * sinX >> 12);
    matrix->m[2][0] = (sinZ * sinX >> 12) + (cosZback * cosX >> 12);
    matrix->m[0][1] = -sinZ * cosY >> 12;
    matrix->m[1][1] = (cosZ * cosX >> 12) + (sinZback * sinX >> 12);
    matrix->m[2][1] = (cosZ * sinX >> 12) - (sinZback * cosX >> 12);
    matrix->m[1][2] = -cosY * sinX >> 12;
    matrix->m[2][2] = cosY * cosX >> 12;
}
