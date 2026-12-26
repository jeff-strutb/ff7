/* Drawing the model of the enemy skill ????. A model is the size of its corners in bytes, the corners, and four lists of faces: triangles and
 * quads with a texture, then the same with colours. Each list begins with its count. A face names its corners by their distance in bytes from
 * the first one. */
#include "question_marks.h"
#include "gte.h"

typedef struct {
    u16 points[3];              /* 00 */
    u16 unk06;                  /* 06 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u16 unk12;                  /* 12 */
} TexturedQuad;

typedef struct {
    u16 points[3];              /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} ShadedTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 colours[4];             /* 08 */
} ShadedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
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

#define CORNER(offset) (*(SVECTOR *)(corners + (offset)))

/*
 * @routine m_hatena 801B0074 DrawQuestionMarksTexturedTriangles
 * WHAT IT DOES: Draws the triangles with a texture of the model of the skill ????.
 * HOW: For each face copies its corners to the work area and projects them. A face that shows its front gets a packet with one fixed
 *      colour, half clear; its middle depth gives its place in the order.
 * Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
 *        count of faces in the work area move on.
 */
void *DrawQuestionMarksTexturedTriangles(ModelDrawWork *work, u8 *corners, s32 *list)
{
    s32 count;
    s32 faceIndex;
    s32 i;
    PsxTexturedTriangle *packet;
    TexturedTriangle *face;
    s32 shift;
    u32 colour;

    count = *list & 0xFFFF;
    faceIndex = work->faceIndex;
    shift = 14 - work->depthShift;
    colour = 0x26808080;
    face = (TexturedTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, faceIndex++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        setlen(packet, 7);
        packet->colour = colour;
        packet->uv1 = face->uv1 | work->textureBits;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->faceIndex = faceIndex;
    work->packet = packet;
    return face;
}

/*
 * @routine m_hatena 801B02AC DrawQuestionMarksTexturedQuads
 * WHAT IT DOES: Draws the quads with a texture of the model of the skill ????.
 * HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
 * Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
 *        count of faces in the work area move on.
 */
void *DrawQuestionMarksTexturedQuads(ModelDrawWork *work, u8 *corners, s32 *list)
{
    s32 count;
    s32 faceIndex;
    s32 i;
    PsxTexturedQuad *packet;
    TexturedQuad *face;
    s32 shift;
    u32 colour;

    count = *list & 0xFFFF;
    faceIndex = work->faceIndex;
    shift = 14 - work->depthShift;
    colour = 0x2E808080;
    face = (TexturedQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, faceIndex++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        work->corner3 = CORNER(face->points[3]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        setlen(packet, 9);
        packet->colour = colour;
        packet->uv1 = face->uv1 | work->textureBits;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        packet->uv3 = face->uv3;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corner3);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->faceIndex = faceIndex;
    work->packet = packet;
    return face;
}

/*
 * @routine m_hatena 801B0544 DrawQuestionMarksShadedTriangles
 * WHAT IT DOES: Draws the triangles with a colour at each corner of the model of the skill ????.
 * HOW: As for those with a texture. The count of this list is a whole word.
 * Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
 *        count of faces in the work area move on.
 */
void *DrawQuestionMarksShadedTriangles(ModelDrawWork *work, u8 *corners, s32 *list)
{
    s32 count;
    s32 faceIndex;
    s32 i;
    PsxShadedTriangle *packet;
    ShadedTriangle *face;
    s32 shift;

    count = *list;
    faceIndex = work->faceIndex;
    shift = 14 - work->depthShift;
    face = (ShadedTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, faceIndex++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        setPolyG3(packet);
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->faceIndex = faceIndex;
    work->packet = packet;
    return face;
}

/*
 * @routine m_hatena 801B0764 DrawQuestionMarksShadedQuads
 * WHAT IT DOES: Draws the quads with a colour at each corner of the model of the skill ????.
 * HOW: As for those with a texture.
 * Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
 *        count of faces in the work area move on.
 */
void *DrawQuestionMarksShadedQuads(ModelDrawWork *work, u8 *corners, s32 *list)
{
    s32 count;
    s32 faceIndex;
    s32 i;
    PsxShadedQuad *packet;
    ShadedQuad *face;
    s32 shift;

    count = *list & 0xFFFF;
    faceIndex = work->faceIndex;
    shift = 14 - work->depthShift;
    face = (ShadedQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, faceIndex++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        work->corner3 = CORNER(face->points[3]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        packet->colour3 = face->colours[3];
        setPolyG4(packet);
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corner3);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->faceIndex = faceIndex;
    work->packet = packet;
    return face;
}

/*
 * @routine m_hatena 801B09E4 DrawQuestionMarksModel
 * WHAT IT DOES: Draws all faces of the model of the skill ????.
 * HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
 *      are drawn.
 * Entry: the work area, with the model, the order, the shift and the packet pointer. Exit: the place behind the last packet.
 */
void *DrawQuestionMarksModel(ModelDrawWork *work)
{
    u8 *corners;
    s32 *list;

    corners = (u8 *)(work->model + 1);
    list = (s32 *)(corners + *work->model);
    work->textureBits = *list & ~0xFFFF;
    work->faceIndex = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawQuestionMarksTexturedTriangles(work, corners, list);
    list = DrawQuestionMarksTexturedQuads(work, corners, list);
    list = DrawQuestionMarksShadedTriangles(work, corners, list);
    list = DrawQuestionMarksShadedQuads(work, corners, list);
    ResetStack();
    return work->packet;
}
