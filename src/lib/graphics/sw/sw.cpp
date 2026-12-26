#include "game.h"

/* WHAT IT DOES: Tells the graphics which pixel formats a texture may have when the software
 *      renderer draws.
 * HOW: Two formats go into the list: one with a palette of 8 bits, made from a short record,
 *      and a copy of the format of the screen. A format there is no memory for is left out.
 * Entry: the graphics record.
 * Exit: the list of texture formats has the two formats. */
/* @implements 0x0067FEB0 ff7 AddSoftwareTextureFormats */
void AddSoftwareTextureFormats(GraphicsState *graphics)
{
    int theScreenFormat;
    int newFormat;
    TextureImage *filledFormat;
    PixelFormatMasks *wantedFormat;
    int i;
    int format;

    wantedFormat = (PixelFormatMasks *)softwareTextureRequest;
    for (i = 0; i < 1; i++) {
        newFormat = NewTextureFormat();
        format = newFormat;
        filledFormat = (TextureImage *)format;
        if (filledFormat) {
            SetPixelFormatFromRequest(wantedFormat, filledFormat);
            AddTextureFormat((TextureImage *)format, graphics);
        }
        wantedFormat++;
    }
    theScreenFormat = NewTextureFormat();
    format = theScreenFormat;
    filledFormat = (TextureImage *)format;
    if (filledFormat) {
        *(Block128 *)format = *(Block128 *)((char *)graphics + 0x79c);
        AddTextureFormat((TextureImage *)format, graphics);
    }
}

/* WHAT IT DOES: Fills in what the software renderer is made with.
 * HOW: The picture has the size of the screen and 2 bytes for a pixel and is drawn in memory.
 *      Picture and depth buffer share one block. A depth has 4 bytes and is cleared to the
 *      largest value, the depth scale is 16,777,216 as a float, and there is room for 2,048
 *      vertices.
 * Entry: the settings to be filled, which may be 0, and the graphics record.
 * Exit: the settings are filled. */
/* @implements 0x0067FF5F ff7 SetSoftwareRendererSettings */
void SetSoftwareRendererSettings(SoftwareRendererSettings *settings, GraphicsState *graphics)
{
    if (settings) {
        ClearMemory(36, (int)settings);
        settings->screenWidth = graphics->screenWidth;
        settings->screenHeight = graphics->screenHeight;
        settings->drawsInMemory = 1;
        settings->bytesPerPixel = 2;
        settings->sharedMemory = 1;
        settings->bytesPerDepth = 4;
        settings->farthestDepth = -1;
        settings->depthScale = 0x4b800000;
        settings->vertexRoom = 0x800;
    }
}

/* WHAT IT DOES: Sets up the drawing data of the software renderer and its tables.
 * HOW: The rounding is hand-written assembly in the original. Clears the record, which includes
 *      the numbers of the middle, left and right corner for each choice of top and bottom, and
 *      sets those. Then it fills the tables: the numbers 0 to 640 as floats and 1 divided by
 *      them, a third of the numbers below 768, the 65,536 colours of 16 bits as colours of 32
 *      bits, and for every shade and every value of a byte the product of the two as parts of
 *      255. DrawSoftwareTriangle is set as the routine for triangles. Black without
 *      transparency is worked out last, as the texel that is left out.
 * Entry: the drawing data and the graphics record.
 * Exit: nothing; the state is filled. */
/* @behaves 0x0067FFDB ff7 FillSoftwareTables */
void FillSoftwareTables(int state, int graphics)
{
    union { u8 part[4]; int word; } black;
    int color;
    int scaled;
    int shade;
    int value;
    float product;
    float factor;
    int i;

    ClearMemory(0x548c4, state);
    *(int *)state = 2;
    *(int *)(state + 4) = 0;
    *(int *)(state + 8) = 1;
    *(int *)(state + 12) = 1;
    *(int *)(state + 16) = 2;
    *(int *)(state + 20) = 0;
    *(int *)(state + 24) = 0;
    *(int *)(state + 28) = 2;
    *(int *)(state + 32) = 1;
    *(int *)(state + 40) = 2;
    *(int *)(state + 44) = 0;
    *(int *)(state + 48) = 0;
    *(int *)(state + 56) = 1;
    *(int *)(state + 60) = 0;
    *(int *)(state + 64) = 0;
    for (i = 0; i <= 640; i++) {
        *(float *)(state + i * 4 + 0x27b8) = (float)i;
        if (i > 0) {
            *(float *)(state + i * 4 + 0x31bc) = 1.0f / (float)i;
        }
    }
    for (i = 0; i < 768; i++) {
        *(u8 *)(state + i + 0x45c4) = (u8)(i / 3);
    }
    *(int *)(state + 384) = (int)DrawSoftwareTriangle;
    for (i = 0; i < 0x10000; i++) {
        color = UnpackColour(i, (TextureImage *)(graphics + 0x79c));
        *(int *)(state + i * 4 + 0x48c4) = color;
    }
    for (shade = 0; shade < 256; shade++) {
        factor = (float)shade / 255.0f;
        for (value = 0; value < 256; value++) {
            product = (float)value / 255.0f * factor * 255.0f;
            scaled = RoundFloatToInt(product);
            *(u8 *)(state + (shade << 8) + value + 0x448c4) = (u8)scaled;
        }
    }
    black.part[2] = 0;
    black.part[1] = 0;
    black.part[0] = 0;
    black.part[3] = 0xff;
    *(int *)(state + 240) = PackScreenColour(black.word, (GraphicsState *)graphics);
}

/* WHAT IT DOES: Frees the software renderer with all that belongs to it.
 * HOW: Frees the vertices, the four colour tables, the picture, the depth buffer and the record
 *      itself. When picture and depth buffer share one block, that block is freed, otherwise
 *      the picture alone.
 * Entry: the renderer; 0 does nothing.
 * Exit: the memory is given back. */
/* @implements 0x00680203 ff7 FreeSoftwareRenderer */
void FreeSoftwareRenderer(SoftwareRendererData *renderer)
{
    if (renderer) {
        FreeVertexRenderData((int)renderer->vertexData);
        FreeMemory((int)renderer->halfColours, softwareSourceName, 194);
        FreeMemory((int)renderer->doubledColours, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 195);
        FreeMemory((int)renderer->quarterColours, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 196);
        FreeMemory((int)renderer->threeQuarterColours, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 197);
        if (*(int *)((char *)renderer + 16)) {
            FreeMemory(renderer->pictureMemory, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 201);
            renderer->pictureMemory = 0;
            renderer->alignedValue = 0.0f;
        } else {
            FreeMemory(*(int *)((char *)renderer + 40), "C:\\lib\\src\\graphics\\sw\\sw.cpp", 207);
            renderer->pictureValue = 0.0f;
        }
        FreeDepthBuffer((DepthBuffer *)renderer->depthBuffer);
        renderer->depthBuffer = 0;
        FreeMemory((int)renderer, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 215);
    }
}

/* WHAT IT DOES: Makes the software renderer: its record, its picture, its depth buffer, its
 *      tables and the room for vertices.
 * HOW: With shared memory one block of 512 rows of 4,096 bytes is taken and its start brought
 *      to a multiple of 4,096. The picture starts 4,096 bytes in and the depth buffer 1,280
 *      bytes, one row of 640 pixels, behind it, so that each row of the picture and its row of
 *      depths lie side by side. The raster record then goes to the work memory of the graphics;
 *      the place in the block that is set first is not used. Without shared memory picture and
 *      depth buffer are taken apart from each other. The depth buffer is told to clear itself
 *      once in 256 frames: 4,294,967,296 divided by the depth scale. When one part fails all is
 *      freed.
 * Entry: the settings and the graphics record.
 * Exit: returns the renderer, or 0 when it could not be made. */
