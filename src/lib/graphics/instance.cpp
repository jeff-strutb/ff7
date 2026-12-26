#include "game.h"

/* WHAT IT DOES: Sets the start values of the list of instances of a polygon set.
 * HOW: Clears it and chooses that the matrix of an instance is multiplied by that of the
 *      camera.
 * Entry: the list.
 * Exit: nothing. */
/* @implements 0x0068DEA0 ff7 InitInstanceList */
void InitInstanceList(NewInstanceList *instanceList)
{
    ClearMemory(24, (int)instanceList);
    instanceList->matrixUse = 2;
}

/* WHAT IT DOES: Frees the memory for instances.
 * HOW: Frees the blocks and then the record.
 * Entry: the record; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068DEBD ff7 FreeInstancePool */
void FreeInstancePool(int instancePool)
{
    if (instancePool) {
        FreeBlockPool((BlockPool *)*(int *)((char *)instancePool + 4));
        FreeMemory(instancePool, "C:\\lib\\src\\graphics\\instance.cpp", 21);
    }
}

/* WHAT IT DOES: Makes the memory for instances.
 * HOW: The blocks are 144 bytes for each instance. The rounds are counted from 1.
 * Entry: the number of instances in one piece of memory.
 * Exit: the record, or 0 when there is no memory. */
/* @implements 0x0068DEEA ff7 NewInstancePool */
InstanceRound *NewInstancePool(int instanceCount)
{
    InstanceRound *instancePool;

    instancePool = (InstanceRound *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\graphics\\instance.cpp", 29);
    if (instancePool) {
        instancePool->roundNumber = 1;
        *(int *)((char *)instancePool + 4) = (int)MakeBlockPool(144, instanceCount * 144, 0);
    }
    return instancePool;
}

/* WHAT IT DOES: Starts a new round of instances.
 * HOW: Raises the number of the round, so that every list that is older counts as empty, and
 *      gives all blocks free.
 * Entry: the record; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068DF39 ff7 AdvanceInstancePool */
void AdvanceInstancePool(InstanceRound *instancePool)
{
    if (instancePool) {
        (*(int *)&instancePool->roundNumber)++;
        ResetBlockPool(instancePool->blockPool);
    }
}

/* WHAT IT DOES: Adds an instance to a polygon set, so that the set is drawn once more in this
 *      round.
 * HOW: A list of an older round is emptied first. The new block is put in front of the chain.
 * Entry: the list, which may be 0, and the memory for instances.
 * Exit: the block, whose matrix the caller fills, or 0 when there is no memory. */
/* @implements 0x0068DF60 ff7 AddInstance */
Matrix4 *AddInstance(InstanceList *instanceList, InstancePool *instancePool)
{
    Matrix4 *block;
    Matrix4 *instance;

    instance = 0;
    if (instanceList) {
        if (instanceList->roundNumber < instancePool->roundNumber) {
            instanceList->inUse = 1;
            instanceList->firstInstance = 0;
            instanceList->instanceCount = 0;
            instanceList->roundNumber = instancePool->roundNumber;
        }
        block = (Matrix4 *)TakePoolBlock(instancePool->blockPool);
        instance = block;
        if (instance) {
            instance->m02 = 0.0f;
            if (instanceList->firstInstance) {
                *(int *)instance = instanceList->firstInstance;
                instanceList->firstInstance = (int)instance;
            } else {
                instance->m00 = 0.0f;
                instanceList->firstInstance = (int)instance;
            }
            instanceList->instanceCount++;
        }
    }
    return instance;
}

/* WHAT IT DOES: Gives the first instance of a list back and empties the list. Nothing calls it.
 * HOW: Only the first block goes back to the memory.
 * Entry: the list and the memory for instances; either may be 0.
 * Exit: nothing. */
/* @implements 0x0068E01B ff7 ReturnInstance */
void ReturnInstance(EmptiedInstanceList *instanceList, ReturnedInstancePool *instancePool)
{
    void *firstInstance;

    if (instanceList && instancePool) {
        instanceList->inUse = 0;
        instanceList->roundNumber = 0;
        firstInstance = instanceList->firstInstance;
        ReturnPoolBlock(firstInstance, instancePool->blockPool);
    }
}
