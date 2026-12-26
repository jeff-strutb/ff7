#include "game.h"

/* A colour that is copied as a record. */
struct ColorWord {
    int word;
};

/* WHAT IT DOES: Gives the drawing set that was made last and forgets it.
 * HOW: Reads the global and clears it. Nothing calls it.
 * Entry: nothing.
 * Exit: the set or 0. */
/* @implements 0x00688010 ff7 TakeLastDrawingSet */
int TakeLastDrawingSet(void)
{
    int drawingSet;

    drawingSet = lastDrawingSet;
    lastDrawingSet = 0;
    return drawingSet;
}

/* WHAT IT DOES: Frees a drawing set with all it holds.
 * HOW: An entry with flag 0x800 has a sprite and a cut table, any other a model and, with flag
 *      0x100, the render state of a second texture. The entries follow, the pointer of the
 *      owner is cleared, and then the set is freed.
 * Entry: drawingSet the set or 0.
 * Exit: nothing. */
/* @implements 0x0068802D ff7 FreeDrawingSet */
void FreeDrawingSet(DrawingSet *drawingSet)
{
    int entryNumber;
    u16 *requestFlags;
    DrawingEntry *drawing;
    GraphicsState *oneGraphics;

    if (drawingSet) {
        if (drawingSet->entries) {
            oneGraphics = GetGraphicsState();
            requestFlags = drawingSet->requests;
            drawing = drawingSet->entries;
            for (entryNumber = 0; entryNumber < drawingSet->entryCount; entryNumber++) {
                if (*requestFlags & 0x800) {
                    FreeSpriteAt((int *)((int)drawing + 4));
                    FreeCutTableAt((int *)((int)drawing + 8));
                } else {
                    if (*requestFlags & 0x100) {
                        FreeTexturedRenderState(drawing->second);
                    }
                    FreeModelAt((int *)((int)drawing + 4), oneGraphics);
                }
                requestFlags += 10;
                drawing++;
            }
            FreeMemory((int)drawingSet->entries, "C:\\lib\\src\\graphics\\render.cpp", 58);
            if (drawingSet->owner) {
                *drawingSet->owner = 0;
            }
        }
        FreeMemory((int)drawingSet, "C:\\lib\\src\\graphics\\render.cpp", 66);
    }
}

/* WHAT IT DOES: Frees the drawing set a pointer names and clears the pointer.
 * HOW: Calls FreeDrawingSet when there is one.
 * Entry: setAddress the address of the pointer.
 * Exit: nothing. */
/* @implements 0x0068813E ff7 FreeDrawingSetAt */
void FreeDrawingSetAt(int *setAddress)
{
    if (setAddress && *setAddress) {
        FreeDrawingSet((DrawingSet *)*setAddress);
        *setAddress = 0;
    }
}

/* WHAT IT DOES: Makes the drawings, models or sprites with their textures, for the records of a
 *      list.
 * HOW: A record for the whole list and an entry of 12 bytes for each drawing are made. For
 *      every record of 20 bytes the load options are translated from its flags and from the
 *      options for all. Flag 0x800 loads the name through CreateSprite with the kind that the
 *      flags 0x1000 (on the screen), 0x400 (triangle) and 0x40 (shaded) choose, clipped with
 *      0x2000, and flag 0x200 the second name as a cut table through LoadCutTable. Without it
 *      the name is loaded by LoadModel, and flag 0x100 loads the second name as a texture and
 *      ties it to the polygon set of the model. The other flags are the scale and blend mode, a
 *      set of matrices (0x10), a list of instances (0x20), one colour (0x8000), a bit of the
 *      load options (8), and one of the image flags (0x80). The kind of the entry is raised by
 *      4 when the low three bits of the flags are 0 to 3, which marks it as blended.
 * Entry: keepKind and keepRounds say how long the set stays without use; folder the path the
 *        names belong to; count the number of records; requests the records, which the set goes
 *        on using; owner the pointer that is cleared when the set is freed; options the options
 *        for all of them.
 * Exit: the set, also in lastDrawingSet, or 0 when there was no memory. */
