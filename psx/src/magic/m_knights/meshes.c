/* The meshes this summon draws in ways of its own. A mesh is the size of its points in bytes, the points, and its lists of faces.
 * A face names its points by their distance in bytes from the first one. */
#include "knights.h"

#define DRAW_BOTH_SIDES 0x20
#define DRAW_UPSIDE_DOWN 0x200          /* turns the texture of a tunnel's section over */

#define SCREEN_WIDTH 320
#define SCREEN_BOTTOM 167
#define TUNNEL_PAGE 44

typedef struct {
    s16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

/* The drawing command, with its colour and points as words. */
typedef struct {
    u32 tag, colour;
    u32 point0; u8 u0, v0; u16 palette;
    u32 point1; u8 u1, v1; u16 texturePage;
    u32 point2; u8 u2, v2; u16 pad2;
    u32 point3; u8 u3, v3; u16 pad3;
} PsxTexturedQuad;

/* The two bytes of a texture place, set as one; the first corner's come with the palette. */
#define setTexture0(p, w) (*(u32 *)&(p)->u0 = (w))
#define setTexture1(p, w) (*(u16 *)&(p)->u1 = (w))
#define setTexture2(p, w) (*(u16 *)&(p)->u2 = (w))
#define setTexture3(p, w) (*(u16 *)&(p)->u3 = (w))

typedef struct {
    SVECTOR corners[4];         /* 00 */
    SVECTOR middle;             /* 20 */
} ShellPieceWork;

typedef struct {
    SVECTOR corners[4];         /* 00 */
    DVECTOR points[4];          /* 20: on the screen */
} TunnelWork;

extern SVECTOR *tube_corners;
extern ShellPieceWork *shell_piece_work;
extern TunnelWork *tunnel_face_work;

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
#define TEXTURED_TRIANGLE ((TexturedTriangle *)face)
#define TEXTURED_QUAD ((TexturedQuad *)face)

/*
 * @routine m_knights 801B0DA8 DrawKnightsTube
 * WHAT IT DOES: Draws a tube of light that sinks through the ground.
 * HOW: Only the list of textured quads is read. Every point is moved down first. A quad with one of its first three corners under the
 *      ground goes in the order list for that; the others go behind everything. The texture can be turned over, so that two
 *      tubes, one above the other, meet at their edges. A fade mixes a quad's own shade with the far colour.
 * Entry: what to draw, two values that are not used, the place for the packets, how far down the tube is moved, whether the texture is
 *        turned over. Exit: the place behind the last packet.
 */
void *DrawKnightsTube(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, s32 sink, s32 flip)
{
    s32 flag;
    s32 facing;
    u32 colour;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedQuad *quad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    count = *(s16 *)face;
    face += 4;
    quad = packet;
    corner0 = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
    for (i = 0; i < count; i++) {
        tube_corners[0].vx = corner0->vx;
        tube_corners[0].vy = corner0->vy + sink;
        tube_corners[0].vz = corner0->vz;
        tube_corners[1].vx = corner1->vx;
        tube_corners[1].vy = corner1->vy + sink;
        tube_corners[1].vz = corner1->vz;
        tube_corners[2].vx = corner2->vx;
        tube_corners[2].vy = corner2->vy + sink;
        tube_corners[2].vz = corner2->vz;
        gte_LoadCorners(&tube_corners[0], &tube_corners[1], &tube_corners[2]);
        gte_TransformThree();
        if (tube_corners[0].vy > 0 || tube_corners[1].vy > 0 || tube_corners[2].vy > 0) {
            order = UNDER_GROUND;
        } else {
            order = BEHIND_ALL;
        }
        corner0 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing >= 0) {
                gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
                tube_corners[3].vx = ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vx;
                tube_corners[3].vy = ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vy + sink;
                tube_corners[3].vz = ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vz;
                gte_LoadCorner(&tube_corners[3]);
                gte_TransformOne();
                gte_StorePoint(&quad->point3);
                quad->tag = 0x09000000;
                addPrim(order, quad);
                setTexture0(quad, TEXTURED_QUAD->uv0);
                setTexture1(quad, TEXTURED_QUAD->uv1);
                setTexture2(quad, TEXTURED_QUAD->uv2);
                setTexture3(quad, TEXTURED_QUAD->uv3);
                if (flip) {
                    quad->v0 = ~(quad->v0 + 2);
                    quad->v1 = ~(quad->v1 + 2);
                    quad->v2 = ~(quad->v2 + 2);
                    quad->v3 = ~(quad->v3 + 2);
                }
                quad->texturePage = texturePage;
                if (request->flags & DRAW_OWN_SHADE) {
                    colour = TEXTURED_QUAD->shade;
                    colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                    if (request->fade) {
                        gte_LoadColour(&colour);
                        gte_LoadFade(request->fade);
                        gte_FadeOne();
                        gte_StoreColour(&quad->colour);
                        setcode(quad, 0x2C);
                    } else {
                        quad->colour = colour;
                    }
                } else {
                    colour = request->fade & 0xFF;
                    quad->colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                }
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(quad, getcode(quad) | 2);
                }
                quad++;
            }
        }
        face += sizeof(TexturedQuad);
    }
    return quad;
}

