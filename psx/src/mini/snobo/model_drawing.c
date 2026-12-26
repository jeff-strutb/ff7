/* Drawing the models of the snowboard game: the rider, and what stands on the slope. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"
#include "snobo_models.h"

/*
 * @routine snobo 800AAE1C PrepareSnowboardModels
 * WHAT IT DOES: Makes a file of models ready for use: its addresses become real ones.
 * HOW: They are counted from the first model. A file that has been here before is left alone.
 * Entry: the file. Exit: its flag is set.
 */
s32 PrepareSnowboardModels(s32 address)
{
    ModelFile *file;
    Model *model;
    u32 base;
    s32 count;

    file = (ModelFile *)address;
    if (file->flags >= 0) {
        model = file->models;
        count = file->count;
        base = (u32)model / 4;
        while (--count != -1) {
            model->corners = (SVECTOR *)(base * 4 + (s32)model->corners);
            model->normals = (void *)(base * 4 + (s32)model->normals);
            model->faces = (void *)(base * 4 + (s32)model->faces);
            model++;
        }
        file->flags |= 0x80000000;
    }
}

/*
 * @routine snobo 800AAE98 DrawSlopeThings
 * WHAT IT DOES: Draws all things on the list of this frame, and empties the list.
 * HOW: A thing of kind 0 brings its own matrix, one of kind 1 only its place, the others stand where the last one
 *      stood. Tinting goes towards white.
 * Entry: the file of models, the ordering table, where the packets go. Exit: the end of the packets.
 */
u32 *DrawSlopeThings(s32 file, u32 *orderTable, u32 *packet)
{
    ModelWork *work;
    SlopeThing *thing;
    s32 count;

    work = (ModelWork *)FAST_RAM;
    gte_SetFarColour(255, 255, 255);
    work->file = (ModelFile *)file;
    work->orderTable = orderTable;
    work->packet = packet;
    thing = slope_things;
    count = slope_thing_count;
    while (--count != -1) {
        work->model = thing->model;
        work->drawMode = thing->drawMode;
        work->drawValue = thing->drawValue;
        switch (thing->kind) {
        case 0:
            gte_SetRotByOne(&thing->screen);
        case 1:
            gte_SetTransByOne(&thing->screen);
        }
        DrawSnowboardModel(work);
        thing++;
    }
    slope_thing_count = 0;
    return work->packet;
}

/*
 * @routine snobo 800AAFE8 DrawSnowboardModel
 * WHAT IT DOES: Draws a model with the matrix that is set.
 * HOW: Its corners go through the geometry processor three at a time, then the routine for its way of drawing does the
 *      faces. A model with more than 84 corners is left out.
 * Entry: the values in the fast RAM. Exit: the packets are linked in.
 */
void DrawSnowboardModel(ModelWork *work)
{
    Model *model;
    SVECTOR *corner;
    s32 *xy;
    s32 *depth;
    s32 count;

    xy = work->xy;
    depth = work->depth;
    model = (Model *)(work->model * sizeof(Model) + (s32)work->file + MODEL_FILE_HEAD);
    count = model->cornerCount;
    corner = model->corners;
    if (count < 85) {
        gte_LoadV3(corner, corner + 1, corner + 2);
        gte_rtpt();
        gte_StoreXY3(xy, xy + 1, xy + 2);
        xy += 3;
        gte_StoreZ3(depth);
        count -= 3;
        corner += 3;
        while (count > 0) {
            depth += 3;
            gte_LoadV3(corner, corner + 1, corner + 2);
            gte_rtpt();
            gte_StoreXY3(xy, xy + 1, xy + 2);
            xy += 3;
            gte_StoreZ3(depth);
            corner += 3;
            count -= 3;
        }
        face_drawers[(u16)work->drawMode](work, model->faces, model->faceCount);
    }
}

/*
 * @routine snobo 800AB154 DrawShadedFaces
 * WHAT IT DOES: Draws the shaded triangles of a model in their own colours.
 * HOW: A triangle that shows its back is left out, and one whose average depth is not from 1 to 0xFFF.
 * Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
 */
void DrawShadedFaces(ModelWork *work, ShadedFace *face, s32 count)
{
    ShadedTriangle *packet;
    s32 *xy;
    s32 *depth;

    xy = work->xy;
    depth = work->depth;
    packet = (ShadedTriangle *)work->packet;
    count--;
    while (count != -1) {
        s32 first;
        s32 second;
        s32 third;

        first = face->corner[0];
        second = face->corner[1];
        third = face->corner[2];

        gte_LoadXY3(xy[first], xy[second], xy[third]);
        gte_nclip();
        gte_StoreClip(&work->result);
        count--;
        if (work->result > 0) {
            gte_LoadZ3(depth[first], depth[second], depth[third]);
            gte_avsz3();
            gte_StoreAverage(&work->result);
            if (work->result >= 1 && work->result < 0x1000) {
                packet->tag = 0x06000000;
                packet->xy0 = xy[first];
                packet->xy1 = xy[second];
                packet->xy2 = xy[third];
                packet->colour0 = face->colour[0];
                packet->colour1 = face->colour[1];
                packet->colour2 = face->colour[2];
                LINK_PACKET(work->orderTable, work->result, packet);
                packet++;
            }
        }
        face++;
    }
    work->packet = (u32 *)packet;
}