/* @implements 0x00688168 ff7 MakeDrawingSet */
DrawingSet *MakeDrawingSet(int keepKind, int keepRounds, void *folder, void *count, DrawingRequest *requests, void *owner, DrawingSetOptions *options)
{
    int oldFolder[50];
    int theModel;
    int thisSmooth;
    int clipOn;
    SoftwareRenderer *kitPointer;
    int i;
    GraphicsLoadOptions *loadOptions;
    DrawingRequest *request;
    DrawingEntryKind *curEntry;
    int myLoadOptionStore[29];
    GraphicsState *oneGraphics;
    int failed;
    DrawingSet *drawingSetPointer;

    failed = 1;
    drawingSetPointer = (DrawingSet *)AllocateClearedMemory(1, 36, "C:\\lib\\src\\graphics\\render.cpp", 85);
    if (drawingSetPointer) {
        *(int *)((char *)drawingSetPointer + 4) = (int)folder;
        *(int *)drawingSetPointer = (int)count;
        *(int *)((char *)drawingSetPointer + 8) = (int)requests;
        *(int *)((char *)drawingSetPointer + 16) = keepKind;
        *(int *)((char *)drawingSetPointer + 20) = keepRounds;
        drawingSetPointer->owner = (int *)owner;
        *(int *)((char *)drawingSetPointer + 12) = (int)AllocateClearedMemory(*(int *)drawingSetPointer, 12, "C:\\lib\\src\\graphics\\render.cpp", 97);
        if (*(int *)((char *)drawingSetPointer + 12)) {
            oneGraphics = GetGraphicsState();
            loadOptions = (GraphicsLoadOptions *)myLoadOptionStore;
            request = requests;
            curEntry = (DrawingEntryKind *)*(int *)((char *)drawingSetPointer + 12);
            for (i = 0; i < *(int *)drawingSetPointer; i++) {
                InitLoadOptions(loadOptions);
                loadOptions->path = folder;
                *(Block16 *)((char *)loadOptions + 64) = *(Block16 *)((char *)options + 12);
                loadOptions->matrixCount = 0;
                if (request->flags & 0x10) {
                    loadOptions->matrixCount = 1;
                }
                if (request->flags & 0x20) {
                    loadOptions->textureKind = 1;
                }
                if (request->flags & 0x8000) {
                    loadOptions->textureMakeFlags |= 1;
                    if (request->colour) {
                        loadOptions->colour = request->colour;
                    } else {
                        *(ColorWord *)&loadOptions->colour = *(ColorWord *)&options->colour;
                    }
                }
                kitPointer = (SoftwareRenderer *)oneGraphics->spriteKit;
                if (options) {
                    if (options->frameCounter) {
                        loadOptions->frameCounter = options->frameCounter;
                    }
                    if (options->spriteKit) {
                        kitPointer = (SoftwareRenderer *)options->spriteKit;
                    }
                }
                if (oneGraphics->driverKind == 1) {
                    *(int *)((char *)loadOptions + 88) |= 1;
                    *(int *)((char *)loadOptions + 88) |= 2;
                }
                loadOptions->scale = (float)request->scale;
                SetLoadBlendMode(request->flags & 7, loadOptions);
                if (request->flags & 8) {
                    loadOptions->optionBits |= 1;
                }
                if (request->flags & 0x80) {
                    loadOptions->flags |= 0x2000000;
                }
                if (request->flags & 0x800) {
                    if (request->flags & 0x2000) {
                        clipOn = 1;
                    } else {
                        clipOn = 0;
                    }
                    if (request->flags & 0x1000) {
                        curEntry->kind = 2;
                        if (request->name) {
                            loadOptions->stateFlags |= 2;
                            if (request->flags & 0x400) {
                                if (request->flags & 0x40) {
                                    *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 6, loadOptions, (char *)request->name, kitPointer);
                                } else {
                                    *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 4, loadOptions, (char *)request->name, kitPointer);
                                }
                            } else if (request->flags & 0x40) {
                                *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 14, loadOptions, (char *)request->name, kitPointer);
                            } else {
                                *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 12, loadOptions, (char *)request->name, kitPointer);
                            }
                        }
                    } else {
                        curEntry->kind = 1;
                        if (request->name) {
                            if (request->flags & 0x400) {
                                if (request->flags & 0x40) {
                                    *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 7, loadOptions, (char *)request->name, kitPointer);
                                } else {
                                    *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 5, loadOptions, (char *)request->name, kitPointer);
                                }
                            } else if (request->flags & 0x40) {
                                *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 15, loadOptions, (char *)request->name, kitPointer);
                            } else {
                                *(int *)((char *)curEntry + 4) = (int)CreateSprite(clipOn, 13, loadOptions, (char *)request->name, kitPointer);
                            }
                        }
                    }
                    if (request->flags & 0x200 && request->secondName) {
                        *(int *)((char *)curEntry + 8) = (int)LoadCutTable(request->secondName, loadOptions);
                    }
                } else {
                    curEntry->kind = 0.0f;
                    if (request->name) {
                        *(int *)((char *)curEntry + 4) = LoadModel(loadOptions, request->name, oneGraphics);
                    }
                    if (request->secondName && request->flags & 0x100) {
                        thisSmooth = 0;
                        if (loadOptions && loadOptions->path) {
                            ChangeFileDirectory((GraphicsLoadOptions *)((int)loadOptions + 64), (s8 *)loadOptions->path, (u8 *)oldFolder);
                        }
                        *(int *)((char *)curEntry + 8) = LoadTexturedRenderState(1, thisSmooth, request->secondName, loadOptions, oneGraphics);
                        if (loadOptions && loadOptions->path) {
                            ChangeFileDirectory((GraphicsLoadOptions *)((int)loadOptions + 64), (s8 *)oldFolder, 0);
                        }
                        theModel = *(int *)((char *)curEntry + 4);
                        if (theModel && *(int *)((char *)theModel + 4)) {
                            *(int *)((char *)*(int *)((char *)theModel + 4) + 160) = *(int *)((char *)curEntry + 8);
                        }
                    }
                }
                switch (request->flags & 7) {
                case 0:
                case 1:
                case 2:
                case 3:
                    *(int *)curEntry += 4;
                }
                *(int *)&request += 20;
                *(int *)&curEntry += 12;
            }
            failed = 0;
        }
    }
    if (failed) {
        FreeDrawingSet(drawingSetPointer);
        drawingSetPointer = 0;
    }
    lastDrawingSet = (int)drawingSetPointer;
    return drawingSetPointer;
}

