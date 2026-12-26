/* What is left of a turning model in the materia menu. Only the first of the empty routines is still
 * called. */
#include "ff7.h"

/* A primitive of a TMD file, as the library's ReadTMD gives it. */
typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ CVECTOR colours[4];
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clut;
    /* 0x18 */ u8 uv[4][2];
    /* 0x20 */ SVECTOR x0, x1, x2, x3;
    /* 0x40 */ SVECTOR n0, n1, n2, n3;
    /* 0x60 */ SVECTOR *points;
    /* 0x64 */ SVECTOR *normals;
    /* 0x68 */ u16 pointNumbers[4];
    /* 0x70 */ u16 normalNumbers[4];
} TmdPrimitive;                         /* 0x78 bytes */

typedef struct {
    /* 0x00 */ SVECTOR n0, n1, n2;
    /* 0x18 */ SVECTOR x0, x1, x2;
} Triangle;                             /* 0x30 bytes */

#define TRIANGLES 1

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ Triangle triangles[TRIANGLES];
    /* 0x34 */ POLY_FT3 polygons[2][TRIANGLES];     /* one set for each picture */
} Model;

#define COPY_VECTOR(to, from) (to)->vx = (from)->vx, (to)->vy = (from)->vy, (to)->vz = (from)->vz

extern u16 menu_pad2_held;
extern SVECTOR materia_model_angles;
extern VECTOR materia_model_place;

extern s32 OpenTMD(u32 *tmd, s32 number);
extern s32 ReadTMD(TmdPrimitive *primitive);
extern void SetPolyFT3(POLY_FT3 *polygon);
extern void SetShadeTex(void *polygon, s32 on);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 mode, s32 blend, s32 x, s32 y);

/*
 * @routine eqipmenu 801D7FF4 ModelMoveByPad
 * WHAT IT DOES: Turns the model a little and moves it up or down while R1 or R2 is held. Nothing calls it.
 * HOW: It changes the angles and the place.
 * Entry: nothing. Exit: nothing.
 */
void ModelMoveByPad(void)
{
    if (menu_pad2_held & 8) {
        materia_model_place.vy -= 128;
    }
    if (menu_pad2_held & 2) {
        materia_model_place.vy += 128;
    }
    materia_model_angles.vx += 32;
}

/*
 * @routine eqipmenu 801D8070 ModelFromTmd
 * WHAT IT DOES: Makes textured triangles from a model file. Nothing calls it.
 * HOW: It takes no more triangles than there is room for, which is one. Each is made for both pictures.
 * Entry: the file and where the model goes. Exit: nothing.
 */
void ModelFromTmd(u32 *tmd, Model *model)
{
    TmdPrimitive primitive;
    SVECTOR unusedVector;
    Triangle *triangle;
    POLY_FT3 *polygon;
    POLY_FT3 *copy;
    s32 count;
    s32 i;

    triangle = model->triangles;
    polygon = model->polygons[0];
    copy = model->polygons[1];
    count = OpenTMD(tmd, 0);
    if (count > TRIANGLES) {
        count = TRIANGLES;
    }
    for (i = 0; i < count; i++, triangle++, polygon++, copy++) {
        if (ReadTMD(&primitive) == 0) {
            break;
        }
        SetPolyFT3(polygon);
        SetShadeTex(polygon, 1);
        COPY_VECTOR(&triangle->n0, &primitive.n0);
        COPY_VECTOR(&triangle->n1, &primitive.n1);
        COPY_VECTOR(&triangle->n2, &primitive.n2);
        COPY_VECTOR(&triangle->x0, &primitive.x0);
        COPY_VECTOR(&triangle->x1, &primitive.x1);
        COPY_VECTOR(&triangle->x2, &primitive.x2);
        polygon->clut = GetClut(0, 510);
        polygon->tpage = GetTPage(1, 1, 832, 0);
        *copy = *polygon;
    }
    model->count = i;
}

/*
 * @routine eqipmenu 801D827C ModelOpen
 * WHAT IT DOES: Nothing. Opening the materia menu hands it a place on the screen.
 * HOW: It returns.
 * Entry: the place. Exit: nothing.
 */
void ModelOpen(s32 x, s32 y)
{
}

/*
 * @routine eqipmenu 801D8284 ModelNothingFirst
 * WHAT IT DOES: Nothing, and nothing calls it.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void ModelNothingFirst(void)
{
}

/*
 * @routine eqipmenu 801D828C ModelNothingSecond
 * WHAT IT DOES: Nothing, and nothing calls it.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void ModelNothingSecond(void)
{
}

/*
 * @routine eqipmenu 801D8294 ModelNothingThird
 * WHAT IT DOES: Nothing, and nothing calls it.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void ModelNothingThird(void)
{
}

/*
 * @routine eqipmenu 801D829C ModelNothingFourth
 * WHAT IT DOES: Nothing, and nothing calls it.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void ModelNothingFourth(void)
{
}
