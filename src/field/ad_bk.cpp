#include "game.h"

/* WHAT IT DOES: Sets the four layers of the background to empty.
 * HOW: Clears sizes, counts and marks of every layer and frees tiles that are left. Nothing is
 *      known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642600 ff7 ResetFieldLayers */
void ResetFieldLayers(void)
{
    layer1Width = 0;
    layer1Height = 0;
    layer1PixelKind = 4;
    layer1Palette = 0;
    layer1Loaded = 0;
    layer1TileCount = 0;
    layer1Loaded = 0;
    if (layer1Tiles) {
        FreeMemory((int)layer1Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 58);
        layer1Tiles = 0;
    }
    layer2Width = 0;
    layer2Height = 0;
    layer2TileCount = 0;
    layer2Loaded = 0;
    if (layer2Tiles) {
        FreeMemory((int)layer2Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 68);
        layer2Tiles = 0;
    }
    layer4Width = 0;
    layer4Height = 0;
    layer4TileCount = 0;
    layer4HeadWord = 0;
    layer4Loaded = 0;
    layer4Drawn = 0;
    if (layer4Tiles) {
        FreeMemory((int)layer4Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 79);
        layer4Tiles = 0;
    }
    layer3Width = 0;
    layer3Height = 0;
    layer3TileCount = 0;
    layer3HeadWord = 1;
    layer3Loaded = 0;
    layer3Drawn = 0;
    if (layer3Tiles) {
        FreeMemory((int)layer3Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 92);
        layer3Tiles = 0;
    }
}

/* WHAT IT DOES: Gives back the second layer of the background.
 * HOW: Does nothing when the layer is not loaded. Frees the list by depth, clears the marks of
 *      every tile and frees the tiles.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064277D ff7 FreeFieldLayer2 */
void FreeFieldLayer2(void)
{
    u16 tile;

    if (!layer2Loaded) {
    } else {
        if (layer2DepthOrder) {
            FreeMemory((int)layer2DepthOrder, "C:\\FF7\\field\\src\\ad_bk.cpp", 106);
            layer2DepthOrder = 0;
        }
        if (layer2Tiles) {
            for (tile = 0; tile < layer2TileCount; tile++) {
                *(int *)((char *)layer2Tiles + tile * 4188 + 0x103c) = 0;
                *(s16 *)((char *)layer2Tiles + tile * 4188 + 0x1038) = 0;
                *(int *)((char *)layer2Tiles + tile * 4188 + 0x1040) = 0;
            }
            FreeMemory((int)layer2Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 117);
            layer2Tiles = 0;
        }
        layer2Width = 0;
        layer2Height = 0;
        layer2Loaded = 0;
    }
}

/* WHAT IT DOES: Gives back all four layers of the background and the texture pages.
 * HOW: Frees the tiles of each layer after clearing the marks of layers 3 and 4, then the pages
 *      and the lists of the drawing order. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064288C ff7 FreeFieldLayersAndPages */
void FreeFieldLayersAndPages(void)
{
    u16 tile;

    if (layer1Tiles) {
        FreeMemory((int)layer1Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 134);
        layer1Tiles = 0;
    }
    layer1Surface = 0;
    layer1Loaded = 0;
    FreeFieldLayer2();
    if (layer4Loaded) {
        layer4Loaded = 0;
        if (layer4Tiles) {
            for (tile = 0; tile < layer4TileCount; tile++) {
                layer4Tiles[tile].blends = 0;
                layer4Tiles[tile].mixedPixelCount = 0;
                layer4Tiles[tile].drawn = 0;
            }
            FreeMemory((int)layer4Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 153);
            layer4Tiles = 0;
        }
    }
    if (layer3Loaded) {
        layer3Loaded = 0;
        if (layer3Tiles) {
            for (tile = 0; tile < layer3TileCount; tile++) {
                layer3Tiles[tile].blends = 0;
                layer3Tiles[tile].mixedPixelCount = 0;
                layer3Tiles[tile].drawn = 0;
            }
            FreeMemory((int)layer3Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 170);
            layer3Tiles = 0;
        }
    }
    FreeTilePages();
    FreeTileOrderLists();
}