/* WHAT IT DOES: Gives a drawing of a drawing set and marks the set as used.
 * HOW: The number of the present round is noted as the round of the last use, so that the set
 *      is drawn and not freed.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the drawing, or 0. */
/* @implements 0x00688905 ff7 GetDrawingOfSet */
DrawingList *GetDrawingOfSet(int entryNumber, UsedDrawingSet *drawingSet)
{
    DrawingList *drawing;

    drawing = 0;
    if (drawingSet && drawingSet->entries) {
        drawing = (DrawingList *)((DrawingEntryPair *)drawingSet->entries)[entryNumber].drawing;
        drawingSet->lastUsedRound = drawingSet->round;
    }
    return drawing;
}

/* WHAT IT DOES: Gives a drawing of a drawing set and marks the set as used.
 * HOW: The same code as GetDrawingOfSet.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the sprite, or 0. */
/* @implements 0x00688945 ff7 GetSpriteOfSet */
DrawingList *GetSpriteOfSet(int entryNumber, UsedDrawingSet *drawingSet)
{
    DrawingList *sprite;

    sprite = 0;
    if (drawingSet && drawingSet->entries) {
        sprite = (DrawingList *)((DrawingEntryPair *)drawingSet->entries)[entryNumber].drawing;
        drawingSet->lastUsedRound = drawingSet->round;
    }
    return sprite;
}

/* WHAT IT DOES: Gives the cut table or the second texture of an entry of a drawing set and
 *      marks the set as used.
 * HOW: As GetDrawingOfSet, with the second address of the entry.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the address, or 0. */
/* @implements 0x00688985 ff7 GetSecondOfSet */
DrawingList *GetSecondOfSet(int entryNumber, UsedDrawingSet *drawingSet)
{
    DrawingList *second;

    second = 0;
    if (drawingSet && drawingSet->entries) {
        second = (DrawingList *)((DrawingEntryPair *)drawingSet->entries)[entryNumber].second;
        drawingSet->lastUsedRound = drawingSet->round;
    }
    return second;
}

/* WHAT IT DOES: Draws the drawings of a drawing set that belong to a pass.
 * HOW: A set that was not used in the last five rounds is not drawn. Pass 0 draws the entries
 *      of the kinds 0 to 2, which are solid, pass 1 those of 4 to 6, which are blended: models,
 *      sprites in space and sprites on the screen. For an entry with flag 0x4000 the leaving
 *      out of back faces is switched off while it is drawn.
 * Entry: endsRound not 0 when the round of the set is counted up; pass the pass; drawingSet the
 *        set or 0.
 * Exit: 3 when the set is in use, 2 when it is not, 1 when a set of keep kind 0 has waited
 *        longer than it may and can be freed, 0 without a set. */
