#include "game.h"

/* WHAT IT DOES: Loads the model, the sprite and the pictures of the blobs of the spell Bio3 on
 *      single targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for ten drawings of the folder MAGIC/BIO3 with keep kind 0: the model of the poison
 *      mass, a sprite, then for each of the four blobs its picture twice, for faces that are
 *      not blended and for faces that are.
 * Entry: nothing.
 * Exit: the set of Bio3 is loaded. */
/* @implements 0x005A2DD0 ff7 LoadBio3Effect */
void LoadBio3Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !bio3Set) {
        myDrawingCount = 10;
        drawings = bio3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BIO3", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&bio3Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bio3 on a single target.
 * HOW: Loads the drawings if needed and gives the poison mass its first shape before the tasks
 *      start.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A2E60 ff7 StartBio3Effect */
void StartBio3Effect(int targets, int caster)
{
    DrawingList *massModel;

    LoadBio3Effect();
    massModel = GetDrawingOfSet(0, bio3Set);
    if (massModel) {
        bio3MassShapeNumber = 0;
        ForEachVertexWithNormal((int)SetBio3MassVertex, (DrawnPolygonSet *)massModel->contents);
    }
    StartBio3OnTargets(targets, caster);
}

/* WHAT IT DOES: Moves one vertex of the poison mass of Bio3 to its place in the present shape.
 * HOW: Called for every vertex of the model. The shape is a list of points of 8 bytes each. The
 *      normal stays as it is.
 * Entry: the number of the vertex, its normal and its place.
 * Exit: the place is set. */
/* @implements 0x005A2EB4 ff7 SetBio3MassVertex */
void SetBio3MassVertex(int vertex, int normal, FloatVector *place)
{
    PsxShortVector *point;
    int shape;

    shape = bio3MassShapes[bio3MassShapeNumber];
    point = (PsxShortVector *)(shape + vertex * 8);
    place->x = (float)point->x;
    place->y = (float)point->y;
    place->z = (float)point->z;
}

/* WHAT IT DOES: Starts Bio3 for each target and plays the sound.
 * HOW: All targets begin on the same frame. The sound comes from the side of the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A2F10 ff7 StartBio3OnTargets */
void StartBio3OnTargets(int targets, int caster)
{
    int unused[3];

    ForEachTarget(targets, caster, 0, (int)StartBio3OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 90);
}

/* WHAT IT DOES: Starts the effect of Bio3 on one target.
 * HOW: The effect stands at the middle of the body and takes its size from the radius of the
 *      target.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005A2F4A ff7 StartBio3OnTarget */
void StartBio3OnTarget(int target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBio3Effect)];
    task->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    task->stepZ = GetActorScaledRadius(target);
}

/* WHAT IT DOES: Task that starts the poison mass, the blobs and the fumes of Bio3 on one
 *      target.
 * HOW: On frame 0 it starts the mass and the task that makes the fumes, on frames 0, 2, 4 and 6
 *      one of the four blobs up to 1024 units from the middle. All get the size of the target.
 *      On frame 30 the target is hit and the task ends. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2FAF ff7 RunBio3Effect */
void RunBio3Effect(void)
{
    MovingEffectTask *part;
    int unused;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3Mass)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneTask + 8);
            part->stepZ = oneTask->stepZ;
        }
        if (oneTask->frame >= 0 && (oneTask->frame < 8 && !(oneTask->frame % 2))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3Blob)];
            part->state = oneTask->frame / 2;
            part->z = oneTask->z + rand() % 0x800 + (-0x400);
            part->valueA = oneTask->valueA + rand() % 0x800 + (-0x400);
            part->stepX = oneTask->stepX + rand() % 0x800 + (-0x400);
            part->stepZ = oneTask->stepZ;
        }
        if (!oneTask->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3FumeSource)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneTask + 8);
            part->stepZ = oneTask->stepZ;
        }
        if (oneTask->frame == 30) {
            ShowTargetHit(oneTask->x);
        }
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Task that draws one blob of the spell Bio3, a mesh with a surface that ripples.
 * HOW: As in Bio2, with a larger swing, 10 frames to close, and the size multiplied by the size
 *      of the target, which is kept in the slot, and held to 0x7FFF. The second axis has a
 *      height of 0: the function is still called and its result multiplied by 0.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005A319C ff7 RunBio3Blob */
