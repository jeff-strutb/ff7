#include "game.h"

/* WHAT IT DOES: Frees the records with which the vertices of the parts of a polygon set are
 *      worked on.
 * HOW: Each record of 36 bytes may own a list of vertices with normals and colours; these are
 *      freed first, then the records.
 * Entry: partCount the number of the parts; lockedParts the records or 0.
 * Exit: nothing. */
/* @implements 0x0066FAA0 ff7 FreeLockedParts */
void FreeLockedParts(int partCount, void *lockedParts)
{
    int part;
    void *record;

    if (lockedParts) {
        record = lockedParts;
        for (part = 0; part < partCount; part++) {
            FreeMemory(*(int *)((char *)record + 24), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 24);
            *(int *)&record += 36;
        }
        FreeMemory((int)lockedParts, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 29);
    }
}

/* WHAT IT DOES: Ends the work on the vertices of a part.
 * HOW: The execute buffer of the part is unlocked; with Direct3D 5 there is nothing to do,
 *      because the vertices lie in the program's own memory.
 * Entry: part the number of the part; polygonSet the polygon set; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0066FB04 ff7 UnlockVertexBuffer */
void UnlockVertexBuffer(int part, DrawnPolygonSet *polygonSet, GraphicsState *graphicsArg)
{
    if (polygonSet && part < *(int *)((char *)polygonSet + 16)) {
        if (graphicsArg->useDirect3d2) {
        } else {
            CheckDirectXResult(((Com5_0 *)*(int *)((char *)polygonSet->executeBuffers + part * 4))->m5(), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 44);
        }
    }
}

/* WHAT IT DOES: Gives access to the vertices of one part of a polygon set.
 * HOW: With Direct3D 5 the address comes from the indexed batch of the part, else the execute
 *      buffer is locked. The address goes into the record of the part. Only sets made with such
 *      records can be worked on.
 * Entry: part the number of the part; polygonSet the polygon set; graphics the graphics record.
 * Exit: the record of the part with the address of the vertices, or 0. UnlockVertexBuffer has
 *        to follow. */
/* @implements 0x0066FB56 ff7 LockVertexBuffer */
LockedVertices *LockVertexBuffer(int part, DrawnPolygonSet *polygonSet, GraphicsState *graphicsArg)
{
    int theDescriptionStore[5];
    TextureOrDeviceCaps *description;
    int *batch;
    LockedVertices *locked;

    locked = 0;
    if (polygonSet && (polygonSet->lockedParts && part < *(int *)((char *)polygonSet + 16))) {
        if (graphicsArg->useDirect3d2) {
            if (polygonSet->batches) {
                batch = (int *)polygonSet->batches[part];
                if (batch) {
                    locked = (LockedVertices *)((int)polygonSet->lockedParts + part * 36);
                    locked->vertices = (ScreenVertex *)batch[4];
                }
            }
        } else {
            description = (TextureOrDeviceCaps *)theDescriptionStore;
            description->sizeOrSurface = 20;
            description->flagsOrTexture = 0;
            if (CheckDirectXResult(((Com4_1 *)*(int *)((char *)polygonSet->executeBuffers + part * 4))->m4((int)description), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 82) && description->redMaskOrSize) {
                locked = (LockedVertices *)((int)polygonSet->lockedParts + part * 36);
                locked->vertices = (ScreenVertex *)description->redMaskOrSize;
            }
        }
    }
    return locked;
}

/* WHAT IT DOES: Gives the shade mode of Direct3D for flat or smooth faces.
 * HOW: 0 and all unknown numbers give 1, flat; 1 gives 2, smooth.
 * Entry: smooth 0 or 1.
 * Exit: the shade mode. */
/* @implements 0x0066FC4E ff7 GetShadeMode */
void *GetShadeMode(int smooth)
{
    int shadeMode;

    switch (smooth) {
    case 0:
        shadeMode = 1;
        break;
    case 1:
        shadeMode = 2;
        break;
    default:
        shadeMode = 1;
    }
    return (void *)shadeMode;
}

/* WHAT IT DOES: Sets up a render state for shapes without a texture.
 * HOW: Shade mode and texture are the only settings that are sent, and the texture is off; the
 *      flags for dithering and the depth test are set as well. All light is white. The blend
 *      mode comes on top.
 * Entry: useDriverBlend 1 when the driver may change the factors of the blend mode; smooth 0
 *        flat, 1 smooth; blendMode the blend mode; renderState the render state or 0.
 * Exit: nothing. */
/* @implements 0x0066FC88 ff7 SetPlainRenderState */
void SetPlainRenderState(int useDriverBlend, int smooth, int blendMode, RenderStateForm *renderState)
{
    int changedMask;

    if (renderState) {
        changedMask = 0x20002;
        *(int *)((char *)renderState + 12) = changedMask;
        renderState->flags = 0.0f;
        *(int *)((char *)renderState + 8) |= 0x20000;
        *(int *)((char *)renderState + 36) = (int)GetShadeMode(smooth);
        *(int *)((char *)renderState + 8) |= 0x200;
        *(int *)((char *)renderState + 8) |= 0x8000;
        *(int *)((char *)renderState + 40) = -1;
        SetStateBlendMode(useDriverBlend, blendMode, renderState);
    }
}

/* WHAT IT DOES: Makes a render state for shapes without a texture.
 * HOW: Calls SetPlainRenderState with the blend mode of the options.
 * Entry: smooth 0 flat, 1 smooth; options the load options; graphics is not used.
 * Exit: the render state, or 0 without memory. */
/* @implements 0x0066FD10 ff7 NewPlainRenderState */
int NewPlainRenderState(int smooth, GraphicsLoadOptions *options, int graphics)
{
    RenderStateForm *renderState;

    renderState = NewRenderState();
    if (renderState) {
        SetPlainRenderState(1, smooth, options->blendMode, renderState);
    }
    return (int)renderState;
}

/* WHAT IT DOES: Sets up a render state for shapes with a texture.
 * HOW: As SetPlainRenderState, but the texture is on, and so are the flags for the soft filter
 *      and for perspective.
 * Entry: useDriverBlend 1 when the driver may change the factors of the blend mode; smooth 0
 *        flat, 1 smooth; blendMode the blend mode; renderState the render state or 0.
 * Exit: nothing. */
/* @implements 0x0066FD42 ff7 SetTexturedRenderState */
void SetTexturedRenderState(int useDriverBlend, int smooth, int blendMode, RenderStateForm *renderState)
{
    int changedMask;

    if (renderState) {
        changedMask = 0x20002;
        *(int *)((char *)renderState + 12) = changedMask;
        renderState->flags = 0.0f;
        *(int *)((char *)renderState + 8) |= 2;
        *(int *)((char *)renderState + 8) |= 0x20000;
        *(int *)((char *)renderState + 36) = (int)GetShadeMode(smooth);
        *(int *)((char *)renderState + 8) |= 4;
        *(int *)((char *)renderState + 8) |= 8;
        *(int *)((char *)renderState + 8) |= 0x200;
        *(int *)((char *)renderState + 8) |= 0x8000;
        *(int *)((char *)renderState + 40) = -1;
        SetStateBlendMode(useDriverBlend, blendMode, renderState);
    }
}

/* WHAT IT DOES: Frees a render state and gives back its texture, with the image when asked to.
 * HOW: The image and the texture are only given back; they go when nobody else uses them.
 * Entry: releasesImage 1 when the image is given back too; renderState the render state or 0.
 * Exit: nothing. */
/* @implements 0x0066FDF9 ff7 FreeRenderStateWithTexture */
void FreeRenderStateWithTexture(int releasesImage, int renderState)
{
    if (renderState) {
        if (*(int *)((char *)renderState + 20)) {
            if (releasesImage) {
                ReleaseTextureImage(*(int *)((char *)*(int *)((char *)renderState + 20) + 132));
            }
            ReleaseTexture((TextureOrDeviceCaps *)*(int *)((char *)renderState + 20));
        }
        FreeRenderState(renderState);
    }
}

/* WHAT IT DOES: Frees a render state with its texture and image.
 * HOW: Calls FreeRenderStateWithTexture with 1.
 * Entry: render state.
 * Exit: nothing. */
/* @implements 0x0066FE43 ff7 FreeTexturedRenderState */
void FreeTexturedRenderState(int renderState)
{
    FreeRenderStateWithTexture(1, renderState);
}

/* WHAT IT DOES: Loads a texture and makes a render state for it.
 * HOW: The image is the ready one of the options, or it is loaded from the named file. Flag
 *      0x20 of the options sets a switch in the image that has to do with its alpha, and the
 *      image gets the number of the palette its pixels are turned into colours with. The render
 *      state is set up with the blend mode of the options, the image takes over the blending,
 *      and the texture is made from it. On a failure the image is freed when it was loaded
 *      here.
 * Entry: textureNumber is only noted in the render state; smooth 0 flat, 1 smooth; name the
 *        name of the file; options the load options; graphics the graphics record.
 * Exit: the render state, or 0. */
/* @implements 0x0066FE56 ff7 LoadTexturedRenderState */
int LoadTexturedRenderState(int textureNumber, int smooth, int name, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    int myResultStore[3];
    int loadedError;
    TimImage *thisLoadedTim;
    TextureImage *loadedImage;
    int oneTexture;
    int thisFailed;
    int loadError;
    TimImage *timImage;
    TextureImage *image_held;
    int theRenderState;

    theRenderState = (int)NewRenderState();
    if (theRenderState) {
        if (options->readyImage) {
            loadError = 0;
            timImage = 0;
            image_held = options->readyImage;
        } else {
            *(Block12 *)&loadedError = *(Block12 *)LoadModelTexture((int)myResultStore, options, (MemoryBlock *)name);
            loadError = loadedError;
            timImage = thisLoadedTim;
            image_held = loadedImage;
        }
        thisFailed = loadError;
        if (!thisFailed) {
            if (image_held) {
                if (options->flags & 0x20) {
                    image_held->keepsBlack = 1;
                }
                image_held->paletteNumber = options->paletteNumber;
            }
            SetTexturedRenderState(1, smooth, options->blendMode, (RenderStateForm *)theRenderState);
            SetTextureBlend(image_held, (RenderStateForm *)theRenderState);
            oneTexture = CreateTextureFromImage(options, image_held, graphics);
            if (oneTexture) {
                *(int *)((char *)theRenderState + 16) = textureNumber;
                *(int *)((char *)theRenderState + 20) = oneTexture;
                FreeTimImage(timImage);
            } else {
                thisFailed = 1;
            }
        } else {
            thisFailed = 1;
        }
        if (thisFailed) {
            if (!options->readyImage) {
                FreeModelTexture((TextureLoadResult *)&loadError);
            }
            FreeRenderState(theRenderState);
            theRenderState = 0;
        }
    }
    return theRenderState;
}

/* WHAT IT DOES: Makes the polygon file for one of the sixteen shapes a sprite can have and
 *      writes it to disk.
 * HOW: The shapes 0 to 7 are triangles and 8 to 15 are squares of two triangles, 100 wide
 *      around the middle. In each eight there are pairs, on the screen and in space, of one
 *      colour, of a colour for each corner, with a texture, and with a texture and a colour for
 *      each corner. An empty set of polygons is made, the three or four corners are added,
 *      white and with texture places where the shape has a texture, then the triangles, turned
 *      the other way round, and one group; the lists are packed and saved.
 * Entry: shapeKind 0 to 15; fileName the name of the file.
 * Exit: 1, or 0 when the shape is unknown or without memory. */