/* WHAT IT DOES: Gives back all four layers of the background and the textures made from its
 *      pages.
 * HOW: Frees the tiles of each layer after clearing the marks of layers 3 and 4, then the
 *      textures and the lists of the drawing order.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642A80 ff7 FreeFieldBackground */
void FreeFieldBackground(void)
{
    u16 tile;

    if (layer1Tiles) {
        FreeMemory((int)layer1Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 186);
        layer1Tiles = 0;
    }
    layer1Surface = 0;
    layer1Loaded = 0;
    FreeFieldLayer2();
    if (layer4Loaded) {
        layer4Loaded = 0;
        if (layer4Tiles) {
            for (tile = 0; tile < layer4TileCount; tile++) {
                layer4Tiles[tile].blends = 0;
                layer4Tiles[tile].mixedPixelCount = 0;
                layer4Tiles[tile].drawn = 0;
            }
            FreeMemory((int)layer4Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 205);
            layer4Tiles = 0;
        }
    }
    if (layer3Loaded) {
        layer3Loaded = 0;
        if (layer3Tiles) {
            for (tile = 0; tile < layer3TileCount; tile++) {
                layer3Tiles[tile].blends = 0;
                layer3Tiles[tile].mixedPixelCount = 0;
                layer3Tiles[tile].drawn = 0;
            }
            FreeMemory((int)layer3Tiles, "C:\\FF7\\field\\src\\ad_bk.cpp", 222);
            layer3Tiles = 0;
        }
    }
    FreeTilePageTextures();
    FreeTileOrderLists();
}

/* WHAT IT DOES: Makes the list of the second layer's tiles in the order of their depth.
 * HOW: Writes the number and the layer depth of every tile into the list and sorts it, the
 *      farthest first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642C74 ff7 SortLayer2ByDepth */
void SortLayer2ByDepth(void)
{
    u16 index;

    for (index = 0; index < layer2TileCount; index++) {
        layer2DepthOrder[index].tile = index;
        layer2DepthOrder[index].depth = *(s16 *)((char *)layer2Tiles + index * 4188 + 50);
    }
    qsort((int)layer2DepthOrder, layer2TileCount, 4, (int)CompareTileDepths);
}

/* WHAT IT DOES: Tells which of two tiles comes first in the list by depth.
 * HOW: The larger depth comes first.
 * Entry: two entries of the list.
 * Exit: -1, 0 or 1, as the sorting asks for it. */
