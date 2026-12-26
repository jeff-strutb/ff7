#include "game.h"

/* WHAT IT DOES: Frees a pool of blocks and the pools added to it.
 * HOW: Frees the next pool of the chain first, then the list of returned blocks, the memory and
 *      the record.
 * Entry: the pool; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x006A0D80 ff7 FreeBlockPool */
void FreeBlockPool(BlockPool *pool)
{
    if (pool) {
        FreeBlockPool((BlockPool *)pool->nextPool);
        FreeMemory((int)pool->returnedBlocks, "C:\\lib\\src\\mem\\heap.cpp", 17);
        FreeMemory(pool->memoryStart, "C:\\lib\\src\\mem\\heap.cpp", 18);
        FreeMemory((int)pool, "C:\\lib\\src\\mem\\heap.cpp", 19);
    }
}

/* WHAT IT DOES: Makes a pool of equal blocks and calls a set-up routine for it.
 * HOW: Takes 32 bytes more than needed and lets the blocks begin at the next multiple of 32.
 *      The list of returned blocks uses numbers of one, two or four bytes, as the count of
 *      blocks needs.
 * Entry: size of a block, size of all blocks, number of the pool in its chain, a value for the
 *        set-up routine, the routine or 0.
 * Exit: returns the pool, or 0 without memory. Whether there was memory for the list of
 *        returned blocks is not checked. */
/* @implements 0x006A0DD8 ff7 MakeBlockPoolWithSetup */
void *MakeBlockPoolWithSetup(int blockBytes, int poolBytes, int level, void *routineValue, int routine)
{
    int rawMemory;
    BlockPool *pool;

    pool = 0;
    if (blockBytes > 0 && poolBytes > 0) {
        pool = (BlockPool *)AllocateClearedMemory(1, 60, "C:\\lib\\src\\mem\\heap.cpp", 30);
        if (pool) {
            *(int *)((char *)pool + 4) = level;
            pool->setUpValue = routineValue;
            pool->setUpRoutine = (void *)routine;
            pool->clearedValue = 0.0f;
            *(int *)((char *)pool + 12) = poolBytes;
            *(int *)((char *)pool + 20) = (int)AllocateClearedMemory(poolBytes + 32, 1, "C:\\lib\\src\\mem\\heap.cpp", 40);
            if (*(int *)((char *)pool + 20)) {
                rawMemory = *(int *)((char *)pool + 20);
                *(int *)((char *)pool + 16) = rawMemory + 31 & ~0x1f;
                *(int *)((char *)pool + 24) = blockBytes;
                pool->blockCount = poolBytes / blockBytes;
                pool->nextBlock = pool->firstBlock;
                if (pool->blockCount <= 256) {
                    pool->indexKind = 0.0f;
                    pool->returnedBlocks = (int *)AllocateClearedMemory(pool->blockCount, 1, "C:\\lib\\src\\mem\\heap.cpp", 59);
                } else if (pool->blockCount <= 0x10000) {
                    pool->indexKind = 1;
                    pool->returnedBlocks = (int *)AllocateClearedMemory(pool->blockCount, 2, "C:\\lib\\src\\mem\\heap.cpp", 66);
                } else {
                    pool->indexKind = 2;
                    pool->returnedBlocks = (int *)AllocateClearedMemory(pool->blockCount, 4, "C:\\lib\\src\\mem\\heap.cpp", 71);
                }
                if (routine) {
                    ((int (*)(int, int))routine)((int)routineValue, (int)pool);
                }
            } else {
                FreeBlockPool(pool);
                pool = 0;
            }
        }
    }
    return pool;
}

/* WHAT IT DOES: Makes a pool of equal blocks from the size of a block and of the whole.
 * HOW: Does so without a set-up routine.
 * Entry: size of a block, size of all blocks, number of the pool in its chain.
 * Exit: returns the pool, or 0. */
/* @implements 0x006A0F70 ff7 MakeBlockPool */
void *MakeBlockPool(int blockBytes, int poolBytes, int level)
{
    int noValue;

    noValue = 0;
    return MakeBlockPoolWithSetup(blockBytes, poolBytes, level, (void *)noValue, 0);
}

/* WHAT IT DOES: Makes a pool for a number of equal blocks.
 * HOW: Works out the size of the whole and makes the pool without a set-up routine.
 * Entry: number of blocks, size of a block, number of the pool in its chain.
 * Exit: returns the pool, or 0. */
/* @implements 0x006A0F99 ff7 MakeBlockPoolForCount */
void *MakeBlockPoolForCount(int blockTotal, int blockBytes, int level)
{
    int noValue;

    noValue = 0;
    return MakeBlockPoolWithSetup(blockBytes, blockTotal * blockBytes, level, (void *)noValue, 0);
}

/* WHAT IT DOES: Marks all blocks of a pool and its added pools as free.
 * HOW: Starts again at the first block and forgets the returned ones. The blocks are not
 *      cleared.
 * Entry: the pool.
 * Exit: nothing. */
/* @implements 0x006A0FC6 ff7 ResetBlockPool */
void ResetBlockPool(BlockPool *pool)
{
    if (pool) {
        pool->takenCount = 0;
        *(void **)&pool->nextBlock = *(void **)&pool->firstBlock;
        pool->returnedCount = 0;
        if (pool->nextPool) {
            ResetBlockPool((BlockPool *)pool->nextPool);
        }
    }
}

/* WHAT IT DOES: Frees the added pools and marks all blocks as free.
 * HOW: Frees the chain behind the first pool and resets that one.
 * Entry: the pool.
 * Exit: nothing. */
