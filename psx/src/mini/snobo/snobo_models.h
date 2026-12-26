/* The models of the snowboard game, what drawing them keeps in the fast RAM, and the macros it needs besides those of
 * snobo_gte.h. */
#ifndef SNOBO_MODELS_H
#define SNOBO_MODELS_H

/* A model. The three addresses are counted from the first model of the file until PrepareSnowboardModels has run. */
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

/* A triangle with a colour at each corner. */
typedef struct {
    u32 head;
    u32 colour[3];
    u16 corner[3];
    u16 unk16;
} ShadedFace;

/* A triangle with a picture. */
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

/* What drawing a model keeps in the fast RAM. */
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

/* sets the drawing mode in one word */
typedef struct {
    u32 tag;
    u32 mode;
} ModePacket;

#define MODEL_FILE_HEAD 12          /* where the first model of a file lies */

extern void (*face_drawers[4])(ModelWork *work, void *faces, s32 count);

void DrawSnowboardModel(ModelWork *work);

/* the colour that tinting goes to */
#define gte_SetFarColour(r, g, b) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(g) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(b) : "$14"); \
    __asm__ volatile("sll $12,$12,4;sll $13,$13,4;sll $14,$14,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : : "$12", "$13", "$14", "$15"); \
}
/* three depths, for their average */
#define gte_LoadZ3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("mtc2 $12,$17;mtc2 $13,$18;mtc2 $14,$19" : : : "$12", "$13", "$14", "$15"); \
}
#define gte_StoreAverage(r) __asm__ volatile("move $12,%0;swc2 $7,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
/* three colours, for tinting, and how far they are tinted */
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

#endif