/* @implements 0x0068031E ff7 CreateSoftwareRenderer */
SoftwareRendererData *CreateSoftwareRenderer(SoftwareRendererSettings *settings, GraphicsState *graphicsArg)
{
    int curDepthMemory;
    int rowBytes;
    SoftwareRendererData *renderer;
    int complete;

    complete = 0;
    renderer = (SoftwareRendererData *)AllocateClearedMemory(1, 0x54a74, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 227);
    if (renderer) {
        *(Block36 *)renderer = *(Block36 *)settings;
        complete = 1;
        if (settings->sharedMemory) {
            rowBytes = 0x1000;
            renderer->pictureMemory = (int)AllocateClearedMemory(rowBytes * 512, 1, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 242);
            *(int *)((char *)renderer + 44) = renderer->pictureMemory + rowBytes & ~(rowBytes - 1);
            *(int *)((char *)renderer + 36) = rowBytes;
            *(int *)((char *)renderer + 40) = *(int *)((char *)renderer + 44) + 0x1000;
            renderer->rasterState = (SoftwareRasterState *)(*(int *)((char *)renderer + 44) + 0xea0);
            renderer->rasterState = (SoftwareRasterState *)(graphicsArg->rendererMemory + 0x8ea0);
            renderer->rasterState->ownAddress = graphicsArg->rendererMemory + 0x8ea0;
            if (complete) {
                curDepthMemory = *(int *)((char *)renderer + 44) + 0x1500;
                renderer->depthBuffer = (int)CreateDepthBufferIn(settings->screenWidth, settings->screenHeight, settings->bytesPerDepth, settings->farthestDepth, (void *)rowBytes, curDepthMemory);
                if (renderer->depthBuffer) {
                    *(int *)((char *)renderer->depthBuffer + 4) = (int)(4294967296.0 / renderer->depthScale);
                } else {
                    complete = 0;
                }
            }
        } else {
            if (settings->drawsInMemory) {
                *(int *)((char *)renderer + 36) = settings->screenWidth * settings->bytesPerPixel;
                *(int *)((char *)renderer + 40) = (int)AllocateClearedMemory(settings->screenWidth * settings->screenHeight, settings->bytesPerPixel, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 282);
            }
            renderer->rasterState = (SoftwareRasterState *)((int)renderer + 0x54900);
            if (complete) {
                renderer->depthBuffer = (int)CreateDepthBuffer(settings->screenWidth, settings->screenHeight, settings->bytesPerDepth, settings->farthestDepth);
                if (renderer->depthBuffer) {
                    *(int *)((char *)renderer->depthBuffer + 4) = (int)(4294967296.0 / renderer->depthScale);
                } else {
                    complete = 0;
                }
            }
        }
        FillSoftwareTables((int)renderer + 56, (int)graphicsArg);
        renderer->raster = renderer->rasterState;
        ClearTriangleClipper((int)renderer + 456);
        ClearTriangleClipper((int)renderer + 0x14bc);
        if (complete) {
            renderer->vertexData = (VertexRenderData *)CreateVertexRenderData(settings->vertexRoom);
            if (renderer->vertexData) {
                renderer->vertexDataAddress = (int)renderer->vertexData;
            } else {
                complete = 0;
            }
        }
    }
    if (!complete) {
        FreeSoftwareRenderer(renderer);
        renderer = 0;
    }
    return renderer;
}

/* WHAT IT DOES: Ends the software renderer.
 * HOW: Hands the renderer of the graphics record to FreeSoftwareRenderer.
 * Entry: the graphics record.
 * Exit: the renderer is freed; the graphics record still has its address. */
/* @implements 0x006805F5 ff7 ShutdownSoftwareRenderer */
void ShutdownSoftwareRenderer(GraphicsState *graphics)
{
    SoftwareRendererData *renderer;

    renderer = GetSoftwareRenderer(graphics);
    FreeSoftwareRenderer(renderer);
}

/* WHAT IT DOES: Starts the software renderer.
 * HOW: Makes the settings and the renderer, puts it in the graphics record and adds the texture
 *      formats. It then hands picture, depth buffer and tables to the raster record and makes
 *      four tables for blending: every colour at half, a quarter and three quarters of its
 *      light, and at twice its light. The half and the double table are in use at the start.
 * Entry: the graphics record.
 * Exit: returns 1 when the renderer was made. That a blend table could be made is not checked. */
/* @implements 0x00680618 ff7 InitSoftwareRenderer */
int InitSoftwareRenderer(GraphicsState *graphics)
{
    int colourBits;
    int drawData;
    SoftwareRendererData *thisRenderer;
    SoftwareRendererSettings *settings;
    int ownWorked;
    int settingsMemoryNow[9];

    ownWorked = 0;
    CheckRecordOffsets();
    settings = (SoftwareRendererSettings *)settingsMemoryNow;
    SetSoftwareRendererSettings(settings, graphics);
    thisRenderer = CreateSoftwareRenderer(settings, graphics);
    if (thisRenderer) {
        drawData = (int)thisRenderer + 56;
        SetSoftwareRenderer(thisRenderer, graphics);
        AddSoftwareTextureFormats(graphics);
        SetRasterTables(thisRenderer->rasterState, graphics);
        SetRasterDepthBuffer(thisRenderer->depthBuffer, thisRenderer->rasterState);
        colourBits = 16;
        thisRenderer->halfColours = (u16 *)((int (*)(int, int, int, int))MakeDarkerColourTable)(0, 0x3fe00000, colourBits, (int)graphics + 0x79c);
        thisRenderer->doubledColours = MakeDoubledColourTable(colourBits, (TextureImage *)((int)graphics + 0x79c));
        thisRenderer->quarterColours = (u16 *)((int (*)(int, int, int, int))MakeDarkerColourTable)(0, 0x3fd00000, colourBits, (int)graphics + 0x79c);
        thisRenderer->threeQuarterColours = (u16 *)((int (*)(int, int, int, int))MakeDarkerColourTable)(0, 0x3fe80000, colourBits, (int)graphics + 0x79c);
        thisRenderer->rasterState->halfColours = thisRenderer->halfColours;
        thisRenderer->rasterState->doubledColours = thisRenderer->doubledColours;
        ownWorked = 1;
    }
    return ownWorked;
}

/* WHAT IT DOES: Clears the picture and the depth buffer of the software renderer.
 * HOW: The area is the viewport or the whole screen. When it is not the area of the last time,
 *      the depth buffer counts as not cleared. The picture is filled in memory when the
 *      renderer draws there. Otherwise the screen surface is filled by the device when it can,
 *      and by locking it and writing when it cannot. The depth buffer is cleared by
 *      ClearDepthBuffer, with the same values in both cases of the last test.
 * Entry: clearPicture not 0 clears the picture, clearDepth not 0 the depth buffer. viewportOnly
 *        not 0 keeps to the viewport. graphics is the graphics record.
 * Exit: the chosen buffers are cleared. */