/* @implements 0x0066FFB0 ff7 WriteSpriteShapeFile */
int WriteSpriteShapeFile(int shapeKind, void *fileName)
{
    int hasTextureKept;
    int cornerNormal;
    RenderStateForm *ownGroup;
    int groupKindWord;
    int oneCorner;
    int cornerCount;
    int colour;
    RenderStateForm *place;
    int done;
    int myTriangleCount;
    int textureStoreKept[2];
    int normalStore[3];
    int *colourPlaceRef;
    SpriteShapeTriangle *triangleHeld;
    PolygonData *polygonData;
    RenderStateForm *thisTexturePlace;
    int theGroupStore[14];
    int placeStore[3];
    int thisTriangleStore[6];

    thisTexturePlace = (RenderStateForm *)textureStoreKept;
    place = (RenderStateForm *)placeStore;
    cornerNormal = (int)normalStore;
    cornerNormal = 0;
    colourPlaceRef = &colour;
    triangleHeld = (SpriteShapeTriangle *)thisTriangleStore;
    done = 0;
    hasTextureKept = 0;
    polygonData = 0;
    groupKindWord = 0;
    myTriangleCount = 0;
    cornerCount = 0;
    switch (shapeKind) {
    case 0:
        groupKindWord = 0;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 1:
        groupKindWord = 0;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 2:
        groupKindWord = 1;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 3:
        groupKindWord = 1;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 4:
        hasTextureKept = 1;
        groupKindWord = 2;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 5:
        hasTextureKept = 1;
        groupKindWord = 2;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 6:
        hasTextureKept = 1;
        groupKindWord = 4;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 7:
        hasTextureKept = 1;
        groupKindWord = 4;
        myTriangleCount = 1;
        cornerCount = 3;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 8:
        groupKindWord = 0;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 9:
        groupKindWord = 0;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 10:
        groupKindWord = 1;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 11:
        groupKindWord = 1;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 12:
        hasTextureKept = 1;
        groupKindWord = 2;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 13:
        hasTextureKept = 1;
        groupKindWord = 2;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 1);
        break;
    case 14:
        hasTextureKept = 1;
        groupKindWord = 4;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 2);
        break;
    case 15:
        hasTextureKept = 1;
        groupKindWord = 4;
        myTriangleCount = 2;
        cornerCount = 6;
        polygonData = CreatePolygonData(1, 1);
    }
    if (polygonData) {
        for (oneCorner = 0; oneCorner < cornerCount; oneCorner++) {
            place->formValue0 = spriteShapeCorners[oneCorner].x;
            place->formValue1 = spriteShapeCorners[oneCorner].y;
            *(int *)&place->flags = spriteShapeCorners[oneCorner].z;
            thisTexturePlace->formValue0 = spriteShapeTexCoords[oneCorner].u;
            thisTexturePlace->formValue1 = spriteShapeTexCoords[oneCorner].v;
            *colourPlaceRef = -1;
            if (hasTextureKept) {
                AddPolygonVertex(oneCorner, colourPlaceRef, thisTexturePlace, cornerNormal, place, polygonData);
            } else {
                AddPolygonVertex(oneCorner, colourPlaceRef, 0, cornerNormal, place, polygonData);
            }
        }
        ClearMemory(24, (int)triangleHeld);
        triangleHeld->headValue = 0;
        triangleHeld->firstCorner = 2;
        triangleHeld->secondCorner = 1;
        triangleHeld->thirdCorner = 0;
        AddPolygonTriangle((int)triangleHeld, polygonData);
        if (myTriangleCount > 1) {
            ClearMemory(24, (int)triangleHeld);
            triangleHeld->headValue = 0;
            triangleHeld->firstCorner = 5;
            triangleHeld->secondCorner = 4;
            triangleHeld->thirdCorner = 3;
            AddPolygonTriangle((int)triangleHeld, polygonData);
        }
        ownGroup = (RenderStateForm *)theGroupStore;
        ClearMemory(56, (int)ownGroup);
        ownGroup->formValue0 = groupKindWord;
        ownGroup->formValue1 = 0;
        *(int *)&ownGroup->flags = myTriangleCount;
        ownGroup->changedMask = 0;
        ownGroup->formValue4 = cornerCount;
        ownGroup->formValue11 = 0;
        ownGroup->formValue12 = hasTextureKept;
        ownGroup->sourceBlend = 0;
        AddPolygonGroup((int)ownGroup, polygonData);
        PackPolygonLists(polygonData);
        SavePolygonFile(fileName, polygonData);
        FreePolygonData(polygonData);
        done = 1;
    }
    return done;
}

/* WHAT IT DOES: Frees a sprite kit.
 * HOW: Frees the five index tables, the polygon data of the sixteen shapes, the four pools
 *      (blocks, polygon blocks and the two of the sprites) and the kit itself.
 * Entry: kit the kit or 0. The pointer of the caller is not cleared.
 * Exit: nothing. */
/* @implements 0x0067065A ff7 FreeSpriteKit */
void FreeSpriteKit(int *kit)
{
    int shapeKind;

    if (kit) {
        FreeMemory(kit[22], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 595);
        FreeMemory(kit[23], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 596);
        FreeMemory(kit[24], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 597);
        FreeMemory(kit[25], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 598);
        FreeMemory(kit[26], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 599);
        for (shapeKind = 0; shapeKind < 16; shapeKind++) {
            FreePolygonData((PolygonData *)kit[shapeKind + 4]);
        }
        FreeBlockPool((BlockPool *)kit[2]);
        FreeBlockPool((BlockPool *)kit[3]);
        FreeBlockPool((BlockPool *)*kit);
        FreeBlockPool((BlockPool *)kit[1]);
        FreeMemory((int)kit, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 611);
    }
}

/* WHAT IT DOES: Makes a sprite kit with its pools and index tables.
 * HOW: The pools hold sprites of 224 bytes, instances of 132, a third kind of 52 and a fourth
 *      of 160 bytes. For each of the sixteen shapes the polygon file is written to disk and
 *      read back at once. The index tables are made for 512 shapes.
 * Entry: spriteCount, instanceCount, smallBlockCount and largeBlockCount the sizes of the
 *        pools; graphics the graphics record.
 * Exit: the kit, or 0 when something failed. */
/* @implements 0x00670767 ff7 NewSpriteKit */
SoftwareRenderer *NewSpriteKit(int spriteCount, int instanceCount, int smallBlockCount, int largeBlockCount, GraphicsState *graphicsArg)
{
    int fileOptions[4];
    int shapeKind;
    void *thisFileName;
    int largeBlockBytesNow;
    SoftwareRenderer *kit;
    int failed;
    int indexCountLocal;

    indexCountLocal = 512;
    failed = 1;
    kit = (SoftwareRenderer *)AllocateClearedMemory(1, 112, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 648);
    if (kit) {
        *(int *)kit = (int)MakeBlockPool(224, spriteCount * 224, 0);
        if (*(int *)kit) {
            largeBlockBytesNow = 160;
            kit->graphics = graphicsArg;
            *(int *)((char *)kit + 4) = (int)MakeBlockPool(132, instanceCount * 132, 0);
            *(int *)((char *)kit + 8) = (int)MakeBlockPool(52, smallBlockCount * 52, 0);
            *(int *)((char *)kit + 12) = (int)MakeBlockPool(largeBlockBytesNow, largeBlockCount * largeBlockBytesNow, 0);
            if (*(int *)((char *)kit + 4) && (*(int *)((char *)kit + 8) && *(int *)((char *)kit + 12))) {
                failed = 0;
                for (shapeKind = 0; shapeKind < 16; shapeKind++) {
                    thisFileName = (void *)spriteShapeFileNames[shapeKind];
                    if (WriteSpriteShapeFile(shapeKind, thisFileName)) {
                        InitFileSettings(0, fileOptions);
                        *(int *)((char *)kit + shapeKind * 4 + 16) = (int)LoadPolygonFile((GraphicsLoadOptions *)fileOptions, 0, thisFileName);
                        if (*(int *)((char *)kit + shapeKind * 4 + 16)) {
                        } else {
                            failed = 1;
                            break;
                        }
                    } else {
                        failed = 1;
                        break;
                    }
                }
                CreateSpriteIndexTables(indexCountLocal, kit);
            }
        }
    }
    if (failed) {
        FreeSpriteKit((int *)kit);
        kit = 0;
    }
    return kit;
}

/* WHAT IT DOES: Starts a new round of the pools of a sprite kit.
 * HOW: Marks the blocks of three pools as free, those of the instances and the two kinds of
 *      drawing blocks; the sprites themselves stay. Two more values of the kit become 0.
 * Entry: kit the kit or 0.
 * Exit: nothing. */
/* @implements 0x00670912 ff7 ResetSpriteKit */
void ResetSpriteKit(SoftwareRenderer *kit)
{
    if (kit) {
        ResetBlockPool((BlockPool *)*(int *)((char *)kit + 4));
        ResetBlockPool((BlockPool *)*(int *)((char *)kit + 8));
        ResetBlockPool((BlockPool *)*(int *)((char *)kit + 12));
        kit->roundValueA = 0;
        kit->roundValueB = 0;
    }
}

/* WHAT IT DOES: Empties the pools of a sprite kit.
 * HOW: As ResetSpriteKit, but the pools that were added later are freed too.
 * Entry: kit the kit or 0.
 * Exit: nothing. */
/* @implements 0x0067095E ff7 EmptySpriteKit */
void EmptySpriteKit(int kit)
{
    if (kit) {
        TrimBlockPool((BlockPool *)*(int *)((char *)kit + 4));
        TrimBlockPool((BlockPool *)*(int *)((char *)kit + 8));
        TrimBlockPool((BlockPool *)*(int *)((char *)kit + 12));
    }
}

/* WHAT IT DOES: Frees a sprite.
 * HOW: The polygon set leaves the layer; then the render state with its texture, the matrices,
 *      the polygon set, the grid and the ready corners are freed and the sprite goes back to
 *      the pool of its kit. The image goes too when the sprite owns it.
 * Entry: sprite the sprite or 0.
 * Exit: nothing. */
/* @implements 0x00670996 ff7 FreeSprite */
void FreeSprite(DrawingList *sprite)
{
    DrawingList *block;

    if (sprite && *(int *)((char *)sprite + 44)) {
        RemoveFromLayer((PolygonSet *)*(int *)((char *)sprite + 20), (GraphicsState *)*(int *)((char *)*(int *)((char *)sprite + 44) + 108));
        FreeRenderStateWithTexture(*(int *)((char *)sprite + 24), *(int *)((char *)sprite + 12));
        FreeMatrixSet((MatrixSet *)*(int *)((char *)sprite + 16));
        FreePolygonSet((PolygonSet *)*(int *)((char *)sprite + 20));
        FreePictureGrid((FreedPictureGrid *)*(int *)((char *)sprite + 28));
        FreeMemory((int)sprite->cornerStore, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 750);
        block = sprite;
        ReturnPoolBlock(block, (BlockPool *)*(int *)*(int *)((char *)sprite + 44));
    }
}

/* WHAT IT DOES: Frees the sprite a pointer names and clears the pointer.
 * HOW: Calls FreeSprite when there is one.
 * Entry: spriteAddress the address of the pointer.
 * Exit: nothing. */
