#include "game.h"

/* WHAT IT DOES: Opens a drawing surface for reading and writing.
 * HOW: Calls the routine of the driver in use.
 * Entry: the surface.
 * Exit: what the driver gives back. */
/* @implements 0x00660010 ff7 LockSurface */
int LockSurface(int surface)
{
    DriverTable *driverTable;
    GraphicsState *state;

    state = GetGraphicsState();
    driverTable = GetDriverTable(state);
    return ((int (*)(int))driverTable->lockSurface)(surface);
}

/* WHAT IT DOES: Closes a drawing surface that was opened.
 * HOW: Calls the routine of the driver in use.
 * Entry: the surface.
 * Exit: nothing. */
/* @implements 0x0066003E ff7 UnlockSurface */
void UnlockSurface(int surface)
{
    DriverTable *driverTable;
    GraphicsState *state;

    state = GetGraphicsState();
    driverTable = GetDriverTable(state);
    ((int (*)(int))driverTable->unlockSurface)(surface);
}

/* WHAT IT DOES: Shows the picture that was drawn.
 * HOW: Calls the routine of the driver in use when showing is switched on.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0066006C ff7 FlipScreen */
void FlipScreen(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    if (state->flipOn) {
        ((int (*)(int))driver->flip)((int)state);
    }
}

/* WHAT IT DOES: Gives the ratio of height to width of the view.
 * HOW: The viewport is used when its width is above 0, otherwise the screen size.
 * Entry: the graphics record.
 * Exit: height divided by width, or 1 when neither width is known. */
/* @implements 0x0066009C ff7 GetViewAspect */
float GetViewAspect(GraphicsState *state)
{
    float aspect;

    aspect = 1.0f;
    if (state->viewportWidth > 0) {
        aspect = (float)state->viewportHeight / ((float)state->viewportWidth);
    } else if (state->screenWidth > 0) {
        aspect = (float)state->screenHeight / ((float)state->screenWidth);
    }
    return aspect;
}

/* WHAT IT DOES: Clears everything on the screen.
 * HOW: Calls the routine of the driver in use.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006600F6 ff7 ClearScreen */
void ClearScreen(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int))driver->clearAll)((int)state);
}

/* WHAT IT DOES: Clears chosen parts of the screen.
 * HOW: Calls the routine of the driver in use.
 * Entry: not 0 to clear the picture; not 0 to clear the depths; a third choice the Direct3D
 *        driver does not use; and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066011A ff7 ClearScreenParts */
void ClearScreenParts(int clearPicture, int clearDepth, int thirdChoice, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int, int, int))driver->clear)(clearPicture, clearDepth, thirdChoice, (int)state);
}

/* WHAT IT DOES: Sets the rectangle of the screen that is drawn to.
 * HOW: Keeps the rectangle with its right and bottom edge, calls the routine of the driver in
 *      use and works out the projection for the new size.
 * Entry: x, y, width and height, and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066014A ff7 SetViewport */
void SetViewport(int x, int y, int width, int height, GraphicsState *state)
{
    DriverTable *driver;

    state->viewportX = x;
    state->viewportY = y;
    state->viewportWidth = width;
    state->viewportHeight = height;
    state->viewportRight = x + width + (-1);
    state->viewportBottom = y + height + (-1);
    driver = GetDriverTable(state);
    ((int (*)(int, int, int, int, int))driver->setViewport)(x, y, width, height, (int)state);
    SetProjection(*(int *)((char *)state + 0x99c), state->nearPlane, *(int *)((char *)state + 0x9a4), *(int *)((char *)state + 0x9a8), *(int *)((char *)state + 0x9ac), (float)state->viewportWidth, (float)state->viewportHeight, state);
}

/* WHAT IT DOES: Sets the colour the screen is cleared with.
 * HOW: Keeps the colour in the driver table and calls the routine of the driver in use.
 * Entry: the colour as four floats, blue first, and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066022C ff7 SetBackgroundColour */
void SetBackgroundColour(int colour, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    *(Block16 *)((char *)driver + 40) = *(Block16 *)colour;
    ((int (*)(int, int))driver->setBackground)(colour, (int)state);
}

/* WHAT IT DOES: Makes a polygon set that the driver can draw.
 * HOW: A set gets as many parts as the polygon data has, or one when a render state is given or
 *      there is no data. Its render states are the given one or those of the data. Bit 0 of the
 *      option bits or bit 0x2000000 of the flags gives each part a record for its unlit
 *      vertices, with the places of its points, texture places and colours. The driver then
 *      prepares the set and loads part by part. For each part the blend mode is set unless it
 *      is 4, the depth bit 0x8000 of its state is taken out when depth is not tested, and the
 *      flags are looked at: 0x2000000 makes the vertices for lighting, 0x8000000 smooth
 *      shading, 0x10000000 a part that is drawn later by its depth, 0x20000000 one whose
 *      triangles are sorted one by one, for which memory for the places on the screen is taken.
 * Entry: the matrix set, one render state or 0, the polygon data or 0, the load options and the
 *        graphics record.
 * Exit: the polygon set, or 0 when the driver could not load a part; the set is freed then. */