/* @implements 0x00680787 ff7 ClearSoftwareBuffers */
void ClearSoftwareBuffers(int clearPicture, int clearDepth, int viewportOnly, GraphicsState *graphicsArg)
{
    DepthBuffer *cleared_depth_here;
    int surfaceStart;
    int surfaceColour;
    ClearedSurfaceFormat *surfaceFormat;
    int *curScreenSurface;
    int fillEffects[20];
    int theFillColour;
    int spare[4];
    int fillLeft;
    int areaTop;
    int fillRightUsed;
    int fillBottom;
    int mustWrite;
    int picture;
    int thePictureColour;
    ClearedPictureFormat *thePictureFormat;
    DepthBuffer *ownDepthBuffer;
    int thisHeight;
    int curTop;
    int width;
    int thisLeft;
    SoftwareRendererData *myRenderer;
    DriverTable *driver;

    myRenderer = GetSoftwareRenderer(graphicsArg);
    driver = GetDriverTable(graphicsArg);
    if (myRenderer) {
        if (viewportOnly) {
            thisLeft = graphicsArg->viewportX;
            curTop = graphicsArg->viewportY;
            width = graphicsArg->viewportWidth;
            thisHeight = graphicsArg->viewportHeight;
        } else {
            thisLeft = 0;
            curTop = 0;
            width = graphicsArg->screenWidth;
            thisHeight = graphicsArg->screenHeight;
        }
        ownDepthBuffer = (DepthBuffer *)myRenderer->depthBuffer;
        if (ownDepthBuffer) {
            if (thisLeft != ownDepthBuffer->clearedX || (curTop != ownDepthBuffer->clearedY || (width != ownDepthBuffer->clearedWidth || thisHeight != ownDepthBuffer->clearedHeight))) {
                ownDepthBuffer->clearCountdown = 0;
            }
            ownDepthBuffer->clearedX = thisLeft;
            ownDepthBuffer->clearedY = curTop;
            ownDepthBuffer->clearedWidth = width;
            ownDepthBuffer->clearedHeight = thisHeight;
        }
        if (clearPicture) {
            if (*(int *)((char *)myRenderer + 8)) {
                thePictureFormat = (ClearedPictureFormat *)((int)graphicsArg + 0x79c);
                if (thePictureFormat->bytesPerPixel == 2) {
                    thePictureColour = SpreadWordToLong(driver->packedClearColour);
                } else {
                    thePictureColour = driver->packedClearColour;
                }
                picture = *(int *)((char *)myRenderer + 40);
                FillRectLongs(thePictureColour, width * *(int *)((char *)myRenderer + 12), thisHeight, *(int *)((char *)myRenderer + 36) - width * *(int *)((char *)myRenderer + 12), picture + (thisLeft * *(int *)((char *)myRenderer + 12) + curTop * *(int *)((char *)myRenderer + 36)));
            } else {
                mustWrite = 1;
                if (graphicsArg->driverCaps & 0x4000000) {
                    fillLeft = thisLeft;
                    areaTop = curTop;
                    fillRightUsed = thisLeft + width;
                    fillBottom = curTop + thisHeight;
                    ClearMemory(100, (int)fillEffects);
                    fillEffects[0] = 100;
                    theFillColour = driver->packedClearColour;
                    curScreenSurface = GetScreenSurface(1);
                    if (curScreenSurface) {
                        if (CheckDirectXResult(((Com5_5 *)curScreenSurface)->m5((int)&fillLeft, 0, 0, 0x600, (int)fillEffects), "C:\\lib\\src\\graphics\\sw\\sw.cpp", 517)) {
                            mustWrite = 0;
                        } else {
                            mustWrite = 1;
                        }
                    }
                }
                if (mustWrite && LockSurface(1)) {
                    surfaceFormat = (ClearedSurfaceFormat *)((int)graphicsArg + 0x79c);
                    surfaceStart = surfaceFormat->pixels;
                    if (surfaceFormat->bytesPerPixel == 2) {
                        surfaceColour = SpreadWordToLong(driver->packedClearColour);
                    } else {
                        surfaceColour = driver->packedClearColour;
                    }
                    FillRectLongs(surfaceColour, width * surfaceFormat->bytesPerPixel, thisHeight, surfaceFormat->lineLength - width * surfaceFormat->bytesPerPixel, surfaceStart + (thisLeft * surfaceFormat->bytesPerPixel + curTop * surfaceFormat->lineLength));
                    UnlockSurface(1);
                }
            }
        }
        if (clearDepth) {
            cleared_depth_here = (DepthBuffer *)myRenderer->depthBuffer;
            if (viewportOnly) {
                ClearDepthBuffer(thisLeft, curTop, width, thisHeight, cleared_depth_here);
            } else {
                ClearDepthBuffer(thisLeft, curTop, width, thisHeight, cleared_depth_here);
            }
        }
    }
}

/* WHAT IT DOES: Clears the picture and the depth buffer within the viewport.
 * HOW: Calls ClearSoftwareBuffers with all three switches on.
 * Entry: the graphics record.
 * Exit: both buffers are cleared. */
/* @implements 0x00680B0F ff7 ClearSoftwareViewport */
void ClearSoftwareViewport(GraphicsState *graphics)
{
    ClearSoftwareBuffers(1, 1, 1, graphics);
}

/* WHAT IT DOES: Hands a new viewport to the software renderer.
 * HOW: The four numbers are not used: the vertex data and both clippers take the viewport from
 *      the graphics record, which has it already.
 * Entry: left edge, top edge, width and height, and the graphics record.
 * Exit: vertices are compared with the new sides and triangles cut at them. */
/* @implements 0x00680B26 ff7 SetSoftwareViewport */
void SetSoftwareViewport(int left, int top, int width, int height, GraphicsState *graphics)
{
    SoftwareRendererData *renderer;

    renderer = GetSoftwareRenderer(graphics);
    if (renderer) {
        SetVertexViewArea(renderer->vertexData, graphics);
        SetTriangleClipSides((TriangleClipSides *)((int)renderer + 456), graphics);
        SetTriangleClipSides((TriangleClipSides *)((int)renderer + 0x14bc), graphics);
    }
}

/* WHAT IT DOES: Sets the colour the picture is cleared with.
 * HOW: The colour is kept in the driver table as four bytes and once more packed for the
 *      screen.
 * Entry: the colour as four fractions, and the graphics record.
 * Exit: the clear colour is set. */
/* @implements 0x00680B85 ff7 SetSoftwareClearColour */
void SetSoftwareClearColour(UnitColour *colour, GraphicsState *graphics)
{
    DriverTable *driver;

    driver = GetDriverTable(graphics);
    UnitFloatsToColour((ByteColour *)((int)driver + 56), colour);
    driver->packedClearColour = PackScreenColour(driver->clearColour, graphics);
}

/* WHAT IT DOES: Makes a polygon set ready for the software renderer.
 * HOW: Makes the list for the indexed batches of its parts.
 * Entry: the polygon set.
 * Exit: returns 1 when it worked. */
/* @implements 0x00680BC8 ff7 PrepareSoftwarePolygonSet */
int PrepareSoftwarePolygonSet(PolygonSetBatchCount *polygonSet)
{
    int ready;

    ready = 0;
    if (polygonSet && AllocateDrawBatches(polygonSet)) {
        ready = 1;
    }
    return ready;
}

/* WHAT IT DOES: Loads one part of a polygon set for the software renderer.
 * HOW: Makes the indexed batch of the part. The test of the file data gives the same answer
 *      both ways.
 * Entry: number of the part, three numbers that are only passed on, the data of the polygon
 *        file, the polygon set, and one more number that is passed on.
 * Exit: returns 1 when the batch was made. */
/* @implements 0x00680BF7 ff7 LoadSoftwarePolygonGroup */
int LoadSoftwarePolygonGroup(int partNumber, int spareOne, int spareTwo, int spareThree, PolygonFileParts *fileParts, PolygonSetBatches *polygonSet, int spareFour)
{
    int loaded;

    loaded = 0;
    if (polygonSet && BuildDrawBatch(partNumber, spareOne, spareTwo, spareThree, fileParts, polygonSet, spareFour)) {
        if (fileParts) {
            loaded = 1;
        } else {
            loaded = 1;
        }
    }
    return loaded;
}

/* WHAT IT DOES: Stores one of the three matrices of a matrix set.
 * HOW: When the set has room for the matrix it is copied there. When it has none, the set keeps
 *      the address that was handed in.
 * Entry: kind of the matrix, 0 for world, 1 for view and 2 for projection; the matrix; the
 *        matrix set, which may be 0.
 * Exit: the matrix set has the matrix. */