/*
 * @routine m_knights 801B1244 DrawKnightsShellPieces
 * WHAT IT DOES: Draws the pieces of the shell that breaks apart.
 * HOW: Every triangle of the model is a piece with a matrix and a colour of its own. Its corners are measured from its own middle before
 *      they go through the matrix, so that it turns about itself. It comes out as a flat triangle without its texture. A piece is left
 *      out when a corner lies too far out or when it shows its back.
 * Entry: the request with the model, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
 *        packets, a matrix and a colour for every piece. Exit: the place behind the last packet.
 */
void *DrawKnightsShellPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrices, u32 *colours)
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
    PsxFlatTriangle *triangle;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 4;
    triangle = packet;
    corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        shell_piece_work->middle.vx = (corner0->vx + corner1->vx + corner2->vx) / 3;
        shell_piece_work->middle.vy = (corner0->vy + corner1->vy + corner2->vy) / 3;
        shell_piece_work->middle.vz = (corner0->vz + corner1->vz + corner2->vz) / 3;
        shell_piece_work->corners[0].vx = corner0->vx - shell_piece_work->middle.vx;
        shell_piece_work->corners[0].vy = corner0->vy - shell_piece_work->middle.vy;
        shell_piece_work->corners[0].vz = corner0->vz - shell_piece_work->middle.vz;
        shell_piece_work->corners[1].vx = corner1->vx - shell_piece_work->middle.vx;
        shell_piece_work->corners[1].vy = corner1->vy - shell_piece_work->middle.vy;
        shell_piece_work->corners[1].vz = corner1->vz - shell_piece_work->middle.vz;
        shell_piece_work->corners[2].vx = corner2->vx - shell_piece_work->middle.vx;
        shell_piece_work->corners[2].vy = corner2->vy - shell_piece_work->middle.vy;
        shell_piece_work->corners[2].vz = corner2->vz - shell_piece_work->middle.vz;
        gte_SetTurn(matrices);
        gte_SetPlace(matrices);
        matrices++;
        gte_LoadCorners(&shell_piece_work->corners[0], &shell_piece_work->corners[1], &shell_piece_work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_Facing();
            gte_StoreFacing(&facing);
            if (facing > 0) {
                gte_AverageThree();
                triangle->tag = 0x04000000;
                gte_StoreAverageDepth(&depth);
                addPrim(&order[depth >> (14 - shift)], triangle);
                gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
                triangle->colour = *colours;
                triangle++;
            }
        }
        face += sizeof(TexturedTriangle);
        colours++;
    }
    return triangle;
}

/*
 * @routine m_knights 801B15E8 DrawKnightsTunnelSection
 * WHAT IT DOES: Draws a section of the tunnel at its distance.
 * HOW: Only the list of textured quads is read. The section's distance is added to every point. A quad is left out when it lies
 *      beside the screen as a whole. The texture places are doubled across, and turned over when the request says so. A fade mixes a
 *      quad's own shade with the far colour.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
 *        packets. Exit: the place behind the last packet.
 */
