#include "game.h"

/* WHAT IT DOES: Sets the depths of the ground for all cells of the sea from the map of a stage.
 * HOW: The map has a digit for each of its 64 by 64 cells. The digit plus the shift of the
 *      stage, held between 0 and 16, times 64 is the depth. After that each cell gets the
 *      depths of its four neighbours; past the rim of the map 960 is taken.
 * Entry: the map.
 * Exit: nothing; the cells are set and hold no mines. */
/* @implements 0x00795770 ff7 LoadSeaHeights */
void LoadSeaHeights(s8 *seaMap)
{
    int depthSteps;
    s8 *theDigit;
    int index;
    SeaCellSpan *seaCell;
    int shift;

    shift = seaHeightShift;
    theDigit = seaMap;
    seaCell = (SeaCellSpan *)&seaCells[0].depth;
    do {
        depthSteps = *theDigit + shift + (-48);
        theDigit++;
        if (depthSteps < 0) {
            depthSteps = 0;
        }
        if (depthSteps > 16) {
            depthSteps = 16;
        }
        seaCell->groundDepth = depthSteps * 64;
        seaCell->depth = seaCell->groundDepth;
        seaCell->mineDepth = seaCell->depth;
        seaCell->flags = 0;
        *(int *)&seaCell += 16;
    } while ((u32)seaCell < (int)seaCellsEnd);
    index = 0;
    seaCell = (SeaCellSpan *)&seaCells[0].depth;
    do {
        seaCell->depthRight = index % 64 == 63 ? 960 : seaCell->rightCellDepth;
        seaCell->depthLeft = !(index % 64) ? 960 : *(u16 *)((char *)seaCell - 16);
        seaCell->depthRowAfter = index / 64 == 63 ? 960 : seaCell->rowAfterCellDepth;
        seaCell->depthRowBefore = !(index / 64) ? 960 : *(u16 *)((char *)seaCell - 0x400);
        *(int *)&seaCell += 16;
        index++;
    } while (index < 0x1000);
}

/* WHAT IT DOES: Puts mines into cells chosen by chance, away from the player.
 * HOW: Goes through all cells again and again until the mines are used up, 500 at most. A free
 *      cell more than two away from the player, with ground below the least depth, gets a mine
 *      with a chance of 127 in 32,768. The mine lies up to 448 above the bottom, but never
 *      below the ground of its cell. When no cell is free the routine ends early.
 * Entry: the number of mines.
 * Exit: nothing; the cells are marked. */
/* @implements 0x007958FF ff7 ScatterSubMines */
void ScatterSubMines(s16 mines)
{
    int mineDepth;
    int rowsAway;
    int columnsAwayNow;
    int freeFound;
    int cellNumberHeld;
    int ownCell;
    int thisPlayerColumn;
    int leastDepth;
    int curPlayerRow;

    leastDepth = seaLeastDepth / 0x1000;
    ownCell = playerSubCell;
    curPlayerRow = ownCell / 64;
    thisPlayerColumn = ownCell % 64;
    if (mines > 500) {
        mines = 500;
    }
    while (mines > 0) {
        freeFound = 0;
        cellNumberHeld = 0;
        do {
            if (!(seaCells[cellNumberHeld].flags & 0x2000)) {
                freeFound = 1;
                rowsAway = cellNumberHeld / 64 - curPlayerRow;
                columnsAwayNow = cellNumberHeld % 64 - thisPlayerColumn;
                if (rowsAway >= -2 && (rowsAway <= 2 && (columnsAwayNow >= -2 && columnsAwayNow <= 2))) {
                } else if (seaCells[cellNumberHeld].groundDepth <= leastDepth) {
                } else {
                    if ((s16)rand() < 127) {
                        seaCells[cellNumberHeld].flags = 0x2000;
                        mineDepth = rand() * 8 / 0x7fff;
                        mineDepth = 0x400 - mineDepth * 64;
                        if (mineDepth < 0) {
                            mineDepth = 0;
                        }
                        if (mineDepth > seaCells[cellNumberHeld].groundDepth) {
                            mineDepth = seaCells[cellNumberHeld].groundDepth;
                        }
                        seaCells[cellNumberHeld].mineDepth = mineDepth;
                        mines--;
                        if (mines <= 0) {
                            break;
                        }
                    }
                }
            }
        } while ((++cellNumberHeld) < 0x1000);
        if (!freeFound) {
            return;
        }
    }
}

/* WHAT IT DOES: Moves the depth of the ground in each cell of the sea toward the wanted one and
 *      lets blown up mines vanish.
 * HOW: The depth grows by 2 or 1 a frame and shrinks by a quarter of the gap, or by 1 when the
 *      gap is 4 or less. A cell with the flag 0x1000 goes for the depth of its mine, the others
 *      for that of their ground. Each new depth is also stored with the four neighbours. A mine
 *      that was hit keeps the flag 0x8000 while the lower byte of the flags counts down; at the
 *      end all flags are cleared.
 * Entry: nothing.
 * Exit: nothing; the cells are changed. */
/* @implements 0x00795AB3 ff7 UpdateSeaCells */
void UpdateSeaCells(void)
{
    int fallNow;
    int deeper;
    SeaCellRight *rightCell;
    SeaCellRowBefore *cellBefore;
    SeaCellRowAfter *theCellAfter;
    int depth;
    SeaCell *curCell;
    SeaCellLeft *leftCell;
    int curWantedDepth;
    u32 indexKept;

    indexKept = 0;
    curCell = (SeaCell *)&seaCells[0].depth;
    leftCell = (SeaCellLeft *)((int)curCell - 16);
    rightCell = (SeaCellRight *)((int)curCell + 16);
    cellBefore = (SeaCellRowBefore *)((int)curCell - 0x400);
    theCellAfter = (SeaCellRowAfter *)((int)curCell + 0x400);
    do {
        depth = curCell->depth;
        curWantedDepth = curCell->groundDepth;
        if (curCell->flags & 0x1000) {
            curWantedDepth = curCell->mineDepth;
        }
        if (depth != curWantedDepth) {
            if (depth < curWantedDepth) {
                deeper = curWantedDepth - depth;
                if (deeper > 2) {
                    depth += 2;
                } else {
                    depth++;
                }
            } else {
                fallNow = depth - curWantedDepth;
                if (fallNow > 4) {
                    depth -= fallNow / 4;
                } else {
                    depth--;
                }
            }
            curCell->depth = depth;
            if (indexKept % 64) {
                leftCell->depthRight = depth;
            }
            if (indexKept % 64 != 63) {
                rightCell->depthLeft = depth;
            }
            if ((indexKept >> 6) != 63) {
                theCellAfter->depthRowBefore = depth;
            }
            if (indexKept >> 6) {
                cellBefore->depthRowAfter = depth;
            }
        } else {
            curCell->flags &= 0xefff;
        }
        if (curCell->flags & 0x8000) {
            depth = curCell->flags & 0xff;
            curWantedDepth = curCell->flags & 0xff00;
            depth--;
            if (depth < 0) {
                depth = 0;
                curWantedDepth = 0;
                curCell->mineDepth = curCell->groundDepth;
            }
            curCell->flags = curWantedDepth | depth;
        }
        curCell++;
        leftCell += 2;
        rightCell += 2;
        *(int *)&theCellAfter += 16;
        cellBefore += 4;
        indexKept++;
    } while (indexKept < 0x1000);
}
