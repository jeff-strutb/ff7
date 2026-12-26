/* The cells of the sea's ground: their heights, the mines in them, and how they move. A height is counted from the top
 * of the sea down, so the larger number lies deeper. */
#include "ff7.h"
#include "submar.h"

#define EDGE_HEIGHT 960              /* what stands for a cell outside the sea */

/*
 * @routine submar 800A2E7C LoadSeaHeights
 * WHAT IT DOES: Sets the height of every cell from the map of the stage.
 * HOW: The map holds one digit to a cell. The stage adds a number to each and the sum is kept to 0-16. Then each cell
 *      gets the heights of the four beside it.
 * Entry: the stage is loaded. Exit: sea_cells.
 */
void LoadSeaHeights(void)
{
    u8 *map;
    SeaCell *cell;
    SeaCell *end;
    s32 shift;
    s32 height;
    s32 i;

    map = sea_map;
    cell = sea_cells;
    end = &sea_cells[SEA_CELLS];
    shift = sub_stage.heightShift - 48;
    do {
        height = *map + shift;
        map++;
        if (height < 0) {
            height = 0;
        }
        if (height > 16) {
            height = 16;
        }
        cell->target = cell->height = cell->ground = height * 64;
        cell->flags = 0;
        cell++;
    } while (cell < end);
    i = 0;
    cell = sea_cells;
    do {
        if (i % SEA_ROW != SEA_ROW - 1) {
            cell->next = cell[1].height;
        } else {
            cell->next = EDGE_HEIGHT;
        }
        if (i % SEA_ROW != 0) {
            cell->previous = cell[-1].height;
        } else {
            cell->previous = EDGE_HEIGHT;
        }
        if (i / SEA_ROW != SEA_ROW - 1) {
            cell->nextRow = cell[SEA_ROW].height;
        } else {
            cell->nextRow = EDGE_HEIGHT;
        }
        if (i / SEA_ROW != 0) {
            cell->previousRow = cell[-SEA_ROW].height;
        } else {
            cell->previousRow = EDGE_HEIGHT;
        }
        cell++;
        i++;
    } while (i < SEA_CELLS);
}

/*
 * @routine submar 800A2FB8 ScatterSubMines
 * WHAT IT DOES: Puts mines into cells chosen by chance.
 * HOW: Goes through all cells again and again until the number is reached or no cell without a mine is left. The
 *      cells around the player stay free, and those whose ground lies no deeper than the submarine's least depth.
 *      How far a mine hangs above the deepest ground there can be is a matter of chance too, but it is never below
 *      the ground of its own cell.
 * Entry: how many. Exit: the flags and the target heights of the cells.
 */
void ScatterSubMines(s16 count)
{
    SeaCell *cell;
    s32 floor;
    s32 row;
    s32 column;
    s32 place;
    s32 found;
    s32 height;
    s32 x;
    s32 y;
    s32 i;

    floor = sub_stage.floor / 4096;
    place = player_sub.cell;
    row = place / SEA_ROW;
    column = place % SEA_ROW;
    if (count > 500) {
        count = 500;
    }
    while (count > 0) {
        found = 0;
        i = 0;
        do {
            if (!(sea_cells[i].flags & CELL_MINE)) {
                cell = &sea_cells[i];
                found = 1;
                y = i / SEA_ROW - row;
                x = i % SEA_ROW - column;
                if (y >= -2 && y <= 2 && x >= -2 && x <= 2) {
                } else if (cell->ground <= floor) {
                } else if ((s16)rand() < 127) {
                    cell->flags = CELL_MINE;
                    height = rand() * 8 / 0x7FFF;
                    height = 1024 - height * 64;
                    if (height < 0) {
                        height = 0;
                    }
                    if (height > cell->ground) {
                        height = cell->ground;
                    }
                    cell->target = height;
                    count--;
                    if (count <= 0) {
                        break;
                    }
                }
            }
            i++;
        } while (i < SEA_CELLS);
        if (found == 0) {
            break;
        }
    }
}

/*
 * @routine submar 800A3188 UpdateSeaCells
 * WHAT IT DOES: Moves the height of every cell a step toward the one it should have.
 * HOW: It sinks by 2 and at the end by 1, and rises by a quarter of the way and at the end by 1. The new height is
 *      told to the four cells beside it. A cell that was hit counts its frames down; then its target is its usual
 *      height again.
 * Entry: the cells. Exit: the cells.
 */
void UpdateSeaCells(void)
{
    SeaCell *cell;
    SeaCell *previous;
    SeaCell *next;
    SeaCell *previousRow;
    SeaCell *nextRow;
    s32 height;
    s32 wanted;
    s32 way;
    u32 i;

    i = 0;
    cell = sea_cells;
    previous = cell - 1;
    next = cell + 1;
    previousRow = cell - SEA_ROW;
    nextRow = cell + SEA_ROW;
    do {
        height = cell->height;
        wanted = cell->ground;
        if (cell->flags & CELL_MOVES) {
            wanted = cell->target;
        }
        if (height != wanted) {
            if (height < wanted) {
                if (wanted - height > 2) {
                    height += 2;
                } else {
                    height++;
                }
            } else {
                way = height - wanted;
                if (way > 4) {
                    height -= way / 4;
                } else {
                    height--;
                }
            }
            cell->height = height;
            if (i % SEA_ROW != 0) {
                previous->next = height;
            }
            if (i % SEA_ROW != SEA_ROW - 1) {
                next->previous = height;
            }
            if (i / SEA_ROW != SEA_ROW - 1) {
                nextRow->previousRow = height;
            }
            if (i / SEA_ROW != 0) {
                previousRow->nextRow = height;
            }
        } else {
            cell->flags &= ~CELL_MOVES;
        }
        if (cell->flags & CELL_HIT) {
            height = cell->flags & 0xFF;
            wanted = cell->flags & 0xFF00;
            height--;
            if (height < 0) {
                height = 0;
                wanted = 0;
                cell->target = cell->ground;
            }
            cell->flags = wanted | height;
        }
        cell++;
        previous++;
        next++;
        nextRow++;
        previousRow++;
        i++;
    } while (i < SEA_CELLS);
}