void RunBio3Blob(void)
{
    Bio3BlobRestPoint *restPoints;
    int onePointCount;
    Bio3BlobPoint *points;
    int i;
    int size;
    ShownEffectTask *blob;
    int ownPhaseFrame;

    blob = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio3BlobMatrix = (PsxSin((blob->frame + blob->state * 3) * 273) * 512 >> 12) + 0x1200;
    bio3BlobScaleY = (PsxSin((blob->frame + blob->state * 3) * 409) * 512 >> 12) + 0x1200;
    ownPhaseFrame = blob->frame;
    if (ownPhaseFrame < 5) {
        bio3BlobMatrix = bio3BlobMatrix * blob->frame / 5;
        bio3BlobScaleY = bio3BlobScaleY * blob->frame / 5;
    } else {
        ownPhaseFrame -= 5;
        if (ownPhaseFrame < 20) {
        } else {
            ownPhaseFrame -= 20;
            if (ownPhaseFrame < 10) {
                bio3BlobMatrix = bio3BlobMatrix * (10 - ownPhaseFrame) / 10;
                bio3BlobScaleY = bio3BlobScaleY * (10 - ownPhaseFrame) / 10;
            } else {
                blob->state = 0xffff;
                return;
            }
        }
    }
    size = bio3BlobMatrix * blob->stepZ >> 12;
    bio3BlobMatrix = size <= 0x7fff ? size : 0x7fff;
    size = bio3BlobScaleY * blob->stepZ >> 12;
    bio3BlobScaleY = size <= 0x7fff ? size : 0x7fff;
    points = (Bio3BlobPoint *)(bio3BlobModels[blob->state] + 4);
    restPoints = (Bio3BlobRestPoint *)(bio3BlobRestModels[blob->state] + 4);
    onePointCount = *(int *)bio3BlobModels[blob->state] / 8;
    for (i = 0; i < onePointCount; i++) {
        points[i].x = restPoints[i].x + (PsxSin(i * 500 + blob->frame * 300) * 50 >> 12);
        points[i].y = restPoints[i].y + (PsxCos(0) * 0 >> 12);
    }
    PlaceBillboard((EffectScratchVector *)((int)blob + 8), 0, (PsxMatrix *)&bio3BlobMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&bio3BlobMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bio3BlobMatrix);
    bio3BlobRequest = (int *)bio3BlobModels[blob->state];
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(bio3BlobSolidPictures[blob->state], bio3Set));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(bio3BlobBlendedPictures[blob->state], bio3Set));
    bio3PacketPointer = DrawBio3Blob((Bio3BlobRequest *)&bio3BlobRequest, battleOrderingTable + 112, 12, (int)bio3PacketPointer);
    if (!battlePaused) {
        blob->frame++;
    }
}

/* WHAT IT DOES: Draws the faces of one poison blob of Bio3.
 * HOW: The model holds the points, then four lists of faces: textured triangles, textured
 *      quads, shaded triangles and shaded quads, of 16, 20, 20 and 24 bytes each. The corners
 *      of the next face are read before the present one is drawn. A texture page stands before
 *      the first list and is joined with the one of the request. With flag 0x20 no test is made
 *      which side of a face is seen, with flag 8 the faces are blended, with flag 0x80 textured
 *      faces take their grey from the model, and a fade level takes the colours to the far
 *      colour. Without flag 0x80 the quads take the fade level as their grey, and the triangles
 *      use a grey that is not set yet. The depth is read but not used, and all faces are built
 *      in the same packet. The last three values that come in are not used.
 * Entry: the request, a depth table, a shift and a packet.
 * Exit: the packet. */
