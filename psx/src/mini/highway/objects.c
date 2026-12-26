/* The objects of the motorcycle chase: a pool of 400, a tree of parents, and a list for each level of the tree. */
#include "ff7.h"
#include "highway.h"

/*
 * @routine highway 800A3AF8 ClearChaseObjects
 * WHAT IT DOES: empties the pool of objects.
 * HOW: makes the root, chains every free object to the one after it and joins the head and the end of each list.
 * Entry: nothing. Exit: chase_root_object, first_free_object, next_free_objects and the ten lists.
 */
void ClearChaseObjects(void)
{
    s32 i;

    ResetChaseObject(&chase_root_object, 0);
    chase_root_level = 0;
    first_free_object = 0;
    for (i = 0; i < 400; i++) {
        next_free_objects[i] = i + 1;
    }
    for (i = 0; i < OBJECT_LEVELS; i++) {
        object_list_heads[i].next = &object_list_ends[i];
        object_list_ends[i].prev = &object_list_heads[i];
        object_list_heads[i].prev = NULL;
        object_list_ends[i].next = NULL;
    }
}

/*
 * @routine highway 800A3BC8 ResetChaseObject
 * WHAT IT DOES: makes an object that stands at the root's own place, not turned.
 * HOW: a matrix of ones, no place, the root as the parent and no list.
 * Entry: object = the object, slot = its number. Exit: the object.
 */
void ResetChaseObject(Object *object, s16 slot)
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
    object->parent = &chase_root_object;
    object->slot = slot;
    object->prev = NULL;
    object->next = NULL;
}

/*
 * @routine highway 800A3C18 MakeChaseObject
 * WHAT IT DOES: makes a new object from a model, a parent, a place and three angles.
 * HOW: takes a free object, puts it into the list of its level and sets its model and matrix.
 * Entry: kind = the model's number, three parameters that are not used, parent, x, y, z = the place seen from the
 *        parent, turnX, turnY, turnZ = its angles. Exit: the object.
 */
Object *MakeChaseObject(s16 kind, s32 unused1, s32 unused2, s32 unused3, Object *parent, s32 x, s32 y, s32 z, s16 turnX, s16 turnY, s16 turnZ)
{
    s16 slot;
    Object *object;
    Model *model;
    SVECTOR turn;

    slot = TakeChaseObjectSlot();
    object = &chase_objects[slot];
    LinkChaseObject(object, parent);
    model = chase_models[kind];
    object->slot = slot;
    object->kind = kind;
    object->model = model;
    turn.vx = turnX;
    turn.vy = turnY;
    turn.vz = turnZ;
    RotMatrix(&turn, &object->matrix);
    object->matrix.t[0] = x;
    object->matrix.t[1] = y;
    object->matrix.t[2] = z;
    return object;
}

/*
 * @routine highway 800A3D24 MoveChaseObject
 * WHAT IT DOES: gives an object a new place and new angles.
 * HOW: makes its matrix again; the turn about the height comes first.
 * Entry: object, turn = its angles, pos = its place. Exit: the object's matrix.
 */
void MoveChaseObject(Object *object, SVECTOR *turn, VECTOR *pos)
{
    RotMatrixYXZ(turn, &object->matrix);
    object->matrix.t[0] = pos->vx;
    object->matrix.t[1] = pos->vy;
    object->matrix.t[2] = pos->vz;
}

/*
 * @routine highway 800A3D84 MakeChaseObjectFromVectors
 * WHAT IT DOES: makes a new object from a model, a parent and vectors with its place and angles.
 * HOW: as MakeChaseObject, but the turn about the height comes first.
 * Entry: kind = the model's number, parent, pos = the place, turn = the angles. Exit: the object.
 */
Object *MakeChaseObjectFromVectors(s16 kind, Object *parent, VECTOR *pos, SVECTOR *turn)
{
    s16 slot;
    Object *object;
    Model *model;
    SVECTOR unused;

    slot = TakeChaseObjectSlot();
    object = &chase_objects[slot];
    LinkChaseObject(object, parent);
    model = chase_models[kind];
    object->kind = kind;
    object->slot = slot;
    object->model = model;
    RotMatrixYXZ(turn, &object->matrix);
    object->matrix.t[0] = pos->vx;
    object->matrix.t[1] = pos->vy;
    object->matrix.t[2] = pos->vz;
    return object;
}

/*
 * @routine highway 800A3E64 RemoveChaseObject
 * WHAT IT DOES: takes an object away.
 * HOW: out of its list and back into the pool.
 * Entry: object = the object. Exit: it is free.
 */
void RemoveChaseObject(Object *object)
{
    UnlinkChaseObject(object);
    FreeChaseObjectSlot(object->slot);
}

/*
 * @routine highway 800A3E98 TakeChaseObjectSlot
 * WHAT IT DOES: takes a free object from the pool.
 * HOW: the first of the chain of free ones; there is no test for the pool's end.
 * Entry: nothing. Exit: the object's number.
 */
s16 TakeChaseObjectSlot(void)
{
    s32 slot;

    slot = first_free_object;
    first_free_object = next_free_objects[slot];
    return slot;
}

/*
 * @routine highway 800A3ECC FreeChaseObjectSlot
 * WHAT IT DOES: gives an object back to the pool.
 * HOW: puts it in front of the chain of free ones.
 * Entry: slot = the object's number. Exit: first_free_object, next_free_objects.
 */
void FreeChaseObjectSlot(s16 slot)
{
    s16 next;

    next = first_free_object;
    first_free_object = slot;
    next_free_objects[slot] = next;
}

/*
 * @routine highway 800A3EFC LinkChaseObject
 * WHAT IT DOES: gives an object its parent.
 * HOW: its level is one more than the parent's; it goes to the end of the list of that level.
 * Entry: object, parent. Exit: the object is in the list.
 */
void LinkChaseObject(Object *object, Object *parent)
{
    s16 level;
    Object *last;

    object->parent = parent;
    level = parent->level + 1;
    object->level = level;
    last = object_list_ends[level].prev;
    object->prev = last;
    object->next = last->next;
    object_list_ends[level].prev->next = object;
    object_list_ends[level].prev = object;
}

/*
 * @routine highway 800A3F78 UnlinkChaseObject
 * WHAT IT DOES: takes an object out of its list.
 * HOW: joins its two neighbours.
 * Entry: object = the object. Exit: the list.
 */
void UnlinkChaseObject(Object *object)
{
    object->prev->next = object->next;
    object->next->prev = object->prev;
}