/* @implements 0x00670A45 ff7 FreeSpriteAt */
void FreeSpriteAt(int *spriteAddress)
{
    if (spriteAddress && *spriteAddress) {
        FreeSprite((DrawingList *)*spriteAddress);
        *spriteAddress = 0;
    }
}

/* WHAT IT DOES: Makes a sprite of a shape, with a texture when a name is given.
 * HOW: Shape 17, corners brought along, is made like 12, a flat square on the screen with a
 *      texture; 18 and 19 are lines, flat and smooth, and have no polygon data. The render
 *      state is plain or loads its texture, for which the folder of the options is entered and
 *      left again. The sprite comes from the pool of the kit and gets a matrix set, a polygon
 *      set made from the data of its shape, which goes into the layer, and the counter of the
 *      round. The size of one pixel of the texture is noted, and SetSpriteDrawMode chooses the
 *      functions of the driver. The size is also asked for while there is no sprite yet; that
 *      call always finds nothing.
 * Entry: clipOn 1 when the device has to clip the sprite; shapeKind the shape; options the load
 *        options; name the name of the texture file; kit the sprite kit.
 * Exit: the sprite, or 0. */
/* @implements 0x00670A6F ff7 CreateSprite */
DrawingList *CreateSprite(int clipOn, int shapeKind, GraphicsLoadOptions *options, char *name, SoftwareRenderer *kit)
{
    DrawingList *block;
    int spriteSize[2];
    int spriteWidth;
    int textureHeightNow;
    int worldMatrix;
    int matrixSet;
    int shapeData;
    int smoothSize[2];
    int thisSmoothWidth;
    int smoothHeightNow;
    int flatSize[2];
    int flatWidthValue;
    int curFlatHeight;
    int drawnInSpace;
    int ownOldFolder[50];
    int textureNumberHeld;
    int failed;
    DrawingList *spriteUsed;
    int hasShapeDataNow;
    void *keptKindKept;
    RenderStateForm *theRenderState;

    failed = 1;
    hasShapeDataNow = 1;
    keptKindKept = (void *)shapeKind;
    spriteUsed = 0;
    if (shapeKind == 17) {
        shapeKind = 12;
    }
    if (options && kit) {
        textureNumberHeld = 0;
        switch (shapeKind) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
            drawnInSpace = 0;
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
            drawnInSpace = 1;
            break;
        case 18:
        case 19:
            drawnInSpace = 0;
            break;
        default:
            drawnInSpace = 0;
        }
        switch (shapeKind) {
        case 0:
        case 1:
        case 8:
        case 9:
            theRenderState = (RenderStateForm *)NewPlainRenderState(0, options, (int)kit->graphics);
            break;
        case 2:
        case 3:
        case 10:
        case 11:
            theRenderState = (RenderStateForm *)NewPlainRenderState(1, options, (int)kit->graphics);
            break;
        case 4:
        case 5:
        case 12:
        case 13:
            if (options && options->path) {
                ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)options->path, (u8 *)ownOldFolder);
            }
            theRenderState = (RenderStateForm *)LoadTexturedRenderState(textureNumberHeld, 0, (int)name, options, kit->graphics);
            if (options && options->path) {
                ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)ownOldFolder, 0);
            }
            if (GetSpriteTextureSize((SpriteTextureSize *)flatSize, spriteUsed)) {
                spriteUsed->texelWidth = 1.0f / (float)flatWidthValue;
                spriteUsed->texelHeight = 1.0f / (float)curFlatHeight;
            }
            break;
        case 6:
        case 7:
        case 14:
        case 15:
            if (options && options->path) {
                ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)options->path, (u8 *)ownOldFolder);
            }
            theRenderState = (RenderStateForm *)LoadTexturedRenderState(textureNumberHeld, 1, (int)name, options, kit->graphics);
            if (options && options->path) {
                ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)ownOldFolder, 0);
            }
            if (GetSpriteTextureSize((SpriteTextureSize *)smoothSize, spriteUsed)) {
                spriteUsed->texelWidth = 1.0f / (float)thisSmoothWidth;
                spriteUsed->texelHeight = 1.0f / (float)smoothHeightNow;
            }
            break;
        case 18:
            theRenderState = (RenderStateForm *)NewPlainRenderState(0, options, (int)kit->graphics);
            hasShapeDataNow = 0;
            break;
        case 19:
            theRenderState = (RenderStateForm *)NewPlainRenderState(1, options, (int)kit->graphics);
            hasShapeDataNow = 0;
        }
        if (theRenderState) {
            block = (DrawingList *)TakePoolBlock((BlockPool *)*(int *)kit);
            spriteUsed = block;
            if (spriteUsed) {
                ClearMemory(224, (int)spriteUsed);
                *(int *)spriteUsed = (int)keptKindKept;
                *(int *)((char *)spriteUsed + 12) = (int)theRenderState;
                *(int *)((char *)spriteUsed + 4) = options->matrixCount > 0;
                spriteUsed->freesTexture = 1;
                if (options->readyImage) {
                    spriteUsed->freesTexture = 0.0f;
                }
                *(int *)((char *)spriteUsed + 44) = (int)kit;
                spriteUsed->frameNumber = kit->graphics->instancePool;
                if (options->frameCounter) {
                    spriteUsed->frameNumber = options->frameCounter;
                }
                shapeData = 0;
                if (hasShapeDataNow) {
                    shapeData = *(int *)((char *)kit + shapeKind * 4 + 16);
                }
                if (shapeData) {
                    matrixSet = (int)NewMatrixSet(options->matrixCount);
                    if (matrixSet) {
                        worldMatrix = (int)NewMatrix();
                        if (worldMatrix) {
                            SetTransformMatrix(0, worldMatrix, matrixSet, kit->graphics);
                        }
                        *(int *)((char *)spriteUsed + 16) = matrixSet;
                        *(int *)((char *)spriteUsed + 20) = (int)PreparePolygonSet((MemoryBlock *)matrixSet, theRenderState, (PreparedPolygonData *)shapeData, options, kit->graphics);
                        if (*(int *)((char *)spriteUsed + 20)) {
                            *(int *)((char *)*(int *)((char *)spriteUsed + 20) + 28) = drawnInSpace;
                            if (*(int *)((char *)spriteUsed + 4)) {
                                *(int *)((char *)*(int *)((char *)spriteUsed + 20) + 20) = 1;
                            }
                            *(int *)((char *)*(int *)((char *)spriteUsed + 20) + 4) = clipOn;
                            AddToLayer(*(int *)((char *)spriteUsed + 20), kit->graphics);
                            failed = 0;
                        }
                    }
                } else {
                    *(int *)((char *)spriteUsed + 20) = (int)PreparePolygonSet(0, theRenderState, 0, options, kit->graphics);
                    if (*(int *)((char *)spriteUsed + 20)) {
                        failed = 0;
                    }
                }
                switch (shapeKind) {
                case 4:
                case 5:
                case 6:
                case 7:
                case 12:
                case 13:
                case 14:
                case 15:
                    if (GetSpriteTextureSize((SpriteTextureSize *)spriteSize, spriteUsed)) {
                        spriteUsed->texelWidth = 1.0f / (float)spriteWidth;
                        spriteUsed->texelHeight = 1.0f / (float)textureHeightNow;
                    }
                }
                SetSpriteDrawMode(options->stateFlags, spriteUsed);
            }
            if (failed) {
                FreeSprite(spriteUsed);
                spriteUsed = 0;
            }
        }
    }
    return spriteUsed;
}

/* WHAT IT DOES: Chooses whether the device clips a sprite at the edges of the view.
 * HOW: Stores the switch in the polygon set of the sprite. Nothing calls it.
 * Entry: clipOn 1 or 0; sprite the sprite or 0.
 * Exit: nothing. */
/* @implements 0x00671051 ff7 SetSpriteClipping */
void SetSpriteClipping(int clipOn, ClippedSprite *sprite)
{
    if (sprite && sprite->polygonSet) {
        sprite->polygonSet->clipOn = clipOn;
    }
}

/* WHAT IT DOES: Shows or hides a sprite.
 * HOW: Stores the switch in the polygon set of the sprite. Nothing calls it.
 * Entry: shown 1 or 0; sprite the sprite or 0.
 * Exit: nothing. */
/* @implements 0x00671071 ff7 SetSpriteShown */
void SetSpriteShown(int shown, ShownSprite *sprite)
{
    if (sprite && sprite->polygonSet) {
        *sprite->polygonSet = shown;
    }
}

/* WHAT IT DOES: Starts the quads of a sprite anew.
 * HOW: Only for a sprite of kind 17 with a grid: the blocks with the corners of its quads are
 *      marked as free.
 * Entry: sprite the sprite.
 * Exit: nothing. */
/* @implements 0x00671090 ff7 ResetSpriteQuads */
void ResetSpriteQuads(DrawingList *sprite)
{
    if ((int)sprite->kind == 17 && sprite->spriteGrid) {
        ResetBlockPool(sprite->spriteGrid->cornerPool);
    }
}

/* WHAT IT DOES: Empties the list of the instances of a sprite.
 * HOW: The count and the round of the list become 0, so that the next instance begins a new
 *      list, and the quads start anew.
 * Entry: sprite the sprite or 0.
 * Exit: nothing. */
/* @implements 0x006710B8 ff7 ResetSprite */
void ResetSprite(DrawingList *sprite)
{
    SpriteInstanceCounts *instances;

    if (sprite && *(int *)((char *)sprite + 20)) {
        instances = (SpriteInstanceCounts *)(*(int *)((char *)sprite + 20) + 20);
        instances->instanceCount = 0;
        instances->round = 0;
        sprite->lastFrame = 0;
        ResetSpriteQuads(sprite);
    }
}

/* WHAT IT DOES: Writes the corners, colours and texture places of an instance into the vertices
 *      of its sprite.
 * HOW: The vertices of the only part are locked, three for the shapes up to 7 and four for the
 *      others. Shapes on the screen take the division by the distance from the instance; those
 *      in space get 0 there. The texture places are written only for shapes with a texture. The
 *      address of the normals is moved along but not used. The palette of the instance is
 *      chosen first, unless the triangles go to the list sorted by depth.
 * Entry: sorted 1 when the triangles are to be sorted by depth; renderState the render state
 *        with the texture; instance the instance.
 * Exit: the vertices of the sprite hold the instance. */
