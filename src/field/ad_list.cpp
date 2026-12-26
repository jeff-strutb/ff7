#include "game.h"

/* WHAT IT DOES: Takes memory for the 42 lists of tiles that wait to be drawn, one for each
 *      texture page.
 * HOW: An older set is freed first. Each list has a count and room for 256 tiles.
 * Entry: nothing.
 * Exit: 1, or 0 when there is no memory; the lists are empty. */
/* @implements 0x006460A0 ff7 AllocTileLists */
int AllocTileLists(void)
{
    if (queuedTiles) {
        FreeMemory((int)queuedTiles, tileListSourceName, 83);
    }
    queuedTiles = (QueuedTileList *)AllocateMemory(0x3f0a8, "C:\\FF7\\field\\src\\ad_list.cpp", 86);
    if (!queuedTiles) {
        return 0;
    }
    ClearTileLists();
    return 1;
}

/* WHAT IT DOES: Gives the lists of waiting tiles back.
 * HOW: Frees the block when there is one and sets its address to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006460F3 ff7 FreeTileLists */
void FreeTileLists(void)
{
    if (queuedTiles) {
        FreeMemory((int)queuedTiles, "C:\\FF7\\field\\src\\ad_list.cpp", 100);
        queuedTiles = 0;
    }
}

/* WHAT IT DOES: Empties the 42 lists of waiting tiles, as is done for each new frame.
 * HOW: Sets the count of each list to 0; the entries stay.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00646120 ff7 ClearTileLists */
void ClearTileLists(void)
{
    int page;

    if (queuedTiles) {
        for (page = 0; page < 42; page++) {
            queuedTiles[page].tileCount = 0;
        }
    }
}

/* WHAT IT DOES: Puts a tile of the background on the list of its texture page.
 * HOW: The place gets the origin of the field on the screen added. The list has room for 256
 *      tiles; whether it is full is not looked at.
 * Entry: the place across and down, the depth, the place across and down in the texture, the
 *        palette, the texture page.
 * Exit: nothing. */
/* @implements 0x00646161 ff7 QueueTile */
void QueueTile(float x, float y, int depth, int textureX, int textureY, void *palette, int page)
{
    *(float *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 4) = (float)fieldOriginX + x;
    *(float *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 8) = (float)fieldOriginY + y;
    *(int *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 12) = depth;
    *(int *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 16) = textureX;
    *(int *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 20) = textureY;
    *(int *)((char *)queuedTiles + page * 6148 + queuedTiles[page].tileCount * 24 + 24) = (int)palette;
    queuedTiles[page].tileCount++;
}

/* WHAT IT DOES: Turns all waiting tiles into rectangles in the drawing lists of their texture
 *      pages.
 * HOW: A page holds tiles of 16 pixels, or of 32 pixels that are drawn at twice the size. For
 *      each tile four corners are written: upper left, lower left, upper right and lower right,
 *      all with the tint of the field and without fog. On pages with palettes each tile also
 *      stores its palette's number. A page that got tiles is marked, so that it is drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006462A2 ff7 WriteQueuedTiles */
