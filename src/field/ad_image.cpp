#include "game.h"

/* WHAT IT DOES: Picks the field that is read ahead: the one behind the exit nearest to the
 *      player. Nothing is known to call it.
 * HOW: Compares the distance to the first end of each of the 12 exits that are used. When
 *      another field than last time is nearest and its number is under 256, the reading ahead
 *      is started for it. It is stopped before a battle, before the world map and while a movie
 *      plays. 8000 bytes are taken to hold one point.
 * Entry: the player's state, the exits.
 * Exit: preloadField, nearestExitField and preloadState are set. */
/* @implements 0x0062D1B0 ff7 ChooseFieldToPreload */
void ChooseFieldToPreload(PreloadPlayer *player, PreloadExit *exits)
{
    int nearestDistance;
    int exit;
    PreloadExit *nearestExit;
    PreloadPlace *place;
    int distance;

    place = 0;
    place = (PreloadPlace *)AllocateMemory(0x1f40, "C:\\FF7\\field\\src\\ad_image.cpp", 88);
    place->x = player->x >> 12;
    place->y = player->y >> 12;
    place->z = player->z >> 12;
    nearestDistance = 0x7fffffff;
    for (exit = 0; exit < 12; exit++, *(int *)&exits += 24) {
        if (exits->targetField != 0x7fff) {
            distance = (exits->startX - place->x) * (exits->startX - place->x) + (exits->startY - place->y) * (exits->startY - place->y);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearestExit = exits;
                preloadField = nearestExit->targetField;
            }
        }
    }
    if (fieldRequest == 3 || (moviePlaying == 1 || fieldRequest == 2)) {
        preloadState = 0;
    }
    if (nearestExitField != preloadField) {
        StopFieldPreload();
        if (preloadField < 256) {
            nearestExitField = preloadField;
            preloadState = 1;
        }
    }
    FreeMemory((int)place, "C:\\FF7\\field\\src\\ad_image.cpp", 130);
}

/* WHAT IT DOES: Stops the reading ahead of the next field.
 * HOW: Sets preloadState to 0.
 * Entry: nothing.
 * Exit: preloadState is 0. */
/* @implements 0x0062D31E ff7 StopFieldPreload */
void StopFieldPreload(void)
{
    preloadState = 0;
}

/* WHAT IT DOES: Holds the view inside the picture of the field and finds the places of the
 *      layers from it. Nothing is known to call it.
 * HOW: The view is 320 by 240 and may not pass the edges that the camera limits give. The
 *      second layer lies where the view is; the third and fourth layers get their own places,
 *      held inside their sizes.
 * Entry: the places across and down of the view, which are changed.
 * Exit: 1, or 0 when there is no first layer. */
/* @implements 0x0062D32C ff7 KeepLayersInView */
int KeepLayersInView(s16 *viewX, s16 *viewY)
{
    u16 height;
    u16 this_width;
    s16 layerY;
    s16 layerX;

    if (!layer1Loaded) {
        return 0;
    }
    this_width = fieldTriggers->cameraRight - fieldTriggers->cameraLeft;
    height = fieldTriggers->cameraBottom - fieldTriggers->cameraTop;
    if (*viewX + this_width / 2 + (-160) < 0) {
        *viewX = 160 - this_width / 2;
    }
    if (*viewY + height / 2 + (-120) < 0) {
        *viewY = 120 - height / 2;
    }
    if (*viewX + this_width / 2 + 160 > this_width) {
        *viewX = this_width / 2 - 160;
    }
    if (*viewY + height / 2 + 120 > height) {
        *viewY = height / 2 - 120;
    }
    layer2ViewX = *viewX;
    layer2ViewY = *viewY;
    if (layer3Loaded) {
        this_width = layer3Width;
        height = layer3Height;
        layerX = layer3ViewX - 160;
        layerY = layer3ViewY - 112;
        if (layerX + this_width / 2 + (-160) < 0) {
            layerX = 160 - this_width / 2;
        }
        if (layerY + height / 2 + (-120) < 0) {
            layerY = 120 - height / 2;
        }
        if (layerX + this_width / 2 + 160 > this_width) {
            layerX = this_width / 2 - 160;
        }
        if (layerY + height / 2 + 120 > height) {
            layerY = height / 2 - 120;
        }
        layer3ViewX = layerX;
        layer3ViewY = layerY;
    }
    if (layer4Loaded) {
        this_width = layer4Width;
        height = layer4Height;
        layerX = layer4ViewX - 160;
        layerY = layer4ViewY - 112;
        if (layerX + this_width / 2 + (-160) < 0) {
            layerX = 160 - this_width / 2;
        }
        if (layerY + height / 2 + (-120) < 0) {
            layerY = 120 - height / 2;
        }
        if (layerX + this_width / 2 + 160 > this_width) {
            layerX = this_width / 2 - 160;
        }
        if (layerY + height / 2 + 120 > height) {
            layerY = height / 2 - 120;
        }
        layer4ViewX = layerX;
        layer4ViewY = layerY;
    }
    return 1;
}

/* WHAT IT DOES: Cuts the part of the screen that is drawn so that nothing is read outside the
 *      picture of the first layer.
 * HOW: The view is 320 by 240 around its place. Where it passes the left or upper edge of the
 *      picture the drawn part starts later, where it passes the right or lower edge the part is
 *      shorter. Nothing is changed without a first layer.
 * Entry: the view, and the places of the left, top, right and bottom edges, which are changed.
 * Exit: 0 when the first layer is not loaded, else 1. */