/* @implements 0x00671105 ff7 FillSpriteVertices */
void FillSpriteVertices(int sorted, RenderStateForm *renderState, SpriteInstance *instance)
{
    ScreenVertex *vertex_ref;
    int the_extra_vertex;
    ScreenVertex *vertex_here;
    int thisExtraPlace;
    ScreenVertex *vertexLocal;
    int theExtraPlace;
    ScreenVertex *vertexPtr;
    int extraVertexHeld;
    ScreenVertex *vertexNow;
    int thisExtraVertex;
    ScreenVertex *target;
    int extraPlace;
    int cornerCount;
    InstanceSpriteKit *thisKit;
    int i;
    SpriteOwner *sprite;
    LockedVertices *locked;
    DrawnPolygonSet *polygonSet;

    sprite = instance->owner;
    if (sprite) {
        thisKit = sprite->kit;
        if (thisKit) {
            polygonSet = (DrawnPolygonSet *)sprite->polygonSet;
            locked = LockVertexBuffer(0, polygonSet, thisKit->graphics);
            if (locked) {
                if (!sorted) {
                    SelectTexturePalette(instance->paletteNumber, renderState);
                }
                if (instance->shapeKind <= 7) {
                    cornerCount = 3;
                } else {
                    cornerCount = 4;
                }
                switch (instance->shapeKind) {
                case 0:
                case 8:
                    target = locked->vertices;
                    extraPlace = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)target = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)target + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)target + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(int *)((char *)target + 12) = *(int *)((char *)instance + i * 4 + 108);
                        target->colour = *(int *)((char *)instance + i * 4 + 92);
                        extraPlace += 32;
                        target++;
                    }
                    break;
                case 1:
                case 9:
                    vertexNow = locked->vertices;
                    thisExtraVertex = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)vertexNow = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)vertexNow + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)vertexNow + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(float *)&vertexNow->rhw = 0.0f;
                        vertexNow->colour = *(int *)((char *)instance + i * 4 + 92);
                        thisExtraVertex += 32;
                        vertexNow++;
                    }
                    break;
                case 2:
                case 10:
                    vertexPtr = locked->vertices;
                    extraVertexHeld = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)vertexPtr = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)vertexPtr + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)vertexPtr + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(int *)((char *)vertexPtr + 12) = *(int *)((char *)instance + i * 4 + 108);
                        vertexPtr->colour = *(int *)((char *)instance + i * 4 + 92);
                        extraVertexHeld += 32;
                        vertexPtr++;
                    }
                    break;
                case 3:
                case 11:
                    vertexLocal = locked->vertices;
                    theExtraPlace = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)vertexLocal = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)vertexLocal + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)vertexLocal + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(float *)&vertexLocal->rhw = 0.0f;
                        vertexLocal->colour = *(int *)((char *)instance + i * 4 + 92);
                        theExtraPlace += 32;
                        vertexLocal++;
                    }
                    break;
                case 4:
                case 6:
                case 12:
                case 14:
                    vertex_here = locked->vertices;
                    thisExtraPlace = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)vertex_here = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)vertex_here + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)vertex_here + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(int *)((char *)vertex_here + 12) = *(int *)((char *)instance + i * 4 + 108);
                        vertex_here->colour = *(int *)((char *)instance + i * 4 + 92);
                        *(int *)((char *)vertex_here + 24) = *(int *)((char *)instance + i * 8 + 60);
                        *(int *)((char *)vertex_here + 28) = *(int *)((char *)instance + i * 8 + 64);
                        thisExtraPlace += 32;
                        vertex_here++;
                    }
                    break;
                case 5:
                case 7:
                case 13:
                case 15:
                    vertex_ref = locked->vertices;
                    the_extra_vertex = locked->extraVertices;
                    for (i = 0; i < cornerCount; i++) {
                        *(int *)vertex_ref = *(int *)((char *)instance + i * 12 + 12);
                        *(int *)((char *)vertex_ref + 4) = *(int *)((char *)instance + i * 12 + 16);
                        *(int *)((char *)vertex_ref + 8) = *(int *)((char *)instance + i * 12 + 20);
                        *(float *)&vertex_ref->rhw = 0.0f;
                        vertex_ref->colour = *(int *)((char *)instance + i * 4 + 92);
                        *(int *)((char *)vertex_ref + 24) = *(int *)((char *)instance + i * 8 + 60);
                        *(int *)((char *)vertex_ref + 28) = *(int *)((char *)instance + i * 8 + 64);
                        the_extra_vertex += 32;
                        vertex_ref++;
                    }
                }
                UnlockVertexBuffer(0, polygonSet, thisKit->graphics);
            }
        }
    }
}

/* WHAT IT DOES: Adds an instance to a sprite and gives its list entry.
 * HOW: The instance comes from the pool of the kit and gets the sprite and the kind of its
 *      shape; the entry goes into the list of the polygon set and is marked as kind 2, a shape
 *      of a sprite. Only sprites made with a list of instances can take one.
 * Entry: sprite the sprite.
 * Exit: the list entry, whose third value is the address of the instance, or 0. */
/* @implements 0x006715EB ff7 AddSpriteInstance */
Matrix4 *AddSpriteInstance(DrawingList *sprite)
{
    NewSpriteInstance *block;
    NewSpriteInstance *theInstance;
    void *graphics;
    SpriteKitGraphics *curKit;
    Matrix4 *listEntry;

    listEntry = 0;
    if (sprite && *(int *)((char *)sprite + 44)) {
        curKit = (SpriteKitGraphics *)*(int *)((char *)sprite + 44);
        if (*(int *)((char *)sprite + 4)) {
            graphics = curKit->graphics;
            block = (NewSpriteInstance *)TakePoolBlock((BlockPool *)*(int *)((char *)curKit + 4));
            theInstance = block;
            if (theInstance) {
                theInstance->shapeKind = *(float *)&sprite->kind;
                theInstance->startValue = 0.0f;
                *(int *)theInstance = (int)sprite;
                listEntry = AddInstance((InstanceList *)(*(int *)((char *)sprite + 20) + 20), (InstancePool *)*(int *)((char *)*(int *)((char *)sprite + 20) + 40));
                if (listEntry) {
                    *(int *)&listEntry->m01 = 2;
                    *(int *)((char *)listEntry + 8) = (int)theInstance;
                }
            }
        }
    }
    return listEntry;
}

/* WHAT IT DOES: Adds a rectangle in one colour to a sprite.
 * HOW: The corners go in the order top left, bottom left, top right, bottom right, all with the
 *      same colour and depth and with 1 for the division by the distance.
 * Entry: x, y, width and height the rectangle; colour; notUsed is not looked at; depth the
 *        depth as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x006716A4 ff7 AddPlainRect */
void *AddPlainRect(int x, int y, int width, int height, int colour, int notUsed, int depth, DrawingList *sprite)
{
    int iHere;
    float topVal;
    float left;
    float rectHeight;
    float rectWidth;
    int rhw;
    int instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        rhw = 0x3f800000;
        iHere = 0;
        instance = *(int *)((char *)listEntry + 8);
        left = (float)x;
        topVal = (float)y;
        rectWidth = (float)width;
        rectHeight = (float)height;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&topVal;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(float *)((char *)instance + iHere * 12 + 16) = topVal + rectHeight;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(float *)((char *)instance + iHere * 12 + 12) = left + rectWidth;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&topVal;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(float *)((char *)instance + iHere * 12 + 12) = left + rectWidth;
        *(float *)((char *)instance + iHere * 12 + 16) = topVal + rectHeight;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
    }
    return (void *)instance;
}

/* WHAT IT DOES: Adds a rectangle with a colour for each corner to a sprite.
 * HOW: As AddPlainRect, but each corner takes its own colour.
 * Entry: x, y, width and height the rectangle; topLeft, bottomLeft, topRight and bottomRight
 *        the colours; notUsed is not looked at; depth the depth as the bits of a float; sprite
 *        the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x0067184F ff7 AddShadedRect */
int AddShadedRect(int x, int y, int width, int height, void *topLeft, void *bottomLeft, void *topRight, void *bottomRight, int notUsed, void *depth, DrawingList *sprite)
{
    int iHere;
    float topVal;
    float left;
    float rectHeight;
    float rectWidth;
    int rhw;
    int instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        rhw = 0x3f800000;
        iHere = 0;
        instance = *(int *)((char *)listEntry + 8);
        left = (float)x;
        topVal = (float)y;
        rectWidth = (float)width;
        rectHeight = (float)height;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&topVal;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)topLeft;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(float *)((char *)instance + iHere * 12 + 16) = topVal + rectHeight;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)bottomLeft;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(float *)((char *)instance + iHere * 12 + 12) = left + rectWidth;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&topVal;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)topRight;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(float *)((char *)instance + iHere * 12 + 12) = left + rectWidth;
        *(float *)((char *)instance + iHere * 12 + 16) = topVal + rectHeight;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)bottomRight;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
    }
    return instance;
}

/* WHAT IT DOES: Adds a rectangle with a texture to a sprite.
 * HOW: The place in the texture is given in pixels and turned into parts of the whole. Flag
 *      0x10000 mirrors the picture from left to right, 0x20000 turns it upside down, and the
 *      low byte of the flags is the number of the palette. The colour is white.
 * Entry: x, y, width and height the rectangle; sourceX, sourceY, sourceWidth and sourceHeight
 *        the place in the texture; paletteAndFlags; depth and rhw, the division by the
 *        distance, as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x006719FA ff7 AddTexturedRect */
SpritePaletteChoice *AddTexturedRect(int x, int y, int width, int height, int sourceX, int sourceY, int sourceWidth, int sourceHeight, int paletteAndFlags, int depth, int rhw, DrawingList *sprite)
{
    float topVValue;
    float thisRight;
    float bottom;
    int iHere;
    float left;
    float top;
    float rightU;
    float myLeftU;
    float sourceV;
    float thisSourceU;
    float ownPartWidth;
    float thisVHeight;
    float bottomV;
    SpritePaletteChoice *instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        thisSourceU = (float)sourceX * sprite->texelWidth;
        sourceV = (float)sourceY * sprite->texelHeight;
        ownPartWidth = (float)sourceWidth * sprite->texelWidth;
        thisVHeight = (float)sourceHeight * sprite->texelHeight;
        iHere = 0;
        instance = (SpritePaletteChoice *)*(int *)((char *)listEntry + 8);
        if (paletteAndFlags & 0x10000) {
            rightU = thisSourceU;
            myLeftU = thisSourceU + ownPartWidth;
        } else {
            myLeftU = thisSourceU;
            rightU = thisSourceU + ownPartWidth;
        }
        if (paletteAndFlags & 0x20000) {
            bottomV = sourceV;
            topVValue = sourceV + thisVHeight;
        } else {
            topVValue = sourceV;
            bottomV = sourceV + thisVHeight;
        }
        left = (float)x;
        top = (float)y;
        thisRight = (float)width + left;
        bottom = (float)height + top;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = -1;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = -1;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = -1;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = depth;
        *(int *)((char *)instance + iHere * 4 + 92) = -1;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        instance->paletteNumber = paletteAndFlags & 0xff;
    }
    return instance;
}

/* WHAT IT DOES: Adds a rectangle with a texture and a colour of its own to a sprite.
 * HOW: As AddTexturedRect, but all four corners take the colour in place of white.
 * Entry: x, y, width and height the rectangle; sourceX, sourceY, sourceWidth and sourceHeight
 *        the place in the texture; colour; paletteAndFlags; depth and rhw, the division by the
 *        distance, as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x00671C9F ff7 AddTintedTexturedRect */
SpritePaletteChoice *AddTintedTexturedRect(int x, int y, int width, int height, int sourceX, int sourceY, int sourceWidth, int sourceHeight, int colour, int paletteAndFlags, void *depth, int rhw, DrawingList *sprite)
{
    float topVValue;
    float thisRight;
    float bottom;
    int iHere;
    float left;
    float top;
    float rightU;
    float myLeftU;
    float sourceV;
    float thisSourceU;
    float ownPartWidth;
    float thisVHeight;
    float bottomV;
    SpritePaletteChoice *instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        thisSourceU = (float)sourceX * sprite->texelWidth;
        sourceV = (float)sourceY * sprite->texelHeight;
        ownPartWidth = (float)sourceWidth * sprite->texelWidth;
        thisVHeight = (float)sourceHeight * sprite->texelHeight;
        iHere = 0;
        instance = (SpritePaletteChoice *)*(int *)((char *)listEntry + 8);
        if (paletteAndFlags & 0x10000) {
            rightU = thisSourceU;
            myLeftU = thisSourceU + ownPartWidth;
        } else {
            myLeftU = thisSourceU;
            rightU = thisSourceU + ownPartWidth;
        }
        if (paletteAndFlags & 0x20000) {
            bottomV = sourceV;
            topVValue = sourceV + thisVHeight;
        } else {
            topVValue = sourceV;
            bottomV = sourceV + thisVHeight;
        }
        left = (float)x;
        top = (float)y;
        thisRight = (float)width + left;
        bottom = (float)height + top;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = colour;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = rhw;
        instance->paletteNumber = paletteAndFlags & 0xff;
    }
    return instance;
}