/* @implements 0x00642D0D ff7 CompareTileDepths */
int CompareTileDepths(TileDepthEntryFirst *first, TileDepthEntrySecond *second)
{
    if (first->depth > second->depth) {
        return -1;
    }
    if (first->depth == second->depth) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty but for a local that is never used. It is called when the field is
 *      left for the main mode.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642D4C ff7 FieldBackgroundStub */
void FieldBackgroundStub(void)
{
    int unused;
}

/* WHAT IT DOES: Gives the value between two values after a number of even steps.
 * HOW: Multiplies the distance by the step and divides by the number of steps. For a distance
 *      of 0x80000 or more it divides first, so that the product stays inside 32 bits.
 * Entry: the first value, the last value, the number of steps and the step.
 * Exit: the value at that step. */
/* @implements 0x00642D54 ff7 InterpolateLinear */
int InterpolateLinear(int from, int to, int steps, int step)
{
    int distance;

    distance = to - from;
    if (distance > -0x80000 && distance < 0x80000) {
        from += distance * step / steps;
    } else {
        from += distance / steps * step;
    }
    return from;
}

/* WHAT IT DOES: Gives the value between two values with a slow start and a slow end.
 * HOW: Turns the step into half a turn of the cosine, from 128 to 256 of 256 units, and takes
 *      the part of the distance that belongs to it.
 * Entry: the first value, the last value, the number of steps and the step.
 * Exit: the value at that step. */
/* @implements 0x00642DA2 ff7 InterpolateSmooth */
int InterpolateSmooth(int from, int to, int steps, int step)
{
    u8 angle;
    int distance;

    angle = (step << 12) / steps / 32 + 128;
    distance = to - from;
    from += (FieldCosine(angle) + 0x1000) * distance / 0x2000;
    return from;
}

/* WHAT IT DOES: Turns a point of the field into a place on the screen and gives its depth.
 * HOW: Loads the field's camera, sets the middle of the projection to the field's origin,
 *      projects the point and sets the middle back.
 * Entry: the point in the field and the room for the place on the screen.
 * Exit: the depth; the place on the screen is stored. */
/* @implements 0x00642DFF ff7 ProjectFieldPoint */
int ProjectFieldPoint(EffectScratchVector *point, EffectScratchVector *screenPlace)
{
    int flagWord;
    int depth;
    int fadeValue;

    PsxSetRotMatrix((PsxTurnMatrix *)&fieldCamera[0].x);
    PsxSetTransMatrix((PsxMatrixNode *)&fieldCamera[0].x);
    PsxSetGeomOffset(fieldOriginX, fieldOriginY);
    depth = PsxRotTransPers(point, screenPlace, &fadeValue, &flagWord);
    PsxSetGeomOffset(projectionCentreX, projectionCentreY);
    return depth;
}

/* WHAT IT DOES: Moves the shaking of the screen in one direction on by one frame.
 * HOW: While it is on, the screen swings from one side to the other: each swing goes to a
 *      random part of the full size, on the other side than the one before, and moves there
 *      with a slow start and end. When it is switched off, one last swing leads back to the
 *      middle, and then the shift is 0.
 * Entry: the state of the shaking.
 * Exit: the state is changed; its shift says how far the screen is moved. */
/* @implements 0x00642E6B ff7 UpdateFieldShake */
void UpdateFieldShake(ShakeState *shake)
{
    if (shake->shakeOn == 1) {
        if (!shake->swinging) {
            shake->swingStep = 0;
            shake->swingFrom = 0;
            shake->swingTo = (s16)(fieldRandomTable[shake->randomPlace] * shake->size) / 256;
            shake->randomPlace++;
            shake->swinging = 1;
        } else if (shake->swingSteps < shake->swingStep) {
            shake->swingStep = 0;
            shake->swingFrom = shake->swingTo;
            if (shake->swingFrom < 0) {
                shake->swingTo = (s16)(fieldRandomTable[shake->randomPlace] * shake->size) / 256;
            } else {
                shake->swingTo = -(s16)(fieldRandomTable[shake->randomPlace] * shake->size) / 256;
            }
            shake->randomPlace++;
        } else {
            shake->swingStep++;
            shake->shift = InterpolateSmooth(shake->swingFrom, shake->swingTo, shake->swingSteps, shake->swingStep);
        }
    } else if (shake->swinging == 1) {
        if (shake->swingSteps < shake->swingStep) {
            shake->swingStep = 0;
            shake->swingFrom = shake->swingTo;
            shake->swingTo = 0;
            shake->randomPlace++;
            shake->swinging = 0;
        } else {
            shake->swingStep++;
            shake->shift = InterpolateSmooth(shake->swingFrom, shake->swingTo, shake->swingSteps, shake->swingStep);
        }
    } else if (shake->swingSteps == shake->swingStep) {
        shake->shift = 0;
    } else {
        shake->swingStep++;
        shake->shift = InterpolateSmooth(shake->swingFrom, shake->swingTo, shake->swingSteps, shake->swingStep);
    }
}

/* WHAT IT DOES: Begins a movement of the view that a script has asked for.
 * HOW: Works only when the scroll is new (state 0). Mode 0 gives the view back to the player, 1
 *      follows a model, 2 and 3 move to a model evenly or smoothly, 4 jumps to a point, 5 and 6
 *      move to a point evenly or smoothly. For the movements it keeps the number of frames, the
 *      present place and the goal. State 1 means under way, 2 done.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006430CC ff7 StartFieldScroll */
void StartFieldScroll(void)
{
    GraphicsState *graphicsState;

    graphicsState = GetGraphicsState();
    if (!fieldScrollState) {
        switch (fieldScrollMode) {
        case 0:
            scriptScrolls = 0;
            fieldScrollX = 0;
            fieldScrollY = 0;
            fieldScrollState = 2;
            break;
        case 1:
            scriptScrolls = 1;
            fieldScrollState = 1;
            break;
        case 2:
            scriptScrolls = 1;
            scrollSteps = fieldScrollFrames;
            scrollStep = 0;
            scrollFromX = fieldScrollX;
            scrollFromY = fieldScrollY;
            fieldScrollState = 1;
            break;
        case 3:
            scriptScrolls = 1;
            scrollSteps = fieldScrollFrames;
            scrollStep = 0;
            scrollFromX = fieldScrollX;
            scrollFromY = fieldScrollY;
            fieldScrollState = 1;
            break;
        case 4:
            scriptScrolls = 1;
            fieldScrollX = fieldScrollGoalX;
            fieldScrollY = fieldScrollGoalY;
            fieldScrollState = 2;
            break;
        case 5:
            scriptScrolls = 1;
            scrollSteps = fieldScrollFrames;
            scrollStep = 0;
            scrollFromX = fieldScrollX;
            scrollFromY = fieldScrollY;
            scrollToX = fieldScrollGoalX;
            scrollToY = fieldScrollGoalY;
            fieldScrollState = 1;
            break;
        case 6:
            scriptScrolls = 1;
            scrollSteps = fieldScrollFrames;
            scrollStep = 0;
            scrollFromX = fieldScrollX;
            scrollFromY = fieldScrollY;
            scrollToX = fieldScrollGoalX;
            scrollToY = fieldScrollGoalY;
            fieldScrollState = 1;
        }
    }
}

/* WHAT IT DOES: Holds the view on a slanting line in fields whose picture runs from corner to
 *      corner.
 * HOW: Kind 1 is the line from the upper left to the lower right limit of the view, kind 2 the
 *      line from the lower left to the upper right. The point is moved to the nearest place on
 *      the line. Kind 2 has a slip: one factor of the squared length takes 120 off the upper
 *      limit in place of adding it.
 * Entry: the trigger section with the limits of the camera, and the point the view looks at.
 * Exit: the point is changed. */
/* @implements 0x006432D8 ff7 KeepViewOnDiagonal */
void KeepViewOnDiagonal(FieldSection *triggers, EffectScratchVector *viewPoint)
{
    int lineX;
    int lengthSquared;
    int product;
    int runY;

    if (triggers->diagonalKind == 1) {
        product = -((triggers->cameraLeft + 160 - viewPoint->x) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) + (triggers->cameraTop + 120 - viewPoint->y) * (triggers->cameraBottom - 120 - (triggers->cameraTop + 120)));
        lengthSquared = (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) + (triggers->cameraBottom - 120 - (triggers->cameraTop + 120)) * (triggers->cameraBottom - 120 - (triggers->cameraTop + 120)) >> 8;
        lineX = triggers->cameraRight - 160 - (triggers->cameraLeft + 160);
        runY = triggers->cameraBottom - 120 - (triggers->cameraTop + 120);
        viewPoint->x = (product * lineX / lengthSquared >> 8) + triggers->cameraLeft + 160;
        viewPoint->y = (product * runY / lengthSquared >> 8) + triggers->cameraTop + 120;
    }
    if (triggers->diagonalKind == 2) {
        product = -((triggers->cameraLeft + 160 - viewPoint->x) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) + (triggers->cameraBottom - 120 - viewPoint->y) * (triggers->cameraTop + 120 - (triggers->cameraBottom - 120)));
        lengthSquared = (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) + (triggers->cameraTop - 120 - (triggers->cameraBottom - 120)) * (triggers->cameraTop + 120 - (triggers->cameraBottom - 120)) >> 8;
        lineX = triggers->cameraRight - 160 - (triggers->cameraLeft + 160);
        runY = triggers->cameraTop + 120 - (triggers->cameraBottom - 120);
        viewPoint->x = (product * lineX / lengthSquared >> 8) + triggers->cameraLeft + 160;
        viewPoint->y = (product * runY / lengthSquared >> 8) + triggers->cameraBottom + (-120);
    }
}