/* @implements 0x00680C4D ff7 SetSoftwareMatrix */
void SetSoftwareMatrix(int matrixKind, int matrix, SoftwareMatrixSet *matrixSet)
{
    if (matrixSet) {
        switch (matrixKind) {
        case 0:
            if (matrixSet->worldMatrix) {
                *(Block64 *)matrixSet->worldMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->worldMatrix = matrix;
            }
            break;
        case 1:
            if (matrixSet->viewMatrix) {
                *(Block64 *)matrixSet->viewMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->viewMatrix = matrix;
            }
            break;
        case 2:
            if (matrixSet->projectionMatrix) {
                *(Block64 *)matrixSet->projectionMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->projectionMatrix = matrix;
            }
        }
    }
}

/* WHAT IT DOES: Does nothing: the software renderer holds no texture of its own that would have
 *      to be given back.
 * HOW: The function is empty; it fills a place of the driver table.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00680CED ff7 UnloadSoftwareTexture */
void UnloadSoftwareTexture(void)
{
}

/* WHAT IT DOES: Makes a texture for the software renderer from an image.
 * HOW: The format of the image is compared with the wanted one in every bit count and mask. A
 *      texture with a palette gets its palettes. When the format differs and nothing has
 *      failed, memory for the pixels is taken and the image is copied into it in the wanted
 *      format; the image keeps the address of that copy. When a part fails the texture is given
 *      back.
 * Entry: a texture record or 0 for a new one, the image, and the wanted format.
 * Exit: returns the texture, or 0 when it could not be made. */
/* @implements 0x00680CF2 ff7 LoadSoftwareTexture */
TextureOrDeviceCaps *LoadSoftwareTexture(TextureOrDeviceCaps *texture, TextureImage *image, TextureImage *format)
{
    int curNewPixels;
    int palettes;
    TextureImage *imageFormat;
    TextureImage *wantedFormat;
    int thisFailed;
    int formatDiffers;
    GraphicsState *oneGraphics;

    thisFailed = 1;
    oneGraphics = GetGraphicsState();
    if (oneGraphics && format) {
        if (!texture) {
            texture = NewTextureRecord();
        }
        if (texture) {
            texture->textureImage = image;
            texture->textureFormat = format;
            imageFormat = (TextureImage *)((int)image + 60);
            wantedFormat = format;
            if (imageFormat->isPaletted == *(int *)((char *)wantedFormat + 16) && (imageFormat->bitsPerIndex == *(int *)((char *)wantedFormat + 20) && (imageFormat->paletteIsIndexed == *(int *)((char *)wantedFormat + 24) && ((int)*(int *)&imageFormat->bitsPerPixel == *(int *)((char *)wantedFormat + 40) && (imageFormat->bytesPerPixel == *(int *)((char *)wantedFormat + 44) && (imageFormat->imageHeight == wantedFormat->imageHeight && (imageFormat->greenMask == wantedFormat->greenMask && (imageFormat->blueMask == wantedFormat->blueMask && imageFormat->alphaMaskOrPalette == wantedFormat->alphaMaskOrPalette)))))))) {
                formatDiffers = 0;
            } else {
                formatDiffers = 1;
            }
            if (*(int *)((char *)format + 16)) {
                palettes = (int)CreateTexturePalette(*(int *)((char *)format + 40), image, texture);
                if (palettes) {
                    texture->palette = palettes;
                    thisFailed = 0;
                } else {
                    thisFailed = 1;
                }
            } else {
                thisFailed = 0;
            }
            if (!thisFailed && formatDiffers) {
                curNewPixels = (int)AllocateClearedMemory(imageFormat->versionOrWidth * imageFormat->unknownOrHeight * *(int *)((char *)wantedFormat + 44), 1, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 806);
                if (curNewPixels) {
                    *(int *)((char *)wantedFormat + 8) = imageFormat->versionOrWidth * *(int *)((char *)wantedFormat + 44);
                    CopyImageToFormat(image, wantedFormat, (PixelBytes *)curNewPixels);
                    image->convertedPixels = curNewPixels;
                } else {
                    thisFailed = 1;
                }
            }
            if (thisFailed) {
                ReleaseTexture(texture);
                texture = 0;
            }
        }
    }
    return texture;
}

/* WHAT IT DOES: Does nothing; it fills the last place of the driver table, the one for drawing
 *      a layer.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00680ECE ff7 SkipSoftwareLastCall */
void SkipSoftwareLastCall(void)
{
}

/* WHAT IT DOES: Gives the blend setting of the software renderer.
 * HOW: There is only one, and it asks for nothing: the renderer has its own way of blending.
 * Entry: nothing.
 * Exit: returns the address of the setting. */
/* @implements 0x00680ED3 ff7 GetSoftwareBlendMode */
int GetSoftwareBlendMode(void)
{
    int setting;

    setting = (int)softwareBlendSetting;
    return setting;
}

/* WHAT IT DOES: Switches one setting of the drawing state on or off.
 * HOW: The number of the setting is the place of its byte in the drawing state. It is not
 *      checked.
 * Entry: number of the setting, the new value, and the graphics record.
 * Exit: the byte is set. */
/* @implements 0x00680EE5 ff7 SetSoftwareStateByte */
void SetSoftwareStateByte(int settingNumber, u8 newValue, StateByteOwner *graphics)
{
    u8 *stateBytes;

    stateBytes = graphics->stateBytes;
    if (stateBytes) {
        stateBytes[settingNumber] = newValue;
    }
}

/* WHAT IT DOES: Takes over a render state for faces without a texture.
 * HOW: The same work as for all render states.
 * Entry: the render state and the graphics record.
 * Exit: the drawing state holds the changes. */
/* @implements 0x00680F0A ff7 ApplySoftwareUntexturedState */
void ApplySoftwareUntexturedState(RenderStateForm *renderState, GraphicsState *graphics)
{
    ApplySoftwareRenderState(renderState, graphics);
}

/* WHAT IT DOES: Takes over a render state for faces with a texture.
 * HOW: The same work as for all render states.
 * Entry: the render state and the graphics record.
 * Exit: the drawing state holds the changes. */
/* @implements 0x00680F1F ff7 ApplySoftwareTexturedState */
void ApplySoftwareTexturedState(RenderStateForm *renderState, GraphicsState *graphics)
{
    ApplySoftwareRenderState(renderState, graphics);
}

/* WHAT IT DOES: Sets the blend mode of the drawing state.
 * HOW: Only the number is kept; the routine for it is chosen when faces are drawn.
 * Entry: number of the blend mode, 4 for none, and the graphics record.
 * Exit: the drawing state has the number. */
/* @implements 0x00680F34 ff7 SetSoftwareBlendMode */
void SetSoftwareBlendMode(int blendMode, BlendStateOwner *graphics)
{
    BlendStateNumber *drawingState;

    drawingState = graphics->drawingState;
    if (drawingState) {
        drawingState->blendMode = blendMode;
    }
}

/* WHAT IT DOES: Takes the changes of a render state into the drawing state of the software
 *      renderer.
 * HOW: One word of the render state says which settings change and a second which of them are
 *      on. Each bit goes to its byte in the drawing state; the texture, the blend mode and the
 *      shading have fields of their own. A texture leaves out a colour when its palette in use
 *      says so, or, without marks in the palette, when the image does. When only the texture,
 *      the blend mode and the shading change, a shorter way does the same. Two slips: switching
 *      off the bit 0x20, textures that go round sideways, clears the byte for up and down, and
 *      the byte for drawing both sides is set but never cleared here. Each empty if (0) is a
 *      test the compiler left out: no code of it is left, only a gap in the order the registers
 *      are used.
 * Entry: the render state, which may be 0, and the graphics record.
 * Exit: the drawing state holds the changes. */