/* @implements 0x0062D6D0 ff7 ClipViewToLayer1 */
int ClipViewToLayer1(s16 *viewX, s16 *viewY, u16 *left, u16 *top, s16 *right, s16 *bottom)
{
    u16 width;
    u16 curHeight;

    if (!layer1Loaded) {
        return 0;
    }
    width = fieldTriggers->cameraRight - fieldTriggers->cameraLeft;
    curHeight = fieldTriggers->cameraBottom - fieldTriggers->cameraTop;
    if (*viewX + width / 2 + (-160) < 0) {
        *left = 160 - width / 2 - *viewX;
        *right = 320 - *left;
    }
    if (*viewY + curHeight / 2 + (-120) < 0) {
        *top = 120 - curHeight / 2 - *viewY;
        *bottom = 240 - *top;
    }
    if (*viewX + width / 2 + 160 > width) {
        *left = 0;
        *right = -*viewX - width / 2 + width + 160;
    }
    if (*viewY + curHeight / 2 + 120 > curHeight) {
        *top = 0;
        *bottom = -*viewY - curHeight / 2 + curHeight + 120;
    }
    return 1;
}

/* WHAT IT DOES: Draws the see-through pixels of the second layer one by one, mixed with what
 *      lies behind them.
 * HOW: Opens the surface for writing and goes through the tiles that are visible and were not
 *      mixed yet. Each keeps a list of its mixed pixels with place, colour and way of mixing.
 *      The mixed colour is written to one pixel, or, when the picture is doubled, to a square
 *      of two by two.
 * Entry: the surface, the view, the width and height of the part that is drawn, the scale.
 * Exit: 0 when there is no surface or it cannot be opened, else 1. */
/* @implements 0x0062D878 ff7 DrawMixedLayer2Pixels */
int DrawMixedLayer2Pixels(int *surface, s16 viewX, s16 viewY, u32 width, u32 height, u16 scale)
{
    s16 theBehind;
    u32 rowBytes;
    int curPairsPerRow;
    u16 pixel;
    int wordsPerRow;
    u16 tileNow;
    s16 y;
    s16 x;
    s16 *surfacePixels;
    s16 *pixels;
    int theColourPair;
    int *thePixelPairs;
    u16 curMixed;

    surfacePixels = 0;
    pixels = 0;
    thePixelPairs = (int *)pixels;
    if (!surface) {
        return 0;
    }
    if (!LockFieldSurface(surface, (int *)&surfacePixels, (int *)&rowBytes)) {
        return 0;
    }
    pixels = surfacePixels;
    thePixelPairs = (int *)surfacePixels;
    wordsPerRow = rowBytes * scale >> 1;
    curPairsPerRow = rowBytes * scale >> 2;
    for (tileNow = 0; tileNow < layer2TileCount; tileNow++) {
        if (*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1040) && (*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1038) > 0 && !*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1048))) {
            for (pixel = 0; pixel < *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1038); pixel++) {
                x = *(s16 *)((char *)layer2Tiles + tileNow * 4188) + *(u16 *)((char *)layer2Tiles + tileNow * 4188 + pixel * 16 + 56) - viewX + (width >> 1);
                y = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) + *(u16 *)((char *)layer2Tiles + tileNow * 4188 + pixel * 16 + 58) - viewY + (height >> 1) + 8;
                *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1048) = 1;
                if (x < width && (y < height && (x >= 0 && y >= 0))) {
                    theBehind = pixels[(y * wordsPerRow + x * scale)];
                    curMixed = MixFieldPixel(theBehind, *(s16 *)((char *)layer2Tiles + tileNow * 4188 + pixel * 16 + 64), *(u8 *)((char *)layer2Tiles + tileNow * 4188 + pixel * 16 + 62), 1);
                    if (scale == 1) {
                        *(s16 *)((char *)layer2Tiles + tileNow * 4188 + pixel * 16 + 66) = curMixed;
                    }
                    if (scale == 1) {
                        pixels[(y * wordsPerRow + x * scale)] = curMixed;
                    } else {
                        theColourPair = curMixed << 16 | curMixed;
                        thePixelPairs[(y * curPairsPerRow + x * scale / 2)] = theColourPair;
                        thePixelPairs[(y * curPairsPerRow + (rowBytes >> 2) + x * scale / 2)] = theColourPair;
                    }
                }
            }
        }
    }
    UnlockFieldSurface(surface);
    return 1;
}

/* WHAT IT DOES: Draws the see-through pixels of one tile, mixed with what lies behind them.
 *      Nothing is known to call it.
 * HOW: The same as DrawMixedLayer2Pixels, but for a single tile and a surface that is open
 *      already.
 * Entry: the surface's pixels, the tile, the place of the view, the width and height of the
 *        drawn part, the scale, the bytes of a row.
 * Exit: always 1. */
