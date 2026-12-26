#include "game.h"

/* WHAT IT DOES: Loads the pictures and models for the spell Fire3 on many targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one picture twice and two models of lights from the folder magic/faiga3 with keep
 *      kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x0056D7F0 ff7 LoadFire3AllEffect */
void LoadFire3AllEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fire3AllSet) {
        myDrawingCount = 4;
        drawings = fire3AllFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/faiga3", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fire3AllSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Fire3 on many targets.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0056D880 ff7 StartFire3AllEffect */
void StartFire3AllEffect(int targets, int user)
{
    LoadFire3AllEffect();
    StartFire3AllOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the tasks of Fire3 on many targets with its sound.
 * HOW: Starts the task that gives the effects their packet buffer and the task that sets the
 *      stage, and keeps the targets.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the targets are kept. */
/* @implements 0x0056D89A ff7 StartFire3AllOnTargets */
void StartFire3AllOnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceFire3All);
    fire3AllTargets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 169);
}

/* WHAT IT DOES: Works out the place of Fire3 on many targets and starts its three parts: the
 *      flash, the blast and the flickering lights.
 * HOW: Counts the targets, but then sets the count to 2, so that the way for one target is
 *      never taken: the place is always the middle of the targets, 1792 above the ground, and
 *      the radius 1536. The task that does this lives for one frame only.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056D8EE ff7 PlaceFire3All */
void PlaceFire3All(void)
{
    ShownEffectTask *effect;
    ShownEffectTask *part;
    int onlyTarget;
    int targetCount;
    int theScaledRadius;
    int theI;
    int size;

    theI = 0;
    for (targetCount = 0; theI < 10; theI++) {
        if (fire3AllTargets & 1 << theI) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = theI;
            }
        }
    }
    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    effect->state = 0xffff;
    effect = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3AllFlash)];
    targetCount = 2;
    if (targetCount == 1) {
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].centerPart, (PointWork *)((int)effect + 4));
        size = battleActorStates[onlyTarget].bodyRadius + 256;
        if (size > 0x76c) {
            size = 0x76c;
        }
    } else {
        GetTargetsCentre(fire3AllTargets, (PointWork *)((int)effect + 4));
        effect->y = 0xf900;
        size = 0x600;
    }
    theScaledRadius = size << 12;
    effect->valueB = 0x2abd;
    effect->valueC = effect->valueB / 8;
    effect->stepC = effect->valueB;
    effect->stepZ = size >> 1;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFire3AllBlast)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
    part->valueB = size;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFire3AllLights)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
    part->valueB = size;
    part->valueC = 0;
    part->stepC = 128;
}

/* WHAT IT DOES: Starts the blast of Fire3 on many targets, colours the stage and shows the
 *      hits.
 * HOW: The ball of the blast and the ring of light on the ground start on frame 32, from
 *      nothing. The stage goes to a dark red in 8 frames and comes back from frame 58 on. All
 *      targets show their hits on frame 57; the task ends on frame 66. It halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056DAC2 ff7 RunFire3AllBlast */
void RunFire3AllBlast(void)
{
    ShownEffectTask *task;
    ShownEffectTask *theBlast;
    int scaledRadius;
    int i;
    s16 darkness;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 32) {
            scaledRadius = task->valueB << 12;
            theBlast = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3AllBlast)];
            *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
            theBlast->valueB = 0;
            theBlast->valueC = scaledRadius / 0x514 / 2;
            theBlast = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3AllGroundLight)];
            *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
            theBlast->valueB = 0;
            theBlast->valueC = scaledRadius / 0x5aa / 2;
        }
        if (task->frame < 8) {
            stageColourRed = 32;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            darkness = task->frame * 448;
        } else if (task->frame >= 58) {
            darkness = 0xe00 - (task->frame - 58) * 597;
            if (darkness < 0) {
                darkness = 0;
            }
        } else {
            darkness = 0xe00;
        }
        if (task->frame == 57) {
            for (i = 0; i < 10; i++) {
                if (fire3AllTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 66) {
            darkness = 0;
            stageColourRed = darkness;
            task->state = 0xffff;
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the ball of the blast of Fire3 on many targets.
 * HOW: The model is drawn face by face, turned to the camera. It grows quickly at first and
 *      slower by an eighth each frame. From frame 12 it goes to black; the task ends on frame
 *      24.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056DCA2 ff7 DrawFire3AllBlast */
void DrawFire3AllBlast(void)
{
    int notUsed[2];
    ShownEffectTask *effect;
    ModelDrawWork *work;
    int unused[13];
    int darkness;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), effect->valueB, 0);
    if (effect->frame >= 12) {
        darkness = (effect->frame - 12) * 341;
    } else {
        darkness = 0;
    }
    work = (ModelDrawWork *)GetScratchpad(0);
    work->model = (int *)fire3AllBlastModel;
    work->orderingTable = battleOrderingTable + 112;
    work->depthShift = 12;
    work->packet = (int)GetPrimitiveBuffer();
    PsxSetFarColour(0, 0, 0);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, fire3AllSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, fire3AllSet));
    effectPacketPointer = DrawFire3AllModel(work, darkness);
    if (effect->frame >= 24) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->valueB += effect->valueC;
        effect->valueC -= effect->valueC >> 3;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the four kinds of faces of the blast's model one after the other.
 * HOW: Behind the list of corners stand the triangles with a texture, the four-cornered faces
 *      with one, and then both kinds with colours instead of a texture.
 * Entry: the work area, how far the colours are gone to black.
 * Exit: the next free packet. */