/* WHAT IT DOES: Adds a rectangle with a texture and a colour for each corner to a sprite.
 * HOW: As AddTexturedRect, but each corner takes its own colour in place of white. Nothing
 *      calls it.
 * Entry: x, y, width and height the rectangle; sourceX, sourceY, sourceWidth and sourceHeight
 *        the place in the texture; topLeft, bottomLeft, topRight and bottomRight the colours;
 *        paletteAndFlags; depth and rhw, the division by the distance, as the bits of a float;
 *        sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x00671F41 ff7 AddShadedTexturedRect */
ShadedRectPalette *AddShadedTexturedRect(int x, int y, int width, int height, int sourceX, int sourceY, int sourceWidth, int sourceHeight, void *topLeft, void *bottomLeft, void *topRight, void *bottomRight, int paletteAndFlags, void *depth, void *rhw, DrawingList *sprite)
{
    float topVValue;
    float thisRight;
    float bottom;
    int iHere;
    float left;
    float top;
    float rightU;
    float myLeftU;
    float sourceV;
    float thisSourceU;
    float ownPartWidth;
    float thisVHeight;
    float bottomV;
    ShadedRectPalette *instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        thisSourceU = (float)sourceX * sprite->texelWidth;
        sourceV = (float)sourceY * sprite->texelHeight;
        ownPartWidth = (float)sourceWidth * sprite->texelWidth;
        thisVHeight = (float)sourceHeight * sprite->texelHeight;
        iHere = 0;
        instance = (ShadedRectPalette *)*(int *)((char *)listEntry + 8);
        if (paletteAndFlags & 0x10000) {
            rightU = thisSourceU;
            myLeftU = thisSourceU + ownPartWidth;
        } else {
            myLeftU = thisSourceU;
            rightU = thisSourceU + ownPartWidth;
        }
        if (paletteAndFlags & 0x20000) {
            bottomV = sourceV;
            topVValue = sourceV + thisVHeight;
        } else {
            topVValue = sourceV;
            bottomV = sourceV + thisVHeight;
        }
        left = (float)x;
        top = (float)y;
        thisRight = (float)width + left;
        bottom = (float)height + top;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)topLeft;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = (int)rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&left;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)bottomLeft;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&myLeftU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = (int)rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&top;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)topRight;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&topVValue;
        *(int *)((char *)instance + iHere * 4 + 108) = (int)rhw;
        iHere++;
        *(int *)((char *)instance + iHere * 12 + 12) = *(int *)&thisRight;
        *(int *)((char *)instance + iHere * 12 + 16) = *(int *)&bottom;
        *(int *)((char *)instance + iHere * 12 + 20) = (int)depth;
        *(int *)((char *)instance + iHere * 4 + 92) = (int)bottomRight;
        *(int *)((char *)instance + iHere * 8 + 60) = *(int *)&rightU;
        *(int *)((char *)instance + iHere * 8 + 64) = *(int *)&bottomV;
        *(int *)((char *)instance + iHere * 4 + 108) = (int)rhw;
        instance->paletteNumber = paletteAndFlags & 0xff;
    }
    return instance;
}

/* WHAT IT DOES: Adds a triangle in one colour to a sprite.
 * HOW: The three corners take the same colour and depth and 1 for the division by the distance.
 *      Nothing calls it.
 * Entry: x1, y1, x2, y2, x3 and y3 the corners; colour; notUsed is not looked at; depth the
 *        depth as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x006721E3 ff7 AddPlainTriangle */
int AddPlainTriangle(int x1, int y1, int x2, int y2, int x3, int y3, void *colour, int notUsed, void *depth, DrawingList *sprite)
{
    int i;
    int rhw;
    int instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        rhw = 0x3f800000;
        i = 0;
        instance = *(int *)((char *)listEntry + 8);
        *(float *)((char *)instance + i * 12 + 12) = (float)x1;
        *(float *)((char *)instance + i * 12 + 16) = (float)y1;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x2;
        *(float *)((char *)instance + i * 12 + 16) = (float)y2;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x3;
        *(float *)((char *)instance + i * 12 + 16) = (float)y3;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
    }
    return instance;
}

/* WHAT IT DOES: Adds a triangle with a colour for each corner to a sprite.
 * HOW: As AddPlainTriangle, but each corner takes its own colour. Nothing calls it.
 * Entry: x1, y1, x2, y2, x3 and y3 the corners; colour1, colour2 and colour3; notUsed is not
 *        looked at; depth the depth as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x00672317 ff7 AddShadedTriangle */
int AddShadedTriangle(int x1, int y1, int x2, int y2, int x3, int y3, void *colour1, void *colour2, void *colour3, int notUsed, void *depth, DrawingList *sprite)
{
    int i;
    int rhw;
    int instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        rhw = 0x3f800000;
        i = 0;
        instance = *(int *)((char *)listEntry + 8);
        *(float *)((char *)instance + i * 12 + 12) = (float)x1;
        *(float *)((char *)instance + i * 12 + 16) = (float)y1;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour1;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x2;
        *(float *)((char *)instance + i * 12 + 16) = (float)y2;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour2;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x3;
        *(float *)((char *)instance + i * 12 + 16) = (float)y3;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = (int)colour3;
        *(int *)((char *)instance + i * 4 + 108) = rhw;
    }
    return instance;
}

/* WHAT IT DOES: Adds a triangle with a texture to a sprite.
 * HOW: The texture places are given ready, as parts of the whole, and copied; the colour is
 *      white. Nothing calls it.
 * Entry: x1, y1, x2, y2, x3 and y3 the corners; u1, v1, u2, v2, u3 and v3 their places in the
 *        texture as the bits of floats; paletteNumber; depth and rhw, the division by the
 *        distance, as the bits of a float; sprite the sprite.
 * Exit: the instance, or 0. */
/* @implements 0x0067244B ff7 AddTexturedTriangle */
TrianglePalette *AddTexturedTriangle(int x1, int y1, int x2, int y2, int x3, int y3, void *u1, MemoryBlock *v1, void *u2, MemoryBlock *v2, void *u3, MemoryBlock *v3, u8 paletteNumber, void *depth, void *rhw, DrawingList *sprite)
{
    int i;
    TrianglePalette *instance;
    int listEntry;

    instance = 0;
    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        i = 0;
        instance = (TrianglePalette *)*(int *)((char *)listEntry + 8);
        *(float *)((char *)instance + i * 12 + 12) = (float)x1;
        *(float *)((char *)instance + i * 12 + 16) = (float)y1;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = -1;
        *(int *)((char *)instance + i * 8 + 60) = (int)u1;
        *(int *)((char *)instance + i * 8 + 64) = (int)v1;
        *(int *)((char *)instance + i * 4 + 108) = (int)rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x2;
        *(float *)((char *)instance + i * 12 + 16) = (float)y2;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = -1;
        *(int *)((char *)instance + i * 8 + 60) = (int)u2;
        *(int *)((char *)instance + i * 8 + 64) = (int)v2;
        *(int *)((char *)instance + i * 4 + 108) = (int)rhw;
        i++;
        *(float *)((char *)instance + i * 12 + 12) = (float)x3;
        *(float *)((char *)instance + i * 12 + 16) = (float)y3;
        *(int *)((char *)instance + i * 12 + 20) = (int)depth;
        *(int *)((char *)instance + i * 4 + 92) = -1;
        *(int *)((char *)instance + i * 8 + 60) = (int)u3;
        *(int *)((char *)instance + i * 8 + 64) = (int)v3;
        *(int *)((char *)instance + i * 4 + 108) = (int)rhw;
        instance->paletteNumber = (void *)paletteNumber;
    }
    return instance;
}

/* WHAT IT DOES: Adds an instance to a sprite and gives the addresses of its matrix and corners.
 * HOW: The caller fills both himself. When no instance could be added the handle stays as it
 *      was.
 * Entry: handle the record that takes the two addresses; sprite the sprite.
 * Exit: nothing. */
/* @implements 0x006725DB ff7 AddRawSpriteInstance */
void AddRawSpriteInstance(QuadHandle *handle, DrawingList *sprite)
{
    int listEntry;

    listEntry = (int)AddSpriteInstance(sprite);
    if (listEntry) {
        handle->matrix = (Matrix4 *)(listEntry + 12);
        handle->vertices = *(int *)((char *)listEntry + 8);
    }
}

/* WHAT IT DOES: Gives the kind of a sprite, the number of palettes and the size of its texture.
 * HOW: Reads the image of the texture. A sprite without a texture has the size 0; its number of
 *      palettes is left as it was.
 * Entry: size the record that is filled; sprite the sprite.
 * Exit: 1, or 0 without a sprite or an image. */
/* @implements 0x0067260F ff7 GetSpriteTextureSize */
int GetSpriteTextureSize(SpriteTextureSize *size, DrawingList *sprite)
{
    TextureImageData *image;
    int theFound;

    theFound = 0;
    if (sprite && sprite->renderSet) {
        size->shapeKind = (int)sprite->kind;
        if (sprite->renderSet->texture) {
            image = sprite->renderSet->texture->image;
            if (image) {
                size->paletteCount = image->paletteCount;
                size->width = image->width;
                size->height = image->height;
                theFound = 1;
            }
        } else {
            size->width = 0;
            size->height = 0;
            theFound = 1;
        }
    }
    return theFound;
}

/* WHAT IT DOES: Fills corners of pictures with the values that do not change.
 * HOW: The place and the texture place become 0, the depth is that of the grid, the division by
 *      the distance is 1, the colour white and the added colour black.
 * Entry: cornerCount how many; corners the corners; grid the grid of the sprite.
 * Exit: nothing. */
/* @implements 0x006726A8 ff7 InitPictureCorners */
void InitPictureCorners(int cornerCount, PictureCorner *corners, PictureGrid *grid)
{
    int i;
    PictureGrid *source;

    source = grid;
    if (source) {
        for (i = 0; i < cornerCount; i++) {
            corners->x = 0;
            corners->y = 0;
            corners->z = source->depth;
            corners->rhw = 0x3f800000;
            corners->colour = -1;
            corners->specular = -0x1000000;
            corners->u = 0;
            corners->v = 0;
            corners++;
        }
    }
}

/* WHAT IT DOES: Prepares all corners of a new pool of pictures; it is the set-up routine of
 *      that pool.
 * HOW: Four corners for each picture, handed to InitPictureCorners.
 * Entry: grid the grid of the sprite; pool the new pool.
 * Exit: nothing. */
/* @implements 0x00672734 ff7 InitPictureCornerPool */
void InitPictureCornerPool(PictureGrid *grid, CornerPoolMemory *pool)
{
    PictureGrid *pictureGrid;
    PictureCorner *corners;

    pictureGrid = grid;
    if (pictureGrid && pool) {
        corners = (PictureCorner *)pool->blocks;
        InitPictureCorners(pictureGrid->pictureCount * 4, corners, grid);
    }
}