/* @implements 0x0062DC52 ff7 DrawMixedTilePixels */
int DrawMixedTilePixels(s16 *pixels, u16 tile, s16 left, s16 top, u32 width, u32 height, u16 scale, u32 rowBytes)
{
    s16 behind;
    u16 pixel;
    s16 y;
    s16 x;
    int colourPair;
    int *pixelPairs;
    u16 theMixed;

    pixelPairs = (int *)pixels;
    for (pixel = 0; pixel < *(u16 *)((char *)layer2Tiles + tile * 4188 + 0x1038); pixel++) {
        x = *(u16 *)((char *)layer2Tiles + tile * 4188 + pixel * 16 + 56) - left;
        y = *(u16 *)((char *)layer2Tiles + tile * 4188 + pixel * 16 + 58) - top + 8;
        *(int *)((char *)layer2Tiles + tile * 4188 + 0x1048) = 1;
        if (x < width && (y < height && (x >= 0 && y >= 0))) {
            behind = pixels[((y * rowBytes >> 1) * scale + x * scale)];
            theMixed = MixFieldPixel(behind, *(s16 *)((char *)layer2Tiles + tile * 4188 + pixel * 16 + 64), *(u8 *)((char *)layer2Tiles + tile * 4188 + pixel * 16 + 62), 1);
            if (scale == 1) {
                pixels[((y * rowBytes >> 1) * scale + x * scale)] = theMixed;
            } else {
                colourPair = theMixed << 16 | theMixed;
                pixelPairs[((y * rowBytes * scale >> 2) + x * scale / 2)] = colourPair;
                pixelPairs[((y * rowBytes * scale >> 2) + (rowBytes >> 2) + x * scale / 2)] = colourPair;
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Finds where a tile of the second layer comes on the small screen and cuts off
 *      what lies outside.
 * HOW: Each of the four edges of the view is tested on its own: 160 to either side, 120 up and
 *      104 down. A tile that is cut on the left or at the top starts further inside its
 *      picture.
 * Entry: the view, the places for the results, the tile's number, the size of a tile.
 * Exit: the place, the place in the picture, the width and the height are stored. */
/* @implements 0x0062DED6 ff7 ClipLayer2Tile */
void ClipLayer2Tile(s16 viewX, s16 viewY, s16 *x, s16 *y, s16 *sourceX, s16 *sourceY, s16 *width, s16 *height, u16 tile, u16 size)
{
    if (*(s16 *)((char *)layer2Tiles + tile * 4188 + 2) < viewY - 120) {
        *height = *(s16 *)((char *)layer2Tiles + tile * 4188 + 2) + size + 120 - viewY;
        *y = viewY - 120;
        *sourceY = *(u16 *)((char *)layer2Tiles + tile * 4188 + 10) + (size - *height);
    }
    if (*(s16 *)((char *)layer2Tiles + tile * 4188 + 2) + size > viewY + 104) {
        *height = viewY + 120 - *(s16 *)((char *)layer2Tiles + tile * 4188 + 2) - 16;
    }
    if (*(s16 *)((char *)layer2Tiles + tile * 4188) < viewX - 160) {
        *width = *(s16 *)((char *)layer2Tiles + tile * 4188) + size + 160 - viewX;
        *x = viewX - 160;
        *sourceX = *(u16 *)((char *)layer2Tiles + tile * 4188 + 8) + (size - *width);
    }
    if (*(s16 *)((char *)layer2Tiles + tile * 4188) + size > viewX + 160) {
        *width = viewX + 160 - *(s16 *)((char *)layer2Tiles + tile * 4188);
    }
}

/* WHAT IT DOES: Cuts a tile of the third layer to the small screen.
 * HOW: Works like ClipLayer2Tile, but takes the place as it was given, since the tiles of this
 *      layer repeat, and lets a tile reach 112 down before it is cut.
 * Entry: the view, the places for the results, the tile's number, the size of a tile.
 * Exit: the place, the place in the picture, the width and the height are stored. */
/* @implements 0x0062E0C6 ff7 ClipLayer3Tile */
void ClipLayer3Tile(s16 viewX, s16 viewY, s16 *x, s16 *y, s16 *sourceXArg, s16 *sourceYArg, s16 *width, s16 *height, u16 tile, u16 size)
{
    if (!layer3Loaded) {
    } else {
        if (*y < viewY - 120) {
            *height = *y + size + 120 - viewY;
            *y = viewY - 120;
            *sourceYArg = layer3Tiles[tile].sourceY + (size - *height);
        }
        if (*y + size > viewY + 112) {
            *height = viewY + 120 - *y - 16;
        }
        if (*x < viewX - 160) {
            *width = *x + size + 160 - viewX;
            *x = viewX - 160;
            *sourceXArg = layer3Tiles[tile].sourceX + (size - *width);
        }
        if (*x + size > viewX + 160) {
            *width = viewX + 160 - *x;
        }
    }
}

/* WHAT IT DOES: Cuts a tile of the fourth layer to the small screen.
 * HOW: Works like ClipLayer3Tile, with the tiles of the fourth layer.
 * Entry: the view, the places for the results, the tile's number, the size of a tile.
 * Exit: the place, the place in the picture, the width and the height are stored. */
/* @implements 0x0062E22D ff7 ClipLayer4Tile */
void ClipLayer4Tile(s16 viewX, s16 viewY, s16 *x, s16 *y, s16 *sourceXArg, s16 *sourceYArg, s16 *width, s16 *height, u16 tile, u16 size)
{
    if (!layer4Loaded) {
    } else {
        if (*y < viewY - 120) {
            *height = *y + size + 120 - viewY;
            *y = viewY - 120;
            *sourceYArg = layer4Tiles[tile].sourceY + (size - *height);
        }
        if (*y + size > viewY + 112) {
            *height = viewY + 120 - *y - 16;
        }
        if (*x < viewX - 160) {
            *width = *x + size + 160 - viewX;
            *x = viewX - 160;
            *sourceXArg = layer4Tiles[tile].sourceX + (size - *width);
        }
        if (*x + size > viewX + 160) {
            *width = viewX + 160 - *x;
        }
    }
}

/* WHAT IT DOES: Draws the visible tiles of the third layer on a surface, when the background is
 *      drawn without textures.
 * HOW: Tiles outside the view come in again on the other side, at the distance of the layer's
 *      width or height. Tiles whose state is hidden are left out.
 * Entry: the view, nonzero for the small surface and 0 for the back surface.
 * Exit: layer3Drawn is 1. */
/* @implements 0x0062E394 ff7 DrawLayer3ToSurface */
int DrawLayer3ToSurface(s16 viewX, s16 viewY, int singleSize)
{
    u16 indexNow;
    s16 curSourceX;
    s16 height;
    int oneTargetArea[4];
    s16 oneY[4];
    u16 thisTile;
    int notUsed[2];
    int sourceArea[4];
    s16 ownSourceY;
    s16 width;
    s16 theX;

    if (!layer3Loaded) {
        return 0;
    }
    if (layer3Drawn) {
        return 1;
    }
    for (indexNow = 0; indexNow < layer3TileCount; indexNow++) {
        thisTile = indexNow;
        theX = layer3Tiles[thisTile].x;
        oneY[0] = layer3Tiles[thisTile].y;
        if (oneY[0] <= viewY - 152 || oneY[0] >= viewY + 104) {
            if (oneY[0] < viewY) {
                oneY[0] += fieldTriggers->layer3Height;
            } else {
                oneY[0] -= fieldTriggers->layer3Height;
            }
        }
        if (theX <= viewX - 192 || theX >= viewX + 160) {
            if (theX < viewX) {
                theX += fieldTriggers->layer3Width;
            } else {
                theX -= fieldTriggers->layer3Width;
            }
        }
        if (oneY[0] > viewY - 152 && (oneY[0] < viewY + 104 && (theX > viewX - 192 && (theX < viewX + 160 && (!layer3Tiles[thisTile].stateGroup || layer3Tiles[thisTile].stateMask & tileGroupStates[layer3Tiles[thisTile].stateGroup]))))) {
            layer3Tiles[thisTile].drawn = 1;
            curSourceX = layer3Tiles[thisTile].sourceX;
            ownSourceY = layer3Tiles[thisTile].sourceY;
            width = 32;
            height = 32;
            ClipLayer3Tile(viewX, viewY, &theX, oneY, &curSourceX, &ownSourceY, &width, &height, thisTile, 32);
            SetRect((int)sourceArea, curSourceX, ownSourceY, curSourceX + width, ownSourceY + height);
            if (singleSize) {
                SetRect((int)oneTargetArea, theX + 160 - viewX, oneY[0] + 120 - viewY + 8, theX + 160 - viewX + width, oneY[0] + 120 - viewY + height + 8);
                BlitFieldSurfaceFast(smallFieldSurface, (int)layer3Surface, (int)sourceArea, (GraphicsPaletteOrRect *)oneTargetArea, 1);
            } else {
                SetRect((int)oneTargetArea, (theX + 160 - viewX) * 2, (oneY[0] + 120 - viewY) * 2 + 16, (theX + 160 - viewX + width) * 2, (oneY[0] + 120 - viewY + height) * 2 + 16);
                BlitFieldSurface(fieldBackSurface, layer3Surface, (int)sourceArea, (int)oneTargetArea, 0x8000, 0);
            }
        }
    }
    layer3Drawn = 1;
    return 1;
}

/* WHAT IT DOES: Draws the visible tiles of the fourth layer on a surface, when the background
 *      is drawn without textures.
 * HOW: The same as DrawLayer3ToSurface for the other layer. A slip: the tile's place is read
 *      again after it was moved to the other side of the view, so that move is lost.
 * Entry: the view, nonzero for the small surface and 0 for the back surface.
 * Exit: layer4Drawn is 1. */
/* @implements 0x0062E76F ff7 DrawLayer4ToSurface */
int DrawLayer4ToSurface(s16 viewX, s16 viewY, int singleSize)
{
    u16 index;
    s16 theSourceX;
    s16 theHeight;
    int targetArea[4];
    s16 ownY;
    float depth;
    u16 tileUsed;
    int tileWidthPart;
    int tile_height_part_var;
    int thisSourceArea[4];
    s16 sourceYUsed;
    s16 width;
    s16 theX;

    if (!layer4Loaded) {
        return 0;
    }
    if (layer4Drawn) {
        return 1;
    }
    tile_height_part_var = 0x3e000000;
    tileWidthPart = 0x3e000000;
    depth = FieldDepthToZ((PsxTurnMatrix *)&fieldCamera[0].x, layer4Depth, 0, 0);
    for (index = 0; index < layer4TileCount; index++) {
        tileUsed = index;
        theX = layer4Tiles[tileUsed].x;
        ownY = layer4Tiles[tileUsed].y;
        if (ownY <= viewY - 152 || ownY >= viewY + 104) {
            if (ownY < viewY) {
                ownY += fieldTriggers->layer4Height;
            } else {
                ownY -= fieldTriggers->layer4Height;
            }
        }
        if (theX <= viewX - 192 || theX >= viewX + 160) {
            if (theX < viewX) {
                theX += fieldTriggers->layer4Width;
            } else {
                theX -= fieldTriggers->layer4Width;
            }
        }
        if (ownY > viewY - 152 && (ownY < viewY + 104 && (theX > viewX - 192 && (theX < viewX + 160 && (!layer4Tiles[tileUsed].stateGroup || layer4Tiles[tileUsed].stateMask & tileGroupStates[layer4Tiles[tileUsed].stateGroup]))))) {
            layer4Tiles[tileUsed].drawn = 1;
            theX = layer4Tiles[tileUsed].x;
            ownY = layer4Tiles[tileUsed].y;
            theSourceX = layer4Tiles[tileUsed].sourceX;
            sourceYUsed = layer4Tiles[tileUsed].sourceY;
            width = 32;
            theHeight = 32;
            ClipLayer4Tile(viewX, viewY, &theX, &ownY, &theSourceX, &sourceYUsed, &width, &theHeight, tileUsed, 32);
            SetRect((int)thisSourceArea, theSourceX, sourceYUsed, theSourceX + width, sourceYUsed + theHeight);
            if (singleSize) {
                SetRect((int)targetArea, theX + 160 - viewX, ownY + 120 - viewY + 8, theX + 160 - viewX + width, ownY + 120 - viewY + theHeight + 8);
                BlitFieldSurfaceFast(smallFieldSurface, (int)layer4Surface, (int)thisSourceArea, (GraphicsPaletteOrRect *)targetArea, 1);
            } else {
                SetRect((int)targetArea, (theX + 160 - viewX) * 2, (ownY + 120 - viewY) * 2 + 16, (theX + 160 - viewX + width) * 2, (ownY + 120 - viewY + theHeight) * 2 + 16);
                BlitFieldSurface(fieldBackSurface, layer4Surface, (int)thisSourceArea, (int)targetArea, 0x8000, 0);
            }
        }
    }
    layer4Drawn = 1;
    return 1;
}

/* WHAT IT DOES: Draws the tiles of the second layer that lie in a range of its depth order,
 *      without textures.
 * HOW: Leaves out the tiles that are drawn already, whose state is hidden or that lie outside
 *      the view. A tile that is less deep than the first drawn model waits, unless no model is
 *      near it. Mixed pixels are drawn afterwards on their own.
 * Entry: the first tile and the one after the last, the view, nonzero for the small surface,
 *        the depth of the first drawn model.
 * Exit: 0 when the range of tiles is not in the layer, else 1. */
/* @implements 0x0062EBA8 ff7 DrawLayer2Tiles */
int DrawLayer2Tiles(u16 firstTile, u16 endTile, s16 viewX, s16 viewY, int singleSize, u16 nearestDepth)
{
    u16 indexNow;
    s16 curSourceX;
    s16 height;
    int oneTargetArea[4];
    s16 y;
    u16 tileNow;
    int sourceArea[4];
    s16 sourceY;
    s16 width;
    s16 theX;

    if (firstTile < 0 || endTile > layer2TileCount) {
        return 0;
    }
    if (singleSize) {
        for (indexNow = firstTile; indexNow < endTile; indexNow++) {
            tileNow = layer2DepthOrder[indexNow].tile;
            if (!*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1044) && (*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 50) >= nearestDepth || IsTileAwayFromModels(*(s16 *)((char *)layer2Tiles + tileNow * 4188), *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) + 8))) {
                *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1044) = 1;
                if (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) > viewY - 136 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) < viewY + 104 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) > viewX - 176 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) < viewX + 160 && (!*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52) || *(u8 *)((char *)layer2Tiles + tileNow * 4188 + 53) & tileGroupStates[*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52)]))))) {
                    *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1040) = 1;
                    if (!*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x103c)) {
                        theX = *(s16 *)((char *)layer2Tiles + tileNow * 4188);
                        y = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2);
                        curSourceX = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 8);
                        sourceY = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 10);
                        width = 16;
                        height = 16;
                        ClipLayer2Tile(viewX, viewY, &theX, &y, &curSourceX, &sourceY, &width, &height, tileNow, 16);
                        SetRect((int)oneTargetArea, theX + 160 - viewX, y + 120 - viewY + 8, theX + 160 - viewX + width, y + 120 - viewY + height + 8);
                        SetRect((int)sourceArea, curSourceX, sourceY, curSourceX + width, sourceY + height);
                        BlitFieldSurfaceFast(smallFieldSurface, (int)layer2Surface, (int)sourceArea, (GraphicsPaletteOrRect *)oneTargetArea, 1);
                    }
                }
            }
        }
        DrawMixedLayer2Pixels(smallFieldSurface, viewX, viewY, 320, 240, 1);
    } else {
        for (indexNow = firstTile; indexNow < endTile; indexNow++) {
            tileNow = layer2DepthOrder[indexNow].tile;
            if (!*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1044) && *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 50) >= nearestDepth) {
                *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1044) = 1;
                if (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) > viewY - 136 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) < viewY + 104 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) > viewX - 176 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) < viewX + 160 && (!*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52) || *(u8 *)((char *)layer2Tiles + tileNow * 4188 + 53) & tileGroupStates[*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52)]))))) {
                    *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1040) = 1;
                    if (!*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x103c)) {
                        theX = *(s16 *)((char *)layer2Tiles + tileNow * 4188);
                        y = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2);
                        curSourceX = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 8);
                        sourceY = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 10);
                        width = 16;
                        height = 16;
                        ClipLayer2Tile(viewX, viewY, &theX, &y, &curSourceX, &sourceY, &width, &height, tileNow, 16);
                        SetRect((int)oneTargetArea, (theX + 160 - viewX) * 2, (y + 120 - viewY) * 2 + 16, (theX + 160 - viewX + width) * 2, (y + 120 - viewY + height) * 2 + 16);
                        SetRect((int)sourceArea, curSourceX, sourceY, curSourceX + width, sourceY + height);
                        BlitFieldSurface(fieldBackSurface, layer2Surface, (int)sourceArea, (int)oneTargetArea, 0x8000, 0);
                    }
                }
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Draws the whole background of a field without textures. Nothing is known to
 *      call it.
 * HOW: Clears the picture when the layers do not fill it, moves the middle of the screen when
 *      it was shifted, and draws the layers on a surface of 320 pixels: the third one first
 *      when it is farthest away, then the first, then the third and fourth where they are
 *      deeper than the first or second drawn model, and the second by its depths. The small
 *      surface is then stretched to double size on the back surface, without the 16 rows above
 *      and below.
 * Entry: the view.
 * Exit: always 1. */