/* @implements 0x00660273 ff7 PreparePolygonSet */
PolygonSet *PreparePolygonSet(MemoryBlock *matrixSet, RenderStateForm *renderState, PreparedPolygonData *polygonData, GraphicsLoadOptions *options, GraphicsState *state)
{
    GroupPlaces *groupPlaces;
    PreparedPolygonData *points;
    PreparedPart *partVertices;
    PreparedGroup *group;
    DriverTable *driver;
    int part_index;
    int sortingOn;
    int ready;
    PolygonSet *polygonSet;

    sortingOn = 0;
    ready = 0;
    polygonSet = NewPolygonSet();
    if (polygonSet) {
        driver = GetDriverTable(state);
        polygonSet->polygonData = polygonData;
        polygonSet->drawFlags = options->imageFlags;
        InitInstanceList((NewInstanceList *)((int)polygonSet + 20));
        *(int *)((char *)polygonSet + 40) = state->instancePool;
        if (options->frameCounter) {
            *(int *)((char *)polygonSet + 40) = options->frameCounter;
        }
        *(int *)((char *)polygonSet + 28) = options->textureKind;
        if (!renderState && (polygonData && polygonData->groupCount > 0)) {
            *(int *)((char *)polygonSet + 16) = polygonData->groupCount;
            group = polygonData->groups;
        } else {
            polygonSet->partOrUserCount = 1;
            group = 0;
        }
        if (!renderState && (polygonData && polygonData->renderStateCount > 0)) {
            polygonSet->ownStates = (RenderStateForm *)polygonData->renderStates;
        } else {
            polygonSet->ownStates = renderState;
        }
        polygonSet->matrixSet = matrixSet;
        if (options->optionBits & 1 || options->flags & 0x2000000) {
            polygonSet->lockedParts = AllocateClearedMemory(*(int *)((char *)polygonSet + 16), 36, "C:\\lib\\src\\graphics\\g_drv.cpp", 178);
            if (polygonSet->lockedParts) {
                polygonSet->lights = (SceneLights *)options->passedValue;
            }
        }
        polygonSet->stateList = AllocateClearedMemory(*(int *)((char *)polygonSet + 16), 4, "C:\\lib\\src\\graphics\\g_drv.cpp", 186);
        if (((int (*)(int))driver->preparePolygonSet)((int)polygonSet)) {
            sortingOn = 0;
            renderState = polygonSet->ownStates;
            for (part_index = 0; part_index < *(int *)((char *)polygonSet + 16); part_index++) {
                if (renderState) {
                    if (options->blendMode == 4) {
                    } else {
                        SetStateBlendMode(1, options->blendMode, renderState);
                    }
                    if (*(int *)((char *)renderState + 8) & 0x8000) {
                        if (state->useZBuffer) {
                        } else {
                            *(int *)((char *)renderState + 8) &= ~0x8000;
                        }
                    }
                    if (options->flags & 0x10000000) {
                        renderState->sortsByDepth = 1;
                    }
                    if (options->flags & 0x20000000) {
                        renderState->sortsTriangles = 1;
                        sortingOn = 1;
                    }
                }
                if (polygonSet->lockedParts) {
                    partVertices = (PreparedPart *)((int)polygonSet->lockedParts + part_index * 36);
                    points = polygonSet->polygonData;
                    if (points) {
                        if (points->groupCount > 1) {
                            groupPlaces = (GroupPlaces *)((int)points->groups + part_index * 56);
                            partVertices->points = points->points + groupPlaces->firstPoint * 12;
                            if (points->pointExtras) {
                                partVertices->pointExtras = points->pointExtras + groupPlaces->firstPoint * 4;
                            }
                        } else {
                            partVertices->points = points->points;
                            partVertices->pointExtras = points->pointExtras;
                        }
                    }
                    if (group) {
                        partVertices->vertexCount = *(int *)((char *)group + 16);
                    } else if (polygonData) {
                        partVertices->vertexCount = *(int *)((char *)polygonData + 12);
                    }
                    if (group && (polygonData && group->hasTexture)) {
                        partVertices->texture = *(int *)((char *)renderState + 20);
                        partVertices->texturePlaces = (int)polygonData->texturePlaces + *(int *)((char *)group + 44) * 8;
                    }
                    if (options->flags & 0x2000000 && polygonSet->lockedParts) {
                        partVertices->litVertices = MakeLitVertices(group, polygonData);
                    }
                }
                if (options->flags & 0x8000000 && renderState) {
                    renderState->shadeMode = 2;
                }
                if (polygonData) {
                    if (((int (*)(int, int, int, int, int, int, int))driver->loadGroup)(part_index, (int)matrixSet, (int)renderState, (int)group, (int)polygonData, (int)polygonSet, (int)state)) {
                        ready = 1;
                    } else {
                        ready = 0;
                        break;
                    }
                } else {
                    ready = 1;
                }
                if (group) {
                    *(int *)&group += 56;
                }
                if (renderState) {
                    *(int *)&renderState += 100;
                }
            }
            if (sortingOn && polygonData) {
                polygonSet->depthPoints = AllocateClearedMemory(*(int *)((char *)polygonData + 12), 20, "C:\\lib\\src\\graphics\\g_drv.cpp", 346);
            }
        }
    }
    if (!ready) {
        FreePolygonSet(polygonSet);
        polygonSet = 0;
    }
    return polygonSet;
}