/* @implements 0x00680F57 ff7 ApplySoftwareRenderState */
void ApplySoftwareRenderState(RenderStateForm *renderState, GraphicsState *graphics)
{
    SoftwareTexture *myShortTexture;
    void *shortImageHeld;
    SoftwareTexturePalette *shortPalette;
    SoftwareTexture *texture;
    void *image;
    SoftwareTexturePalette *thePalette;
    int switchedOn;
    SoftwareRenderState *drawingState;
    int changes;

    if (renderState) {
        changes = *(int *)((char *)renderState + 12);
        drawingState = graphics->featureStates;
        if (changes & ~0x20402) {
            if (changes & 2) {
                texture = (SoftwareTexture *)*(int *)((char *)renderState + 20);
                drawingState->texture = texture;
                if (texture && *(int *)((char *)renderState + 8) & 2) {
                    image = texture->image;
                    thePalette = texture->palette;
                    if (thePalette) {
                        if (*(int *)((char *)thePalette + 28)) {
                            if (*(u8 *)((char *)thePalette->keyFlags + (int)texture->paletteNumber) & 1) {
                                switchedOn = 1;
                            } else {
                                switchedOn = 0;
                            }
                        } else if (*(int *)((char *)image + 8)) {
                            switchedOn = 1;
                        } else {
                            switchedOn = 0;
                        }
                    } else if (*(int *)((char *)image + 8)) {
                        switchedOn = 1;
                    } else {
                        switchedOn = 0;
                    }
                    drawingState->colourKey = switchedOn;
                }
            }
            if (changes & 0x200) {
                if (*(int *)((char *)renderState + 8) & 0x200) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                drawingState->dithering = switchedOn;
            }
            if (changes & 8) {
                if (*(int *)((char *)renderState + 8) & 8) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                drawingState->perspectiveTextures = switchedOn;
            }
            if (changes & 0x4000) {
                if (*(int *)((char *)renderState + 8) & 0x4000) {
                    drawingState->bothSidesDrawn = 1;
                } else if (changes & 0x2000) {
                    if (*(int *)((char *)renderState + 8) & 0x2000) {
                        drawingState->cullClockwise = 1;
                    } else {
                        drawingState->cullClockwise = 0;
                    }
                }
            } else if (changes & 0x2000) {
                if (*(int *)((char *)renderState + 8) & 0x2000) {
                    drawingState->cullClockwise = 1;
                } else {
                    drawingState->cullClockwise = 0;
                }
            }
            if (changes & 0x8000) {
                if (*(int *)((char *)renderState + 8) & 0x8000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                drawingState->depthTestOn = switchedOn;
            }
            if (changes & 0x10000) {
                if (*(int *)((char *)renderState + 8) & 0x10000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                drawingState->depthWriteOn = switchedOn;
            }
            if (changes & 0x100) {
                if (*(int *)((char *)renderState + 8) & 0x100) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                drawingState->colourKey = switchedOn;
            }
            if (changes & 0x400) {
                if (*(int *)((char *)renderState + 8) & 0x400) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                if (switchedOn) {
                    if (graphics->blendStateForced) {
                        drawingState->blendMode = graphics->forcedBlendState->blendMode;
                    } else {
                        drawingState->blendMode = renderState->blendMode;
                    }
                } else {
                    drawingState->blendMode = 4;
                }
            }
            if (changes & 0x20000) {
                if (*(int *)((char *)renderState + 8) & 0x20000 && !graphics->flatShadingOnly) {
                    if (*(int *)((char *)renderState + 36) == 1) {
                        drawingState->smoothShading = 0;
                    } else {
                        drawingState->smoothShading = 1;
                    }
                } else {
                    drawingState->smoothShading = 0;
                }
            }
            if (0) {
                /* left out by the compiler */
            }
            if (changes & 0x20) {
                if (*(int *)((char *)renderState + 8) & 0x20) {
                    drawingState->repeatTextureU = 1;
                } else {
                    drawingState->repeatTextureV = 0;
                }
            }
            if (changes & 0x40) {
                if (*(int *)((char *)renderState + 8) & 0x40) {
                    drawingState->repeatTextureV = 1;
                } else {
                    drawingState->repeatTextureV = 0;
                }
            }
        } else {
            if (changes & ~0x20002) {
                if (changes & 0x400) {
                    if (*(int *)((char *)renderState + 8) & 0x400) {
                        switchedOn = 1;
                    } else {
                        switchedOn = 0;
                    }
                    if (switchedOn) {
                        if (graphics->blendStateForced) {
                            drawingState->blendMode = graphics->forcedBlendState->blendMode;
                        } else {
                            drawingState->blendMode = renderState->blendMode;
                        }
                    } else {
                        drawingState->blendMode = 4;
                    }
                } else {
                    drawingState->blendMode = 4;
                }
            }
            if (changes & 2) {
                myShortTexture = (SoftwareTexture *)*(int *)((char *)renderState + 20);
                drawingState->texture = myShortTexture;
                if (myShortTexture && *(int *)((char *)renderState + 8) & 2) {
                    shortImageHeld = myShortTexture->image;
                    shortPalette = myShortTexture->palette;
                    if (shortPalette) {
                        if (*(int *)((char *)shortPalette + 28)) {
                            if (*(u8 *)((char *)shortPalette->keyFlags + (int)myShortTexture->paletteNumber) & 1) {
                                switchedOn = 1;
                            } else {
                                switchedOn = 0;
                            }
                        } else if (*(int *)((char *)shortImageHeld + 8)) {
                            switchedOn = 1;
                        } else {
                            switchedOn = 0;
                        }
                    } else if (*(int *)((char *)shortImageHeld + 8)) {
                        switchedOn = 1;
                    } else {
                        switchedOn = 0;
                    }
                    drawingState->colourKey = switchedOn;
                }
            }
            if (changes & 0x20000) {
                if (*(int *)((char *)renderState + 8) & 0x20000 && !graphics->flatShadingOnly) {
                    if (*(int *)((char *)renderState + 36) == 1) {
                        drawingState->smoothShading = 0;
                    } else {
                        drawingState->smoothShading = 1;
                    }
                } else {
                    drawingState->smoothShading = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the polygon set that a record points to.
 * HOW: Hands it to DrawSoftwarePolygonSet.
 * Entry: the record, which may be 0, and the graphics record.
 * Exit: the polygon set is drawn. */
/* @implements 0x00681495 ff7 DrawHeldSoftwarePolygonSet */
void DrawHeldSoftwarePolygonSet(PolygonSetHolder *holder, GraphicsState *graphics)
{
    if (holder) {
        DrawSoftwarePolygonSet(holder->polygonSet, graphics);
    }
}

/* WHAT IT DOES: Starts a pass of a scene, the solid or the blended one.
 * HOW: Each pass has an empty polygon set whose render state goes with it. The one of the new
 *      pass is switched on, the other off, and the first is drawn, which puts its state in
 *      force. Other passes only get their number.
 * Entry: number of the pass, 0 solid and 1 blended, and the graphics record.
 * Exit: the pass is set. */
/* @implements 0x006814B3 ff7 SetSoftwareRenderPass */
void SetSoftwareRenderPass(int passNumber, GraphicsState *graphics)
{
    graphics->drawPass = passNumber;
    switch (passNumber) {
    case 0:
        graphics->solidPassStart->shown = 1;
        graphics->blendedPassStart->shown = 0.0f;
        DrawPolygonSet((int)graphics->solidPassStart, graphics);
        break;
    case 1:
        graphics->solidPassStart->shown = 0.0f;
        graphics->blendedPassStart->shown = 1;
        DrawPolygonSet((int)graphics->blendedPassStart, graphics);
    }
}

/* WHAT IT DOES: Starts a scene of the software renderer.
 * HOW: Does nothing while a scene is open. It starts the pass, locks the screen surface when
 *      the renderer draws there and is to keep it locked, and sets the counter of drawings to
 *      0. The depth offset of the scene is the clear countdown of the depth buffer times the
 *      depth scale: every scene lies nearer than the one before, so the depth buffer need not
 *      be cleared each time.
 * Entry: number of the first pass and the graphics record.
 * Exit: returns 1 when the scene was started and the lock worked. */
/* @implements 0x00681545 ff7 BeginSoftwareScene */
int BeginSoftwareScene(int firstPass, GraphicsState *graphics)
{
    SoftwareRendererData *theRenderer;
    int worked;

    worked = 0;
    if (!graphics->sceneBegun) {
        theRenderer = GetSoftwareRenderer(graphics);
        SetSoftwareRenderPass(firstPass, graphics);
        worked = 1;
        graphics->sceneBegun = 1;
        if (graphics->lockDuringScene) {
            if (*(int *)((char *)theRenderer + 8)) {
            } else {
                if (LockSurface(1)) {
                } else {
                    worked = 0;
                }
            }
        }
        ResetSoftwareDrawCount(GetGraphicsState());
        SetVertexDepthRange((float)*(int *)theRenderer->depthBuffer * theRenderer->depthScale, *(int *)((char *)theRenderer + 28), theRenderer->vertexData);
    }
    return worked;
}

/* WHAT IT DOES: Ends a scene of the software renderer.
 * HOW: Unlocks the screen surface when it was locked for the whole scene, and hands the counter
 *      of drawings to the statistics when they are kept.
 * Entry: the graphics record.
 * Exit: the scene is over. */
/* @implements 0x00681603 ff7 EndSoftwareScene */
void EndSoftwareScene(GraphicsState *graphics)
{
    void *renderer;

    if (graphics->sceneBegun) {
        if (graphics->lockDuringScene) {
            renderer = GetSoftwareRenderer(graphics);
            if (*(int *)((char *)renderer + 8)) {
            } else {
                UnlockSurface(1);
            }
        }
        if (graphics->drawStats) {
            graphics->drawStats->softwareDrawCount = GetSoftwareDrawCount(GetGraphicsState());
        }
        graphics->sceneBegun = 0;
    }
}

/* WHAT IT DOES: Says that a changed palette is taken over.
 * HOW: Nothing has to be done, because the colours are packed when they are written.
 * Entry: nothing.
 * Exit: returns 1. */
/* @implements 0x0068167D ff7 SoftwarePaletteChanged */
int SoftwarePaletteChanged(void)
{
    return 1;
}

/* WHAT IT DOES: Writes colours to the palette of a texture, with their copies at half light.
 * HOW: The colours are packed for the screen; each half copy is looked up in the table of half
 *      colours. The half copies are read and written from the number of the first source
 *      colour, so they fit only when it is also the number of the first target.
 * Entry: first source colour, number of colours, the colours, first target entry, and the
 *        palette.
 * Exit: returns 1 when there is a palette and a renderer. */
/* @implements 0x00681687 ff7 WriteSoftwarePalette */
int WriteSoftwarePalette(int firstSource, int colourCount, int *colours, int firstTarget, WrittenSoftwarePalette *palette)
{
    int *lookupTable;
    SoftwareRendererData *renderer;
    int written;

    written = 0;
    if (palette) {
        renderer = GetSoftwareRenderer(GetGraphicsState());
        if (renderer) {
            lookupTable = (int *)renderer->halfColours;
            PackPaletteColours(colourCount, firstSource, colours, firstTarget, palette->packedColours);
            LookUpPaletteColours(colourCount, firstSource, firstSource, palette->packedColours, lookupTable, palette->halfColours);
            written = 1;
        }
    }
    return written;
}

/* WHAT IT DOES: Works out light and fog for the vertices of a polygon set.
 * HOW: Hands both to LightVertexColours.
 * Entry: the polygon set and the lights of its model.
 * Exit: the colours of the vertices are set. */
/* @implements 0x00681710 ff7 LightSoftwarePolygonSet */
void LightSoftwarePolygonSet(int polygonSet, ModelLights *lights)
{
    LightVertexColours((DrawnPolygonSet *)polygonSet, lights);
}

/* WHAT IT DOES: Reads the first word of a record and drops it. It fills the place of the driver
 *      table for an entry of the list sorted by depth, so the software renderer does not draw
 *      those.
 * HOW: The word is read into a local that nothing uses.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x00681725 ff7 PeekSoftwareRecord */
void PeekSoftwareRecord(int *record)
{
    int firstWord;
    int *source;

    source = record;
    firstWord = *source;
}

/* WHAT IT DOES: Draws all parts of a polygon set, or puts the blended ones off.
 * HOW: Each part has its render state. In the solid pass a part with blending or with opacity
 *      in its texture is put on the list of waiting drawings, together with a copy of its
 *      matrix and of the drawing state of the model; when the sorting by depth is on and its
 *      state asks for it, its triangles go into the sorted list in place of that. A set with
 *      instances is drawn once for each of them, but only when the list was filled in the
 *      present round. An instance is a plain place, a place with a drawing state of its own, or
 *      a sprite, and its matrix may have to be multiplied by the camera. Parts with an effect
 *      go to DrawSoftwareEffectPart. Only the passes 0, 1 and 3 draw parts that have a render
 *      state. A set that is switched off is not drawn, and it is not drawn without a world
 *      matrix unless it is a sprite with places on the screen.
 * Entry: the polygon set, which may be 0, and the graphics record.
 * Exit: the parts are drawn or on their lists. */
/* @implements 0x0068173D ff7 DrawSoftwarePolygonSet */
void DrawSoftwarePolygonSet(DrawnPolygonSet *polygonSet, GraphicsState *graphics)
{
    Matrix4 *foundMatrix;
    DeferredDrawing *ownWaitingSet;
    SpriteInstance *spriteAt;
    int spriteMatrixUsed;
    int oneCornerVertices;
    int effectMatrix;
    DeferredDrawing *effectDrawingKept;
    int myPlaceMatrix;
    DeferredDrawing *waitingPlace;
    Matrix4 *entryRef;
    int depthSortedUsed;
    int curPutOff;
    int drawNow;
    int partNow;
    int partNumber;
    SoftwareInstanceList *instances;
    int thisFilledNow;
    RenderStateForm *renderState;
    int listed;
    MemoryBlock *ownMatrixSet;
    void *batch;
    int unread;

    unread = 0;
    if (polygonSet && polygonSet->shown) {
        ownMatrixSet = polygonSet->matrixSet;
        instances = (SoftwareInstanceList *)((int)polygonSet + 20);
        listed = 0;
        if (instances->inUse) {
            listed = 1;
            if (*instances->presentRound == instances->filledRound) {
                thisFilledNow = 1;
            } else {
                thisFilledNow = 0;
            }
        }
        renderState = 0;
        if (polygonSet->usesStates) {
            renderState = polygonSet->ownStates;
        }
        partNow = 0;
        if (polygonSet->polygonFile) {
            partNow = polygonSet->polygonFile->partRecords;
        }
        for (partNumber = 0; partNumber < polygonSet->numParts; partNumber++) {
            curPutOff = 0;
            if (polygonSet->usesStateList) {
                renderState = (RenderStateForm *)polygonSet->stateList[partNumber];
            }
            if (graphics->depthSortOn && (renderState && renderState->sortsByDepth)) {
                depthSortedUsed = 1;
            } else {
                depthSortedUsed = 0;
            }
            if (renderState) {
                switch (graphics->drawPass) {
                case 0:
                    drawNow = !(*(int *)((char *)renderState + 8) & 0x410);
                    if (depthSortedUsed) {
                    } else {
                        curPutOff = !drawNow;
                    }
                    drawNow = 1;
                    break;
                case 1:
                    drawNow = 1;
                    break;
                case 3:
                    drawNow = 1;
                    break;
                default:
                    drawNow = 0;
                }
            } else {
                drawNow = 1;
            }
            if (drawNow) {
                if (curPutOff) {
                } else {
                    ApplySoftwareRenderState(renderState, graphics);
                }
                if (listed) {
                    if (thisFilledNow) {
                        entryRef = instances->firstInstance;
                        if (entryRef) {
                            switch (*(int *)&entryRef->m01) {
                            case 0:
                                do {
                                    if (curPutOff) {
                                        waitingPlace = AddDeferredDrawing(graphics->deferredDrawings);
                                        if (waitingPlace) {
                                            waitingPlace->partNumber = partNumber;
                                            waitingPlace->polygonSet = polygonSet;
                                            waitingPlace->renderState = renderState;
                                            if (polygonSet->effectOn) {
                                                *(Block68 *)((char *)waitingPlace + 92) = *(Block68 *)polygonSet->effect;
                                            }
                                            switch (instances->matrixUse) {
                                            case 0:
                                                waitingPlace->hasOwnMatrix = 0;
                                                waitingPlace->hasMatrixAddress = 0;
                                                break;
                                            case 1:
                                                waitingPlace->hasOwnMatrix = 0;
                                                waitingPlace->hasMatrixAddress = 1;
                                                waitingPlace->matrixAddress = (int)entryRef + 12;
                                                break;
                                            case 2:
                                                waitingPlace->hasOwnMatrix = 1;
                                                MultiplyMoveMatrix((int)entryRef + 12, (int)graphics->cameraMatrix, (int)waitingPlace + 20);
                                                ClearMatrixLastColumn((Matrix4 *)((int)waitingPlace + 20));
                                                waitingPlace->hasMatrixAddress = 0;
                                                break;
                                            default:
                                                waitingPlace->hasOwnMatrix = 0;
                                                waitingPlace->hasMatrixAddress = 0;
                                            }
                                        }
                                    } else {
                                        switch (instances->matrixUse) {
                                        case 0:
                                            myPlaceMatrix = 0;
                                            break;
                                        case 1:
                                            myPlaceMatrix = (int)entryRef + 12;
                                            break;
                                        case 2:
                                            MultiplyMoveMatrix((int)entryRef + 12, (int)graphics->cameraMatrix, (int)softwareInstanceMatrix);
                                            myPlaceMatrix = (int)softwareInstanceMatrix;
                                            break;
                                        default:
                                            myPlaceMatrix = 0;
                                        }
                                        if (polygonSet->batches) {
                                            batch = (void *)polygonSet->batches[partNumber];
                                            if (batch) {
                                                if (depthSortedUsed) {
                                                    AddMeshToDepthList(myPlaceMatrix, 0, (PolygonBatch *)batch, polygonSet, renderState, partNow, graphics);
                                                } else if (polygonSet->clipOn && myPlaceMatrix) {
                                                    DrawSoftwarePartInSpace(myPlaceMatrix, batch, polygonSet, (int)renderState, partNow, graphics);
                                                }
                                            }
                                        }
                                    }
                                } while ((entryRef = *(Matrix4 **)&entryRef->m00) != 0);
                                break;
                            case 1:
                                do {
                                    if (curPutOff) {
                                        effectDrawingKept = AddDeferredDrawing(graphics->deferredDrawings);
                                        if (effectDrawingKept) {
                                            effectDrawingKept->partNumber = partNumber;
                                            effectDrawingKept->polygonSet = polygonSet;
                                            effectDrawingKept->renderState = renderState;
                                            if (polygonSet->effectOn) {
                                                *(Block68 *)((char *)effectDrawingKept + 92) = *(Block68 *)polygonSet->effect;
                                            }
                                            switch (instances->matrixUse) {
                                            case 0:
                                                effectDrawingKept->hasOwnMatrix = 0;
                                                effectDrawingKept->hasMatrixAddress = 0;
                                                break;
                                            case 1:
                                                effectDrawingKept->hasOwnMatrix = 0;
                                                effectDrawingKept->hasMatrixAddress = 1;
                                                effectDrawingKept->matrixAddress = (int)entryRef + 12;
                                                break;
                                            case 2:
                                                effectDrawingKept->hasOwnMatrix = 1;
                                                MultiplyMoveMatrix((int)entryRef + 12, (int)graphics->cameraMatrix, (int)effectDrawingKept + 20);
                                                ClearMatrixLastColumn((Matrix4 *)((int)effectDrawingKept + 20));
                                                effectDrawingKept->hasMatrixAddress = 0;
                                                break;
                                            default:
                                                effectDrawingKept->hasOwnMatrix = 0;
                                                effectDrawingKept->hasMatrixAddress = 0;
                                            }
                                        }
                                    } else {
                                        switch (instances->matrixUse) {
                                        case 0:
                                            effectMatrix = 0;
                                            break;
                                        case 1:
                                            effectMatrix = (int)entryRef + 12;
                                            break;
                                        case 2:
                                            MultiplyMoveMatrix((int)entryRef + 12, (int)graphics->cameraMatrix, (int)softwareInstanceMatrix);
                                            effectMatrix = (int)softwareInstanceMatrix;
                                            break;
                                        default:
                                            effectMatrix = 0;
                                        }
                                        if (polygonSet->batches) {
                                            batch = (void *)polygonSet->batches[partNumber];
                                            if (batch) {
                                                if (entryRef->effectSwitchA || entryRef->effectSwitchB) {
                                                    ApplyVertexEffect(partNumber, polygonSet, (ModelDrawState *)((int)entryRef + 76));
                                                    DrawSoftwareEffectPart(effectMatrix, batch, polygonSet, (int)renderState, partNow, (MemoryBlock *)((int)entryRef + 76), graphics);
                                                } else if (depthSortedUsed) {
                                                    AddMeshToDepthList(effectMatrix, 0, (PolygonBatch *)batch, polygonSet, renderState, partNow, graphics);
                                                } else {
                                                    ApplyVertexEffect(partNumber, polygonSet, (ModelDrawState *)((int)entryRef + 76));
                                                    if (polygonSet->clipOn && effectMatrix) {
                                                        DrawSoftwarePartInSpace(effectMatrix, batch, polygonSet, (int)renderState, partNow, graphics);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } while ((entryRef = *(Matrix4 **)&entryRef->m00) != 0);
                                break;
                            case 2:
                                if (polygonSet->batches) {
                                    batch = (void *)polygonSet->batches[partNumber];
                                    if (batch) {
                                        oneCornerVertices = *(int *)((char *)batch + 16);
                                        do {
                                            switch (instances->matrixUse) {
                                            case 0:
                                                spriteMatrixUsed = 0;
                                                break;
                                            case 1:
                                                spriteMatrixUsed = (int)entryRef + 12;
                                                break;
                                            case 2:
                                                MultiplyMoveMatrix((int)entryRef + 12, (int)graphics->cameraMatrix, (int)softwareInstanceMatrix);
                                                spriteMatrixUsed = (int)softwareInstanceMatrix;
                                                break;
                                            default:
                                                spriteMatrixUsed = 0;
                                            }
                                            spriteAt = *(SpriteInstance **)&entryRef->m02;
                                            if (spriteAt->shapeKind == 17) {
                                                oneCornerVertices = spriteAt->quadVertices;
                                            } else {
                                                FillSpriteVertices(depthSortedUsed, renderState, spriteAt);
                                            }
                                            if (depthSortedUsed) {
                                                AddSpriteToDepthList(spriteMatrixUsed, oneCornerVertices, (PolygonBatch *)batch, renderState, spriteAt, graphics);
                                            } else if (polygonSet->clipOn) {
                                                if (spriteMatrixUsed) {
                                                    DrawSoftwarePartInSpace(spriteMatrixUsed, batch, polygonSet, (int)renderState, 0, graphics);
                                                } else {
                                                    DrawSoftwarePartOnScreen(batch, polygonSet, (int)renderState, partNow, graphics);
                                                }
                                            }
                                        } while ((entryRef = *(Matrix4 **)&entryRef->m00) != 0);
                                    }
                                }
                            }
                        }
                    }
                } else if (curPutOff) {
                    ownWaitingSet = AddDeferredDrawing(graphics->deferredDrawings);
                    if (ownWaitingSet) {
                        ownWaitingSet->partNumber = partNumber;
                        ownWaitingSet->polygonSet = polygonSet;
                        ownWaitingSet->renderState = renderState;
                        if (polygonSet->effectOn) {
                            *(Block68 *)((char *)ownWaitingSet + 92) = *(Block68 *)polygonSet->effect;
                        }
                        foundMatrix = GetMatrixOfKind(0, ownMatrixSet);
                        if (foundMatrix) {
                            ownWaitingSet->hasOwnMatrix = 1;
                            *(Block64 *)((char *)ownWaitingSet + 20) = *(Block64 *)foundMatrix;
                            ownWaitingSet->hasMatrixAddress = 0;
                        } else {
                            ownWaitingSet->hasOwnMatrix = 0;
                            ownWaitingSet->hasMatrixAddress = 0;
                        }
                    }
                } else if (polygonSet->batches) {
                    batch = (void *)polygonSet->batches[partNumber];
                    if (batch) {
                        if (depthSortedUsed) {
                            AddMeshToDepthList(ownMatrixSet->worldMatrix, 0, (PolygonBatch *)batch, polygonSet, renderState, partNow, graphics);
                        } else if (polygonSet->clipOn && ownMatrixSet->worldMatrix) {
                            DrawSoftwarePartInSpace(ownMatrixSet->worldMatrix, batch, polygonSet, (int)renderState, partNow, graphics);
                        }
                    }
                }
            }
            if (renderState) {
                *(int *)&renderState += 100;
            }
            if (partNow) {
                *(&partNow) += 56;
            }
        }
    }
}

/* WHAT IT DOES: Draws one part of a polygon set that waited for the blended pass.
 * HOW: Takes the batch, the record and the render state of the part and uses the matrix that
 *      stands in the entry or the one it points to. When neither mark is set no matrix is
 *      chosen, and whatever stood in its place is used.
 * Entry: the waiting drawing and the graphics record.
 * Exit: the part is drawn. */
/* @implements 0x00682065 ff7 DrawDeferredSoftwareGroup */
void DrawDeferredSoftwareGroup(DeferredSoftwareDrawing *drawing, GraphicsState *graphics)
{
    int part;
    void *batch;
    RenderStateForm *renderStateNow;
    int theMatrix;
    DrawnPolygonSet *polygonSet;

    polygonSet = drawing->polygonSet;
    renderStateNow = (RenderStateForm *)drawing->renderState;
    if (polygonSet->batches) {
        batch = (void *)polygonSet->batches[drawing->partNumber];
        if (batch) {
            if (polygonSet->polygonFile->partRecords) {
                part = polygonSet->polygonFile->partRecords + drawing->partNumber * 56;
            } else {
                part = 0;
            }
            ApplySoftwareRenderState(renderStateNow, graphics);
            if (drawing->ownMatrixUsed) {
                theMatrix = (int)drawing + 20;
            }
            if (drawing->outsideMatrixUsed) {
                theMatrix = drawing->outsideMatrix;
            }
            if (polygonSet->clipOn) {
                DrawSoftwarePartInSpace(theMatrix, batch, polygonSet, (int)renderStateNow, part, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Shows the picture that the software renderer has drawn in memory.
 * HOW: The screen surface is locked and the picture is copied row by row with CopyRectLongs:
 *      one or two rectangles from the graphics record when that is asked for, the viewport
 *      otherwise. An older way through CopyPixelRect is switched off. FlipDirect3dScreen is
 *      called at the end in every case. Each empty if (0) is a test the compiler left out: no
 *      code of it is left, only a gap in the order the registers are used.
 * Entry: the graphics record.
 * Exit: the picture is on the surface when the renderer draws in memory and the lock worked. */
/* @implements 0x00682133 ff7 ShowSoftwarePicture */
void ShowSoftwarePicture(GraphicsState *graphics)
{
    ShownRectangle *rectangle;
    int theSurfacePixels;
    int curPicture;
    int rectangleNumber;
    ShownSurfaceFormat *format;
    int rows;
    int firstRow;
    int widthNow;
    int thisFirstColumn;
    int oldPicture;
    void *renderer;

    renderer = GetSoftwareRenderer(graphics);
    if (renderer && *(int *)((char *)renderer + 8)) {
        if (0) {
            oldPicture = *(int *)((char *)renderer + 40);
            CopyPixelRect(100, 100, 0, 0, *(int *)((char *)renderer + 36), oldPicture, 100, 100, *(int *)((char *)renderer + 36), oldPicture);
        }
        if (LockSurface(1)) {
            format = (ShownSurfaceFormat *)((int)graphics + 0x79c);
            theSurfacePixels = format->pixels;
            curPicture = *(int *)((char *)renderer + 40);
            if (graphics->copyRectanglesOn) {
                for (rectangleNumber = 0; rectangleNumber < 2; rectangleNumber++) {
                    rectangle = (ShownRectangle *)((int)graphics + rectangleNumber * 20 + 0x868);
                    if (rectangle->inUse) {
                        thisFirstColumn = rectangle->left;
                        firstRow = rectangle->top;
                        widthNow = rectangle->width;
                        rows = rectangle->height;
                        SetCopyRectangle(rectangleNumber, thisFirstColumn, firstRow, widthNow, rows, graphics);
                        CopyRectLongs(widthNow * format->bytesPerPixel, rows, *(int *)((char *)renderer + 36) - widthNow * *(int *)((char *)renderer + 12), format->lineLength - widthNow * format->bytesPerPixel, curPicture + (thisFirstColumn * *(int *)((char *)renderer + 12) + firstRow * *(int *)((char *)renderer + 36)), theSurfacePixels + (thisFirstColumn * format->bytesPerPixel + firstRow * format->lineLength));
                    }
                }
            } else {
                thisFirstColumn = graphics->viewportX;
                firstRow = graphics->viewportY;
                widthNow = graphics->viewportWidth;
                rows = graphics->viewportHeight;
                CopyRectLongs(widthNow * format->bytesPerPixel, rows, *(int *)((char *)renderer + 36) - widthNow * *(int *)((char *)renderer + 12), format->lineLength - widthNow * format->bytesPerPixel, curPicture + (thisFirstColumn * *(int *)((char *)renderer + 12) + firstRow * *(int *)((char *)renderer + 36)), theSurfacePixels + (thisFirstColumn * format->bytesPerPixel + firstRow * format->lineLength));
            }
            UnlockSurface(1);
            if (0) {
                /* left out by the compiler */
            }
        }
    }
    FlipDirect3dScreen(graphics);
}

/* WHAT IT DOES: Gives the row length and the address of the picture in memory.
 * HOW: Both are read from the renderer of the graphics record.
 * Entry: the record to be filled and the graphics record.
 * Exit: returns 1 when there is a renderer; the record is filled. */
/* @implements 0x0068238D ff7 GetSoftwarePicture */
int GetSoftwarePicture(SoftwarePictureInfo *pictureInfo, GraphicsState *graphics)
{
    int found;
    void *renderer;

    found = 0;
    renderer = graphics->softwareRenderer;
    if (renderer) {
        pictureInfo->pictureLineLength = *(int *)((char *)renderer + 36);
        pictureInfo->picturePixels = *(int *)((char *)renderer + 40);
        found = 1;
    }
    return found;
}

/* WHAT IT DOES: Clears the work memory of the software renderer and keeps where it starts.
 * HOW: The block has 44,080 bytes. Its start is moved to the next multiple of 4,096, always by
 *      at least one byte; the raster record lies in it.
 * Entry: the memory and the graphics record.
 * Exit: the graphics record has the address. */
/* @implements 0x006823D1 ff7 SetSoftwareWorkMemory */
void SetSoftwareWorkMemory(int memory, GraphicsState *graphics)
{
    int aligned;

    ClearMemory(0xac30, memory);
    aligned = memory;
    aligned = aligned + 0x1000 & ~0xfff;
    graphics->rendererMemory = aligned;
}