/* @implements 0x0062F315 ff7 DrawFieldWithSurfaces */
int DrawFieldWithSurfaces(s16 viewX, s16 viewY)
{
    u16 topVal;
    u16 left;
    int resultKept;
    int thisTargetArea[4];
    int mySourceArea[4];
    int fillRequest[20];
    int fillColour;
    int notUsed[4];
    u16 bottomHere;
    u16 right;

    left = 0;
    topVal = 0;
    right = 320;
    bottomHere = 240;
    if (!smallFieldSurface) {
        return 0;
    }
    ClipViewToLayer1(&viewX, &viewY, &left, &topVal, (s16 *)&right, (s16 *)&bottomHere);
    right += left;
    bottomHere += topVal;
    layer2ViewX = viewX;
    layer2ViewY = viewY;
    layer3ViewX = layer3ViewX - 160;
    layer3ViewY = layer3ViewY - 112;
    layer4ViewX = layer4ViewX - 160;
    layer4ViewY = layer4ViewY - 112;
    if (left || (topVal || (right != 320 || bottomHere != 240))) {
        fillRequest[0] = 100;
        fillColour = 0;
        resultKept = ((Com5_5 *)smallFieldSurface)->m5(0, 0, 0, 0x400, (int)fillRequest);
    }
    if (lastScreenShiftX != screenShiftX || lastScreenShiftY != screenShiftY) {
        lastScreenShiftX = screenShiftX;
        lastScreenShiftY = screenShiftY;
        PsxSetScreenCentre(screenShiftX * 2, screenShiftY * 2);
    }
    if (layer3Depth >= 0xfff) {
        DrawLayer3ToSurface(layer3ViewX, layer3ViewY, 1);
    }
    if (layer1Loaded) {
        SetRect((int)thisTargetArea, left, topVal + 8, right, bottomHere - 8);
        SetRect((int)mySourceArea, viewX - layer1Left + left + (-160), topVal + (viewY - layer1Top) + (-120), viewX - layer1Left + right + (-160), viewY - layer1Top + bottomHere + (-136));
        if (!layer3Loaded || !layer3Drawn) {
            BlitFieldSurfaceFast(smallFieldSurface, layer1Surface, (int)mySourceArea, (GraphicsPaletteOrRect *)thisTargetArea, 0);
        } else {
            BlitFieldSurfaceFast(smallFieldSurface, layer1Surface, (int)mySourceArea, (GraphicsPaletteOrRect *)thisTargetArea, 1);
        }
    }
    if (layer3Depth > drawnModels[0].depth && !layer3Drawn) {
        DrawLayer3ToSurface(layer3ViewX, layer3ViewY, 1);
    }
    if (layer4Depth > drawnModels[0].depth && !layer4Drawn) {
        DrawLayer4ToSurface(layer4ViewX, layer4ViewY, 1);
    }
    if (layer2Loaded) {
        DrawLayer2Tiles(0, layer2TileCount, viewX, viewY, 1, drawnModels[0].depth);
    }
    if (drawnModelCount > 0) {
        if (layer3Depth > secondDrawnDepth && !layer3Drawn) {
            DrawLayer3ToSurface(layer3ViewX, layer3ViewY, 1);
        }
        if (layer4Depth > secondDrawnDepth && !layer4Drawn) {
            DrawLayer4ToSurface(layer4ViewX, layer4ViewY, 1);
        }
    }
    if (1) {
        SetRect((int)thisTargetArea, 0, 16, 640, 464);
        SetRect((int)mySourceArea, 0, 8, 320, 232);
        BlitFieldSurface(fieldBackSurface, smallFieldSurface, (int)mySourceArea, (int)thisTargetArea, 0, 0);
    }
    return 1;
}

