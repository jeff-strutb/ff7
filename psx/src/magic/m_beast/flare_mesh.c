/* The mesh of the balls of Beast Flare. Its colour goes from one to a second and from there to black. */
#include "beast_flare.h"
#include "gte.h"

/* A textured triangle of the mesh. */
typedef struct {
    u16 corner0, corner1, corner2; /* 00: in bytes from the first point */
    u16 unk06;                  /* 06 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1;                    /* 0C */
    u16 uv2;                    /* 0E */
} BeastFlareFace;

#define MESH_POINT(place) (*(SVECTOR *)(points + (place)))

/* Mixes a colour with the far colour that is set. */
#define MIX_COLOUR(from, part, to) \
    gte_ldrgb(from); \
    gte_lddp(part); \
    gte_dpcs(); \
    gte_strgb(to)

/*
 * @routine m_beast 801B0078 DrawBeastFlareFaces
 * WHAT IT DOES: Draws the textured triangles of a ball, half clear.
 * HOW: Faces that look away or lie too far out are left out. The colour is the same for the whole ball and is still worked out again for each face.
 * Entry: the working memory with the packet pointer, the colours and the texture page, the points, the list of faces. Exit: the end of the list; the
 *        packet pointer in the working memory moves on.
 */
s32 *DrawBeastFlareFaces(FlareWork *work, u8 *points, s32 *list)
{
    POLY_FT3 *packet;
    BeastFlareFace *face;
    s32 count;
    s32 shift;
    s32 i;

    count = *list & 0xFFFF;
    shift = 14 - work->shift;
    face = (BeastFlareFace *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->corner0);
        work->corners[1] = MESH_POINT(face->corner1);
        work->corners[2] = MESH_POINT(face->corner2);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 7);
        *(u32 *)&packet->u1 = face->uv1 | work->texturePage;
        *(u32 *)&packet->u0 = face->uv0;
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            continue;
        }
        gte_nclip();
        *(u16 *)&packet->u2 = face->uv2;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            SetFarColor(work->secondColour.r, work->secondColour.g, work->secondColour.b);
            MIX_COLOUR(&work->colour, work->firstBlend, &work->blended);
            if (work->secondBlend) {
                SetFarColor(0, 0, 0);
                MIX_COLOUR(&work->blended, work->secondBlend, &packet->r0);
                setcode(packet, 0x26);
            } else {
                setColour0(packet, *(u32 *)&work->blended);
                setcode(packet, 0x26);
            }
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_beast 801B0398 DrawBeastFlareModel
 * WHAT IT DOES: Draws a ball.
 * HOW: The stack is in the fast RAM while its faces are drawn.
 * Entry: the working memory with model, order table, shift, packet pointer and colours. Exit: the place behind the last packet.
 */
void *DrawBeastFlareModel(FlareWork *work)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    DrawBeastFlareFaces(work, points, list);
    ResetStack();
    return work->packet;
}
