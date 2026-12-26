/* Drawing the blocks of ice, whole or as pieces that fly off. A mesh is the size of its points in bytes, the points, a list of triangles and a
 * list of quads. Each list begins with its count. A face names its points by their distance in bytes from the first one. */
#include "shiva.h"

typedef struct {
    s16 points[3];              /* 00 */
    u16 texturePage;            /* 06 */
    u32 colour;                 /* 08: with the kind of the packet */
    u32 uv0;                    /* 0C: with the palette */
    u16 uv1, uv2;               /* 10 */
} IceTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 colour;                 /* 08: with the kind of the packet */
    u32 uv0;                    /* 0C: with the palette */
    u16 uv1, uv2, uv3;          /* 10 */
    u16 texturePage;            /* 16 */
} IceQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} IceTrianglePacket;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} IceQuadPacket;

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
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_LoadColour(a) gte_Address12(a); GTE("lwc2 $6,0($12)")
#define gte_LoadFade(v) gte_Address12(v); GTE("mtc2 $12,$8")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreColour(a) gte_Address12(a); GTE("swc2 $22,0($12)")
#define gte_StoreFacing(a) gte_Address12(a); GTE("swc2 $24,0($12)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_Facing() GTE("nop"); GTE("nop"); GTE("cop2 0x1400006")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_AverageFour() GTE("nop"); GTE("nop"); GTE("cop2 0x168002E")
#define gte_FadeOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0780010")

/* The face that is being drawn, by the list it is in. */
#define TRIANGLE ((IceTriangle *)face)
#define QUAD ((IceQuad *)face)

/*
 * @routine m_siva 801B1364 DrawShivaIceMesh
 * WHAT IT DOES: Draws a whole block of ice.
 * HOW: Goes through the triangles, then the quads. A face is left out when a corner lies too far out or when it shows its back. The depth of its
 *      middle picks an entry of the order table; the packet is linked in behind the one that entry points to, not at the entry itself.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
 *        Exit: the place behind the last packet.
 */
void *DrawShivaIceMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 flag;
    s32 facing;
    s32 depth;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    IceTrianglePacket *triangle;
    IceQuadPacket *quad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 4;
    triangle = packet;
    corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
            if (facing > 0) {
                gte_AverageThree();
                triangle->tag = 0x07000000;
                gte_StoreAverageDepth(&depth);
                addPrim(order[depth >> (14 - shift)], triangle);
                gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
                triangle->texturePage = TRIANGLE->texturePage;
                triangle->colour = TRIANGLE->colour;
                triangle->uv0 = TRIANGLE->uv0;
                triangle->uv1 = TRIANGLE->uv1;
                triangle->uv2 = TRIANGLE->uv2;
                triangle++;
            }
        }
        face += sizeof(IceTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    quad = (IceQuadPacket *)triangle;
    corner0 = (SVECTOR *)(points + QUAD->points[0]);
    corner1 = (SVECTOR *)(points + QUAD->points[1]);
    corner2 = (SVECTOR *)(points + QUAD->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
            if (facing >= 0) {
                gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
                gte_LoadCorner(points + QUAD->points[3]);
                gte_TransformOne();
                gte_StorePoint(&quad->point3);
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                quad->tag = 0x09000000;
                addPrim(order[depth >> (14 - shift)], quad);
                quad->colour = QUAD->colour;
                quad->uv0 = QUAD->uv0;
                quad->uv1 = QUAD->uv1;
                quad->uv2 = QUAD->uv2;
                quad->uv3 = QUAD->uv3;
                quad->texturePage = QUAD->texturePage;
                quad++;
            }
        }
        face += sizeof(IceQuad);
    }
    return quad;
}

/*
 * @routine m_siva 801B1760 DrawShivaIcePieces
 * WHAT IT DOES: Draws a block of ice as pieces, every triangle where its own matrix puts it.
 * HOW: The corners are measured from the triangle's middle, so that it turns about itself. Both sides are drawn, half clear, and the colour goes
 *      to the far colour by the request's fade. The packet is linked in as in DrawShivaIceMesh.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrices of
 *        the pieces. Exit: the place behind the last packet.
 */
void *DrawShivaIcePieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrix)
{
    s32 flag;
    s32 depth;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    IceTrianglePacket *triangle;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 4;
    triangle = packet;
    corner0 = (SVECTOR *)(points + TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        shiva_ice_face_work->middle.vx = (corner0->vx + corner1->vx + corner2->vx) / 3;
        shiva_ice_face_work->middle.vy = (corner0->vy + corner1->vy + corner2->vy) / 3;
        shiva_ice_face_work->middle.vz = (corner0->vz + corner1->vz + corner2->vz) / 3;
        shiva_ice_face_work->corners[0].vx = corner0->vx - shiva_ice_face_work->middle.vx;
        shiva_ice_face_work->corners[0].vy = corner0->vy - shiva_ice_face_work->middle.vy;
        shiva_ice_face_work->corners[0].vz = corner0->vz - shiva_ice_face_work->middle.vz;
        shiva_ice_face_work->corners[1].vx = corner1->vx - shiva_ice_face_work->middle.vx;
        shiva_ice_face_work->corners[1].vy = corner1->vy - shiva_ice_face_work->middle.vy;
        shiva_ice_face_work->corners[1].vz = corner1->vz - shiva_ice_face_work->middle.vz;
        shiva_ice_face_work->corners[2].vx = corner2->vx - shiva_ice_face_work->middle.vx;
        shiva_ice_face_work->corners[2].vy = corner2->vy - shiva_ice_face_work->middle.vy;
        shiva_ice_face_work->corners[2].vz = corner2->vz - shiva_ice_face_work->middle.vz;
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        matrix++;
        gte_LoadCorners(&shiva_ice_face_work->corners[0], &shiva_ice_face_work->corners[1], &shiva_ice_face_work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->texturePage = TRIANGLE->texturePage | 0x20;
            gte_LoadColour(&TRIANGLE->colour);
            gte_LoadFade(request->fade);
            gte_FadeOne();
            gte_StoreColour(&triangle->colour);
            setcode(triangle, 0x26);
            triangle->uv0 = TRIANGLE->uv0;
            triangle->uv1 = TRIANGLE->uv1;
            triangle->uv2 = TRIANGLE->uv2;
            triangle++;
        }
        face += sizeof(IceTriangle);
    }
    return triangle;
}