/*
 * @routine snobo 800AB350 DrawTintedFaces
 * WHAT IT DOES: Draws the shaded triangles of a model with their colours tinted towards white.
 * HOW: As DrawShadedFaces. The drawing value says how far, 0x1000 would be white.
 * Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
 */
void DrawTintedFaces(ModelWork *work, ShadedFace *face, s32 count)
{
    ShadedTriangle *packet;
    s32 *xy;
    s32 *depth;
    s32 tint;

    xy = work->xy;
    depth = work->depth;
    packet = (ShadedTriangle *)work->packet;
    tint = work->drawValue;
    count--;
    while (count != -1) {
        s32 first;
        s32 second;
        s32 third;

        first = face->corner[0];
        second = face->corner[1];
        third = face->corner[2];

        gte_LoadXY3(xy[first], xy[second], xy[third]);
        gte_nclip();
        gte_StoreClip(&work->result);
        count--;
        if (work->result > 0) {
            gte_LoadZ3(depth[first], depth[second], depth[third]);
            gte_avsz3();
            gte_StoreAverage(&work->result);
            if (work->result >= 1 && work->result < 0x1000) {
                packet->tag = 0x06000000;
                packet->xy0 = xy[first];
                packet->xy1 = xy[second];
                packet->xy2 = xy[third];
                gte_LoadColour3(&face->colour[2], &face->colour[1], &face->colour[0]);
                gte_LoadTint(tint);
                gte_dpct();
                gte_StoreColour3(&packet->colour2, &packet->colour1, &packet->colour0);
                LINK_PACKET(work->orderTable, work->result, packet);
                packet++;
            }
        }
        face++;
    }
    work->packet = (u32 *)packet;
}

/*
 * @routine snobo 800AB5A0 DrawPictureFaces
 * WHAT IT DOES: Draws the triangles of a model that carry a picture.
 * HOW: As DrawShadedFaces. The lower half of the drawing value is the palette; with 0 there the first triangle's palette
 *      goes for all of them. The upper half adds to the command: bit 25 makes them see-through.
 * Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
 */
void DrawPictureFaces(ModelWork *work, PictureFace *face, s32 count)
{
    PictureTriangle *packet;
    s32 *xy;
    s32 *depth;
    u32 palette;
    u32 colour;

    xy = work->xy;
    depth = work->depth;
    palette = work->drawValue << 16;
    colour = (work->drawValue & 0xFFFF0000) | 0x25000000;
    if (palette == 0) {
        palette = face->palette << 16;
    }
    packet = (PictureTriangle *)work->packet;
    count--;
    while (count != -1) {
        s32 first;
        s32 second;
        s32 third;

        first = face->corner[0];
        second = face->corner[1];
        third = face->corner[2];

        gte_LoadXY3(xy[first], xy[second], xy[third]);
        gte_nclip();
        gte_StoreClip(&work->result);
        count--;
        if (work->result > 0) {
            gte_LoadZ3(depth[first], depth[second], depth[third]);
            gte_avsz3();
            gte_StoreAverage(&work->result);
            if (work->result >= 1 && work->result < 0x1000) {
                packet->tag = 0x07000000;
                packet->colour = colour;
                packet->xy0 = xy[first];
                packet->xy1 = xy[second];
                packet->xy2 = xy[third];
                packet->picture0 = face->picture0 | palette;
                packet->picture1 = face->picture1;
                packet->picture2 = face->picture2;
                LINK_PACKET(work->orderTable, work->result, packet);
                packet++;
            }
        }
        face++;
    }
    work->packet = (u32 *)packet;
}

/*
 * @routine snobo 800AB7E4 DrawSeeThroughFaces
 * WHAT IT DOES: Draws the shaded triangles of a model see-through.
 * HOW: As DrawShadedFaces. A packet behind each triangle sets the way of mixing, which the drawing value gives; it is
 *      linked in later and so comes first.
 * Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
 */
void DrawSeeThroughFaces(ModelWork *work, ShadedFace *face, s32 count)
{
    ShadedTriangle *packet;
    s32 *xy;
    s32 *depth;
    u32 mode;

    xy = work->xy;
    depth = work->depth;
    packet = (ShadedTriangle *)work->packet;
    mode = (work->drawValue & 3) << 5 | 0xE1000200;
    count--;
    while (count != -1) {
        s32 first;
        s32 second;
        s32 third;

        first = face->corner[0];
        second = face->corner[1];
        third = face->corner[2];

        gte_LoadXY3(xy[first], xy[second], xy[third]);
        gte_nclip();
        gte_StoreClip(&work->result);
        count--;
        if (work->result > 0) {
            gte_LoadZ3(depth[first], depth[second], depth[third]);
            gte_avsz3();
            gte_StoreAverage(&work->result);
            if (work->result >= 1 && work->result < 0x1000) {
                packet->tag = 0x06000000;
                packet->xy0 = xy[first];
                packet->xy1 = xy[second];
                packet->xy2 = xy[third];
                packet->colour0 = face->colour[0] | 0x02000000;
                packet->colour1 = face->colour[1];
                packet->colour2 = face->colour[2];
                LINK_PACKET(work->orderTable, work->result, packet);
                packet++;
                ((ModePacket *)packet)->tag = 0x01000000;
                ((ModePacket *)packet)->mode = mode;
                LINK_PACKET(work->orderTable, work->result, packet);
                packet = (ShadedTriangle *)((ModePacket *)packet + 1);
            }
        }
        face++;
    }
    work->packet = (u32 *)packet;
}
