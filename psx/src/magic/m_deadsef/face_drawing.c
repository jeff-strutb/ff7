/* Drawing a part of the body whose faces have come apart. The part's model still gives the textures and colours, in four lists: textured
 * triangles, textured quads, shaded triangles and shaded quads. Each list begins with its count. The corners come from the scene's own tables. */
#include "dead_sephiroth.h"

typedef struct {
    s16 points[3];              /* 00 */
    s16 shade;                  /* 06: only the low byte counts */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

typedef struct {
    s16 points[3];              /* 00 */
    s16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} ShadedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 colours[4];             /* 08 */
} ShadedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
} PsxShadedTriangle;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} PsxShadedQuad;

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of
 * assembly is a statement of its own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_LoadColour(a) gte_Address12(a); GTE("lwc2 $6,0($12)")
#define gte_LoadColours(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $20,0($12)"); GTE("lwc2 $21,0($13)"); GTE("lwc2 $22,0($14)"); GTE("lwc2 $6,0($14)")
#define gte_LoadFade(v) gte_Address12(v); GTE("mtc2 $12,$8")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreColour(a) gte_Address12(a); GTE("swc2 $22,0($12)")
#define gte_StoreColours(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $20,0($12)"); GTE("swc2 $21,0($13)"); GTE("swc2 $22,0($14)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_AverageFour() GTE("nop"); GTE("nop"); GTE("cop2 0x168002E")
#define gte_FadeOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0780010")
#define gte_FadeThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0F8002A")

/* The face that is being drawn, by the list it is in. */
#define TEXTURED_TRIANGLE ((TexturedTriangle *)face)
#define TEXTURED_QUAD ((TexturedQuad *)face)
#define SHADED_TRIANGLE ((ShadedTriangle *)face)
#define SHADED_QUAD ((ShadedQuad *)face)

/* A corner of the running face in the battle: the face's middle and the way from there to the corner. */
#define PLACE_CORNER(n, from) \
    dead_sephiroth_face_corners[n].vx = corner[from].vx + middle->vx; \
    dead_sephiroth_face_corners[n].vy = corner[from].vy + middle->vy; \
    dead_sephiroth_face_corners[n].vz = corner[from].vz + middle->vz

/*
 * @routine m_deadsef 801B0060 DrawDeadSephirothPart
 * WHAT IT DOES: Draws one part of the body from faces that move on their own.
 * HOW: Goes through the four lists of the model. A face's corners are its middle and four ways from there, which three tables hold together with
 *      how white the face is. A face is left out when a corner lies too far out; its back shows too. The depth of its middle gives its place
 *      in the order. The whiteness mixes the colours with the far colour; textured faces take it only when they use their own shade.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, and where the
 *        pointers into the three tables are kept. Exit: the place behind the last packet; the three pointers move on by the part's faces.
 */