/* WHAT IT DOES: Writes the palettes of the current field to the file NAME\NAME.fpl. Nothing is
 *      known to call it.
 * HOW: Builds the path from fieldFolder and the field's name, writes the 12 byte head and then
 *      the colours.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0062F792 ff7 SaveFieldPalettes */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SaveFieldPalettes(void)
{
    int thePath[33];
    void *file;
    int nameText[137];

    if (!GetFieldName(fieldNumber, (PathBuffer *)nameText)) {
        return;
    }
    strcpy((char *)thePath, (const char *)fieldFolder);
    strcat((char *)thePath, (const char *)nameText);
    strcat((char *)thePath, (const char *)"\\");
    strcat((char *)thePath, (const char *)nameText);
    strcat((char *)thePath, (const char *)".fpl");
    file = OpenFieldDataFile((char *)thePath, "wb");
    if (!file) {
        return;
    }
    WriteFileLong(file, paletteBlockSize);
    WriteFileLong(file, paletteBlockY << 16 | paletteBlockX);
    WriteFileLong(file, imagePaletteCount << 16 | imagePaletteColours);
    WriteFileBytes(file, (char *)imagePalettes, paletteBlockSize - 12);
    CloseFieldDataFile(file);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the palettes of the field's image and stops before its pixels.
 * HOW: The data hold the size of the palette block, its place in the picture memory, the number
 *      of colours and of palettes, and the colours. They are handed to SetFieldPalettes.
 * Entry: the image data.
 * Exit: 1, or 0 when the palettes could not be taken over. */
/* @implements 0x0062F942 ff7 LoadFieldPaletteHeader */
int LoadFieldPaletteHeader(int *imageData)
{
    int *source;

    source = imageData;
    paletteBlockSize = *source;
    source++;
    paletteBlockX = *source & 0xffff;
    paletteBlockY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePaletteColours = *source & 0xffff;
    imagePaletteCount = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePalettes = source;
    if (!SetFieldPalettes(imagePaletteColours, imagePaletteCount, (u16 *)imagePalettes, GetFieldPaletteKind(imagePaletteColours, imagePaletteCount))) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Gives the kind of a set of palettes from its size.
 * HOW: Tests first for no palettes, then for the number of colours.
 * Entry: the colours in a palette, the number of palettes.
 * Exit: 2 when there are no palettes, 0 for up to 16 colours, else 1. */
/* @implements 0x0062FA0E ff7 GetFieldPaletteKind */
int GetFieldPaletteKind(u16 colours, u16 rows)
{
    int kind;

    kind = 0;
    if (!rows) {
        kind = 2;
    } else if (colours <= 16) {
        kind = 0;
    } else {
        kind = 1;
    }
    return kind;
}

/* WHAT IT DOES: Reads the palettes and both images of a field.
 * HOW: Goes through the data block by block: the palettes, the first image with its place,
 *      width and height, and the second one, which may be missing. The widths are stored
 *      doubled, as they count words.
 * Entry: the image data.
 * Exit: 1, or 0 when the palettes could not be taken over. */
/* @implements 0x0062FA53 ff7 LoadFieldPaletteAndImages */
int LoadFieldPaletteAndImages(int *imageData)
{
    int *source;

    source = imageData;
    paletteBlockSize = *source;
    source++;
    paletteBlockX = *source & 0xffff;
    paletteBlockY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePaletteColours = *source & 0xffff;
    imagePaletteCount = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePalettes = source;
    source = (int *)((int)source + (paletteBlockSize >> 2) * 4 + (-12));
    if (!SetFieldPalettes(imagePaletteColours, imagePaletteCount, (u16 *)imagePalettes, GetFieldPaletteKind(imagePaletteColours, imagePaletteCount))) {
        return 0;
    }
    imageOneSize = *source;
    source++;
    imageOneX = *source & 0xffff;
    imageOneY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageOneWidth = (u16)(*source & 0xffff) * 2;
    imageOneHeight = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageOnePixels = source;
    source = (int *)((int)source + (imageOneSize >> 2) * 4 + (-12));
    imageTwoSize = *source;
    source++;
    if (imageTwoSize > 0) {
        imageTwoX = *source & 0xffff;
        imageTwoY = (u32)(*source & ~0xffff) >> 16;
        source++;
        imageTwoWidth = (u16)(*source & 0xffff) * 2;
        imageTwoHeight = (u32)(*source & ~0xffff) >> 16;
        source++;
        imageTwoPixels = source;
    }
    return 1;
}

/* WHAT IT DOES: Reads an image file with palettes and two images. Nothing is known to call it.
 * HOW: Like LoadFieldPaletteAndImages, but the data start with a mark and with flags, the kind
 *      of the palettes comes from the flags, and a second image is always taken to be there.
 * Entry: the image file.
 * Exit: 1, or 0 when the palettes could not be taken over. */
/* @implements 0x0062FC54 ff7 LoadFieldImageFile */
int LoadFieldImageFile(int *imageData)
{
    int *source;

    source = imageData;
    imageFileMark = *source;
    source++;
    imageFileFlags = *source;
    source++;
    paletteBlockSize = *source;
    source++;
    paletteBlockX = *source & 0xffff;
    paletteBlockY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePaletteColours = *source & 0xffff;
    imagePaletteCount = (u32)(*source & ~0xffff) >> 16;
    source++;
    imagePalettes = source;
    *(int *)&source += (paletteBlockSize - 12 >> 2) * 4;
    imageOneSize = *source;
    source++;
    imageOneX = *source & 0xffff;
    imageOneY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageOneWidth = (u16)(*source & 0xffff) * 2;
    imageOneHeight = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageOnePixels = source;
    if (!SetFieldPalettes(imagePaletteColours, imagePaletteCount, (u16 *)imagePalettes, GetImagePixelKind(imageFileFlags))) {
        return 0;
    }
    source = (int *)((int)source + (imageOneSize >> 2) * 4 + (-12));
    imageTwoSize = *source;
    source++;
    imageTwoX = *source & 0xffff;
    imageTwoY = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageTwoWidth = (u16)(*source & 0xffff) * 2;
    imageTwoHeight = (u32)(*source & ~0xffff) >> 16;
    source++;
    imageTwoPixels = source;
    return 1;
}

/* WHAT IT DOES: Gives the kind of the pixels from the flags of an image file.
 * HOW: Each of the four values is given back as it is.
 * Entry: the flags.
 * Exit: the two lowest bits: 0 for 16 colours, 1 for 256 colours, 2 for pixels without
 *        palettes; 3 is handed on as well. */
/* @implements 0x0062FE69 ff7 GetImagePixelKind */
int GetImagePixelKind(int flags)
{
    int kind;

    kind = 0;
    switch (flags & 3) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    case 3:
        kind = 3;
    }
    return kind;
}

/* WHAT IT DOES: Copies the first image of the field to the screen. Nothing is known to call it.
 * HOW: Sets the mark and copies sheet 0.
 * Entry: nothing.
 * Exit: always 1; fieldImageShown is 1. */
/* @implements 0x0062FEC8 ff7 ShowFieldImage */
int ShowFieldImage(void)
{
    fieldImageShown = 1;
    CopyFieldSheetToScreen((ImageSheet *)&imageFileMark, 0);
    return 1;
}

/* WHAT IT DOES: Sorts the tiles of 16 pixels by their depth. Nothing is known to call it.
 * HOW: Sorts smallTiles, 16 bytes for each tile, with CompareSmallTileDepths.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0062FEEB ff7 SortSmallTilesByDepth */
void SortSmallTilesByDepth(void)
{
    qsort((int)smallTiles, smallTileCount, 16, (int)CompareSmallTileDepths);
}

/* WHAT IT DOES: Compares two background tiles by depth, for sorting.
 * HOW: A tile's depth is the 16 bit number in its bytes 4 and 5. Two bytes of 128 count as
 *      depth 0. It never tells that the first is smaller, only that it is not greater.
 * Entry: the two tiles.
 * Exit: 1 when the first's number is greater, else 0. */
/* @implements 0x0062FF0E ff7 CompareSmallTileDepths */
int CompareSmallTileDepths(SortedTileFirst *firstTile, SortedTileSecond *secondTile)
{
    u32 second;
    u32 first;

    if (firstTile->depthLow != 128 || firstTile->depthHigh != 128) {
        first = firstTile->depthLow + firstTile->depthHigh * 256;
    } else {
        first = 0;
    }
    if (secondTile->depthLow != 128 || secondTile->depthHigh != 128) {
        second = secondTile->depthLow + secondTile->depthHigh * 256;
    } else {
        second = 0;
    }
    return first > second;
}

/* WHAT IT DOES: Fills a rectangle on the back surface with the colour number 255, a pure blue
 *      on a screen of 16 bits.
 * HOW: A rectangle that reaches past 630 across or 460 down is refused.
 * Entry: the place, the width and the height; the last value is not used.
 * Exit: 1 when it was filled, else 0. */
/* @implements 0x0062FFA2 ff7 FillFieldRectangle */
int FillFieldRectangle(u16 x, u16 y, u16 width, u16 height, int unusedColour)
{
    int resultKept;
    int fillRequest[20];
    int fillColour;
    int notUsed[4];
    int area[4];

    if (x < 0 || (y < 0 || (x + width > 630 || y + height > 460))) {
        return 0;
    }
    fillRequest[0] = 100;
    fillColour = 255;
    SetRect((int)area, x, y, x + width, y + height);
    resultKept = ((Com5_5 *)fieldBackSurface)->m5((int)area, 0, 0, 0x400, (int)fillRequest);
    if (resultKept) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Fills the area of the first text window that is open. Nothing is known to call
 *      it.
 * HOW: Takes the first of the four windows in state 2 or 6 and doubles its place and size.
 * Entry: nothing.
 * Exit: windowAreaFilled is 1 when there was one, else 0. */
/* @implements 0x0063008B ff7 FillOpenFieldWindow */
void FillOpenFieldWindow(void)
{
    u16 oneWindow;
    int found;

    found = 0;
    for (oneWindow = 0; oneWindow < 4 & !found; oneWindow++) {
        if (fieldWindows[oneWindow].state == 2 || fieldWindows[oneWindow].state == 6) {
            found = 1;
            FillFieldRectangle(fieldWindows[oneWindow].x * 2, fieldWindows[oneWindow].y * 2, fieldWindows[oneWindow].width * 2, fieldWindows[oneWindow].height * 2, 0);
            windowAreaFilled = 1;
        }
    }
    if (!found) {
        windowAreaFilled = 0;
    }
}

/* WHAT IT DOES: Reads an extra image with its own palettes. Nothing is known to call it.
 * HOW: Takes the mark, the flags, the block of palettes and one image, and hands the palettes
 *      to SetExtraPalettes.
 * Entry: the image file.
 * Exit: 1, or 0 when the palettes could not be taken over. */
/* @implements 0x0063018A ff7 LoadExtraFieldImage */
int LoadExtraFieldImage(int *imageData)
{
    int *source;

    source = imageData;
    extraImageMark = *source;
    source++;
    extraImageFlags = *source;
    source++;
    extraPaletteBlockSize = *source;
    source++;
    extraPaletteX = *source & 0xffff;
    extraPaletteY = (u32)(*source & ~0xffff) >> 16;
    source++;
    extraImageColours = *source & 0xffff;
    extraImagePaletteCount = (u32)(*source & ~0xffff) >> 16;
    source++;
    extraImagePalettes = source;
    source = (int *)((int)source + (extraPaletteBlockSize >> 2) * 4 + (-12));
    extraImageSize = *source;
    source++;
    extraImageX = *source & 0xffff;
    extraImageY = (u32)(*source & ~0xffff) >> 16;
    source++;
    extraImageWidth = (u16)(*source & 0xffff) * 2;
    extraImageHeight = (u32)(*source & ~0xffff) >> 16;
    source++;
    extraImagePixels = source;
    if (!SetExtraPalettes(extraImageColours, extraImagePaletteCount, (u16 *)extraImagePalettes, GetFieldPaletteKind(extraImageColours, extraImagePaletteCount))) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Makes the sprite of the pointing hand from its picture file in the folder of
 *      the fields.
 * HOW: Sets the folder and the flag for it in the options and makes a sprite of one picture.
 * Entry: the graphics record, the options for loading, which are changed.
 * Exit: pointerQuad is the sprite. */
/* @implements 0x00630310 ff7 LoadPointerSprite */
void LoadPointerSprite(GraphicsState *graphicsState, GraphicsLoadOptions *loadOptions)
{
    loadOptions->path = fieldFolder;
    loadOptions->flags |= 0x10;
    pointerQuad = (int)CreateSprite(1, 12, loadOptions, pointerTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
}

/* WHAT IT DOES: Draws a picture of 32 by 32 pixels on the back surface. Nothing is known to
 *      call it or to make the picture.
 * HOW: Copies it from fieldIconSurface with its see-through colour; does nothing when there is
 *      no such surface.
 * Entry: the place across and down.
 * Exit: nothing. */
/* @implements 0x00630350 ff7 DrawFieldIcon */
void DrawFieldIcon(s16 x, s16 y)
{
    int targetArea[4];
    int theSourceArea[4];

    if (!fieldIconSurface) {
    } else {
        SetRect((int)theSourceArea, 0, 0, 32, 32);
        SetRect((int)targetArea, x, y, x + 32, y + 32);
        BlitFieldSurfaceFast(fieldBackSurface, fieldIconSurface, (int)theSourceArea, (GraphicsPaletteOrRect *)targetArea, 1);
    }
}

/* WHAT IT DOES: Tells whether a tile of the background lies away from every model that is
 *      drawn.
 * HOW: Compares the tile's place with the place of each drawn model on the screen. The reach
 *      around a model is smaller when it is deeper than 350.
 * Entry: the tile's place across and down.
 * Exit: 1 when no model is near, else 0. */
/* @implements 0x006303BA ff7 IsTileAwayFromModels */
int IsTileAwayFromModels(s16 x, s16 y)
{
    s16 screenYHeld;
    s16 screenX;
    u16 theModel;
    u16 curReachUp;
    u16 reachDownHere;
    u16 reachLeft;
    u16 thisReachRight;
    int myIsNear;

    theModel = 0;
    myIsNear = 0;
    screenX = x + 160 - layer2ViewX;
    screenYHeld = y + 120 - layer2ViewY;
    for (theModel = 0; theModel < drawnModelCount && !myIsNear; theModel++) {
        if (drawnModels[theModel].depth > 350) {
            thisReachRight = 25;
            reachLeft = 25;
            reachDownHere = 70;
            curReachUp = 20;
        } else {
            thisReachRight = 40;
            reachLeft = 40;
            reachDownHere = 100;
            curReachUp = 30;
        }
        if (drawnModels[theModel].screenX < screenX + thisReachRight && (drawnModels[theModel].screenX > screenX - reachLeft && (drawnModels[theModel].screenY < screenYHeld + reachDownHere && drawnModels[theModel].screenY > screenYHeld - curReachUp))) {
            myIsNear = 1;
        }
    }
    return !myIsNear;
}