/* @implements 0x0056DDFE ff7 DrawFire3AllModel */
PsxTexturedPacket *DrawFire3AllModel(ModelDrawWork *work, int fade)
{
    int corners;
    int *faces;

    corners = (int)work->model + 4;
    faces = (int *)(corners + *work->model);
    work->textureBits = *faces & ~0xffff;
    work->lastDepth = 0;
    faces = DrawFire3AllTexturedTriangles(work, corners, faces, fade);
    faces = DrawFire3AllTexturedQuads(work, corners, faces, fade);
    faces = DrawFire3AllShadedTriangles(work, corners, faces, fade);
    faces = DrawFire3AllShadedQuads(work, corners, faces, fade);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Draws the triangles with a texture of the blast's model.
 * HOW: Each has one level of light, which goes to the far colour. A face that looks away would
 *      be left out, but the test always says that it looks at the camera.
 * Entry: the work area, the list of corners, the list of triangles with their number first, the
 *        fade.
 * Exit: the place behind the triangles. */
/* @implements 0x0056DEAC ff7 DrawFire3AllTexturedTriangles */
int *DrawFire3AllTexturedTriangles(ModelDrawWork *work, int corners, int *triangleList, int fade)
{
    int ownTriangleCount;
    int ownUnused;
    int drawnCount;
    int index;
    PsxFaceBytes *thePacket;
    BlastTexturedTriangle *triangle;
    int shift;
    int light;

    ownTriangleCount = *triangleList & 0xffff;
    shift = 14 - work->depthShift;
    triangle = (BlastTexturedTriangle *)((int)triangleList + 4);
    thePacket = (PsxFaceBytes *)work->packet;
    for (index = 0; index < ownTriangleCount; index++, drawnCount++, triangle++) {
        *(Block8 *)((char *)work + 44) = *(Block8 *)((char *)corners + triangle->corner0);
        *(Block8 *)((char *)work + 52) = *(Block8 *)((char *)corners + triangle->corner1);
        *(Block8 *)((char *)work + 60) = *(Block8 *)((char *)corners + triangle->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 44), (TracedPoint *)((int)work + 52), (TracedPoint *)((int)work + 60));
        GteTransformTriangle();
        thePacket->tag = thePacket->tag & 0xffffff | 0x7000000;
        thePacket->uv1 = triangle->uv1 | work->textureBits;
        thePacket->uv0 = triangle->uv0;
        thePacket->uv2 = triangle->uv2;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            light = triangle->light & 0xff;
            work->faceIndex = light << 16 | light * 256 | light;
            PsxDpqColour((ColourBytes *)((int)work + 36), fade, (ColourBytes *)((int)thePacket + 4));
            thePacket->code = 38;
            DrawPsxPrimitive((PsxPacket *)thePacket);
        }
    }
    work->packet = (int)thePacket;
    return (int *)triangle;
}

/* WHAT IT DOES: Draws the four-cornered faces with a texture of the blast's model.
 * HOW: The same as for the triangles; the fourth corner is transformed by itself.
 * Entry: the work area, the list of corners, the list of faces with their number first, the
 *        fade.
 * Exit: the place behind the faces. */
