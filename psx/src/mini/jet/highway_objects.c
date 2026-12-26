/* The same code as mini/highway/objects.c, with the addresses of jet (tools/clone.py). */
#include "ff7.h"
typedef struct Object Object;
typedef struct Model Model;
struct Model {
    s16 polygonCount;           /* 00 */
    s16 clearedFirst;
    s16 g3Count;                /* 04 */
    s16 ft3Count;               /* 06 */
    s16 clearedSecond;
    u8 *g3Meshes;               /* 0C  36 bytes for each polygon */
    u8 *ft3Meshes;              /* 10  40 bytes for each polygon */
    s16 x2;
    s16 x1;
    s16 z2;
    s16 z1;
    s16 size;                   /* 1C  how far it reaches, for the test whether it is in the picture */
    s16 pad1E;
};
struct Object {
    Model *model;               /* 00 */
    MATRIX matrix;              /* 04 */
    Object *parent;             /* 24 */
    s16 kind;                   /* 28  the model's number */
    s16 slot;                   /* 2A  its own number */
    s16 level;                  /* 2C  how many parents it has */
    s16 pad2E;
    Object *prev;               /* 30 */
    Object *next;               /* 34 */
};
extern Object coaster_root_node;
extern void ResetCoasterInstance(Object *object, s16 slot);
extern void FreeCoasterInstance(Object *object);
extern void ReturnCoasterInstanceNumber(s16 slot);
extern void UnlinkCoasterInstance(Object *object);
void ReturnCoasterInstanceNumber(s16 slot);
void UnlinkCoasterInstance(Object *object);

/*
 * @routine jet 800A80A8 ResetCoasterInstance
 * WHAT IT DOES: makes an object that stands at the root's own place, not turned.
 * HOW: a matrix of ones, no place, the root as the parent and no list.
 * Entry: object = the object, slot = its number. Exit: the object.
 */
void ResetCoasterInstance(Object *object, s16 slot)
{
    object->matrix.m[0][0] = 0x1000;
    object->matrix.m[1][1] = 0x1000;
    object->matrix.m[2][2] = 0x1000;
    object->matrix.t[0] = 0;
    object->matrix.t[1] = 0;
    object->matrix.t[2] = 0;
    object->matrix.m[0][1] = 0;
    object->matrix.m[0][2] = 0;
    object->matrix.m[1][0] = 0;
    object->matrix.m[1][2] = 0;
    object->matrix.m[2][0] = 0;
    object->matrix.m[2][1] = 0;
    object->parent = &coaster_root_node;
    object->slot = slot;
    object->prev = NULL;
    object->next = NULL;
}

/*
 * @routine jet 800A8204 FreeCoasterInstance
 * WHAT IT DOES: Calls UnlinkCoasterInstance, which takes an object out of its list, then ReturnCoasterInstanceNumber, which gives a node
 *      back.
 * HOW: The same few steps as RemoveChaseObject of highway.
 * Entry and exit: those of what it calls.
 */
void FreeCoasterInstance(Object *object)
{
    UnlinkCoasterInstance(object);
    ReturnCoasterInstanceNumber(object->slot);
}

/*
 * @routine jet 800A82F0 UnlinkCoasterInstance
 * WHAT IT DOES: takes an object out of its list.
 * HOW: joins its two neighbours.
 * Entry: object = the object. Exit: the list.
 */
void UnlinkCoasterInstance(Object *object)
{
    object->prev->next = object->next;
    object->next->prev = object->prev;
}