/* @implements 0x006889C5 ff7 DrawDrawingSet */
int DrawDrawingSet(int endsRound, int pass, DrawingSet *drawingSet)
{
    GraphicsState *graphics;
    int requestFlags;
    int myDrawsNow;
    int roundsUnused;
    int oneNotInUse;
    int theEntryNumber;
    u16 *request;
    int answer;
    DrawingEntry *thisEntry;

    answer = 0;
    if (drawingSet) {
        myDrawsNow = 0;
        oneNotInUse = 0;
        roundsUnused = drawingSet->round - drawingSet->lastUsedRound;
        if (roundsUnused > 5) {
            oneNotInUse = 1;
            answer = 2;
        }
        if (oneNotInUse) {
            switch (drawingSet->keepKind) {
            case 0:
                if (roundsUnused > drawingSet->keepRounds + 5) {
                    answer = 1;
                }
            }
        } else {
            myDrawsNow = 1;
            answer = 3;
        }
        if (myDrawsNow) {
            graphics = GetGraphicsState();
            request = drawingSet->requests;
            thisEntry = drawingSet->entries;
            for (theEntryNumber = 0; theEntryNumber < drawingSet->entryCount; theEntryNumber++) {
                requestFlags = *request;
                switch (pass) {
                case 0:
                    switch (thisEntry->kind) {
                    case 0:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawModelPolygonSet((int)thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawModelPolygonSet((int)thisEntry->drawing, graphics);
                        }
                        break;
                    case 1:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawSprite((int)thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawSprite((int)thisEntry->drawing, graphics);
                        }
                        break;
                    case 2:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawSpriteBlocks(thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawSpriteBlocks(thisEntry->drawing, graphics);
                        }
                    }
                    break;
                case 1:
                    switch (thisEntry->kind) {
                    case 0:
                        break;
                    case 4:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawModelPolygonSet((int)thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawModelPolygonSet((int)thisEntry->drawing, graphics);
                        }
                        break;
                    case 5:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawSprite((int)thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawSprite((int)thisEntry->drawing, graphics);
                        }
                        break;
                    case 6:
                        if (requestFlags & 0x4000) {
                            SetRenderFeature(14, 1, graphics);
                            DrawSpriteBlocks(thisEntry->drawing, graphics);
                            SetRenderFeature(14, 0, graphics);
                        } else {
                            DrawSpriteBlocks(thisEntry->drawing, graphics);
                        }
                    }
                }
                thisEntry++;
                request += 10;
            }
        }
        if (endsRound) {
            drawingSet->round++;
        }
    }
    return answer;
}

/* WHAT IT DOES: Frees a pool of drawing sets with all it holds.
 * HOW: Every set, the sprite kit, the instance pool, the two lists and the pool itself.
 * Entry: pool the pool or 0.
 * Exit: nothing. */
/* @implements 0x00688D57 ff7 FreeDrawingSetPool */
void FreeDrawingSetPool(DrawingSetPool *pool)
{
    int slot;
    DrawingSet *drawingSet;

    if (pool) {
        for (slot = 0; slot < *(int *)((char *)pool + 4); slot++) {
            drawingSet = (DrawingSet *)*(int *)((char *)*(int *)((char *)pool + 8) + slot * 4);
            FreeDrawingSet(drawingSet);
            drawingSet++;
        }
        FreeSpriteKit((int *)*(int *)((char *)pool + 20));
        pool->spriteKit = 0.0f;
        FreeInstancePool(*(int *)((char *)pool + 24));
        pool->instancePool = 0.0f;
        FreeMemory(*(int *)((char *)pool + 16), "C:\\lib\\src\\graphics\\render.cpp", 612);
        FreeMemory(*(int *)((char *)pool + 8), "C:\\lib\\src\\graphics\\render.cpp", 613);
        FreeMemory((int)pool, "C:\\lib\\src\\graphics\\render.cpp", 615);
    }
}

/* WHAT IT DOES: Makes a pool of drawing sets.
 * HOW: Two lists with a place for each set, then a sprite kit and an instance pool of the sizes
 *      in the options, which both have to be asked for. The settings for reading files are
 *      copied. When something is missing the pool is freed again; whether the kit and the
 *      instance pool could be made is not looked at.
 * Entry: slotCount how many sets it can hold; options the options.
 * Exit: the pool, or 0. */