void *DrawDeadSephirothPart(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR **corners, SVECTOR **middles, s16 **whitening)
{
    s32 flag;
    s32 depth;
    u32 colour;
    u8 *points;
    u8 *face;
    SVECTOR *corner;
    SVECTOR *middle;
    s16 *white;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    corner = *corners;
    middle = *middles;
    white = *whitening;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    triangle = packet;
    for (i = 0; i < count; i++) {
        PLACE_CORNER(0, 0);
        PLACE_CORNER(1, 1);
        PLACE_CORNER(2, 2);
        gte_LoadCorners(&dead_sephiroth_face_corners[0], &dead_sephiroth_face_corners[1], &dead_sephiroth_face_corners[2]);
        gte_TransformThree();
        corner += 4;
        middle++;
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->uv0 = TEXTURED_TRIANGLE->uv0;
            triangle->uv1 = TEXTURED_TRIANGLE->uv1;
            triangle->uv2 = TEXTURED_TRIANGLE->uv2;
            triangle->texturePage = texturePage;
            if (request->flags & DRAW_OWN_SHADE) {
                colour = TEXTURED_TRIANGLE->shade & 0xFF;
                colour = colour << 16 | 0x24000000 | colour << 8 | colour;
                if (*white) {
                    gte_LoadColour(&colour);
                    gte_LoadFade(*white);
                    gte_FadeOne();
                    gte_StoreColour(&triangle->colour);
                    setcode(triangle, 0x24);
                } else {
                    triangle->colour = colour;
                }
            } else {
                triangle->colour = colour << 16 | 0x24000000 | colour << 8 | colour;
            }
            if (request->flags & DRAW_HALF_CLEAR) {
                setcode(triangle, getcode(triangle) | 2);
            }
            triangle++;
        }
        white++;
        face += sizeof(TexturedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    quad = (PsxTexturedQuad *)triangle;
    for (i = 0; i < count; i++) {
        PLACE_CORNER(0, 0);
        PLACE_CORNER(1, 1);
        PLACE_CORNER(2, 2);
        gte_LoadCorners(&dead_sephiroth_face_corners[0], &dead_sephiroth_face_corners[1], &dead_sephiroth_face_corners[2]);
        gte_TransformThree();
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
            PLACE_CORNER(2, 3);
            gte_LoadCorner(&dead_sephiroth_face_corners[2]);
            gte_TransformOne();
            gte_StorePoint(&quad->point3);
            gte_AverageFour();
            gte_StoreAverageDepth(&depth);
            quad->tag = 0x09000000;
            addPrim(&order[depth >> (14 - shift)], quad);
            quad->uv0 = TEXTURED_QUAD->uv0;
            quad->uv1 = TEXTURED_QUAD->uv1;
            quad->uv2 = TEXTURED_QUAD->uv2;
            quad->uv3 = TEXTURED_QUAD->uv3;
            quad->texturePage = texturePage;
            if (request->flags & DRAW_OWN_SHADE) {
                colour = TEXTURED_QUAD->shade;
                colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                if (*white) {
                    gte_LoadColour(&colour);
                    gte_LoadFade(*white);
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
        corner += 4;
        middle++;
        white++;
        face += sizeof(TexturedQuad);
    }
    count = *(s16 *)face;
    face += 4;
    shadedTriangle = (PsxShadedTriangle *)quad;
    for (i = 0; i < count; i++) {
        PLACE_CORNER(0, 0);
        PLACE_CORNER(1, 1);
        PLACE_CORNER(2, 2);
        gte_LoadCorners(&dead_sephiroth_face_corners[0], &dead_sephiroth_face_corners[1], &dead_sephiroth_face_corners[2]);
        gte_TransformThree();
        corner += 4;
        middle++;
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            shadedTriangle->tag = 0x06000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], shadedTriangle);
            gte_StorePoints(&shadedTriangle->point0, &shadedTriangle->point1, &shadedTriangle->point2);
            if (*white) {
                gte_LoadColours(&SHADED_TRIANGLE->colours[0], &SHADED_TRIANGLE->colours[1], &SHADED_TRIANGLE->colours[2]);
                gte_LoadFade(*white);
                gte_FadeThree();
                gte_StoreColours(&shadedTriangle->colour0, &shadedTriangle->colour1, &shadedTriangle->colour2);
                setcode(shadedTriangle, 0x30);
            } else {
                shadedTriangle->colour0 = SHADED_TRIANGLE->colours[0];
                shadedTriangle->colour1 = SHADED_TRIANGLE->colours[1];
                shadedTriangle->colour2 = SHADED_TRIANGLE->colours[2];
            }
            if (request->flags & DRAW_HALF_CLEAR) {
                setcode(shadedTriangle, getcode(shadedTriangle) | 2);
            }
            shadedTriangle++;
        }
        white++;
        face += sizeof(ShadedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    shadedQuad = (PsxShadedQuad *)shadedTriangle;
    for (i = 0; i < count; i++) {
        PLACE_CORNER(0, 0);
        PLACE_CORNER(1, 1);
        PLACE_CORNER(2, 2);
        gte_LoadCorners(&dead_sephiroth_face_corners[0], &dead_sephiroth_face_corners[1], &dead_sephiroth_face_corners[2]);
        gte_TransformThree();
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_StorePoints(&shadedQuad->point0, &shadedQuad->point1, &shadedQuad->point2);
            PLACE_CORNER(2, 3);
            gte_LoadCorner(&dead_sephiroth_face_corners[2]);
            gte_TransformOne();
            gte_StorePoint(&shadedQuad->point3);
            gte_AverageFour();
            gte_StoreAverageDepth(&depth);
            shadedQuad->tag = 0x08000000;
            addPrim(&order[depth >> (14 - shift)], shadedQuad);
            if (*white) {
                gte_LoadColours(&SHADED_QUAD->colours[0], &SHADED_QUAD->colours[1], &SHADED_QUAD->colours[2]);
                gte_LoadFade(*white);
                gte_FadeThree();
                gte_StoreColours(&shadedQuad->colour0, &shadedQuad->colour1, &shadedQuad->colour2);
                gte_LoadColour(&SHADED_QUAD->colours[3]);
                gte_LoadFade(*white);
                gte_FadeOne();
                gte_StoreColour(&shadedQuad->colour3);
                setcode(shadedQuad, 0x38);
            } else {
                shadedQuad->colour0 = SHADED_QUAD->colours[0];
                shadedQuad->colour1 = SHADED_QUAD->colours[1];
                shadedQuad->colour2 = SHADED_QUAD->colours[2];
                shadedQuad->colour3 = SHADED_QUAD->colours[3];
            }
            if (request->flags & DRAW_HALF_CLEAR) {
                setcode(shadedQuad, getcode(shadedQuad) | 2);
            }
            shadedQuad++;
        }
        corner += 4;
        middle++;
        white++;
        face += sizeof(ShadedQuad);
    }
    *corners = corner;
    *middles = middle;
    *whitening = white;
    return shadedQuad;
}
