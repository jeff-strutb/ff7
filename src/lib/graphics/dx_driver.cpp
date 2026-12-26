#include "game.h"

/* WHAT IT DOES: Makes the table of the functions of the Direct3D driver.
 * HOW: Stores the address of each function. With the Direct3D 5 interface the parts of a
 *      polygon set are kept as indexed batches, without it as execute buffers; the functions
 *      that prepare, load and draw them later are chosen by that. Plain and smooth shapes share
 *      the same functions.
 * Entry: the graphics record, read for the interface that is used.
 * Exit: the table, or 0 without memory. */
/* @implements 0x006A2F40 ff7 CreateDirect3dDriver */
DriverTable *CreateDirect3dDriver(GraphicsState *state)
{
    DriverTable *driver;

    driver = NewDriverTable();
    if (driver) {
        driver->startDriver = (int)StartDirect3dDriver;
        driver->endDriver = (int)EndDirect3dDriver;
        driver->lockSurface = (int)LockDirect3dSurface;
        driver->unlockSurface = (int)UnlockDirect3dSurface;
        driver->clear = (int)ClearDirect3dScreen;
        driver->clearAll = (int)ClearDirect3dAll;
        driver->setViewport = (int)SetDirect3dViewport;
        driver->setBackground = (int)SetDirect3dBackground;
        driver->flip = (int)FlipDirect3dScreen;
        if (state->useDirect3d2) {
            driver->preparePolygonSet = (int)AllocateDrawBatches;
            driver->loadGroup = (int)BuildDrawBatch;
        } else {
            driver->preparePolygonSet = (int)AllocateExecuteBuffers;
            driver->loadGroup = (int)BuildExecuteBuffer;
        }
        driver->setMatrix = (int)SetDirect3dMatrix;
        driver->unloadTexture = (int)UnloadDirect3dTexture;
        driver->loadTexture = (int)LoadDirect3dTexture;
        driver->paletteChanged = (int)UploadPalette;
        driver->writePalette = (int)StorePaletteColours;
        driver->getBlendSettings = (int)FindSupportedBlendMode;
        driver->lightPolygonSet = (int)LightVertexColours;
        driver->setRenderFeature = (int)SetDirect3dFeature;
        driver->bindRenderState = (int)ApplyDirect3dRenderState;
        driver->usePlainState = (int)ApplyPlainDeviceState;
        driver->useTexturedState = (int)ApplyTexturedDeviceState;
        driver->useBlendState = (int)ApplyBlendState;
        driver->drawPolygonSet = (int)DrawPolygonSetInScene;
        if (state->useDirect3d2) {
            driver->drawDeferred = (int)DrawDeferredByBatch;
        } else {
            driver->drawDeferred = (int)DrawDeferredByBuffer;
        }
        driver->drawSprite = (int)DrawSpriteInScene;
        driver->startPass = (int)StartDirect3dPass;
        driver->beginScene = (int)BeginDirect3dScene;
        driver->endScene = (int)EndDirect3dScene;
        driver->drawSortedItem = (int)DrawSortedDirect3dItem;
        driver->startFlat2d = (int)StartFlatSprites;
        driver->startSmooth2d = (int)StartFlatSprites;
        driver->startTextured2d = (int)StartTexturedSprites;
        driver->startPaletted2d = (int)StartOnePaletteSprites;
        driver->startManyPalettes2d = (int)StartManyPaletteSprites;
        driver->drawFlat2d = (int)DrawScreenBlock;
        driver->drawSmooth2d = (int)DrawScreenBlock;
        driver->drawTextured2d = (int)DrawScreenBlock;
        driver->drawPaletted2d = (int)DrawScreenBlockByPalette;
        driver->startFlat3d = (int)StartFlatSprites3d;
        driver->startSmooth3d = (int)StartFlatSprites3d;
        driver->startTextured3d = (int)StartTexturedSprites3d;
        driver->startPaletted3d = (int)StartOnePaletteSprites3d;
        driver->startManyPalettes3d = (int)StartManyPaletteSprites3d;
        driver->drawFlat3d = (int)DrawSpaceBlock;
        driver->drawSmooth3d = (int)DrawSpaceBlock;
        driver->drawTextured3d = (int)DrawSpaceBlock;
        driver->drawPaletted3d = (int)DrawSpaceBlockByPalette;
        driver->startFlatLines = (int)StartLines;
        driver->startSmoothLines = (int)StartLines;
        driver->drawFlatLines = (int)DrawLineBlock;
        driver->drawSmoothLines = (int)DrawLineBlock;
        driver->drawLayer = (int)DrawWholeLayer;
    }
    return driver;
}