/* @implements 0x006A1007 ff7 TrimBlockPool */
void TrimBlockPool(BlockPool *pool)
{
    if (pool) {
        FreeBlockPool((BlockPool *)pool->nextPool);
        pool->nextPool = 0;
        ResetBlockPool(pool);
    }
}

/* WHAT IT DOES: Takes one block and adds another pool when none is left.
 * HOW: The block that was returned last comes first, then the next one that was never taken,
 *      then one of the next pool. When there is no next pool, one of the same size is made.
 * Entry: the pool.
 * Exit: returns the block, or 0. It still holds what was in it before. */
/* @implements 0x006A1035 ff7 TakePoolBlock */
void *TakePoolBlock(BlockPool *pool)
{
    int thisNewPoolBlock;
    int nextPoolBlock;
    int number;
    int taken;

    taken = 0;
    if (pool) {
        if (pool->returnedCount > 0) {
            pool->returnedCount--;
            switch (*(int *)&pool->indexKind) {
            case 0:
                number = *(u8 *)((char *)pool->returnedBlocks + pool->returnedCount);
                break;
            case 1:
                number = *(u16 *)((char *)pool->returnedBlocks + pool->returnedCount * 2);
                break;
            case 2:
                number = pool->returnedBlocks[pool->returnedCount];
            }
            taken = (int)*(void **)&pool->firstBlock + pool->blockSize * number;
        } else if (pool->takenCount < pool->blockCount) {
            taken = *(int *)&pool->nextBlock;
            *(int *)((char *)pool + 36) += pool->blockSize;
            pool->takenCount++;
        } else if (pool->nextPool) {
            nextPoolBlock = (int)TakePoolBlock((BlockPool *)pool->nextPool);
            taken = nextPoolBlock;
        } else {
            pool->nextPool = (int)MakeBlockPoolWithSetup(pool->blockSize, pool->byteSize, pool->poolLevel + 1, pool->setUpValue, (int)pool->setUpRoutine);
            thisNewPoolBlock = (int)TakePoolBlock((BlockPool *)pool->nextPool);
            taken = thisNewPoolBlock;
        }
    }
    return (void *)taken;
}

/* WHAT IT DOES: Gives one block back to its pool.
 * HOW: Finds the pool of the chain by the address. The block's number goes on the list of
 *      returned ones. For the block that was taken last the next free block should go back by
 *      one instead, but the test for it compares the distance from the start with the distance
 *      from the next free block, which is below 0, so it is never true.
 * Entry: the block, the pool.
 * Exit: returns 1, or 0 when the block belongs to no pool of the chain. */
/* @implements 0x006A118A ff7 ReturnPoolBlock */
int ReturnPoolBlock(void *block, BlockPool *pool)
{
    int blockNumber;
    int distanceToNext;
    int theBlockOffset;
    int result;

    result = 0;
    if (pool) {
        theBlockOffset = (int)block - (int)*(void **)&pool->firstBlock;
        if (theBlockOffset >= 0 && theBlockOffset < pool->byteSize) {
            distanceToNext = (int)block - (int)*(void **)&pool->nextBlock;
            if (theBlockOffset + pool->blockSize == distanceToNext) {
                *(int *)((char *)pool + 36) -= pool->blockSize;
            } else {
                blockNumber = theBlockOffset / pool->blockSize;
                switch (*(int *)&pool->indexKind) {
                case 0:
                    *(u8 *)((char *)pool->returnedBlocks + pool->returnedCount) = blockNumber;
                    break;
                case 1:
                    *(s16 *)((char *)pool->returnedBlocks + pool->returnedCount * 2) = blockNumber;
                    break;
                case 2:
                    pool->returnedBlocks[pool->returnedCount] = blockNumber;
                }
                pool->returnedCount++;
            }
            result = 1;
        } else {
            return ReturnPoolBlock(block, (BlockPool *)pool->nextPool);
        }
    }
    return result;
}

/* WHAT IT DOES: Takes a run of blocks that lie side by side.
 * HOW: Takes them from the part that was never used. If it is too short, the next pool of the
 *      chain is asked; when there is none, one is made that is big enough. Returned blocks are
 *      not used.
 * Entry: number of blocks, the pool.
 * Exit: returns the first block, or 0. */
/* @implements 0x006A128D ff7 TakePoolBlocks */
void *TakePoolBlocks(int blockTotal, BlockPool *pool)
{
    int newPoolBlocks;
    int further;
    int firstTaken;

    firstTaken = 0;
    if (pool) {
        if (pool->takenCount + blockTotal <= pool->blockCount) {
            firstTaken = *(int *)&pool->nextBlock;
            *(int *)((char *)pool + 36) += blockTotal * pool->blockSize;
            pool->takenCount += blockTotal;
        } else if (pool->nextPool) {
            further = (int)TakePoolBlocks(blockTotal, (BlockPool *)pool->nextPool);
            firstTaken = further;
        } else {
            if (blockTotal > pool->blockCount) {
                pool->nextPool = (int)MakeBlockPoolWithSetup(pool->blockSize, blockTotal * pool->blockSize, pool->poolLevel + 1, pool->setUpValue, (int)pool->setUpRoutine);
            } else {
                pool->nextPool = (int)MakeBlockPoolWithSetup(pool->blockSize, pool->byteSize, pool->poolLevel + 1, pool->setUpValue, (int)pool->setUpRoutine);
            }
            newPoolBlocks = (int)TakePoolBlocks(blockTotal, (BlockPool *)pool->nextPool);
            firstTaken = newPoolBlocks;
        }
    }
    return (void *)firstTaken;
}