/* WHAT IT DOES: Frees the grid of a sprite with its pool of corners.
 * HOW: The pool goes first, then the grid.
 * Entry: grid the grid or 0.
 * Exit: nothing. */
/* @implements 0x00672773 ff7 FreePictureGrid */
void FreePictureGrid(FreedPictureGrid *grid)
{
    if (grid) {
        FreeBlockPool(grid->cornerPool);
        FreeMemory((int)grid, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x922);
    }
}

/* WHAT IT DOES: Makes a sprite that draws pictures of one size cut from a texture.
 * HOW: The sprite is of kind 17, squares that bring their corners along. Its grid keeps the
 *      size on the screen, the size of a cell in the texture, both also as parts of the whole
 *      texture, and the depth, and has a pool with four corners for each picture. When flag
 *      0x200000 of the options is set there is only one ready set of corners, and each picture
 *      is drawn at once in place of being listed. The grid is lost when the size of the texture
 *      is not known.
 * Entry: width and height the size on the screen; cellWidth and cellHeight the size of a cell;
 *        pictureCount how many pictures the first pool holds; depth the depth as the bits of a
 *        float; clipOn 1 when the device has to clip; options the load options; name the name
 *        of the texture file; kit the sprite kit.
 * Exit: the sprite, or 0. */
/* @implements 0x006727A3 ff7 CreatePictureGridSprite */
DrawingList *CreatePictureGridSprite(int width, int height, int cellWidth, int cellHeight, int pictureCount, void *depth, int clipOn, GraphicsLoadOptions *options, int name, SoftwareRenderer *kit)
{
    PictureCorner *theReadyCorners;
    PictureGrid *cornerGrid;
    int theTextureSize[2];
    int textureWidth;
    int textureHeightHere;
    PictureGrid *grid;
    DrawingList *sprite;
    PictureGrid *setupGrid;

    sprite = CreateSprite(clipOn, 17, options, (char *)name, kit);
    if (sprite) {
        grid = (PictureGrid *)AllocateClearedMemory(1, 60, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x931);
        if (grid) {
            *(int *)grid = width;
            *(int *)((char *)grid + 4) = height;
            grid->screenWidth = (float)width;
            grid->screenHeight = (float)height;
            if (GetSpriteTextureSize((SpriteTextureSize *)theTextureSize, sprite)) {
                *(int *)((char *)grid + 16) = textureWidth;
                *(int *)((char *)grid + 20) = textureHeightHere;
                grid->texelWidth = 1.0f / (float)textureWidth;
                grid->texelHeight = 1.0f / (float)textureHeightHere;
                grid->cellTexels = (void *)cellWidth;
                *(int *)((char *)grid + 36) = cellHeight;
                grid->cellU = (float)cellWidth * grid->texelWidth;
                grid->cellV = (float)cellHeight * grid->texelHeight;
                grid->depth = depth;
                grid->pictureCount = pictureCount;
                setupGrid = grid;
                grid->cornerPool = MakeBlockPoolWithSetup(128, pictureCount * 128, 0, setupGrid, (int)InitPictureCornerPool);
                if (options->flags & 0x200000) {
                    cornerGrid = grid;
                    sprite->drawsAtOnce = 1;
                    sprite->cornerStore = (PictureCorner *)AllocateClearedMemory(4, 32, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x955);
                    theReadyCorners = sprite->cornerStore;
                    if (theReadyCorners) {
                        InitPictureCorners(4, theReadyCorners, cornerGrid);
                    }
                }
                *(int *)((char *)sprite + 28) = (int)grid;
            }
        }
    }
    return sprite;
}

/* WHAT IT DOES: Adds a cell of a picture at a place on the screen.
 * HOW: When the sprite has ready corners they are filled and the picture is drawn at once. Else
 *      an instance is added, four corners come from the pool of the grid, and only their places
 *      and texture places are written. The corners go in the order top left, bottom left, top
 *      right, bottom right. The palette is number 0.
 * Entry: x and y the place on the screen; sourceX and sourceY the place in the texture in
 *        pixels; sprite a sprite made by CreatePictureGridSprite.
 * Exit: nothing. */
/* @implements 0x00672936 ff7 AddPictureQuad */
void AddPictureQuad(int x, int y, int sourceX, int sourceY, DrawingList *sprite)
{
    PolygonFile *block;
    float list_top_v_now;
    float listLeftU;
    float ownTopV;
    float leftU;
    PictureCorner *oneReadyCorner;
    PlainQuadInstance *theInstance;
    PlainQuadGrid *grid;
    float bottomHere;
    PolygonFile *curCorner;
    float right;
    float bottomV;
    float rightU;
    int listEntry;
    float thisLeft;
    float thisTop;

    if (sprite) {
        if (*(int *)((char *)sprite + 8)) {
            grid = (PlainQuadGrid *)*(int *)((char *)sprite + 28);
            oneReadyCorner = sprite->cornerStore;
            *(int *)((char *)*(int *)((char *)sprite + 20) + 84) = (int)oneReadyCorner;
            if (oneReadyCorner) {
                leftU = (float)sourceX * grid->texelWidth;
                ownTopV = (float)sourceY * grid->texelHeight;
                thisLeft = (float)x;
                thisTop = (float)y;
                oneReadyCorner->x = *(int *)&thisLeft;
                oneReadyCorner->y = *(int *)&thisTop;
                oneReadyCorner->u = *(int *)&leftU;
                oneReadyCorner->v = *(int *)&ownTopV;
                oneReadyCorner++;
                right = thisLeft + grid->screenWidth;
                bottomHere = thisTop + grid->screenHeight;
                rightU = leftU + grid->cellU;
                bottomV = ownTopV + grid->cellV;
                oneReadyCorner->x = *(int *)&thisLeft;
                oneReadyCorner->y = *(int *)&bottomHere;
                oneReadyCorner->u = *(int *)&leftU;
                oneReadyCorner->v = *(int *)&bottomV;
                oneReadyCorner++;
                oneReadyCorner->x = *(int *)&right;
                oneReadyCorner->y = *(int *)&thisTop;
                oneReadyCorner->u = *(int *)&rightU;
                oneReadyCorner->v = *(int *)&ownTopV;
                oneReadyCorner++;
                oneReadyCorner->x = *(int *)&right;
                oneReadyCorner->y = *(int *)&bottomHere;
                oneReadyCorner->u = *(int *)&rightU;
                oneReadyCorner->v = *(int *)&bottomV;
            }
            DrawPictureAtOnce((PicturePolygonSet *)*(int *)((char *)sprite + 20), GetGraphicsState());
        } else {
            listEntry = (int)AddSpriteInstance(sprite);
            grid = (PlainQuadGrid *)*(int *)((char *)sprite + 28);
            if (listEntry && grid) {
                block = (PolygonFile *)TakePoolBlock(grid->cornerPool);
                curCorner = block;
                if (curCorner) {
                    listLeftU = (float)sourceX * grid->texelWidth;
                    list_top_v_now = (float)sourceY * grid->texelHeight;
                    theInstance = (PlainQuadInstance *)*(int *)((char *)listEntry + 8);
                    theInstance->quadVertices = curCorner;
                    theInstance->paletteNumber = 0;
                    thisLeft = (float)x;
                    thisTop = (float)y;
                    curCorner->cornerX = thisLeft;
                    curCorner->cornerY = thisTop;
                    curCorner->cornerU = listLeftU;
                    curCorner->cornerV = list_top_v_now;
                    *(int *)&curCorner += 32;
                    right = thisLeft + grid->screenWidth;
                    bottomHere = thisTop + grid->screenHeight;
                    rightU = listLeftU + grid->cellU;
                    bottomV = list_top_v_now + grid->cellV;
                    curCorner->cornerX = thisLeft;
                    curCorner->cornerY = bottomHere;
                    curCorner->cornerU = listLeftU;
                    curCorner->cornerV = bottomV;
                    *(int *)&curCorner += 32;
                    curCorner->cornerX = right;
                    curCorner->cornerY = thisTop;
                    curCorner->cornerU = rightU;
                    curCorner->cornerV = list_top_v_now;
                    *(int *)&curCorner += 32;
                    curCorner->cornerX = right;
                    curCorner->cornerY = bottomHere;
                    curCorner->cornerU = rightU;
                    curCorner->cornerV = bottomV;
                }
            }
        }
    }
}

/* WHAT IT DOES: Adds a cell of a picture at a place on the screen and shows it with one of its
 *      palettes.
 * HOW: As AddPictureQuad, but the instance gets the number of the palette. A sprite that draws
 *      at once does not look at that number. Nothing calls it.
 * Entry: x and y the place on the screen; sourceX and sourceY the place in the texture in
 *        pixels; paletteNumber; sprite a sprite made by CreatePictureGridSprite.
 * Exit: nothing. */
/* @implements 0x00672BFC ff7 AddPaletteQuad */
void AddPaletteQuad(int x, int y, int sourceX, int sourceY, void *paletteNumber, DrawingList *sprite)
{
    PaletteQuadCorner *block;
    float list_top_v_now;
    float listLeftU;
    float ownTopV;
    float leftU;
    PictureCorner *oneReadyCorner;
    PaletteQuadInstance *theInstance;
    PaletteQuadGrid *grid;
    float bottomHere;
    PaletteQuadCorner *curCorner;
    float right;
    float bottomV;
    float rightU;
    int listEntry;
    float thisLeft;
    float thisTop;

    if (sprite) {
        if (*(int *)((char *)sprite + 8)) {
            grid = (PaletteQuadGrid *)*(int *)((char *)sprite + 28);
            oneReadyCorner = sprite->cornerStore;
            *(int *)((char *)*(int *)((char *)sprite + 20) + 84) = (int)oneReadyCorner;
            if (oneReadyCorner) {
                leftU = (float)sourceX * grid->texelWidth;
                ownTopV = (float)sourceY * grid->texelHeight;
                thisLeft = (float)x;
                thisTop = (float)y;
                oneReadyCorner->x = *(int *)&thisLeft;
                oneReadyCorner->y = *(int *)&thisTop;
                oneReadyCorner->u = *(int *)&leftU;
                oneReadyCorner->v = *(int *)&ownTopV;
                oneReadyCorner++;
                right = thisLeft + grid->screenWidth;
                bottomHere = thisTop + grid->screenHeight;
                rightU = leftU + grid->cellU;
                bottomV = ownTopV + grid->cellV;
                oneReadyCorner->x = *(int *)&thisLeft;
                oneReadyCorner->y = *(int *)&bottomHere;
                oneReadyCorner->u = *(int *)&leftU;
                oneReadyCorner->v = *(int *)&bottomV;
                oneReadyCorner++;
                oneReadyCorner->x = *(int *)&right;
                oneReadyCorner->y = *(int *)&thisTop;
                oneReadyCorner->u = *(int *)&rightU;
                oneReadyCorner->v = *(int *)&ownTopV;
                oneReadyCorner++;
                oneReadyCorner->x = *(int *)&right;
                oneReadyCorner->y = *(int *)&bottomHere;
                oneReadyCorner->u = *(int *)&rightU;
                oneReadyCorner->v = *(int *)&bottomV;
            }
            DrawPictureAtOnce((PicturePolygonSet *)*(int *)((char *)sprite + 20), GetGraphicsState());
        } else {
            listEntry = (int)AddSpriteInstance(sprite);
            grid = (PaletteQuadGrid *)*(int *)((char *)sprite + 28);
            if (listEntry && grid) {
                block = (PaletteQuadCorner *)TakePoolBlock(grid->cornerPool);
                curCorner = block;
                if (curCorner) {
                    listLeftU = (float)sourceX * grid->texelWidth;
                    list_top_v_now = (float)sourceY * grid->texelHeight;
                    theInstance = (PaletteQuadInstance *)*(int *)((char *)listEntry + 8);
                    theInstance->quadVertices = curCorner;
                    theInstance->paletteNumber = paletteNumber;
                    thisLeft = (float)x;
                    thisTop = (float)y;
                    curCorner->x = thisLeft;
                    curCorner->y = thisTop;
                    curCorner->u = listLeftU;
                    curCorner->v = list_top_v_now;
                    *(int *)&curCorner += 32;
                    right = thisLeft + grid->screenWidth;
                    bottomHere = thisTop + grid->screenHeight;
                    rightU = listLeftU + grid->cellU;
                    bottomV = list_top_v_now + grid->cellV;
                    curCorner->x = thisLeft;
                    curCorner->y = bottomHere;
                    curCorner->u = listLeftU;
                    curCorner->v = bottomV;
                    *(int *)&curCorner += 32;
                    curCorner->x = right;
                    curCorner->y = thisTop;
                    curCorner->u = rightU;
                    curCorner->v = list_top_v_now;
                    *(int *)&curCorner += 32;
                    curCorner->x = right;
                    curCorner->y = bottomHere;
                    curCorner->u = rightU;
                    curCorner->v = bottomV;
                }
            }
        }
    }
}

