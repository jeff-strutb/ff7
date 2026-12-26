/* The triangles of the motorcycle chase. The original routines but one are assembly; here they stand in C with the
 * macros of the geometry processor. */
#include "ff7.h"
#include "gte.h"
#include "highway.h"
#include "chase_more.h"

/* what the assembly takes from the geometry processor's registers by itself */
#define gte_KeepCue(v) __asm__ volatile("mfc2 %0,$8" : "=r"(v))
#define gte_ReadClip(v) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(v))
#define gte_ReadDepth(v) __asm__ volatile("mfc2 %0,$7;nop" : "=r"(v))
#define gte_ReadColour(v) __asm__ volatile("mfc2 %0,$22;nop" : "=r"(v))
#define gte_StoreScreen(r) __asm__ volatile("swc2 $12,0(%0);swc2 $13,4(%0);swc2 $14,8(%0)" : : "r"(r) : "memory")

/* the colour and code of a textured triangle, and of one with a colour for each corner */
#define TEXTURED_CODE 0x26808080
#define SHADED_CODE 0x36808080

/* puts a corner of a triangle on the screen */
#define PROJECT_CORNER(place) \
    gte_ldv0(place); \
    gte_rtps()
/* hangs a packet into the ordering table and goes to the next one, by its 24-bit address */
#define LINK_TRIANGLE(entry, packet, sort) { \
    s32 before = *(entry); \
    s32 address = (s32)(packet) & 0xFFFFFF; \
    (packet)->tag = ((packet)->tag & 0xFF000000) | (before & 0xFFFFFF); \
    *(entry) = address | (before & 0xFF000000); \
    (packet) = (sort *)(address + sizeof(sort)); \
}

/*
 * @behaves highway 800B3BFC DrawChasePlainMeshes
 * WHAT IT DOES: draws the triangles of a model without textures.
 * HOW: a triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
 *      that of the mist by the cue the processor worked out for the corner. The original is assembly.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the request with the triangles, the next packet and the ordering table. Exit: the next free packet.
 */
POLY_G3 *DrawChasePlainMeshes(MeshRequest *request)
{
    PlainMesh *mesh;
    POLY_G3 *packet;
    u32 *ot;
    u32 *entry;
    s32 count;
    s32 cue0;
    s32 cue1;
    s32 clip;
    s32 depth;
    s32 colour;

    count = request->model->g3Count;
    ot = request->ot;
    packet = request->packet;
    mesh = request->meshes;
    do {
        PROJECT_CORNER(&mesh->corners[0]);
        gte_KeepCue(cue0);
        PROJECT_CORNER(&mesh->corners[1]);
        gte_KeepCue(cue1);
        PROJECT_CORNER(&mesh->corners[2]);
        gte_nclip();
        gte_ReadClip(clip);
        gte_avsz3();
        if (clip >= 0) {
            gte_ReadDepth(depth);
            if (depth > 0) {
                gte_stsxy0(&packet->x0);
                if (depth <= 0x1000) {
                    gte_stsxy1(&packet->x1);
                    gte_stsxy2(&packet->x2);
                    gte_ldrgb(&mesh->colours[2]);
                    entry = &ot[depth];
                    gte_dpcs();
                    gte_strgb(&packet->r2);
                    gte_lddp(cue1);
                    gte_ldrgb(&mesh->colours[1]);
                    gte_dpcs();
                    gte_strgb(&packet->r1);
                    gte_lddp(cue0);
                    gte_ldrgb(&mesh->colours[0]);
                    gte_dpcs();
                    gte_ReadColour(colour);
                    *(s32 *)&packet->r0 = colour;
                    LINK_TRIANGLE(entry, packet, POLY_G3);
                }
            }
        }
        mesh++;
        count--;
    } while (count != 0);
    return packet;
}

/*
 * @behaves highway 800B3D28 DrawChaseFarPlainMeshes
 * WHAT IT DOES: draws the triangles of a model without textures that stands far away.
 * HOW: a triangle that shows its back is left out. All go to one place of the ordering table and keep their colours.
 *      The cues of two corners are read and not used. The original is assembly.
 * Entry: the request with the triangles, the next packet and the place in the ordering table. Exit: the next free
 *      packet.
 */