/* @implements 0x005A34EE ff7 DrawBio3Blob */
PsxShadedQuad *DrawBio3Blob(Bio3BlobRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    Bio3BlobFace *faceWords;
    PsxShadedQuad *myShadedQuad;
    int pointFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int theGrey[2];
    int count;
    TracedPoint *thisCornerC;
    int modelBaseWord;
    s16 thePageBits;
    TracedPoint *cornerB;
    int unusedNow;
    ScratchCorners *cornerA;

    modelBaseWord = (int)request->model + 4;
    faceWords = (Bio3BlobFace *)(modelBaseWord + *request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceWords->cornerA;
    *(int *)&faceWords += 2;
    thePageBits = faceWords->cornerA & 0x19f | request->texturePage;
    *(int *)&faceWords += 2;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + *(s16 *)((char *)faceWords + 16));
        cornerB = (TracedPoint *)(modelBaseWord + *(s16 *)((char *)faceWords + 18));
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerA);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                texturedTriangle->uv0 = faceWords->colourA;
                texturedTriangle->uv1 = faceWords->colourB;
                texturedTriangle->uv2 = *(s16 *)((char *)faceWords + 14);
                texturedTriangle->texturePage = thePageBits;
                if (request->flags & 0x80) {
                    theGrey[0] = faceWords->cornerD & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = theGrey[0];
                    }
                } else {
                    texturedTriangle->colour = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&faceWords += 16;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    texturedQuad = texturedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = faceWords->colourA;
                texturedQuad->uv1 = faceWords->colourB;
                texturedQuad->uv2 = *(s16 *)((char *)faceWords + 14);
                texturedQuad->uv3 = faceWords->colourC;
                texturedQuad->texturePage = thePageBits;
                if (request->flags & 0x80) {
                    theGrey[0] = *(s16 *)((char *)faceWords + 18) & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = theGrey[0];
                    }
                } else {
                    theGrey[0] = request->fade & 0xff;
                    texturedQuad->colour = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = faceWords->colourA;
                    shadedTriangle->colour1 = faceWords->colourB;
                    shadedTriangle->colour2 = faceWords->colourC;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    myShadedQuad = shadedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerC);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerD);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerE);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myShadedQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)faceWords + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                } else {
                    myShadedQuad->colour0 = faceWords->colourA;
                    myShadedQuad->colour1 = faceWords->colourB;
                    myShadedQuad->colour2 = faceWords->colourC;
                    myShadedQuad->colour3 = *(int *)((char *)faceWords + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)myShadedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&faceWords += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Task that draws the mass of poison around the target of Bio3, a model that
 *      changes its shape each frame.
 * HOW: It goes round through 16 shapes. The size swings a little with a sine, grows in 10
 *      frames, stays 20, and shrinks in 10; then the task ends. It is multiplied by the size of
 *      the target and held to 0x7FFF.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A3CFA ff7 RunBio3Mass */
void RunBio3Mass(void)
{
    int heldSize;
    int oneUnused;
    EffectScratchWork *matrix;
    int curUnused[2];
    MovingEffectTask *task;
    int growth;
    int size;
    int ownPhaseFrame;
    ScaleWork *scale;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    bio3MassRequest = GetDrawingOfSet(0, bio3Set);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    size = (PsxSin(task->frame * 273) * 256 >> 13) + 0xe80;
    ownPhaseFrame = task->frame;
    if (ownPhaseFrame < 10) {
        growth = (ownPhaseFrame << 12) / 10;
    } else {
        ownPhaseFrame -= 10;
        if (ownPhaseFrame < 20) {
            growth = 0x1000;
        } else {
            ownPhaseFrame -= 20;
            if (ownPhaseFrame < 10) {
                growth = ownPhaseFrame * -0x1000 / 10 + 0x1000;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    size = (size * growth >> 12) * task->stepZ >> 12;
    if (size < 0x7fff) {
        heldSize = size;
    } else {
        heldSize = 0x7fff;
    }
    scale->scaleZ = heldSize;
    scale->scaleY = heldSize;
    scale->scaleX = heldSize;
    if (!battlePaused) {
        bio3MassShapeNumber = task->frame & 0xf;
        ForEachVertexWithNormal((int)SetBio3MassVertex, (DrawnPolygonSet *)bio3MassRequest->contents);
    }
    bio3MassX = task->z;
    bio3MassY = task->valueA;
    bio3MassZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, bio3MassMatrix, (PsxMatrixNode *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    bio3PacketPointer = (PsxShadedQuad *)DrawEffectModel((ModelDrawRequest *)&bio3MassRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bio3PacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Task that lets fumes rise from the ground around the target of Bio3.
 * HOW: Starts a fume in every frame: the test is the frame divided by 1, which never leaves a
 *      rest. The place, up to 1000 units to the side, and the size go with the size of the
 *      target; the size is held to 0x7FFF. It rises at 10 to 149 a frame. The task ends after
 *      30 frames and stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A3EFC ff7 RunBio3FumeSource */
void RunBio3FumeSource(void)
{
    MovingEffectTask *fume;
    int fumeSize;
    MovingEffectTask *source;

    source = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(source->frame % 1)) {
            fume = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3Fume)];
            fume->z = source->z + ((rand() % 0x7d0 - 1000) * source->stepZ >> 12);
            fume->valueA = 0;
            fume->stepX = source->stepX + ((rand() % 0x7d0 - 1000) * source->stepZ >> 12);
            fumeSize = (rand() % 0xa00 + 0x1000) * source->stepZ >> 12;
            fume->stepZ = fumeSize < 0x8000 ? fumeSize : 0x7fff;
            fume->valueB = rand() % 140 + 10;
        }
        source->frame++;
        if (source->frame >= 30) {
            source->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of one fume of Bio3 that rises.
 * HOW: A sprite that faces the camera goes round through seven pictures. It has full brightness
 *      for 10 frames, then gets dark in 10 frames and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A404D ff7 RunBio3Fume */
void RunBio3Fume(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio3FumeAnimation = GetSecondOfSet(1, bio3Set);
    bio3FumeTexture = GetSpriteOfSet(1, bio3Set);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        bio3FumeColour = 0x2c808080;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            bio3FumeCode = 46;
            bio3FumeBlue = phaseFrame * -128 / 10 + 128;
            bio3FumeGreen = bio3FumeBlue;
            *(u8 *)&bio3FumeColour = bio3FumeGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bio3FumeFrame = task->frame % 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bio3PacketPointer = (PsxShadedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&bio3FumeAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bio3PacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->valueA -= task->valueB;
    }
}