/* WHAT IT DOES: Gives one of the matrices to the driver.
 * HOW: Calls the routine of the driver in use.
 * Entry: which matrix it is, the matrix, the matrix set it belongs to and the graphics record.
 * Exit: nothing. */
/* @implements 0x006606B3 ff7 SetTransformMatrix */
void SetTransformMatrix(int matrixKind, int matrix, int matrixSet, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int, int, int))driver->setMatrix)(matrixKind, matrix, matrixSet, (int)state);
}

/* WHAT IT DOES: Lets the driver draw its layer of polygon sets. Nothing calls it.
 * HOW: Calls the routine of the driver in use.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006606E3 ff7 DrawPolygonLayer */
void DrawPolygonLayer(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int))driver->drawLayer)((int)state);
}

/* WHAT IT DOES: Switches a feature of the drawing on or off.
 * HOW: Calls the routine of the driver in use.
 * Entry: the number of the feature, its new value and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066070A ff7 SetRenderFeature */
void SetRenderFeature(int feature, int value, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int, int))driver->setRenderFeature)(feature, value, (int)state);
}

/* WHAT IT DOES: Applies the ready render state for flat shading. Nothing calls it.
 * HOW: Calls the driver with the state that is kept in the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00660736 ff7 UseFlatRenderState */
void UseFlatRenderState(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->usePlainState)(state->featureStates->flatStateBlock, (int)state);
}

/* WHAT IT DOES: Applies the ready render state for smooth shading.
 * HOW: Calls the driver with the state that is kept in the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0066076A ff7 UseSmoothRenderState */
void UseSmoothRenderState(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->usePlainState)(state->featureStates->smoothStateBlock, (int)state);
}

/* WHAT IT DOES: Applies a render state without a texture.
 * HOW: Calls the routine of the driver in use.
 * Entry: the render state and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066079E ff7 UsePlainRenderState */
void UsePlainRenderState(int renderState, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->usePlainState)(renderState, (int)state);
}

/* WHAT IT DOES: Applies a render state together with its texture.
 * HOW: Calls the routine of the driver in use.
 * Entry: the render state and the graphics record.
 * Exit: nothing. */
/* @implements 0x006607C6 ff7 UseTexturedRenderState */
void UseTexturedRenderState(int renderState, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->useTexturedState)(renderState, (int)state);
}

/* WHAT IT DOES: Applies the blending of a render state.
 * HOW: Calls the routine of the driver in use.
 * Entry: the render state and the graphics record.
 * Exit: nothing. */
/* @implements 0x006607EE ff7 UseBlendState */
void UseBlendState(int renderState, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->useBlendState)(renderState, (int)state);
}

/* WHAT IT DOES: Makes a render state ready for the driver.
 * HOW: Calls the routine of the driver in use.
 * Entry: the render state and the graphics record.
 * Exit: nothing. */
/* @implements 0x00660816 ff7 BindRenderState */
void BindRenderState(int renderState, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->bindRenderState)(renderState, (int)state);
}

/* WHAT IT DOES: Draws a polygon set.
 * HOW: Calls the routine of the driver in use.
 * Entry: the polygon set and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066083E ff7 DrawPolygonSet */
void DrawPolygonSet(int polygonSet, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->drawPolygonSet)(polygonSet, (int)state);
}

/* WHAT IT DOES: Draws the parts that were put aside for a later pass.
 * HOW: Each entry of the list keeps the effect it was put aside with. When its set has an
 *      effect, the hook of the effect is called for the matrices of the entry, and the effect
 *      is worked into the vertices before the driver draws the entry.
 * Entry: the list, which may be 0, and the graphics record.
 * Exit: nothing. */