/* @implements 0x0056E05A ff7 DrawFire3AllTexturedQuads */
int *DrawFire3AllTexturedQuads(ModelDrawWork *work, int corners, int *quadList, int fade)
{
    int myQuadCount;
    int ownUnused;
    int drawnCount;
    int index;
    PsxFaceBytes *facePacket;
    BlastTexturedQuad *ownQuad;
    int shift;
    int light;

    myQuadCount = *quadList & 0xffff;
    shift = 14 - work->depthShift;
    ownQuad = (BlastTexturedQuad *)((int)quadList + 4);
    facePacket = (PsxFaceBytes *)work->packet;
    for (index = 0; index < myQuadCount; index++, drawnCount++, ownQuad++) {
        *(Block8 *)((char *)work + 44) = *(Block8 *)((char *)corners + ownQuad->corner0);
        *(Block8 *)((char *)work + 52) = *(Block8 *)((char *)corners + ownQuad->corner1);
        *(Block8 *)((char *)work + 60) = *(Block8 *)((char *)corners + ownQuad->corner2);
        *(Block8 *)((char *)work + 68) = *(Block8 *)((char *)corners + ownQuad->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 44), (TracedPoint *)((int)work + 52), (TracedPoint *)((int)work + 60));
        GteTransformTriangle();
        facePacket->tag = facePacket->tag & 0xffffff | 0x9000000;
        facePacket->uv1 = ownQuad->uv1 | work->textureBits;
        facePacket->uv0 = ownQuad->uv0;
        facePacket->uv2 = ownQuad->uv2;
        facePacket->uv3 = ownQuad->uv3;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 68));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            light = ownQuad->light & 0xff;
            work->faceIndex = light << 16 | light * 256 | light;
            PsxDpqColour((ColourBytes *)((int)work + 36), fade, (ColourBytes *)((int)facePacket + 4));
            facePacket->code = 46;
            DrawPsxPrimitive((PsxPacket *)facePacket);
        }
    }
    work->packet = (int)facePacket;
    return (int *)ownQuad;
}

/* WHAT IT DOES: Draws the triangles with three colours of the blast's model.
 * HOW: All three colours go to the far colour. The faces are see-through.
 * Entry: the work area, the list of corners, the list of triangles with their number first, the
 *        fade.
 * Exit: the place behind the triangles. */
/* @implements 0x0056E246 ff7 DrawFire3AllShadedTriangles */
int *DrawFire3AllShadedTriangles(ModelDrawWork *work, int corners, int *triangleList, int fade)
{
    int ownTriangleCount;
    int drawnCount;
    int index;
    PsxShadedQuad *facePacket;
    BlastShadedTriangle *face;
    int unusedShift;

    ownTriangleCount = *triangleList;
    unusedShift = 14 - work->depthShift;
    face = (BlastShadedTriangle *)((int)triangleList + 4);
    facePacket = (PsxShadedQuad *)work->packet;
    for (index = 0; index < ownTriangleCount; index++, drawnCount++, face++) {
        *(Block8 *)((char *)work + 44) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 52) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 60) = *(Block8 *)((char *)corners + face->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 44), (TracedPoint *)((int)work + 52), (TracedPoint *)((int)work + 60));
        GteTransformTriangle();
        facePacket->colour0 = face->colour0;
        facePacket->colour1 = face->colour1;
        facePacket->colour2 = face->colour2;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            PsxDpqColour3((ColourBytes *)((int)face + 8), (ColourBytes *)((int)face + 12), (ColourBytes *)((int)face + 16), fade, (ColourBytes *)((int)facePacket + 4), (ColourBytes *)((int)facePacket + 12), (ColourBytes *)((int)facePacket + 20));
            facePacket->tag = facePacket->tag & 0xffffff | 0x6000000;
            *(u8 *)((char *)facePacket + 7) = 50;
            DrawPsxPrimitive((PsxPacket *)facePacket);
        }
    }
    work->packet = (int)facePacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the faces with four corners and four colours of the blast's model.
 * HOW: All four colours go to the far colour, three at once and the last by itself. The faces
 *      are see-through.
 * Entry: the work area, the list of corners, the list of faces with their number first, the
 *        fade.
 * Exit: the place behind the faces. */
/* @implements 0x0056E3D8 ff7 DrawFire3AllShadedQuads */
int *DrawFire3AllShadedQuads(ModelDrawWork *work, int corners, int *quadList, int fade)
{
    int curQuadCount;
    int drawnCount;
    int index;
    PsxShadedQuad *facePacket;
    BlastShadedQuad *face;
    int unusedShift;

    curQuadCount = *quadList & 0xffff;
    unusedShift = 14 - work->depthShift;
    face = (BlastShadedQuad *)((int)quadList + 4);
    facePacket = (PsxShadedQuad *)work->packet;
    for (index = 0; index < curQuadCount; index++, drawnCount++, face++) {
        *(Block8 *)((char *)work + 44) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 52) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 60) = *(Block8 *)((char *)corners + face->corner2);
        *(Block8 *)((char *)work + 68) = *(Block8 *)((char *)corners + face->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 44), (TracedPoint *)((int)work + 52), (TracedPoint *)((int)work + 60));
        GteTransformTriangle();
        facePacket->colour0 = face->colour0;
        facePacket->colour1 = face->colour1;
        facePacket->colour2 = face->colour2;
        facePacket->colour3 = face->colour3;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 68));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            PsxDpqColour3((ColourBytes *)((int)face + 8), (ColourBytes *)((int)face + 12), (ColourBytes *)((int)face + 16), fade, (ColourBytes *)((int)facePacket + 4), (ColourBytes *)((int)facePacket + 12), (ColourBytes *)((int)facePacket + 20));
            PsxDpqColour((ColourBytes *)((int)face + 20), fade, (ColourBytes *)((int)facePacket + 28));
            facePacket->tag = facePacket->tag & 0xffffff | 0x8000000;
            *(u8 *)((char *)facePacket + 7) = 58;
            DrawPsxPrimitive((PsxPacket *)facePacket);
        }
    }
    work->packet = (int)facePacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the light of the blast that spreads over the ground.
 * HOW: The model is laid down by a quarter turn about x, at height 0. It comes out of black in
 *      6 frames, goes back from frame 12 on, and grows all the time; the task ends on frame 24.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056E5CA ff7 DrawFire3AllGroundLight */