/* WHAT IT DOES: Holds the point the view looks at so far inside the picture that no edge comes
 *      into sight.
 * HOW: Keeps 160 from the left and right limit of the camera and 120 from the upper and lower
 *      one.
 * Entry: the point.
 * Exit: the point is changed. */
/* @implements 0x006435A6 ff7 KeepViewInsideField */
void KeepViewInsideField(EffectScratchVector *viewPoint)
{
    if (viewPoint->x > fieldTriggers->cameraRight - 160) {
        viewPoint->x = fieldTriggers->cameraRight - 160;
    }
    if (viewPoint->x < fieldTriggers->cameraLeft + 160) {
        viewPoint->x = fieldTriggers->cameraLeft + 160;
    }
    if (viewPoint->y > fieldTriggers->cameraBottom - 120) {
        viewPoint->y = fieldTriggers->cameraBottom - 120;
    }
    if (viewPoint->y < fieldTriggers->cameraTop + 120) {
        viewPoint->y = fieldTriggers->cameraTop + 120;
    }
}

/* WHAT IT DOES: Sets the scroll counters of the moving layers to 0.
 * HOW: Clears the four counters, two for each of the layers 3 and 4.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064365F ff7 ResetLayerScrollSteps */
void ResetLayerScrollSteps(void)
{
    layer3ScrollStepX = 0;
    layer3ScrollStepY = 0;
    layer4ScrollStepX = 0;
    layer4ScrollStepY = 0;
}