void WriteQueuedTiles(void)
{
    ScreenVertex *thisPlainCornerFour;
    PlainTileCornerThree *plainCornerThreeUsed;
    PlainTileCornerTwo *thePlainCornerTwo;
    PlainTileCornerOne *plainCornerOne;
    ScreenVertex *cornerFour;
    TileCornerThree *cornerThree;
    TileCornerTwo *cornerTwo;
    TileCornerOne *cornerOne;
    int oneTile;
    int curPage;
    float tileSize;
    float thisTextureSize;

    for (curPage = 0; curPage < 42; curPage++) {
        if (queuedTiles[curPage].tileCount > 0) {
            if (!*(u16 *)((char *)tilePages[curPage] + 24)) {
                thisTextureSize = 0.0625f;
                tileSize = fieldTileSize;
            } else {
                thisTextureSize = 0.125f;
                tileSize = fieldTileSize * 2.0f;
            }
            if (ReserveSpritePrimitives(queuedTiles[curPage].tileCount, (DrawingList *)*(int *)((char *)tilePages[curPage] + 8))) {
                if (*(u16 *)((char *)tilePages[curPage] + 26) != 2) {
                    for (oneTile = 0; oneTile < queuedTiles[curPage].tileCount; oneTile++) {
                        *(u8 *)*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 120) = *(u8 *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 24);
                        *(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 124) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 24);
                        cornerOne = (TileCornerOne *)*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112);
                        *(int *)cornerOne = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4);
                        *(int *)((char *)cornerOne + 4) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8);
                        *(int *)((char *)cornerOne + 8) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        cornerOne->rhw = 1.0f;
                        *(int *)((char *)cornerOne + 16) = fieldTintColour;
                        cornerOne->specular = -1.7014118e+38f;
                        *(int *)((char *)cornerOne + 24) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16);
                        *(int *)((char *)cornerOne + 28) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20);
                        cornerTwo = (TileCornerTwo *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 32);
                        cornerTwo->x = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4);
                        cornerTwo->y = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8) + tileSize;
                        cornerTwo->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        cornerTwo->rhw = 0x3f800000;
                        cornerTwo->colour = fieldTintColour;
                        cornerTwo->specular = -0x1000000;
                        cornerTwo->u = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16);
                        cornerTwo->v = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20) + thisTextureSize;
                        cornerThree = (TileCornerThree *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 64);
                        cornerThree->x = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4) + tileSize;
                        cornerThree->y = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8);
                        cornerThree->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        cornerThree->rhw = 0x3f800000;
                        cornerThree->colour = fieldTintColour;
                        cornerThree->specular = -0x1000000;
                        cornerThree->u = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16) + thisTextureSize;
                        cornerThree->v = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20);
                        cornerFour = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 96);
                        cornerFour->x = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4) + tileSize;
                        cornerFour->y = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8) + tileSize;
                        cornerFour->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        cornerFour->rhw = 0x3f800000;
                        cornerFour->colour = fieldTintColour;
                        cornerFour->specular = -0x1000000;
                        *(float *)&cornerFour->u = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16) + thisTextureSize;
                        *(float *)&cornerFour->v = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20) + thisTextureSize;
                        *(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) += *(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 64);
                        (*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 120))++;
                    }
                } else {
                    for (oneTile = 0; oneTile < queuedTiles[curPage].tileCount; oneTile++) {
                        plainCornerOne = (PlainTileCornerOne *)*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112);
                        *(int *)plainCornerOne = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4);
                        *(int *)((char *)plainCornerOne + 4) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8);
                        *(int *)((char *)plainCornerOne + 8) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        plainCornerOne->rhw = 1.0f;
                        *(int *)((char *)plainCornerOne + 16) = fieldTintColour;
                        plainCornerOne->specular = -1.7014118e+38f;
                        *(int *)((char *)plainCornerOne + 24) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16);
                        *(int *)((char *)plainCornerOne + 28) = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20);
                        thePlainCornerTwo = (PlainTileCornerTwo *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 32);
                        thePlainCornerTwo->x = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4);
                        thePlainCornerTwo->y = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8) + tileSize;
                        thePlainCornerTwo->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        thePlainCornerTwo->rhw = 0x3f800000;
                        thePlainCornerTwo->colour = fieldTintColour;
                        thePlainCornerTwo->specular = -0x1000000;
                        thePlainCornerTwo->u = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16);
                        thePlainCornerTwo->v = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20) + thisTextureSize;
                        plainCornerThreeUsed = (PlainTileCornerThree *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 64);
                        plainCornerThreeUsed->x = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4) + tileSize;
                        plainCornerThreeUsed->y = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8);
                        plainCornerThreeUsed->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        plainCornerThreeUsed->rhw = 0x3f800000;
                        plainCornerThreeUsed->colour = fieldTintColour;
                        plainCornerThreeUsed->specular = -0x1000000;
                        plainCornerThreeUsed->u = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16) + thisTextureSize;
                        plainCornerThreeUsed->v = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20);
                        thisPlainCornerFour = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) + 96);
                        thisPlainCornerFour->x = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 4) + tileSize;
                        thisPlainCornerFour->y = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 8) + tileSize;
                        thisPlainCornerFour->z = *(int *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 12);
                        thisPlainCornerFour->rhw = 0x3f800000;
                        thisPlainCornerFour->colour = fieldTintColour;
                        thisPlainCornerFour->specular = -0x1000000;
                        *(float *)&thisPlainCornerFour->u = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 16) + thisTextureSize;
                        *(float *)&thisPlainCornerFour->v = *(float *)((char *)queuedTiles + curPage * 6148 + oneTile * 24 + 20) + thisTextureSize;
                        *(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 112) += *(int *)((char *)*(int *)((char *)tilePages[curPage] + 8) + 64);
                    }
                }
            }
            *(int *)((char *)tilePages[curPage] + 20) = 1;
        }
    }
}
