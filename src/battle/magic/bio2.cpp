#include "game.h"

/* WHAT IT DOES: Loads the sprites and the pictures of the blobs of the spell Bio2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for ten drawings of the folder MAGIC/BIO2 with keep kind 0: two sprites, then for each
 *      of the four blobs its picture twice, for faces that are not blended and for faces that
 *      are.
 * Entry: nothing.
 * Exit: the set of Bio2 is loaded. */
/* @implements 0x005A5490 ff7 LoadBio2Effect */
void LoadBio2Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !bio2Set) {
        myDrawingCount = 10;
        drawings = bio2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BIO2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&bio2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bio2.
 * HOW: Loads the drawings if needed, then starts the effect for the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A5520 ff7 StartBio2Effect */
void StartBio2Effect(int targets, int caster)
{
    LoadBio2Effect();
    StartBio2OnTargets(targets, caster);
}

/* WHAT IT DOES: Starts Bio2 for each target, 4 frames apart.
 * HOW: Hands the routine for one target to the routine that goes through a mask of targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A553A ff7 StartBio2OnTargets */
void StartBio2OnTargets(int targets, int caster)
{
    ForEachTarget(targets, caster, 4, (int)StartBio2OnTarget);
}

/* WHAT IT DOES: Starts the effect of Bio2 on one target and plays the sound.
 * HOW: The effect stands at the middle of the body. The sound comes from the middle.
 * Entry: the target and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A5556 ff7 StartBio2OnTarget */
void StartBio2OnTarget(int target, s16 caster)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBio2Effect)];
    task->x = target;
    task->y = caster;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    PlayEffectSound(32, 64, 90);
}

/* WHAT IT DOES: Task that starts the blobs, the bubbles and the fumes of Bio2 on one target.
 * HOW: On frames 0, 2, 4 and 6 it starts one of the four blobs up to 800 units from the middle,
 *      on the even frames 0 to 18 a bubble up to 600 units from it, and on frame 0 the task
 *      that makes the fumes. On frame 20 the target is hit and the task ends. It stops while
 *      the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A55C1 ff7 RunBio2Effect */
void RunBio2Effect(void)
{
    MovingEffectTask *part;
    int spare[2];
    EffectTask *taskUsed;
    int unused[2];

    taskUsed = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (taskUsed->frame >= 0 && (taskUsed->frame < 8 && !(taskUsed->frame % 2))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio2Blob)];
            part->state = taskUsed->frame / 2;
            part->z = taskUsed->z + rand() % 0x640 + (-800);
            part->valueA = taskUsed->valueA + rand() % 0x640 + (-800);
            part->stepX = taskUsed->stepX + rand() % 0x640 + (-800);
        }
        if (taskUsed->frame >= 0 && (taskUsed->frame < 20 && !(taskUsed->frame % 2))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio2Bubble)];
            part->z = taskUsed->z + rand() % 0x4b0 + (-600);
            part->valueA = taskUsed->valueA + rand() % 0x4b0 + (-600);
            part->stepX = taskUsed->stepX + rand() % 0x4b0 + (-600);
            part->stepZ = rand() % 0x1000 + 0x1000;
        }
        if (!taskUsed->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio2FumeSource)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)taskUsed + 8);
        }
        if (taskUsed->frame == 20) {
            ShowTargetHit(taskUsed->x);
        }
        if (taskUsed->frame == 20) {
            taskUsed->state = 0xffff;
        }
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Task that draws one blob of the spell Bio2, a mesh with a surface that ripples.
 * HOW: The size swings with a sine for each axis, grows in 5 frames, stays 20, and closes in 5.
 *      Each point is its rest place (bio2BlobRestModels) plus a sine by its number and the
 *      frame. The second axis has the same shape with a height of 0: the function is still
 *      called and its result multiplied by 0.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005A5813 ff7 RunBio2Blob */