POLY_G3 *DrawChaseFarPlainMeshes(MeshRequest *request)
{
    PlainMesh *mesh;
    POLY_G3 *packet;
    u32 *entry;
    s32 count;
    s32 cue;
    s32 clip;

    count = request->model->g3Count;
    entry = request->ot;
    packet = request->packet;
    mesh = request->meshes;
    do {
        PROJECT_CORNER(&mesh->corners[0]);
        gte_KeepCue(cue);
        PROJECT_CORNER(&mesh->corners[1]);
        gte_KeepCue(cue);
        PROJECT_CORNER(&mesh->corners[2]);
        gte_nclip();
        gte_ReadClip(clip);
        if (clip >= 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            *(u32 *)&packet->r2 = mesh->colours[2];
            *(u32 *)&packet->r1 = mesh->colours[1];
            *(u32 *)&packet->r0 = mesh->colours[0];
            LINK_TRIANGLE(entry, packet, POLY_G3);
        }
        mesh++;
        count--;
    } while (count != 0);
    return packet;
}

/*
 * @behaves highway 800B3E04 DrawChaseShadedMeshAtOrder
 * WHAT IT DOES: draws a triangle with a texture and a colour for each corner that goes to one place of the ordering
 *      table. Nothing is known to call it.
 * HOW: all three corners get the same grey. A triangle that shows its back is left out. The original is assembly.
 * Entry: the triangle, the packet and the place in the ordering table. Exit: the next free packet.
 */
POLY_GT3 *DrawChaseShadedMeshAtOrder(TexturedMesh *mesh, POLY_GT3 *packet, u32 *entry)
{
    s32 clip;

    gte_ldv3c(mesh->corners);
    gte_rtpt();
    gte_nclip();
    gte_ReadClip(clip);
    gte_avsz3();
    if (clip >= 0) {
        gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
        *(u32 *)&packet->r0 = SHADED_CODE;
        *(u32 *)&packet->r1 = SHADED_CODE;
        *(u32 *)&packet->r2 = SHADED_CODE;
        *(u32 *)&packet->u0 = mesh->uv[0];
        *(u32 *)&packet->u1 = mesh->uv[1];
        *(u32 *)&packet->u2 = mesh->uv[2];
        LINK_TRIANGLE(entry, packet, POLY_GT3);
    }
    return packet;
}

/*
 * @behaves highway 800B3EC0 DrawChaseFarTexturedMesh
 * WHAT IT DOES: draws a triangle with a texture that stands far away.
 * HOW: it goes to one place of the ordering table. A triangle that shows its back is left out. The original is
 *      assembly.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the triangle, the packet and the place in the ordering table. Exit: the next free packet.
 */
POLY_FT3 *DrawChaseFarTexturedMesh(u8 *data, POLY_FT3 *packet, u32 *entry)
{
    TexturedMesh *mesh;
    s32 clip;

    mesh = (TexturedMesh *)data;
    gte_ldv3c(mesh->corners);
    gte_rtpt();
    gte_nclip();
    gte_ReadClip(clip);
    gte_avsz3();
    gte_stsxy0(&packet->x0);
    if (clip >= 0) {
        gte_stsxy1(&packet->x1);
        gte_stsxy2(&packet->x2);
        *(u32 *)&packet->r0 = TEXTURED_CODE;
        *(u32 *)&packet->u0 = mesh->uv[0];
        *(u32 *)&packet->u1 = mesh->uv[1];
        *(u32 *)&packet->u2 = mesh->uv[2];
        LINK_TRIANGLE(entry, packet, POLY_FT3);
    }
    return packet;
}

/*
 * @behaves highway 800B3F74 DrawChaseShadedMesh
 * WHAT IT DOES: draws a triangle with a texture and a colour for each corner by its depth. Nothing is known to call it.
 * HOW: all three corners get the same grey. A triangle that shows its back or lies too near is left out. The original
 *      is assembly.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the triangle, the packet and the ordering table. Exit: the next free packet.
 */