/* @implements 0x00688E28 ff7 NewDrawingSetPool */
DrawingSetPool *NewDrawingSetPool(void *slotCount, DrawingPoolOptions *options)
{
    int oneFailed;
    DrawingSetPool *pool;

    pool = (DrawingSetPool *)AllocateClearedMemory(1, 44, "C:\\lib\\src\\graphics\\render.cpp", 624);
    if (pool) {
        oneFailed = 0;
        *(int *)((char *)pool + 4) = (int)slotCount;
        *(int *)((char *)pool + 16) = (int)AllocateClearedMemory((int)slotCount, 4, "C:\\lib\\src\\graphics\\render.cpp", 630);
        *(int *)((char *)pool + 8) = (int)AllocateClearedMemory((int)slotCount, 4, "C:\\lib\\src\\graphics\\render.cpp", 631);
        pool->fileSettings = 0.0f;
        if (!*(int *)((char *)pool + 16)) {
            oneFailed = 1;
        }
        if (!*(int *)((char *)pool + 8)) {
            oneFailed = 1;
        }
        if (options) {
            if (options->wantsSpriteKit) {
                *(int *)((char *)pool + 20) = (int)NewSpriteKit(options->spriteRoom, options->roomA, options->roomB, options->roomC, GetGraphicsState());
            } else {
                oneFailed = 1;
            }
            if (options->wantsInstancePool) {
                *(int *)((char *)pool + 24) = (int)NewInstancePool(options->instanceRoom);
            } else {
                oneFailed = 1;
            }
            *(Block16 *)((char *)pool + 28) = *(Block16 *)((char *)options + 28);
        }
        if (oneFailed) {
            FreeDrawingSetPool(pool);
            pool = 0;
        }
    }
    return pool;
}

/* WHAT IT DOES: Puts a drawing set in a pool.
 * HOW: A place that became free is used first, else the next one after the last. When the pool
 *      is full the set is freed.
 * Entry: drawingSet the set or 0; pool the pool or 0.
 * Exit: the set, or 0 when it was freed. */
/* @implements 0x00688F7B ff7 AddDrawingSetToPool */
DrawingSet *AddDrawingSetToPool(DrawingSet *drawingSet, DrawingSetPoolSlots *pool)
{
    DrawingSet *keptSet;

    keptSet = drawingSet;
    if (drawingSet && pool) {
        if (pool->setCount < pool->slotCount) {
            pool->sets[(pool->freeCount > 0 ? (pool->freeCount--, pool->freeSlots[pool->freeCount]) : pool->setCount)] = (int)drawingSet;
            pool->setCount++;
        } else {
            FreeDrawingSet(drawingSet);
            keptSet = 0;
        }
    }
    return keptSet;
}

/* WHAT IT DOES: Frees a drawing set of a pool and its place.
 * HOW: The number of the place goes on the list of the free ones.
 * Entry: slot the number of the place; drawingSet the set in it; pool the pool or 0.
 * Exit: nothing. */
/* @implements 0x0068900C ff7 RemoveDrawingSetFromPool */
void RemoveDrawingSetFromPool(int slot, DrawingSet *drawingSet, DrawingSetPool *pool)
{
    if (pool) {
        FreeDrawingSet(drawingSet);
        pool->sets[slot] = 0;
        pool->freeSlots[pool->freeCount] = slot;
        pool->freeCount++;
        pool->setCount--;
    }
}

/* WHAT IT DOES: Starts a new round of the sprite kit and the instance pool of a drawing set
 *      pool.
 * HOW: Calls ResetSpriteKit and AdvanceInstancePool.
 * Entry: pool the pool or 0.
 * Exit: nothing. */
/* @implements 0x00689061 ff7 AdvanceDrawingSetPool */
void AdvanceDrawingSetPool(int pool)
{
    if (pool) {
        ResetSpriteKit((SoftwareRenderer *)*(int *)((char *)pool + 20));
        AdvanceInstancePool((InstanceRound *)*(int *)((char *)pool + 24));
    }
}