void DrawFire3AllGroundLight(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *effect;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0xfc00;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = effect->x;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = effect->z;
    scaleZ = effect->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)matrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, fire3AllSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame < 6) {
        request->fade = 0x1000 - effect->frame * 597;
    } else if (effect->frame >= 12) {
        request->fade = (effect->frame - 12) * 298;
    } else {
        request->fade = 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 24) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->valueB += effect->valueC;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the flash that opens Fire3 on many targets and lights up the screen
 *      twice.
 * HOW: The light starts big and loses an eighth of its first size each frame; on frame 4 it is
 *      big again and shrinks once more. The grey over the screen comes on frames 2 and 6 and
 *      goes in 2 and 4 frames. The task ends on frame 12.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056E78E ff7 DrawFire3AllFlash */
void DrawFire3AllFlash(void)
{
    int notUsed[2];
    ShownEffectTask *flash;
    int thisUnused[8];
    ModelDrawRequest *request;
    int unused[4];

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), flash->valueB, -(flash->valueB >> 3));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, fire3AllSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flash->frame >= 12) {
        flash->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        switch (flash->frame) {
        case 0:
        case 1:
            flash->valueB -= flash->valueC;
            break;
        case 2:
            FadeScreenToWhite(1);
            flash->valueB -= flash->valueC;
            break;
        case 3:
            FadeScreenFromWhite(2);
            flash->valueB -= flash->valueC;
            break;
        case 4:
            flash->valueB = flash->stepC;
            break;
        case 5:
            flash->valueB -= flash->valueC;
            break;
        case 6:
            FadeScreenToWhite(1);
            flash->valueB -= flash->valueC;
            break;
        case 7:
            FadeScreenFromWhite(4);
        case 8:
        case 9:
        case 10:
        case 11:
            flash->valueB -= flash->valueC;
        }
        flash->frame++;
    }
}

/* WHAT IT DOES: Starts the flickering lights of Fire3 on many targets.
 * HOW: Three a frame from frame 3 to 34, at random places within one and a half times the
 *      radius. Their size goes with the radius, has a random part and grows with time. The task
 *      ends on frame 46 and halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056E98D ff7 RunFire3AllLights */
void RunFire3AllLights(void)
{
    ShownEffectTask *effect;
    ShownEffectTask *light;
    int random;
    int scale;
    int curRange;
    int ownRadius;
    int indexKept;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame >= 3 && effect->frame <= 34) {
            ownRadius = effect->valueB;
            scale = (ownRadius << 12) / 0x7d0;
            ownRadius += ownRadius >> 1;
            curRange = ownRadius * 2;
            for (indexKept = 0; indexKept < 3; indexKept++) {
                light = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3AllLight)];
                *(Block8 *)((char *)light + 4) = *(Block8 *)((char *)effect + 4);
                light->x += rand() % curRange - ownRadius;
                light->y += rand() % curRange - ownRadius;
                light->z += rand() % curRange - ownRadius;
                random = effect->valueC + rand() % 0x1000 + 0x800;
                light->valueB = random * scale >> 12;
                light->valueC = light->valueB / 6;
            }
            effect->valueC += effect->stepC;
        }
        if (effect->frame >= 46) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one flickering light of Fire3 on many targets.
 * HOW: It faces the camera, shrinks by a sixth of its first size each frame and goes to black
 *      in 6 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0056EB37 ff7 DrawFire3AllLight */
void DrawFire3AllLight(void)
{
    int curSpare[2];
    ShownEffectTask *light;
    int thisUnused[8];
    ModelDrawRequest *request;
    int unused[4];

    light = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), light->valueB, -(light->valueB >> 3));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, fire3AllSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    request->fade = light->frame * 682;
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (light->frame >= 5) {
        light->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        light->valueB -= light->valueC;
        light->frame++;
    }
}
