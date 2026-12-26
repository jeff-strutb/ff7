#include "game.h"

/* WHAT IT DOES: Makes the driver table of the software renderer.
 * HOW: Fills an empty table with the functions of the software renderer; locking and unlocking
 *      the screen is that of Direct3D. The shapes of one colour and those with a colour for
 *      each corner have the same functions, because the drawing state tells them apart. The
 *      places for an entry of the sorted list and for a layer get functions that draw nothing.
 * Entry: the graphics record, which is not used.
 * Exit: returns the table, or 0 when there was no memory. */
/* @implements 0x006A2CB0 ff7 CreateSoftwareDriver */
DriverTable *CreateSoftwareDriver(int graphics)
{
    DriverTable *driver;

    driver = NewDriverTable();
    if (driver) {
        driver->startDriver = (int)InitSoftwareRenderer;
        driver->endDriver = (int)ShutdownSoftwareRenderer;
        driver->lockSurface = (int)LockDirect3dSurface;
        driver->unlockSurface = (int)UnlockDirect3dSurface;
        driver->clear = (int)ClearSoftwareBuffers;
        driver->clearAll = (int)ClearSoftwareViewport;
        driver->setViewport = (int)SetSoftwareViewport;
        driver->setBackground = (int)SetSoftwareClearColour;
        driver->flip = (int)ShowSoftwarePicture;
        driver->preparePolygonSet = (int)PrepareSoftwarePolygonSet;
        driver->loadGroup = (int)LoadSoftwarePolygonGroup;
        driver->setMatrix = (int)SetSoftwareMatrix;
        driver->unloadTexture = (int)UnloadSoftwareTexture;
        driver->loadTexture = (int)LoadSoftwareTexture;
        driver->paletteChanged = (int)SoftwarePaletteChanged;
        driver->writePalette = (int)WriteSoftwarePalette;
        driver->getBlendSettings = (int)GetSoftwareBlendMode;
        driver->lightPolygonSet = (int)LightSoftwarePolygonSet;
        driver->setRenderFeature = (int)SetSoftwareStateByte;
        driver->bindRenderState = (int)ApplySoftwareRenderState;
        driver->usePlainState = (int)ApplySoftwareUntexturedState;
        driver->useTexturedState = (int)ApplySoftwareTexturedState;
        driver->useBlendState = (int)SetSoftwareBlendMode;
        driver->drawPolygonSet = (int)DrawSoftwarePolygonSet;
        driver->drawDeferred = (int)DrawDeferredSoftwareGroup;
        driver->drawSprite = (int)DrawHeldSoftwarePolygonSet;
        driver->startPass = (int)SetSoftwareRenderPass;
        driver->beginScene = (int)BeginSoftwareScene;
        driver->endScene = (int)EndSoftwareScene;
        driver->drawSortedItem = (int)PeekSoftwareRecord;
        driver->startFlat2d = (int)SetSoftwareUntextured2dState;
        driver->startSmooth2d = (int)SetSoftwareUntextured2dState;
        driver->startTextured2d = (int)SetSoftwareTextured2dState;
        driver->startPaletted2d = (int)SetSoftwarePaletted2dState;
        driver->startManyPalettes2d = (int)SetSoftwarePaletted2dStateToo;
        driver->drawFlat2d = (int)DrawSoftwareUntextured2d;
        driver->drawSmooth2d = (int)DrawSoftwareUntextured2d;
        driver->drawTextured2d = (int)DrawSoftwareTextured2d;
        driver->drawPaletted2d = (int)DrawSoftwarePaletted2d;
        driver->startFlat3d = (int)SetSoftwareUntextured3dState;
        driver->startSmooth3d = (int)SetSoftwareUntextured3dState;
        driver->startTextured3d = (int)SetSoftwareTextured3dState;
        driver->startPaletted3d = (int)SetSoftwarePaletted3dState;
        driver->startManyPalettes3d = (int)SetSoftwarePaletted3dStateToo;
        driver->drawFlat3d = (int)DrawSoftwareUntextured3d;
        driver->drawSmooth3d = (int)DrawSoftwareUntextured3d;
        driver->drawTextured3d = (int)DrawSoftwareTextured3d;
        driver->drawPaletted3d = (int)DrawSoftwarePaletted3d;
        driver->startFlatLines = (int)SetSoftwareFlatLineState;
        driver->startSmoothLines = (int)SetSoftwareShadedLineState;
        driver->drawFlatLines = (int)DrawSoftwareFlatLines;
        driver->drawSmoothLines = (int)DrawSoftwareShadedLines;
        driver->drawLayer = (int)SkipSoftwareLastCall;
    }
    return driver;
}
