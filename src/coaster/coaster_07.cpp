#include "game.h"

/* WHAT IT DOES: Prepares the records for the models that stand in the scene of the coaster.
 * HOW: Resets the scene itself as the parent of all, puts 200 records into the chain of free
 *      ones, and starts ten chains, one for each level of parents. The first and last link of a
 *      chain lie in two lists of their own, which are read as if they were the end of a record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EF130 ff7 SetUpCoasterInstances */
void SetUpCoasterInstances(void)
{
    int index;

    ResetCoasterInstance((CoasterInstance *)coasterScene, 0);
    coasterSceneLevel = 0;
    firstFreeInstance = 0;
    for (index = 0; index < 200; index++) {
        nextFreeInstance[index] = index + 1;
    }
    for (index = 0; index < 10; index++) {
        chainStarts[index].previous = 0;
        chainStarts[index].next = index * 56 + (int)chainEndRecords;
        chainEnds[index].previous = (CoasterInstance *)(index * 56 + (int)chainStartRecords);
        chainEnds[index].next = 0;
    }
}

/* WHAT IT DOES: Sets a model in the scene of the coaster to its start values.
 * HOW: No turn, no shift, the scene as its parent and no neighbours in a chain.
 * Entry: the record and its number.
 * Exit: nothing. */
/* @implements 0x005EF1F1 ff7 ResetCoasterInstance */
void ResetCoasterInstance(CoasterInstance *instance, s16 number)
{
    instance->placeX = 0;
    instance->placeY = 0;
    instance->placeZ = 0;
    instance->turnXX = 0x1000;
    instance->turnXY = 0;
    instance->turnXZ = 0;
    instance->turnYX = 0;
    instance->turnYY = 0x1000;
    instance->turnYZ = 0;
    instance->turnZX = 0;
    instance->turnZY = 0;
    instance->turnZZ = 0x1000;
    instance->parent = (CoasterInstance *)coasterScene;
    instance->number = number;
    instance->previous = 0;
    instance->next = 0;
}

/* WHAT IT DOES: Puts a model into the scene of the coaster.
 * HOW: Takes a free record, hangs it on its parent, builds its turn and sets its place.
 * Entry: the number of the model, the parent, the place, and the three angles.
 * Exit: the record. */
/* @implements 0x005EF28E ff7 CreateCoasterInstance */
CoasterInstance *CreateCoasterInstance(s16 modelNumber, CoasterInstance *parent, int placeX, int placeY, int placeZ, s16 angleX, s16 angleY, s16 angleZ)
{
    s16 turnAngles[2];
    s16 rollAngle;
    CoasterInstance *theInstance;
    s16 number;

    number = TakeCoasterInstanceNumber();
    theInstance = (CoasterInstance *)(number * 56 + (int)coasterInstances);
    LinkCoasterInstance(theInstance, parent);
    theInstance->model = coasterModels[modelNumber];
    theInstance->modelNumber = modelNumber;
    theInstance->number = number;
    turnAngles[0] = angleX;
    turnAngles[1] = angleY;
    rollAngle = angleZ;
    PsxRotMatrixZYX((ShownEffectTask *)turnAngles, (PsxMatrixNode *)((int)theInstance + 4));
    theInstance->placeX = placeX;
    theInstance->placeY = placeY;
    theInstance->placeZ = placeZ;
    return theInstance;
}

/* WHAT IT DOES: Takes a model out of the scene of the coaster.
 * HOW: Takes it out of its chain and gives its record back.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x005EF32F ff7 FreeCoasterInstance */
void FreeCoasterInstance(CoasterTargetInstance *instance)
{
    UnlinkCoasterInstance(instance);
    ReturnCoasterInstanceNumber(instance->number);
}

/* WHAT IT DOES: Gives the number of a free record for a model in the scene.
 * HOW: Takes the first of the chain of free ones; it is not checked whether one is left.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x005EF350 ff7 TakeCoasterInstanceNumber */
s16 TakeCoasterInstanceNumber(void)
{
    s16 number;

    number = firstFreeInstance;
    firstFreeInstance = nextFreeInstance[firstFreeInstance];
    return number;
}

/* WHAT IT DOES: Gives the number of a record back.
 * HOW: Puts it at the start of the chain of free ones.
 * Entry: the number.
 * Exit: nothing. */
/* @implements 0x005EF37C ff7 ReturnCoasterInstanceNumber */
void ReturnCoasterInstanceNumber(s16 number)
{
    nextFreeInstance[number] = firstFreeInstance;
    firstFreeInstance = number;
}

/* WHAT IT DOES: Hangs a model in the scene on its parent.
 * HOW: Its level is one more than that of the parent. It becomes the last one of the chain of
 *      its level.
 * Entry: the record and its parent.
 * Exit: nothing. */
/* @implements 0x005EF39F ff7 LinkCoasterInstance */
void LinkCoasterInstance(CoasterInstance *instance, CoasterInstance *parent)
{
    s16 level;

    instance->parent = parent;
    level = parent->level + 1;
    instance->level = level;
    instance->previous = chainEnds[level].previous;
    instance->next = instance->previous->next;
    *(int *)((char *)chainEnds[level].previous + 52) = (int)instance;
    chainEnds[level].previous = instance;
}

/* WHAT IT DOES: Takes a model in the scene out of the chain of its level.
 * HOW: Ties its two neighbours together.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x005EF40E ff7 UnlinkCoasterInstance */
void UnlinkCoasterInstance(CoasterTargetInstance *instance)
{
    instance->previous->next = instance->next;
    instance->next->previous = instance->previous;
}