/* WHAT IT DOES: Adds a cell of a picture at a place on the screen and at a depth of its own.
 * HOW: As the listing half of AddPictureQuad, but each corner also gets the depth. Nothing
 *      calls it.
 * Entry: x and y the place on the screen; sourceX and sourceY the place in the texture in
 *        pixels; depth the depth as the bits of a float; sprite a sprite made by
 *        CreatePictureGridSprite.
 * Exit: nothing. */
/* @implements 0x00672EC1 ff7 AddDepthQuad */
void AddDepthQuad(int x, int y, int sourceX, int sourceY, void *depth, DrawingList *sprite)
{
    DepthQuadCorner *block;
    float ownTopV;
    float leftU;
    DepthQuadInstance *theInstance;
    DepthQuadGrid *grid;
    float bottomHere;
    DepthQuadCorner *curCorner;
    float right;
    float bottomV;
    float rightU;
    int listEntry;
    float thisLeft;
    float thisTop;

    if (sprite) {
        listEntry = (int)AddSpriteInstance(sprite);
        grid = (DepthQuadGrid *)*(int *)((char *)sprite + 28);
        if (listEntry && grid) {
            block = (DepthQuadCorner *)TakePoolBlock(grid->cornerPool);
            curCorner = block;
            if (curCorner) {
                leftU = (float)sourceX * grid->texelWidth;
                ownTopV = (float)sourceY * grid->texelHeight;
                theInstance = (DepthQuadInstance *)*(int *)((char *)listEntry + 8);
                theInstance->quadVertices = curCorner;
                theInstance->paletteNumber = 0;
                thisLeft = (float)x;
                thisTop = (float)y;
                curCorner->x = thisLeft;
                curCorner->y = thisTop;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = leftU;
                curCorner->v = ownTopV;
                *(int *)&curCorner += 32;
                right = thisLeft + grid->screenWidth;
                bottomHere = thisTop + grid->screenHeight;
                rightU = leftU + grid->cellU;
                bottomV = ownTopV + grid->cellV;
                curCorner->x = thisLeft;
                curCorner->y = bottomHere;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = leftU;
                curCorner->v = bottomV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = thisTop;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = rightU;
                curCorner->v = ownTopV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = bottomHere;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = rightU;
                curCorner->v = bottomV;
            }
        }
    }
}

/* WHAT IT DOES: Adds a cell of a picture at a place on the screen when the place in the texture
 *      is already a part of the whole.
 * HOW: As the listing half of AddPictureQuad, without turning pixels into parts. Nothing calls
 *      it.
 * Entry: x and y the place on the screen; sourceU and sourceV the place in the texture, 0 to 1;
 *        sprite a sprite made by CreatePictureGridSprite.
 * Exit: nothing. */
/* @implements 0x00673061 ff7 AddTexturePlaceQuad */
void AddTexturePlaceQuad(int x, int y, float sourceU, float sourceV, DrawingList *sprite)
{
    TexturePlaceQuadCorner *block;
    TexturePlaceQuadInstance *theInstance;
    TexturePlaceQuadGrid *grid;
    float bottomHere;
    TexturePlaceQuadCorner *curCorner;
    float right;
    float bottomV;
    float rightU;
    int listEntry;
    float thisLeft;
    float thisTop;

    if (sprite) {
        listEntry = (int)AddSpriteInstance(sprite);
        grid = (TexturePlaceQuadGrid *)*(int *)((char *)sprite + 28);
        if (listEntry && grid) {
            block = (TexturePlaceQuadCorner *)TakePoolBlock(grid->cornerPool);
            curCorner = block;
            if (curCorner) {
                theInstance = (TexturePlaceQuadInstance *)*(int *)((char *)listEntry + 8);
                theInstance->quadVertices = curCorner;
                theInstance->paletteNumber = 0;
                thisLeft = (float)x;
                thisTop = (float)y;
                curCorner->x = thisLeft;
                curCorner->y = thisTop;
                curCorner->u = sourceU;
                curCorner->v = sourceV;
                *(int *)&curCorner += 32;
                right = thisLeft + grid->screenWidth;
                bottomHere = thisTop + grid->screenHeight;
                rightU = sourceU + grid->cellU;
                bottomV = sourceV + grid->cellV;
                curCorner->x = thisLeft;
                curCorner->y = bottomHere;
                curCorner->u = sourceU;
                curCorner->v = bottomV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = thisTop;
                curCorner->u = rightU;
                curCorner->v = sourceV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = bottomHere;
                curCorner->u = rightU;
                curCorner->v = bottomV;
            }
        }
    }
}

/* WHAT IT DOES: Adds a cell of a picture at a depth of its own when the place in the texture is
 *      already a part of the whole.
 * HOW: AddTexturePlaceQuad with the depth written to each corner. Nothing calls it.
 * Entry: x and y the place on the screen; sourceU and sourceV the place in the texture, 0 to 1;
 *        depth the depth as the bits of a float; sprite a sprite made by
 *        CreatePictureGridSprite.
 * Exit: nothing. */
/* @implements 0x006731C5 ff7 AddTexturePlaceDepthQuad */
void AddTexturePlaceDepthQuad(int x, int y, float sourceU, float sourceV, void *depth, DrawingList *sprite)
{
    TexturePlaceDepthCorner *block;
    TexturePlaceDepthInstance *theInstance;
    PalettedTexture *grid;
    float bottomHere;
    TexturePlaceDepthCorner *curCorner;
    float right;
    float bottomV;
    float rightU;
    int listEntry;
    float thisLeft;
    float thisTop;

    if (sprite) {
        listEntry = (int)AddSpriteInstance(sprite);
        grid = (PalettedTexture *)*(int *)((char *)sprite + 28);
        if (listEntry && grid) {
            block = (TexturePlaceDepthCorner *)TakePoolBlock(grid->cornerPool);
            curCorner = block;
            if (curCorner) {
                theInstance = (TexturePlaceDepthInstance *)*(int *)((char *)listEntry + 8);
                theInstance->quadVertices = curCorner;
                theInstance->paletteNumber = 0;
                thisLeft = (float)x;
                thisTop = (float)y;
                curCorner->x = thisLeft;
                curCorner->y = thisTop;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = sourceU;
                curCorner->v = sourceV;
                *(int *)&curCorner += 32;
                right = thisLeft + grid->cellWidth;
                bottomHere = thisTop + grid->cellHeight;
                rightU = sourceU + grid->cellU;
                bottomV = sourceV + grid->cellV;
                curCorner->x = thisLeft;
                curCorner->y = bottomHere;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = sourceU;
                curCorner->v = bottomV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = thisTop;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = rightU;
                curCorner->v = sourceV;
                *(int *)&curCorner += 32;
                curCorner->x = right;
                curCorner->y = bottomHere;
                *(int *)((char *)curCorner + 8) = (int)depth;
                curCorner->u = rightU;
                curCorner->v = bottomV;
            }
        }
    }
}

/* WHAT IT DOES: Writes colours into the palette of the texture of a sprite.
 * HOW: Finds the texture through the render state and calls WriteTexturePalette.
 * Entry: firstSource, count, colours and firstTarget are handed on; sprite the sprite.
 * Exit: the answer of WriteTexturePalette, 0 when the sprite has no texture. */
/* @implements 0x0067334D ff7 WriteSpritePalette */
int WriteSpritePalette(int firstSource, int count, PaletteRow *colours, int firstTarget, int sprite)
{
    int written;

    written = 0;
    if (sprite && (*(int *)((char *)sprite + 12) && *(int *)((char *)*(int *)((char *)sprite + 12) + 20))) {
        written = WriteTexturePalette(firstSource, count, (int)colours, firstTarget, (WritablePaletteTexture *)*(int *)((char *)*(int *)((char *)sprite + 12) + 20));
    }
    return written;
}

/* WHAT IT DOES: Calls a function for every vertex of a polygon set.
 * HOW: Part after part is locked, walked through and unlocked.
 * Entry: callback gets the number of the vertex in its part and its address; polygonSet the
 *        polygon set.
 * Exit: nothing. */
/* @implements 0x0067339F ff7 ForEachVertex */
void ForEachVertex(int callback, int polygonSet)
{
    ScreenVertex *theCurrent;
    int i;
    ScreenVertex *vertex;
    int part;
    LockedVertices *locked;
    GraphicsState *graphics_held;

    if (callback && polygonSet) {
        graphics_held = GetGraphicsState();
        for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
            locked = LockVertexBuffer(part, (DrawnPolygonSet *)polygonSet, graphics_held);
            if (locked) {
                vertex = locked->vertices;
                for (i = 0; i < locked->numVertices; i++) {
                    theCurrent = vertex;
                    ((int (*)(int, int))callback)(i, (int)theCurrent);
                    vertex++;
                }
                UnlockVertexBuffer(part, (DrawnPolygonSet *)polygonSet, graphics_held);
            }
        }
    }
}

/* WHAT IT DOES: Calls a function for every pair of vertices of two polygon sets.
 * HOW: Both must have the same number of parts and, part by part, of vertices; at the first
 *      part that differs the walk ends, with both parts still locked. Only the vertex of the
 *      first set moves on: the vertex and the normal of the second set stay those of the first
 *      corner of the part.
 * Entry: callback gets the number of the vertex, the vertex of the first set, the normal of the
 *        second and the vertex of the second; firstSet and secondSet the polygon sets.
 * Exit: nothing. */