POLY_GT3 *DrawChaseShadedMesh(TexturedMesh *mesh, POLY_GT3 *packet, u32 *ot)
{
    u32 *entry;
    s32 clip;
    s32 depth;

    gte_ldv3c(mesh->corners);
    gte_rtpt();
    gte_nclip();
    gte_ReadClip(clip);
    gte_avsz3();
    if (clip >= 0) {
        gte_ReadDepth(depth);
        gte_stsxy0(&packet->x0);
        if (depth > 0) {
            gte_stsxy1(&packet->x1);
            gte_stsxy2(&packet->x2);
            entry = &ot[depth];
            *(u32 *)&packet->r0 = SHADED_CODE;
            *(u32 *)&packet->r1 = SHADED_CODE;
            *(u32 *)&packet->r2 = SHADED_CODE;
            *(u32 *)&packet->u0 = mesh->uv[0];
            *(u32 *)&packet->u1 = mesh->uv[1];
            *(u32 *)&packet->u2 = mesh->uv[2];
            LINK_TRIANGLE(entry, packet, POLY_GT3);
        }
    }
    return packet;
}

/*
 * @behaves highway 800B404C DrawChaseTexturedMesh
 * WHAT IT DOES: draws a triangle with a texture by its depth.
 * HOW: a triangle that shows its back or lies too near is left out. The original is assembly.
 *      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
 * Entry: the triangle, the packet and the ordering table. Exit: the next free packet.
 */
POLY_FT3 *DrawChaseTexturedMesh(u8 *data, POLY_FT3 *packet, u32 *ot)
{
    TexturedMesh *mesh;
    u32 *entry;
    s32 clip;
    s32 depth;

    mesh = (TexturedMesh *)data;
    gte_ldv3c(mesh->corners);
    gte_rtpt();
    gte_nclip();
    gte_ReadClip(clip);
    gte_avsz3();
    if (clip >= 0) {
        gte_ReadDepth(depth);
        gte_stsxy0(&packet->x0);
        if (depth > 0) {
            gte_stsxy1(&packet->x1);
            gte_stsxy2(&packet->x2);
            entry = &ot[depth];
            *(u32 *)&packet->r0 = TEXTURED_CODE;
            *(u32 *)&packet->u0 = mesh->uv[0];
            *(u32 *)&packet->u1 = mesh->uv[1];
            *(u32 *)&packet->u2 = mesh->uv[2];
            LINK_TRIANGLE(entry, packet, POLY_FT3);
        }
    }
    return packet;
}

/*
 * @routine highway 800B4114 ProjectChaseCorners
 * WHAT IT DOES: puts three points on the screen. Nothing is known to call it.
 * HOW: all three together.
 * Entry: the points, and where their places on the screen go. Exit: three pairs of x and y.
 */
void ProjectChaseCorners(SVECTOR *points, s32 *screen)
{
    gte_ldv3c(points);
    gte_rtpt();
    gte_StoreScreen(screen);
}

/*
 * @behaves highway 800B414C GiveRoadPacketPicture
 * WHAT IT DOES: gives the packet of a piece of road its picture, unless the piece lies too far away. Nothing is known
 *      to call it.
 * HOW: takes the largest of four depths, two of each edge. The third value handed over is not used. The original is
 *      assembly.
 * Entry: edges = the two edges with the room between them, as they lie in the fast RAM, the picture and the packet.
 * Exit: the packet's texture words.
 */
void GiveRoadPacketPicture(RoadEdge *edges, Picture *picture, s32 unused, POLY_FT4 *packet)
{
    s32 depth;

    depth = edges[0].z[0];
    if (edges[0].z[1] >= depth) {
        depth = edges[0].z[1];
    }
    if (edges[2].z[0] >= depth) {
        depth = edges[2].z[0];
    }
    if (edges[2].z[1] >= depth) {
        depth = edges[2].z[1];
    }
    if (depth <= 0x1000) {
        *(u32 *)&packet->u0 = *(u32 *)&picture->u0;
        *(u32 *)&packet->u1 = *(u32 *)&picture->u1;
        *(u32 *)&packet->u2 = *(u32 *)&picture->u2;
        *(u32 *)&packet->u3 = *(u32 *)&picture->u3;
    }
}