/* WHAT IT DOES: Draws the drawing sets of a pool that are in use and frees the old ones.
 * HOW: Goes through the places until all sets have been seen; a set that DrawDrawingSet calls
 *      too old is removed.
 * Entry: endsRound not 0 when the round of each set is counted up; pass the pass; pool the pool
 *        or 0.
 * Exit: nothing. */
/* @implements 0x0068908A ff7 DrawDrawingSets */
void DrawDrawingSets(int endsRound, int pass, DrawingSetPool *pool)
{
    int i;
    int setsSeen;
    int setCount;
    DrawingSet *drawingSet;
    int answer;

    if (pool) {
        setsSeen = 0;
        setCount = pool->setCount;
        for (i = 0; i < pool->slotCount; i++) {
            drawingSet = (DrawingSet *)pool->sets[i];
            if (drawingSet) {
                answer = DrawDrawingSet(endsRound, pass, drawingSet);
                switch (answer) {
                case 0:
                    break;
                case 1:
                    RemoveDrawingSetFromPool(i, drawingSet, pool);
                }
                setsSeen++;
            }
            if (setsSeen >= setCount) {
                break;
            }
            drawingSet++;
        }
    }
}

/* WHAT IT DOES: Frees the drawing sets of a pool that have a given keep kind.
 * HOW: Goes through all places and removes the ones that match.
 * Entry: keepKind the kind; pool the pool or 0.
 * Exit: nothing. */
/* @implements 0x00689141 ff7 FreeDrawingSetsOfKind */
void FreeDrawingSetsOfKind(int keepKind, DrawingSetPool *pool)
{
    int slot;
    DrawingSet *drawingSet;

    if (pool) {
        for (slot = 0; slot < *(int *)((char *)pool + 4); slot++) {
            drawingSet = (DrawingSet *)*(int *)((char *)*(int *)((char *)pool + 8) + slot * 4);
            if (drawingSet && drawingSet->keepKind == keepKind) {
                RemoveDrawingSetFromPool(slot, drawingSet, pool);
            }
            drawingSet++;
        }
    }
}

/* WHAT IT DOES: Clears the options for all drawings of a set.
 * HOW: Sets the 28 bytes to 0 and the colour to the grey 0xFF242424.
 * Entry: options the options or 0.
 * Exit: nothing. */
/* @implements 0x006891AD ff7 InitDrawingSetOptions */
void InitDrawingSetOptions(DrawingSetOptions *options)
{
    if (options) {
        ClearMemory(28, (int)options);
        options->colour = -0xdbdbdc;
    }
}

/* WHAT IT DOES: Clears a request for a drawing set and sets its time to live to 1500 rounds.
 * HOW: Sets its 12 bytes to 0 first. The kind is 0, which lets the set be freed after that
 *      time.
 * Entry: request the request.
 * Exit: nothing. */
/* @implements 0x006891D0 ff7 InitDrawingSetRequest */
void InitDrawingSetRequest(TextureSetOptions *request)
{
    ClearMemory(12, (int)request);
    request->keepKind = 0;
    request->keepRounds = 0x5dc;
}

/* WHAT IT DOES: Loads a drawing set and puts it in a pool unless it is there already.
 * HOW: The drawings use the sprite kit, the instance pool and the file settings of the pool.
 *      MakeDrawingSet does the work.
 * Entry: count the number of drawings; requests the records of the drawings; setRequest the
 *        folder and how long the set stays; setAddress the pointer to the set, which has to be
 *        0; pool the pool or 0.
 * Exit: the pointer holds the set, or 0. It is cleared when the set is freed. */
/* @implements 0x006891F6 ff7 LoadDrawingSet */
void LoadDrawingSet(void *count, void *requests, TextureSetOptions *setRequest, int *setAddress, void *pool)
{
    int optionStore[7];
    int drawingSet;
    DrawingSetOptions *options;

    if (!*setAddress && pool) {
        options = (DrawingSetOptions *)optionStore;
        InitDrawingSetOptions(options);
        options->spriteKit = *(int *)((char *)pool + 20);
        options->frameCounter = *(int *)((char *)pool + 24);
        *(Block16 *)((char *)options + 12) = *(Block16 *)((char *)pool + 28);
        drawingSet = (int)MakeDrawingSet(setRequest->keepKind, setRequest->keepRounds, setRequest->folder, count, (DrawingRequest *)requests, setAddress, options);
        *setAddress = (int)AddDrawingSetToPool((DrawingSet *)drawingSet, (DrawingSetPoolSlots *)pool);
    }
}
