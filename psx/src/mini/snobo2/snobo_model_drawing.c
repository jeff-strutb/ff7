/* The same code as mini/snobo/model_drawing.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
extern s32 PrepareSnowboardModels(s32 file);
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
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
typedef struct {
    SVECTOR *corners;
    s32 cornerCount;
    void *normals;
    s32 normalCount;
    void *faces;
    s32 faceCount;
    s32 scale;
} Model;
typedef struct {
    s32 id;
    s32 flags;                  /* the highest bit: the addresses are real ones */
    s32 count;
    Model models[1];
} ModelFile;
typedef struct {
    MATRIX screen;
    s16 kind;                   /* 0: has its own matrix, 2: stands where the one before it stands */
    s16 model;
    s32 drawMode;
    s32 drawValue;
} SlopeThing;
#define FAST_RAM 0x1F800000
extern SlopeThing saucer_slope_things[];
extern s16 saucer_slope_thing_count;
extern u32 *DrawSlopeThings(s32 file, u32 *orderTable, u32 *packet);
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
typedef struct {
    ModelFile *file;
    s32 model;
    u32 *orderTable;
    s32 drawMode;               /* which routine of face_drawers draws it, */
    s32 drawValue;              /* and the value for it */
    s32 xy[84];
    s32 depth[86];
    s32 result;                 /* the side a triangle shows, then its depth */
    s32 unk2C0[3];
    u32 *packet;
} ModelWork;
void DrawSnowboardModel(ModelWork *work);
#define gte_SetFarColour(r, g, b) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(g) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(b) : "$14"); \
    __asm__ volatile("sll $12,$12,4;sll $13,$13,4;sll $14,$14,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : : "$12", "$13", "$14", "$15"); \
}
#define GTE_STORE(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15", "memory")
#define GTE_POINTER(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15")
#define GTE_THREE(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")
#define gte_LoadV3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
    GTE_STEP("lwc2 $2,0($13)"); \
    GTE_STEP("lwc2 $3,4($13)"); \
    GTE_STEP("lwc2 $4,0($14)"); \
    GTE_STEP("lwc2 $5,4($14)"); \
}
#define gte_StoreXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STORE("swc2 $12,0($12)"); \
    GTE_STORE("swc2 $13,0($13)"); \
    GTE_STORE("swc2 $14,0($14)"); \
}
#define gte_StoreZ3(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $17,0($12)"); \
    GTE_STORE("swc2 $18,4($12)"); \
    GTE_STORE("swc2 $19,8($12)"); \
}
#define MODEL_FILE_HEAD 12          /* where the first model of a file lies */
extern void (*face_drawers[4])(ModelWork *work, void *faces, s32 count);
typedef struct {
    u32 tag;
    u32 colour0;
    s32 xy0;
    u32 colour1;
    s32 xy1;
    u32 colour2;
    s32 xy2;
} ShadedTriangle;
#define LINK_PACKET(table, depth, packet) addPrim(&(table)[depth], packet)
#define gte_LoadXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("mtc2 $12,$12"); \
    GTE_STEP("mtc2 $14,$14"); \
    GTE_STEP("mtc2 $13,$13"); \
}
#define gte_StoreClip(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $24,0($12)"); \
}
typedef struct {
    u32 head;
    u32 colour[3];
    u16 corner[3];
    u16 unk16;
} ShadedFace;
#define gte_LoadZ3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("mtc2 $12,$17;mtc2 $13,$18;mtc2 $14,$19" : : : "$12", "$13", "$14", "$15"); \
}
#define gte_StoreAverage(r) __asm__ volatile("move $12,%0;swc2 $7,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadColour3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("lwc2 $20,0($12);lwc2 $21,0($13);lwc2 $22,0($14);lwc2 $6,0($14)" : : : "$12", "$13", "$14", "$15"); \
}
#define gte_LoadTint(value) __asm__ volatile("move $12,%0;mtc2 $12,$8" : : "r"(value) : "$12", "$13", "$14", "$15")
#define gte_StoreColour3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("swc2 $20,0($12);swc2 $21,0($13);swc2 $22,0($14)" : : : "$12", "$13", "$14", "$15", "memory"); \
}
typedef struct {
    u32 head;
    u16 picture0;               /* place in the page */
    u16 palette;
    u32 picture1;               /* place in the page, then the page */
    u32 picture2;
    u32 colour;
    u16 corner[3];
    u16 unk1A;
} PictureFace;
typedef struct {
    u32 tag;
    u32 colour;
    s32 xy0;
    u32 picture0;               /* place in the page, then the palette */
    s32 xy1;
    u32 picture1;               /* place in the page, then the page */
    s32 xy2;
    u32 picture2;
} PictureTriangle;
typedef struct {
    u32 tag;
    u32 mode;
} ModePacket;

/*
 * @routine snobo2 800ACF90 PrepareSnowboardModels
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
 * @routine snobo2 800AD00C DrawSlopeThings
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
    thing = saucer_slope_things;
    count = saucer_slope_thing_count;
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
    saucer_slope_thing_count = 0;
    return work->packet;
}

/*
 * @routine snobo2 800AD15C DrawSnowboardModel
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
 * @routine snobo2 800AD2C8 DrawShadedFaces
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
 * @routine snobo2 800AD4C4 DrawTintedFaces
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
 * @routine snobo2 800AD714 DrawPictureFaces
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
 * @routine snobo2 800AD958 DrawSeeThroughFaces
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