void RunBio2Blob(void)
{
    Bio2BlobRestPoint *restPoints;
    int onePointCount;
    Bio2BlobPoint *points;
    int curI;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    bio2BlobMatrix = (PsxSin((task->frame + task->state * 3) * 273) * 80 >> 12) + 0x1000;
    bio2BlobScaleY = (PsxSin((task->frame + task->state * 3) * 409) * 80 >> 12) + 0x1000;
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        bio2BlobMatrix = bio2BlobMatrix * task->frame / 5;
        bio2BlobScaleY = bio2BlobScaleY * task->frame / 5;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 20) {
        } else {
            phaseFrame -= 20;
            if (phaseFrame < 5) {
                bio2BlobMatrix = bio2BlobMatrix * (5 - phaseFrame) / 5;
                bio2BlobScaleY = bio2BlobScaleY * (5 - phaseFrame) / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    points = (Bio2BlobPoint *)(bio2BlobModels[task->state] + 4);
    restPoints = (Bio2BlobRestPoint *)(bio2BlobRestModels[task->state] + 4);
    onePointCount = *(int *)bio2BlobModels[task->state] / 8;
    for (curI = 0; curI < onePointCount; curI++) {
        points[curI].x = restPoints[curI].x + (PsxSin(curI * 500 + task->frame * 300) * 50 >> 12);
        points[curI].y = restPoints[curI].y + (PsxCos(0) * 0 >> 12);
    }
    PlaceBillboard((EffectScratchVector *)((int)task + 8), 0, (PsxMatrix *)&bio2BlobMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&bio2BlobMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bio2BlobMatrix);
    bio2BlobRequest = (int *)bio2BlobModels[task->state];
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(bio2BlobSolidPictures[task->state], bio2Set));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(bio2BlobBlendedPictures[task->state], bio2Set));
    bio2PacketPointer = DrawBio2Blob((Bio2BlobRequest *)&bio2BlobRequest, battleOrderingTable + 112, 12, (int)bio2PacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the faces of one poison blob of Bio2.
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
/* @implements 0x005A5AF2 ff7 DrawBio2Blob */
PsxShadedQuad *DrawBio2Blob(Bio2BlobRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    Bio2BlobFace *faceWords;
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
    faceWords = (Bio2BlobFace *)(modelBaseWord + *request->model);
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

/* WHAT IT DOES: Task of one bubble of Bio2.
 * HOW: A sprite that faces the camera shows its six pictures once and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A62FE ff7 RunBio2Bubble */
void RunBio2Bubble(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio2BubbleAnimation = GetSecondOfSet(0, bio2Set);
    bio2BubbleTexture = GetSpriteOfSet(0, bio2Set);
    bio2BubbleFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bio2PacketPointer = (PsxShadedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&bio2BubbleAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bio2PacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 6) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that lets fumes rise from the ground around the target of Bio2.
 * HOW: On every fourth frame it starts a fume on the ground up to 1000 units to the side, which
 *      rises at 50 to 99 a frame and has a size chosen by chance. It ends after 20 frames and
 *      stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A63C1 ff7 RunBio2FumeSource */
void RunBio2FumeSource(void)
{
    MovingEffectTask *fume;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(task->frame % 4)) {
            fume = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio2Fume)];
            fume->z = task->z + rand() % 0x7d0 + (-1000);
            fume->valueA = 0;
            fume->stepX = task->stepX + rand() % 0x7d0 + (-1000);
            fume->stepZ = rand() % 0x500 + 0x1000;
            fume->valueB = rand() % 50 + 50;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of one fume of Bio2 that rises.
 * HOW: A sprite that faces the camera goes round through seven pictures. It has full brightness
 *      for 10 frames, then gets dark in 10 frames and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A64CA ff7 RunBio2Fume */
void RunBio2Fume(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio2FumeAnimation = GetSecondOfSet(1, bio2Set);
    bio2FumeTexture = GetSpriteOfSet(1, bio2Set);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        bio2FumeColour = 0x2c808080;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            bio2FumeCode = 46;
            bio2FumeBlue = phaseFrame * -128 / 10 + 128;
            bio2FumeGreen = bio2FumeBlue;
            *(u8 *)&bio2FumeColour = bio2FumeGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bio2FumeFrame = task->frame % 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bio2PacketPointer = (PsxShadedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&bio2FumeAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bio2PacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->valueA -= task->valueB;
    }
}