/* @implements 0x0067345D ff7 ForEachVertexPair */
void ForEachVertexPair(int callback, DrawnPolygonSet *firstSet, DrawnPolygonSet *secondSet)
{
    ScreenVertex *oneFirstNow;
    ScreenVertex *secondNow;
    int normalCurrent;
    ScreenVertex *secondVertex;
    int i;
    ScreenVertex *firstVertex;
    int secondNormalNow;
    int part;
    LockedVertices *theFirstLocked;
    GraphicsState *oneGraphics;
    LockedVertices *mySecondLocked;

    if (callback && firstSet) {
        oneGraphics = GetGraphicsState();
        if (*(int *)((char *)firstSet + 16) == *(int *)((char *)secondSet + 16)) {
            for (part = 0; part < *(int *)((char *)firstSet + 16); part++) {
                theFirstLocked = LockVertexBuffer(part, firstSet, oneGraphics);
                mySecondLocked = LockVertexBuffer(part, secondSet, oneGraphics);
                if (theFirstLocked && mySecondLocked) {
                    if (theFirstLocked->numVertices == mySecondLocked->numVertices) {
                        firstVertex = theFirstLocked->vertices;
                        secondVertex = mySecondLocked->vertices;
                        secondNormalNow = mySecondLocked->points;
                        for (i = 0; i < theFirstLocked->numVertices; i++) {
                            oneFirstNow = firstVertex;
                            secondNow = secondVertex;
                            normalCurrent = secondNormalNow;
                            ((int (*)(int, int, int, int))callback)(i, (int)oneFirstNow, normalCurrent, (int)secondNow);
                            firstVertex++;
                        }
                    } else {
                        break;
                    }
                }
                if (theFirstLocked) {
                    UnlockVertexBuffer(part, firstSet, oneGraphics);
                }
                if (mySecondLocked) {
                    UnlockVertexBuffer(part, secondSet, oneGraphics);
                }
            }
        }
    }
}

/* WHAT IT DOES: Calls a function for every vertex of a polygon set with its normal.
 * HOW: Part after part is locked, walked through and unlocked. Parts without a list of the
 *      numbers of their normals are skipped.
 * Entry: callback gets the number of the normal, the address of a triple of 12 bytes that moves
 *        along with the vertices, and the vertex; polygonSet the polygon set.
 * Exit: nothing. */
/* @implements 0x006735AA ff7 ForEachVertexWithNormal */
void ForEachVertexWithNormal(int callback, DrawnPolygonSet *polygonSet)
{
    ScreenVertex *theCurrent;
    int thePointNow;
    int i;
    ScreenVertex *vertex;
    int onePoint;
    int part;
    LockedVertices *locked;
    GraphicsState *graphics_held;

    if (callback && polygonSet) {
        graphics_held = GetGraphicsState();
        for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
            locked = LockVertexBuffer(part, polygonSet, graphics_held);
            if (locked && locked->normalNumbers) {
                vertex = locked->vertices;
                onePoint = locked->points;
                for (i = 0; i < locked->numVertices; i++) {
                    theCurrent = vertex;
                    thePointNow = onePoint;
                    ((int (*)(int, int, int))callback)(locked->normalNumbers[i], thePointNow, (int)theCurrent);
                    onePoint += 12;
                    vertex++;
                }
            }
            if (locked) {
                UnlockVertexBuffer(part, polygonSet, graphics_held);
            }
        }
    }
}

/* WHAT IT DOES: Copies the pixels of a picture from the screen or from memory into a new image.
 * HOW: Without steps the rectangle is copied as it is. With steps, only for pixels of 2 bytes,
 *      every stepX-th pixel of every stepY-th line is taken, which makes the picture smaller;
 *      pixels beyond the edge of the screen become 0.
 * Entry: request the request with the source, the rectangle, the steps and the target.
 * Exit: nothing. */
/* @implements 0x006736A0 ff7 CopyPicturePixels */
void CopyPicturePixels(PictureRequest *request)
{
    s16 *own_target_pixel;
    int rightEdge;
    int rowHeld;
    int xHere;
    int bottomEdgeValue;
    s16 *thisSourcePixel;
    GraphicsState *thisGraphics;
    s16 *curSourceLine;
    int sourceStep;
    s16 *targetLine;
    int targetSkipNow;
    int rowBytesHere;
    MemoryBlock *rowCount;
    s16 *mySourcePixels;
    int sourceSkip;
    int sourceStart;
    s16 *targetPixels;

    if (!request->stepX && !request->stepY) {
        rowBytesHere = request->width * request->bytesPerPixel;
        rowCount = (MemoryBlock *)request->height;
        sourceSkip = request->surfacePitch - request->width * request->bytesPerPixel;
        targetSkipNow = 0;
        mySourcePixels = request->surfacePixels;
        sourceStart = (int)mySourcePixels + request->sourceX * request->bytesPerPixel + request->sourceY * request->surfacePitch;
        targetPixels = request->targetPixels;
        CopyRectLongs(rowBytesHere, (int)rowCount, sourceSkip, targetSkipNow, sourceStart, (int)targetPixels);
    } else if (request->bytesPerPixel == 2) {
        thisGraphics = GetGraphicsState();
        rightEdge = request->sourceX + request->width * request->stepX;
        bottomEdgeValue = request->sourceY + request->height * request->stepY;
        sourceStep = (request->surfacePitch >> 1) * request->stepY;
        curSourceLine = request->surfacePixels;
        *(int *)&curSourceLine += (request->sourceX + request->sourceY * (request->surfacePitch >> 1)) * 2;
        targetLine = request->targetPixels;
        for (rowHeld = request->sourceY; rowHeld < bottomEdgeValue; rowHeld += request->stepY) {
            thisSourcePixel = curSourceLine;
            own_target_pixel = targetLine;
            if (rowHeld < thisGraphics->screenHeight) {
                for (xHere = request->sourceX; xHere < rightEdge; xHere += request->stepX) {
                    if (xHere < thisGraphics->screenWidth) {
                        *own_target_pixel = *thisSourcePixel;
                    } else {
                        *own_target_pixel = 0;
                    }
                    *(int *)&thisSourcePixel += request->stepX * 2;
                    own_target_pixel++;
                }
            } else {
                for (xHere = request->sourceX; xHere < rightEdge; xHere += request->stepX) {
                    *own_target_pixel = 0;
                    own_target_pixel++;
                }
            }
            *(int *)&curSourceLine += sourceStep * 2;
            *(int *)&targetLine += request->width * 2;
        }
    }
}

/* WHAT IT DOES: Makes the image of a texture from a part of the screen or from a picture in
 *      memory.
 * HOW: The image takes over the pixel format of its source. For the shown surface (0) and the
 *      surface that is drawn to (1) the surface is locked and its size, line length and address
 *      are used; the software renderer brings its own line length and address when it draws
 *      into a buffer. For kind 2 the format stands in the request itself, which also has to
 *      name the pixels.
 * Entry: request the request.
 * Exit: the image, or 0 when there is no memory, the surface cannot be locked or the kind is
 *        unknown. */
/* @implements 0x006738D6 ff7 MakePictureImage */
TextureImage *MakePictureImage(PictureRequest *request)
{
    void *curSoftwareRenderer;
    GraphicsState *thisGraphics;
    int oneFailed;
    TextureImage *image;
    int surfaceNumber;
    PictureSourceFormat *surfaceFormat;

    oneFailed = 1;
    image = 0;
    if (request) {
        thisGraphics = GetGraphicsState();
        image = NewTextureImage();
        if (image) {
            if (request->colourKeyOn) {
                image->hasClearColour = 1;
                image->keepsBlack = 1;
            }
            image->bitsPerIndex = 4;
            image->paletteIsIndexed = 8;
            image->paletteSize = 0.0f;
            image->coloursPerPalette = 0;
            *(int *)&image->paletteColours = 16;
            *(int *)&image->bitsPerPixel = 32;
            surfaceFormat = 0;
            switch (request->sourceKind) {
            case 0:
            case 1:
                surfaceFormat = (PictureSourceFormat *)((int)thisGraphics + 0x79c);
                break;
            case 2:
                surfaceFormat = (PictureSourceFormat *)((int)request + 52);
            }
            if (surfaceFormat) {
                image->pixels = (u8 *)AllocateMemory(request->width * request->height * surfaceFormat->bytesPerPixel, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0xc7b);
                if (image->pixels) {
                    request->targetPixels = (s16 *)image->pixels;
                    image->sourceBits = surfaceFormat->bitsPerPixel;
                    *(Block128 *)((char *)image + 60) = *(Block128 *)surfaceFormat;
                    image->imageWidth = request->width;
                    image->imageHeight = request->height;
                    image->greenMask = surfaceFormat->bytesPerPixel;
                    image->blueMask = 0;
                    switch (request->sourceKind) {
                    case 0:
                    case 1:
                        if (!request->sourceKind) {
                            surfaceNumber = 0;
                        } else {
                            surfaceNumber = 1;
                        }
                        request->surfaceWidth = surfaceFormat->width;
                        request->surfaceHeight = surfaceFormat->height;
                        request->bytesPerPixel = surfaceFormat->bytesPerPixel;
                        request->surfacePitch = surfaceFormat->pitch;
                        request->surfacePixels = surfaceFormat->pixels;
                        if (thisGraphics->driverKind == 1) {
                            curSoftwareRenderer = thisGraphics->softwareRenderer;
                            if (*(int *)((char *)curSoftwareRenderer + 16)) {
                                request->surfacePitch = *(int *)((char *)curSoftwareRenderer + 36);
                                request->surfacePixels = (s16 *)*(int *)((char *)curSoftwareRenderer + 44);
                            }
                        }
                        if (LockSurface(surfaceNumber)) {
                            CopyPicturePixels(request);
                            oneFailed = 0;
                            UnlockSurface(surfaceNumber);
                        }
                        break;
                    case 2:
                        CopyPicturePixels(request);
                        oneFailed = 0;
                    }
                }
            }
        }
        if (oneFailed) {
            FreeTextureImage(image);
            image = 0;
        }
    }
    return image;
}

/* WHAT IT DOES: Clears a request for a picture.
 * HOW: Sets its 184 bytes to 0.
 * Entry: request.
 * Exit: nothing. */
/* @implements 0x00673B65 ff7 ClearPictureRequest */
void ClearPictureRequest(int request)
{
    ClearMemory(184, request);
}

/* WHAT IT DOES: Makes a sprite whose texture is copied from the screen or from a picture in
 *      memory.
 * HOW: MakePictureImage makes the image, which is handed to CreateSprite as a ready one. The
 *      image belongs to the sprite when it came from the screen.
 * Entry: shapeKind the shape of the sprite; blendMode the blend mode; frontFacing sets flag 2
 *        of the sprite's settings, which chooses the other index table; request the request for
 *        the picture; frameCounter where the rounds are counted, or 0; kit the sprite kit.
 * Exit: the sprite, or 0. */
/* @implements 0x00673B7B ff7 CreatePictureSprite */
DrawingList *CreatePictureSprite(int shapeKind, int blendMode, int frontFacing, PictureRequest *request, int frameCounterArg, SoftwareRenderer *kit)
{
    int noName;
    DrawingList *sprite;
    GraphicsLoadOptions *ownOptions;
    int myImage;
    int optionStore[29];

    sprite = 0;
    noName = 0;
    ownOptions = (GraphicsLoadOptions *)optionStore;
    InitBlendLoadOptions(blendMode, ownOptions);
    ownOptions->flags |= 4;
    if (frontFacing) {
        ownOptions->stateFlags |= 2;
    }
    ownOptions->frameCounter = frameCounterArg;
    myImage = (int)MakePictureImage(request);
    if (myImage) {
        ownOptions->readyImage = (TextureImage *)myImage;
        sprite = CreateSprite(1, shapeKind, ownOptions, (char *)noName, kit);
        if (sprite) {
            switch (request->sourceKind) {
            case 0:
            case 1:
                sprite->freesTexture = 1;
            }
        }
    }
    return sprite;
}