/* WHAT IT DOES: Moves the layers 3 and 4 on by their speed and starts again at the edge of the
 *      picture.
 * HOW: Adds the counter times the speed to each place, counts on, and sets the counter to 0
 *      when the place meets a limit. Nothing is known to call it.
 * Entry: the places of layer 3 across and down and of layer 4 across and down.
 * Exit: the four places and their counters are changed. */
/* @implements 0x00643688 ff7 ScrollLayersInsideField */
void ScrollLayersInsideField(s16 *layer3X, s16 *layer3Y, s16 *layer4X, s16 *layer4Y)
{
    if (layer3ScrollSpeedX) {
        *layer3X += layer3ScrollStepX * layer3ScrollSpeedX;
        layer3ScrollStepX++;
        if (*layer3X < 160) {
            *layer3X = 160;
            layer3ScrollStepX = 0;
        }
        if (*layer3X > fieldTriggers->cameraRight - fieldTriggers->cameraLeft - 160) {
            *layer3X = fieldTriggers->cameraRight - fieldTriggers->cameraLeft - 160;
            layer3ScrollStepX = 0;
        }
    }
    if (layer3ScrollSpeedY) {
        *layer3Y += layer3ScrollStepY * layer3ScrollSpeedY;
        layer3ScrollStepY++;
        if (*layer3Y < 120) {
            *layer3Y = 120;
            layer3ScrollStepY = 0;
        }
        if (*layer3Y > fieldTriggers->cameraBottom - fieldTriggers->cameraTop - 120) {
            *layer3Y = fieldTriggers->cameraBottom - fieldTriggers->cameraTop - 120;
            layer3ScrollStepY = 0;
        }
    }
    if (layer4ScrollSpeedX) {
        *layer4X += layer4ScrollStepX * layer4ScrollSpeedX;
        layer4ScrollStepX++;
        if (*layer4X < 160) {
            *layer4X = 160;
            layer4ScrollStepX = 0;
        }
        if (*layer4X > fieldTriggers->cameraRight - fieldTriggers->cameraLeft - 160) {
            *layer4X = fieldTriggers->cameraRight - fieldTriggers->cameraLeft - 160;
            layer4ScrollStepX = 0;
        }
    }
    if (layer4ScrollSpeedY) {
        *layer4Y += layer4ScrollStepY * layer4ScrollSpeedY;
        layer4ScrollStepY++;
        if (*layer4Y < 120) {
            *layer4Y = 120;
            layer4ScrollStepY = 0;
        }
        if (*layer4Y > fieldTriggers->cameraBottom - fieldTriggers->cameraTop - 120) {
            *layer4Y = fieldTriggers->cameraBottom - fieldTriggers->cameraTop - 120;
            layer4ScrollStepY = 0;
        }
    }
}

/* WHAT IT DOES: Gives the place on the screen of the model that a scripted scroll follows.
 * HOW: Takes the model's place, adds the height the view looks at, projects it and takes off
 *      the field's origin.
 * Entry: the room for the place.
 * Exit: the place is stored. */
/* @implements 0x00643936 ff7 ProjectFollowedModel */
void ProjectFollowedModel(EffectScratchVector *screenPlace)
{
    s16 modelPlace[2];
    s16 modelHeight;

    modelPlace[0] = fieldModelStates[fieldScrollModel].x >> 12;
    modelPlace[1] = fieldModelStates[fieldScrollModel].y >> 12;
    modelHeight = (s16)(fieldModelStates[fieldScrollModel].z >> 12) + cameraFocusHeight;
    ProjectFieldPoint((EffectScratchVector *)modelPlace, screenPlace);
    screenPlace->x -= fieldOriginX;
    screenPlace->y -= fieldOriginY;
}