/* @implements 0x00660866 ff7 DrawDeferredList */
void DrawDeferredList(DeferredList *deferredList, GraphicsState *state)
{
    ModelDrawState *theEffect;
    DeferredDrawing *entry;
    DrawnPolygonSet *mesh;
    DriverTable *driver;

    driver = GetDriverTable(state);
    if (deferredList) {
        entry = (DeferredDrawing *)deferredList->first;
        while (entry) {
            mesh = entry->polygonSet;
            if (mesh->effectOn) {
                theEffect = (ModelDrawState *)((int)entry + 92);
                switch (theEffect->drawHookOn) {
                case 0:
                    break;
                case 1:
                    if (entry->hasOwnMatrix) {
                        ((int (*)(int))theEffect->drawHook)((int)entry + 20);
                    }
                    if (entry->hasMatrixAddress) {
                        ((int (*)(int))theEffect->drawHook)(entry->matrixAddress);
                    }
                }
                ApplyVertexEffect(entry->partNumber, mesh, theEffect);
            }
            ((int (*)(int, int))driver->drawDeferred)((int)entry, (int)state);
            entry = (DeferredDrawing *)entry->next;
        }
    }
}

/* WHAT IT DOES: Draws a sprite.
 * HOW: Calls the routine of the driver in use.
 * Entry: the drawing list of the sprite and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066093A ff7 DrawSprite */
void DrawSprite(int drawingList, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->drawSprite)(drawingList, (int)state);
}

/* WHAT IT DOES: Starts one of the passes in which a scene is drawn.
 * HOW: Calls the routine of the driver in use.
 * Entry: the number of the pass and the graphics record.
 * Exit: nothing. */
/* @implements 0x00660965 ff7 StartDrawPass */
void StartDrawPass(int pass, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int, int))driver->startPass)(pass, (int)state);
}

/* WHAT IT DOES: Starts the drawing of a scene.
 * HOW: Calls the routine of the driver in use.
 * Entry: a value handed on to the driver and the graphics record.
 * Exit: what the driver gives back, not 0 when drawing may start. */
/* @implements 0x00660990 ff7 BeginScene */
int BeginScene(int sceneValue, GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    return ((int (*)(int, int))driver->beginScene)(sceneValue, (int)state);
}

/* WHAT IT DOES: Ends the drawing of a scene.
 * HOW: Calls the routine of the driver in use.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006609BB ff7 EndScene */
void EndScene(GraphicsState *state)
{
    DriverTable *driver;

    driver = GetDriverTable(state);
    ((int (*)(int))driver->endScene)((int)state);
}

/* WHAT IT DOES: Writes colours into the palette of a texture.
 * HOW: Calls the routine of the driver in use.
 * Entry: the first of the new colours, how many there are, the colours, the place of the first
 *        one in the palette, and the palette.
 * Exit: what the driver gives back. */
/* @implements 0x006609E2 ff7 WritePalette */
int WritePalette(int firstColour, int colourCount, int colours, int targetIndex, int palette)
{
    DriverTable *driverTable;
    GraphicsState *state;

    state = GetGraphicsState();
    driverTable = GetDriverTable(state);
    return ((int (*)(int, int, int, int, int))driverTable->writePalette)(firstColour, colourCount, colours, targetIndex, palette);
}

/* WHAT IT DOES: Tells the driver that one palette of a texture has new colours.
 * HOW: Works out where the colours of the palette start and calls the routine of the driver in
 *      use.
 * Entry: the number of the palette and the texture.
 * Exit: what the driver gives back, 0 when the texture has no palette. */
/* @implements 0x00660A20 ff7 ShowChangedPalette */
int ShowChangedPalette(int paletteNumber, PaletteTexture *texture)
{
    DriverTable *driverTable;
    int curResult;
    GraphicsState *graphics;
    int paletteNow;
    int firstColour;

    graphics = GetGraphicsState();
    driverTable = GetDriverTable(graphics);
    curResult = 0;
    paletteNow = texture->palette;
    if (paletteNow) {
        firstColour = paletteNumber * *(int *)((char *)paletteNow + 16);
        curResult = ((int (*)(int, int, int, int, int))driverTable->paletteChanged)(0, *(int *)((char *)paletteNow + 16), firstColour, paletteNow, (int)texture);
    }
    return curResult;
}

/* WHAT IT DOES: Works a set of lights into the vertices of a polygon set.
 * HOW: Calls the routine of the driver in use.
 * Entry: the polygon set and the lights.
 * Exit: nothing. */
/* @implements 0x00660A8B ff7 LightPolygonSet */
void LightPolygonSet(PolygonSet *polygonSet, SceneLights *lights)
{
    DriverTable *driverTable;
    GraphicsState *state;

    state = GetGraphicsState();
    driverTable = GetDriverTable(state);
    ((int (*)(int, int))driverTable->lightPolygonSet)((int)polygonSet, (int)lights);
}