void *DrawKnightsTunnelSection(TunnelDrawRequest *request, u32 *order, s32 shift, void *packet)
{
    MATRIX unused;              /* never touched, but it takes its place on the stack */
    s32 flag;
    s32 facing;
    s32 depth;
    u32 colour;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    s16 distance;
    PsxTexturedQuad *quad;

    points = (u8 *)(request->model.model + 1);
    face = points + *request->model.model;
    face += 4;
    count = *(s16 *)face;
    face += 4;
    quad = packet;
    corner0 = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
    distance = request->places->vz;
    for (i = 0; i < count; i++) {
        tunnel_face_work->corners[0].vx = corner0->vx;
        tunnel_face_work->corners[0].vy = corner0->vy;
        tunnel_face_work->corners[0].vz = distance + corner0->vz;
        tunnel_face_work->corners[1].vx = corner1->vx;
        tunnel_face_work->corners[1].vy = corner1->vy;
        tunnel_face_work->corners[1].vz = distance + corner1->vz;
        tunnel_face_work->corners[2].vx = corner2->vx;
        tunnel_face_work->corners[2].vy = corner2->vy;
        tunnel_face_work->corners[2].vz = distance + corner2->vz;
        gte_LoadCorners(&tunnel_face_work->corners[0], &tunnel_face_work->corners[1], &tunnel_face_work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        if (flag & TOO_FAR_OUT) {
            face += sizeof(TexturedQuad);
            continue;
        }
        if (request->model.flags & DRAW_BOTH_SIDES) {
            facing = 1;
        } else {
            gte_Facing();
            gte_StoreFacing(&facing);
        }
        if (facing >= 0) {
            gte_StorePoints(&tunnel_face_work->points[0], &tunnel_face_work->points[1], &tunnel_face_work->points[2]);
            tunnel_face_work->corners[3].vx = ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vx;
            tunnel_face_work->corners[3].vy = ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vy;
            tunnel_face_work->corners[3].vz = distance + ((SVECTOR *)(points + TEXTURED_QUAD->points[3]))->vz;
            gte_LoadCorner(&tunnel_face_work->corners[3]);
            gte_TransformOne();
            gte_StorePoint(&tunnel_face_work->points[3]);
            if ((tunnel_face_work->points[0].vx >= 0 || tunnel_face_work->points[1].vx >= 0 || tunnel_face_work->points[2].vx >= 0 || tunnel_face_work->points[3].vx >= 0)
                && (tunnel_face_work->points[0].vx <= SCREEN_WIDTH || tunnel_face_work->points[1].vx <= SCREEN_WIDTH || tunnel_face_work->points[2].vx <= SCREEN_WIDTH || tunnel_face_work->points[3].vx <= SCREEN_WIDTH)
                && (tunnel_face_work->points[0].vy >= 0 || tunnel_face_work->points[1].vy >= 0 || tunnel_face_work->points[2].vy >= 0 || tunnel_face_work->points[3].vy >= 0)
                && (tunnel_face_work->points[0].vy < SCREEN_BOTTOM || tunnel_face_work->points[1].vy < SCREEN_BOTTOM || tunnel_face_work->points[2].vy < SCREEN_BOTTOM || tunnel_face_work->points[3].vy < SCREEN_BOTTOM)) {
                quad->point0 = *(u32 *)&tunnel_face_work->points[0];
                quad->point1 = *(u32 *)&tunnel_face_work->points[1];
                quad->point2 = *(u32 *)&tunnel_face_work->points[2];
                quad->point3 = *(u32 *)&tunnel_face_work->points[3];
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                quad->tag = 0x09000000;
                addPrim(&order[depth >> (14 - shift)], quad);
                setTexture0(quad, TEXTURED_QUAD->uv0);
                setTexture1(quad, TEXTURED_QUAD->uv1);
                setTexture2(quad, TEXTURED_QUAD->uv2);
                setTexture3(quad, TEXTURED_QUAD->uv3);
                quad->u0 *= 2;
                quad->u1 *= 2;
                quad->u2 *= 2;
                quad->u3 *= 2;
                if (request->model.flags & DRAW_UPSIDE_DOWN) {
                    quad->v0 = ~(quad->v0 + 2);
                    quad->v1 = ~(quad->v1 + 2);
                    quad->v2 = ~(quad->v2 + 2);
                    quad->v3 = ~(quad->v3 + 2);
                }
                quad->texturePage = TUNNEL_PAGE;
                if (request->model.flags & DRAW_OWN_SHADE) {
                    colour = TEXTURED_QUAD->shade;
                    colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                    if (request->model.fade) {
                        gte_LoadColour(&colour);
                        gte_LoadFade(request->model.fade);
                        gte_FadeOne();
                        gte_StoreColour(&quad->colour);
                        setcode(quad, 0x2C);
                    } else {
                        quad->colour = colour;
                    }
                } else {
                    colour = request->model.fade & 0xFF;
                    quad->colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                }
                if (request->model.flags & DRAW_HALF_CLEAR) {
                    setcode(quad, getcode(quad) | 2);
                }
                quad++;
            }
        }
        face += sizeof(TexturedQuad);
    }
    return quad;
}