/* WHAT IT DOES: Moves the view on by one frame along the scripted scroll.
 * HOW: Works only while a scroll is under way (state 1). The view is stored with its sign
 *      turned. Following a model never ends by itself; the other movements end at their last
 *      frame and set the state to 2.
 * Entry: nothing.
 * Exit: the place of the view is changed. */
/* @implements 0x006439D2 ff7 UpdateFieldScroll */
void UpdateFieldScroll(void)
{
    s16 viewPoint[4];

    if (fieldScrollState == 1) {
        switch (fieldScrollMode) {
        case 0:
            break;
        case 1:
            ProjectFollowedModel((EffectScratchVector *)viewPoint);
            KeepViewInsideField((EffectScratchVector *)viewPoint);
            fieldScrollX = -viewPoint[0];
            fieldScrollY = -viewPoint[1];
            break;
        case 2:
            ProjectFollowedModel((EffectScratchVector *)viewPoint);
            KeepViewInsideField((EffectScratchVector *)viewPoint);
            if (!scrollSteps) {
                fieldScrollState = 2;
                break;
            }
            fieldScrollX = InterpolateLinear(scrollFromX, -viewPoint[0], scrollSteps, scrollStep);
            fieldScrollY = InterpolateLinear(scrollFromY, -viewPoint[1], scrollSteps, scrollStep);
            if (scrollSteps == scrollStep) {
                fieldScrollState = 2;
                break;
            }
            scrollStep++;
            break;
        case 3:
            ProjectFollowedModel((EffectScratchVector *)viewPoint);
            KeepViewInsideField((EffectScratchVector *)viewPoint);
            if (!scrollSteps) {
                fieldScrollState = 2;
                break;
            }
            fieldScrollX = InterpolateSmooth(scrollFromX, -viewPoint[0], scrollSteps, scrollStep);
            fieldScrollY = InterpolateSmooth(scrollFromY, -viewPoint[1], scrollSteps, scrollStep);
            if (scrollSteps == scrollStep) {
                fieldScrollState = 2;
                break;
            }
            scrollStep++;
            break;
        case 5:
            if (!scrollSteps) {
                fieldScrollState = 2;
                break;
            }
            fieldScrollX = InterpolateLinear(scrollFromX, scrollToX, scrollSteps, scrollStep);
            fieldScrollY = InterpolateLinear(scrollFromY, scrollToY, scrollSteps, scrollStep);
            if (scrollSteps == scrollStep) {
                fieldScrollState = 2;
                break;
            }
            scrollStep++;
            break;
        case 6:
            if (!scrollSteps) {
                fieldScrollState = 2;
            } else {
                fieldScrollX = InterpolateSmooth(scrollFromX, scrollToX, scrollSteps, scrollStep);
                fieldScrollY = InterpolateSmooth(scrollFromY, scrollToY, scrollSteps, scrollStep);
                if (scrollSteps == scrollStep) {
                    fieldScrollState = 2;
                } else {
                    scrollStep++;
                }
            }
        }
    }
}

/* WHAT IT DOES: Works out where each layer and the camera stand from the scroll values, and
 *      where the pointing hand goes.
 * HOW: Lets the layers 3 and 4 drift by their speed and wraps them at their size. When no
 *      script moves the view, it follows the player: the height it looks at may still be
 *      changing, and the point is kept inside the picture and on the slanting line if there is
 *      one. Layers 3 and 4 move by a part of the view's movement, in 256ths. The shaking of the
 *      screen is added to all. While a movie brings its own camera only the shift of the screen
 *      is worked out.
 * Entry: nothing.
 * Exit: the screen shift, the places of the layers 2 to 4 and the place of the hand are set. */
/* @implements 0x00643D25 ff7 PlaceFieldLayers */
void PlaceFieldLayers(void)
{
    s16 viewPoint[8];
    s16 curHeadPlace[2];
    s16 headHeight;
    s16 headPoint[4];
    s16 playerPlace[2];
    s16 ownPlayerHeight;
    s16 layer4Down;
    s16 thisLayer4Across;
    s16 curLayer3Down;
    s16 across3;

    fieldTriggers->shiftX += layer3ScrollSpeedX;
    fieldTriggers->shiftY += layer3ScrollSpeedY;
    fieldTriggers->shiftX = fieldTriggers->shiftX % (fieldTriggers->layer3Width * 16);
    fieldTriggers->shiftY = fieldTriggers->shiftY % (fieldTriggers->layer3Height * 16);
    fieldTriggers->driftOrDistance += layer4ScrollSpeedX;
    fieldTriggers->layer4DriftY += layer4ScrollSpeedY;
    fieldTriggers->driftOrDistance = fieldTriggers->driftOrDistance % (fieldTriggers->layer4Width * 16);
    fieldTriggers->layer4DriftY = fieldTriggers->layer4DriftY % (fieldTriggers->layer4Height * 16);
    PsxSetGeomScreen(activeCamera->driftOrDistance);
    if (!moviePlaying || backgroundMovie) {
        if (!scriptScrolls) {
            switch (focusHeightMode) {
            case 0:
                break;
            case 1:
                cameraFocusHeight = (u8)(InterpolateLinear(focusHeightFrom, focusHeightTo, focusHeightSteps, focusHeightStep) & 0xff);
                if (focusHeightStep == focusHeightSteps) {
                    focusHeightMode = 3;
                } else {
                    focusHeightStep++;
                }
                break;
            case 2:
                cameraFocusHeight = (u8)(InterpolateSmooth(focusHeightFrom, focusHeightTo, focusHeightSteps, focusHeightStep) & 0xff);
                if (focusHeightStep == focusHeightSteps) {
                    focusHeightMode = 3;
                } else {
                    focusHeightStep++;
                }
            }
            playerPlace[0] = fieldModelStates[playerModelSlot].x >> 12;
            playerPlace[1] = fieldModelStates[playerModelSlot].y >> 12;
            ownPlayerHeight = (s16)(fieldModelStates[playerModelSlot].z >> 12) + cameraFocusHeight;
            playerViewDepth = ProjectFieldPoint((EffectScratchVector *)playerPlace, (EffectScratchVector *)viewPoint);
            viewPoint[0] -= fieldOriginX;
            viewPoint[1] -= fieldOriginY;
            KeepViewInsideField((EffectScratchVector *)viewPoint);
            KeepViewOnDiagonal(fieldTriggers, (EffectScratchVector *)viewPoint);
            fieldScrollX = -viewPoint[0];
            fieldScrollY = -viewPoint[1];
            across3 = (s16)(viewPoint[0] * fieldTriggers->layer3PartX >> 8) + (fieldTriggers->shiftX >> 4);
            curLayer3Down = (s16)(viewPoint[1] * fieldTriggers->layer3PartY >> 8) + (fieldTriggers->shiftY >> 4);
            across3 = across3 % fieldTriggers->layer3Width;
            curLayer3Down = curLayer3Down % fieldTriggers->layer3Height;
            thisLayer4Across = (s16)(viewPoint[0] * fieldTriggers->layer4PartX >> 8) + (fieldTriggers->driftOrDistance >> 4);
            layer4Down = (s16)(viewPoint[1] * fieldTriggers->layer4PartY >> 8) + (fieldTriggers->layer4DriftY >> 4);
            thisLayer4Across = thisLayer4Across % fieldTriggers->layer4Width;
            layer4Down = layer4Down % fieldTriggers->layer4Height;
            screenShiftX = (s16)(screenCentreX - viewPoint[0] + screenShakeX) - 160;
            screenShiftY = (s16)(screenCentreY - viewPoint[1] + screenShakeY) - 120;
            layer2ViewX = 320 - screenCentreX + viewPoint[0] - screenShakeX;
            layer2ViewY = 232 - screenCentreY + viewPoint[1] - screenShakeY;
            layer3ViewX = 320 - screenCentreX + across3 - screenShakeX;
            layer3ViewY = 232 - screenCentreY + curLayer3Down - screenShakeY;
            layer4ViewX = 320 - screenCentreX + thisLayer4Across - screenShakeX;
            layer4ViewY = 232 - screenCentreY + layer4Down - screenShakeY;
            curHeadPlace[0] = (s16)(fieldModelStates[playerModelSlot].x >> 12) + fieldModelStates[playerModelSlot].offsetX;
            curHeadPlace[1] = (s16)(fieldModelStates[playerModelSlot].y >> 12) + fieldModelStates[playerModelSlot].offsetY;
            headHeight = (s16)(fieldModelStates[playerModelSlot].z >> 12) + fieldModelStates[playerModelSlot].offsetZ + (s16)(fieldScale * 128 >> 9);
            ProjectFieldPoint((EffectScratchVector *)curHeadPlace, (EffectScratchVector *)headPoint);
            pointerScreenX = headPoint[0] * fieldPixelScale + fieldHalfWidth + screenShiftX * fieldPixelScale;
            pointerScreenY = headPoint[1] * fieldPixelScale + fieldHalfHeight + screenShiftY * fieldPixelScale - fieldPixelScale * 8;
        } else {
            across3 = (s16)(-fieldScrollX * fieldTriggers->layer3PartX >> 8) + (fieldTriggers->shiftX >> 4);
            curLayer3Down = (s16)(-fieldScrollY * fieldTriggers->layer3PartY >> 8) + (fieldTriggers->shiftY >> 4);
            across3 = across3 % fieldTriggers->layer3Width;
            curLayer3Down = curLayer3Down % fieldTriggers->layer3Height;
            thisLayer4Across = (s16)(-fieldScrollX * fieldTriggers->layer4PartX >> 8) + (fieldTriggers->driftOrDistance >> 4);
            layer4Down = (s16)(-fieldScrollY * fieldTriggers->layer4PartY >> 8) + (fieldTriggers->layer4DriftY >> 4);
            thisLayer4Across = thisLayer4Across % fieldTriggers->layer4Width;
            layer4Down = layer4Down % fieldTriggers->layer4Height;
            screenShiftX = (s16)(screenCentreX - activeCamera->shiftX + fieldScrollX + screenShakeX) - 160;
            screenShiftY = (s16)(screenCentreY + activeCamera->shiftY + fieldScrollY + screenShakeY) - 120;
            layer2ViewX = 320 - screenCentreX - fieldScrollX - screenShakeX;
            layer2ViewY = 232 - screenCentreY - fieldScrollY - screenShakeY;
            layer2ViewY += layer2ShiftY;
            layer3ViewX = 320 - screenCentreX + across3 - screenShakeX;
            layer3ViewY = 232 - screenCentreY + curLayer3Down - screenShakeY;
            layer4ViewX = 320 - screenCentreX + thisLayer4Across - screenShakeX;
            layer4ViewY = 232 - screenCentreY + layer4Down - screenShakeY;
            if (*(s8 *)&fieldModelStates[playerModelSlot].visible) {
                curHeadPlace[0] = (s16)(fieldModelStates[playerModelSlot].x >> 12) + fieldModelStates[playerModelSlot].offsetX;
                curHeadPlace[1] = (s16)(fieldModelStates[playerModelSlot].y >> 12) + fieldModelStates[playerModelSlot].offsetY;
                headHeight = (s16)(fieldModelStates[playerModelSlot].z >> 12) + fieldModelStates[playerModelSlot].offsetZ + (s16)(fieldScale * 128 >> 9);
                ProjectFieldPoint((EffectScratchVector *)curHeadPlace, (EffectScratchVector *)headPoint);
                pointerScreenX = headPoint[0] * fieldPixelScale + fieldHalfWidth + screenShiftX * fieldPixelScale;
                pointerScreenY = headPoint[1] * fieldPixelScale + fieldHalfHeight + screenShiftY * fieldPixelScale - fieldPixelScale * 8;
            }
        }
    } else {
        movieViewUsed = 1;
        if (movieCameraOff == 1) {
            screenShiftX = (s16)(screenCentreX + fieldScrollX) - 160;
            screenShiftY = (s16)(screenCentreY + fieldScrollY) - 120;
        } else {
            screenShiftX = (s16)(screenCentreX - activeCamera->shiftX) - 160;
            screenShiftY = (s16)(screenCentreY + activeCamera->shiftY) - 120;
        }
    }
}
