#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack whose rays turn the target to
 *      stone.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 18 files of the folder SPECIAL/SEKIKA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the petrifying rays is loaded. */
/* @implements 0x0051C380 ff7 LoadPetrifyRayEffect */
void LoadPetrifyRayEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !petrifyRaySet) {
        myDrawingCount = 18;
        drawings = petrifyRayFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SEKIKA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&petrifyRaySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack whose rays turn the target to stone.
 * HOW: Loads the files, sets the brightness of the rays to 0 and starts the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051C410 ff7 StartPetrifyRayEffect */
void StartPetrifyRayEffect(int targets, int attacker)
{
    LoadPetrifyRayEffect();
    petrifyRayLight = 0;
    StartPetrifyRayOnTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the petrifying rays for every target, with their sound and a dark stage.
 * HOW: Starts the attack for each target four frames apart, lets the stage go black within ten
 *      frames and makes the pieces of the stone ready.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051C433 ff7 StartPetrifyRayOnTargets */
void StartPetrifyRayOnTargets(int targets, int attacker)
{
    int unused[3];

    ForEachTarget(targets, attacker, 4, (int)StartPetrifyRayOnTarget);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
    ResetPetrifyPieces();
}

/* WHAT IT DOES: Makes the 128 pieces ready into which the stone bursts.
 * HOW: Sets each piece back to its own place and gives it a random speed: up to 179 along the
 *      ground in any direction and 100 to 199 upwards.
 * Entry: nothing.
 * Exit: places and speeds of the pieces are set. */
/* @implements 0x0051C496 ff7 ResetPetrifyPieces */
void ResetPetrifyPieces(void)
{
    s16 piece;
    s16 speed;
    s16 oneAngle;

    for (piece = 0; piece < 128; piece++) {
        speed = rand() % 180;
        oneAngle = rand() % 0x1000;
        petrifyPieces[piece].movedZ = 0;
        petrifyPieces[piece].movedY = 0;
        petrifyPieces[piece].movedX = 0;
        petrifyPieceSpeeds[piece].speedX = PsxCos(oneAngle) * speed >> 12;
        petrifyPieceSpeeds[piece].speedZ = PsxSin(oneAngle) * speed >> 12;
        petrifyPieceSpeeds[piece].speedY = -rand() % 100 - 100;
    }
}

/* WHAT IT DOES: Starts the petrifying rays for one target.
 * HOW: Notes a point on the attacker and the middle of the target and builds the turn along the
 *      way between them. All targets share this one turn. Plays the sound of the rays once
 *      more.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051C57F ff7 StartPetrifyRayOnTarget */
void StartPetrifyRayOnTarget(int targetArg, int attacker)
{
    s16 way[2];
    s16 wayZ;
    MovingEffectTask *started;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPetrifyRayEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)started + 12));
    started->target = targetArg;
    way[0] = started->stepX - started->x;
    way[1] = started->stepY - started->y;
    wayZ = started->stepZ - started->z;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)petrifyRayMatrix);
    PlayBattleSoundAtActor(98, attacker, 0);
}

/* WHAT IT DOES: Directs the rays, the light, the stone that closes around the target and the
 *      hit.
 * HOW: Frame 0 starts four rays, an inner and an outer one for each of two directions, as long
 *      as the way measured against 2800. Frame 45 flashes a light on the target, and up to
 *      frame 56 one glimmer a frame drifts off in a random direction. Frame 55 starts the stone
 *      and the dust around it. Frame 85, when the stone bursts, shows the hit. On frame 100 the
 *      stage gets its light back and the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051C655 ff7 RunPetrifyRayEffect */
void RunPetrifyRayEffect(void)
{
    s16 turnAngles[2];
    s16 curAngleZ;
    int myFlag;
    s16 drift[2];
    s16 theDriftZ;
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    ShownEffectTask *child;
    s16 i;
    MovingEffectTask *ownTask;
    s16 angle;
    s16 distance;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            petrifyRayWayX = ownTask->stepX - ownTask->x;
            petrifyRayWayY = ownTask->stepY - ownTask->y;
            petrifyRayWayZ = ownTask->stepZ - ownTask->z;
            distance = PsxSquareRoot0(petrifyRayWayX * petrifyRayWayX + petrifyRayWayY * petrifyRayWayY + petrifyRayWayZ * petrifyRayWayZ);
            for (i = 0; i < 4; i++) {
                child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyRay)];
                child->x = ownTask->x;
                child->y = ownTask->y;
                child->z = ownTask->z;
                child->stepY = PsxArcTan(ownTask->stepX - ownTask->x, ownTask->stepZ - ownTask->z);
                child->valueC = distance * 0x1500 / 0xaf0;
                child->stepD = i;
                child->valueD = distance;
            }
        }
        if (ownTask->frame == 45) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyLight)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)child + 4));
            PlayBattleSoundAtActor(392, ownTask->target, 0);
        }
        if (ownTask->frame >= 45 && ownTask->frame < 57) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyGlimmer)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)child + 4));
            child->x += rand() % 0x4b0 - 600;
            child->y += rand() % 0x4b0 - 600;
            child->z += rand() % 0x4b0 - 600;
            child->stepD = rand() % 3;
            child->valueC = rand() % 3 * 0x800 + 0x1000;
            angle = rand() % 0x1000;
            drift[0] = PsxCos(angle) * 60 >> 12;
            drift[1] = PsxSin(angle) * 60 >> 12;
            theDriftZ = 0;
            curAngleZ = 0;
            turnAngles[0] = curAngleZ;
            turnAngles[1] = rand() % 0x1000;
            PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)myModelMatrix);
            *(int *)((char *)matrixShiftZ + 2) = 0;
            *(int *)((char *)shiftUsed + 6) = *(int *)((char *)matrixShiftZ + 2);
            *(int *)((char *)shiftUsed + 2) = *(int *)((char *)shiftUsed + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
            PsxRotTransSV((EffectScratchVector *)drift, (EffectScratchVector *)((int)child + 12), &myFlag);
        }
        if (ownTask->frame == 55) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyStone)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)child + 4));
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPetrifyDust)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)child + 4));
            child->y -= 0x578;
            PlayBattleSoundAtActor(316, ownTask->target, 0);
        }
        if (ownTask->frame == 85) {
            ShowTargetHit(ownTask->target);
            PlayBattleSoundAtActor(393, ownTask->target, 0);
        }
        ownTask->frame++;
        if (ownTask->frame == 100) {
            ownTask->state = 0xffff;
            FadeStageBrightness(0, 10);
        }
    }
}

/* WHAT IT DOES: Draws one glimmer that drifts off the target.
 * HOW: The kind picks one of three sprites, shown once while it moves. A size is chosen for it
 *      at the start but not used here. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051CB43 ff7 DrawPetrifyGlimmer */
void DrawPetrifyGlimmer(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    petrifyGlimmerFrame = task->frame;
    petrifyGlimmerAnimation = GetSecondOfSet(petrifyGlimmerSprites[task->stepD], petrifyRaySet);
    petrifyGlimmerTexture = GetSpriteOfSet(petrifyGlimmerSprites[task->stepD], petrifyRaySet);
    petrifyRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&petrifyGlimmerAnimation, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (petrifyGlimmerAnimation) {
            task->frame++;
            if (task->frame == petrifyGlimmerAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light that flashes on the target when it turns to stone.
 * HOW: The model faces the camera, grows and fades by 256 a frame. The matrix is set up by
 *      hand: its turn is cleared to the size on the diagonal. Ends after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051CC6C ff7 DrawPetrifyLight */
void DrawPetrifyLight(void)
{
    int curDepthFlag;
    int turnMatrix[9];
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    int unused[2];

    ownTask = &effectTasks[currentEffectTask];
    petrifyLightModel = GetDrawingOfSet(2, petrifyRaySet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)ownTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &curDepthFlag);
    lastScale[0] = ownTask->frame * 600 + 0x800;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)petrifyLightAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    PsxSetFarColour(0, 0, 0);
    petrifyLightFade = ownTask->frame * 256;
    petrifyRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&petrifyLightModel, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets dust come down around the target while the stone closes.
 * HOW: Comes down by 190 a frame from 1400 above the middle of the target. Every frame starts
 *      three puffs at random angles, at a distance that follows a sine. Ends on frame 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051CDE6 ff7 RunPetrifyDust */
void RunPetrifyDust(void)
{
    ShownEffectTask *newTask;
    s16 i;
    EffectTask *ownTask;

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        ownTask->y += 190;
        for (i = 0; i < 3; i++) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyDust)];
            newTask->x = ownTask->x;
            newTask->y = ownTask->y;
            newTask->z = ownTask->z;
            newTask->stepC = rand() % 0x1000;
            newTask->valueD = PsxSin(ownTask->frame * 128) * 800 + 400 >> 12;
        }
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of dust around the stone.
 * HOW: The puff circles around the target, rises by 50 a frame and shows its sprite once with a
 *      shared texture of the battle; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051CEF9 ff7 DrawPetrifyDust */
void DrawPetrifyDust(void)
{
    s16 puffPlace[2];
    s16 puffZ;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    petrifyDustAnimation = GetSecondOfSet(16, petrifyRaySet);
    petrifyDustTexture = GetBattleTexture(1, battleResources);
    puffPlace[0] = task->x + (PsxCos(task->stepC) * task->valueD >> 12);
    puffZ = task->z + (PsxSin(task->stepC) * task->valueD >> 12);
    puffPlace[1] = task->y;
    PlaceScaledBillboard((EffectScratchVector *)puffPlace, 0x2000, 0);
    petrifyDustFrame = task->frame;
    petrifyRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&petrifyDustAnimation, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (!battlePaused) {
        task->y -= 50;
        task->stepC += 256;
        if (petrifyDustAnimation) {
            task->frame++;
            if (task->frame == petrifyDustAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the stone that closes around the target and then bursts.
 * HOW: For 16 frames eight models take turns, each one larger, and the last stays until frame
 *      29. Then 24 puffs of smoke fly off and the stone is drawn face by face, each face
 *      tumbling and flying by itself and getting darker by eight a frame. Ends on frame 45.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051D04E ff7 DrawPetrifyStone */
void DrawPetrifyStone(void)
{
    int spinMatrix[8];
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    MovingEffectTask *puff;
    s16 theI;
    EffectTask *theSelf;
    s16 speed;
    s16 oneAngle;

    theSelf = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)petrifyStoneAngles, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)petrifyStoneScale);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    if (theSelf->frame < 30) {
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        petrifyBurstRequest = petrifyStoneData[theSelf->frame < 16 ? theSelf->frame >> 1 : 7];
        petrifyStoneModel = GetDrawingOfSet(petrifyStoneModels[theSelf->frame < 16 ? theSelf->frame >> 1 : 7], petrifyRaySet);
        petrifyRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&petrifyStoneModel, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    } else {
        petrifyBurstFade = 128 - (theSelf->frame * 8 + (-240));
        PsxRotMatrixYXZ((EffectScratchVector *)petrifyStoneAngles, (PsxMatrix *)spinMatrix);
        PsxRotMatrixX((theSelf->frame - 30) * 256, (PsxMatrix *)spinMatrix);
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(17, petrifyRaySet));
        petrifyRayPacketPointer = DrawPetrifyStonePieces((PetrifyBurstRequest *)&petrifyBurstRequest, battleOrderingTable + 112, 12, (int)petrifyRayPacketPointer, (PetrifyPiece *)&petrifyPieces[0].movedX, (PsxMatrix *)modelMatrix, (PsxMatrix *)spinMatrix);
    }
    if (battlePaused) {
    } else {
        if (theSelf->frame == 30) {
            for (theI = 0; theI < 24; theI++) {
                puff = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifySmoke)];
                puff->x = theSelf->x;
                puff->y = theSelf->y;
                puff->z = theSelf->z;
                oneAngle = rand() % 0x1000;
                speed = rand() % 400;
                puff->stepX = PsxCos(oneAngle) * speed >> 12;
                puff->stepZ = PsxSin(oneAngle) * speed >> 12;
                puff->stepY = -rand() % 400;
            }
        }
        if (theSelf->frame >= 30) {
            MovePetrifyPieces();
        }
        theSelf->frame++;
        if (theSelf->frame == 45) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model as loose faces, each one moved and turned by itself.
 * HOW: Goes through the textured triangles of the model and then through its shaded ones. For
 *      each face it takes the middle, moves the corners so that the middle is the origin, adds
 *      the place of the piece to the middle and projects the corners with the turn of the
 *      pieces. Faces that the projection marks as bad are left out. The colour is the fade
 *      value, or the brightness of the face when flag 0x80 is set.
 * Entry: the request with the model, its flags, fade and texture page; the depth table, the
 *        shift of the depth and the packet buffer, which are not used; the places of the
 *        pieces; the matrix of the model; the matrix of a piece.
 * Exit: where the next packet goes. */
/* @implements 0x0051D354 ff7 DrawPetrifyStonePieces */
PsxTexturedPacket *DrawPetrifyStonePieces(PetrifyBurstRequest *request, int orderingTable, int depthShift, int packetBuffer, PetrifyPiece *pieces, PsxMatrix *modelMatrix, PsxMatrix *pieceMatrix)
{
    int theDepth;
    PsxTurnMatrix *matrix;
    int curUnused;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    PetrifyFaceCursor *faceRecord;
    s16 theGrey;
    int flag[2];
    PsxTexturedPacket *nextPacketKept;
    int spare;
    int count;
    PsxShortVector *curVertexC;
    int vertices;
    s16 myTexturePage;
    PsxShortVector *theVertexB;
    int unused;
    PsxShortVector *vertexANow;

    curCorners = GetScratchpad(192);
    matrix = (PsxTurnMatrix *)((int)curCorners + 40);
    vertices = (int)request->modelData + 4;
    faceRecord = (PetrifyFaceCursor *)(vertices + *request->modelData);
    texturedPacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceRecord->cornerA;
    *(int *)&faceRecord += 2;
    myTexturePage = faceRecord->cornerA & 0x19f | request->texturePageBits;
    *(int *)&faceRecord += 2;
    vertexANow = (PsxShortVector *)(vertices + faceRecord->cornerA);
    theVertexB = (PsxShortVector *)(vertices + faceRecord->cornerB);
    curVertexC = (PsxShortVector *)(vertices + faceRecord->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (vertexANow->x + theVertexB->x + curVertexC->x) / 3;
        curCorners->centerY = (vertexANow->y + theVertexB->y + curVertexC->y) / 3;
        curCorners->centerZ = (vertexANow->z + theVertexB->z + curVertexC->z) / 3;
        curCorners->corner0X = vertexANow->x - curCorners->centerX;
        curCorners->corner0Y = vertexANow->y - curCorners->centerY;
        curCorners->corner0Z = vertexANow->z - curCorners->centerZ;
        curCorners->corner1X = theVertexB->x - curCorners->centerX;
        curCorners->corner1Y = theVertexB->y - curCorners->centerY;
        curCorners->corner1Z = theVertexB->z - curCorners->centerZ;
        curCorners->corner2X = curVertexC->x - curCorners->centerX;
        curCorners->corner2Y = curVertexC->y - curCorners->centerY;
        curCorners->corner2Z = curVertexC->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->movedX;
        pieceMatrix->transY = curCorners->centerY + pieces->movedY;
        pieceMatrix->transZ = curCorners->centerZ + pieces->movedZ;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        vertexANow = (PsxShortVector *)(vertices + faceRecord->nextCornerA);
        theVertexB = (PsxShortVector *)(vertices + faceRecord->nextCornerB);
        curVertexC = (PsxShortVector *)(vertices + faceRecord->nextCornerC);
        GteStoreFlag(flag);
        if (!(flag[0] & 0x60000)) {
            texturedPacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            texturedPacket->uv0 = faceRecord->textureA;
            texturedPacket->uv1 = faceRecord->textureB;
            texturedPacket->uv2 = faceRecord->textureC;
            texturedPacket->texturePage = myTexturePage;
            if (request->flags & 0x80) {
                theGrey = faceRecord->shade & 0xff;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            } else {
                theGrey = request->fade;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            }
            *(u8 *)((char *)texturedPacket + 7) |= request->flags & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)texturedPacket);
        }
        *(int *)&faceRecord += 16;
    }
    *(int *)&faceRecord += 4;
    count = faceRecord->cornerA;
    *(int *)&faceRecord += 4;
    nextPacketKept = texturedPacket;
    vertexANow = (PsxShortVector *)(vertices + faceRecord->cornerA);
    theVertexB = (PsxShortVector *)(vertices + faceRecord->cornerB);
    curVertexC = (PsxShortVector *)(vertices + faceRecord->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (vertexANow->x + theVertexB->x + curVertexC->x) / 3;
        curCorners->centerY = (vertexANow->y + theVertexB->y + curVertexC->y) / 3;
        curCorners->centerZ = (vertexANow->z + theVertexB->z + curVertexC->z) / 3;
        curCorners->corner0X = vertexANow->x - curCorners->centerX;
        curCorners->corner0Y = vertexANow->y - curCorners->centerY;
        curCorners->corner0Z = vertexANow->z - curCorners->centerZ;
        curCorners->corner1X = theVertexB->x - curCorners->centerX;
        curCorners->corner1Y = theVertexB->y - curCorners->centerY;
        curCorners->corner1Z = theVertexB->z - curCorners->centerZ;
        curCorners->corner2X = curVertexC->x - curCorners->centerX;
        curCorners->corner2Y = curVertexC->y - curCorners->centerY;
        curCorners->corner2Z = curVertexC->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->movedX;
        pieceMatrix->transY = curCorners->centerY + pieces->movedY;
        pieceMatrix->transZ = curCorners->centerZ + pieces->movedZ;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        vertexANow = (PsxShortVector *)(vertices + faceRecord->nextCornerC);
        theVertexB = (PsxShortVector *)(vertices + faceRecord->nextShadedB);
        curVertexC = (PsxShortVector *)(vertices + faceRecord->nextShadedC);
        GteStoreFlag(flag);
        if (!(flag[0] & 0x60000)) {
            nextPacketKept->tag = 0x6000000;
            GteStoreAverageDepth(&theDepth);
            PsxDpqColour3((ColourBytes *)((int)faceRecord + 8), (ColourBytes *)((int)faceRecord + 12), (ColourBytes *)((int)faceRecord + 16), request->fade, (ColourBytes *)((int)nextPacketKept + 4), (ColourBytes *)((int)nextPacketKept + 12), (ColourBytes *)((int)nextPacketKept + 20));
            *(u8 *)((char *)nextPacketKept + 7) = request->flags & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)nextPacketKept);
        }
        *(int *)&faceRecord += 20;
    }
    return nextPacketKept;
}

/* WHAT IT DOES: Draws one puff of smoke that flies off when the stone bursts.
 * HOW: The puff is pulled down by 20 a frame and shows its sprite once with a shared texture of
 *      the battle; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051DA3A ff7 DrawPetrifySmoke */
void DrawPetrifySmoke(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    petrifySmokeAnimation = GetSecondOfSet(16, petrifyRaySet);
    petrifySmokeTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    petrifySmokeFrame = task->frame;
    petrifyRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&petrifySmokeAnimation, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepY += 20;
        if (petrifySmokeAnimation) {
            task->frame++;
            if (task->frame == petrifySmokeAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves the pieces of the burst stone by one frame.
 * HOW: Adds the speed to each of the 128 places, pulls the pieces down by 20 a frame and lets
 *      them bounce at their full speed. The ground is counted from each piece's own place at
 *      the start.
 * Entry: none.
 * Exit: places and speeds of the pieces are changed. */
/* @implements 0x0051DB60 ff7 MovePetrifyPieces */
void MovePetrifyPieces(void)
{
    s16 piece;

    for (piece = 0; piece < 128; piece++) {
        petrifyPieces[piece].movedX += petrifyPieceSpeeds[piece].speedX;
        petrifyPieces[piece].movedY += petrifyPieceSpeeds[piece].speedY;
        petrifyPieces[piece].movedZ += petrifyPieceSpeeds[piece].speedZ;
        petrifyPieceSpeeds[piece].speedY += 20;
        if (petrifyPieces[piece].movedY > 0) {
            petrifyPieces[piece].movedY = 0;
            petrifyPieceSpeeds[piece].speedY = -petrifyPieceSpeeds[piece].speedY;
        }
    }
}

/* WHAT IT DOES: Draws one petrifying ray, which sweeps over the target, and leaves sparks at
 *      its end.
 * HOW: The number of the ray gives its model and the side to which it sweeps; the sweep follows
 *      sines of the frame. The outer ray is fainter. Each inner ray starts a spark at its far
 *      end on every frame. All rays count one shared brightness up for eight frames and down
 *      after frame 24. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051DC51 ff7 DrawPetrifyRay */
void DrawPetrifyRay(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 rayEnd[2];
    s16 farEndZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    MovingEffectTask *sparkHeld;
    int spare[2];
    int flag;
    s16 sweepAngles[2];
    s16 sweepZWord;
    ShownEffectTask *ownTaskHeld;
    int unused[8];
    s16 sweepSide;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ownTaskHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sweepSide = (ownTaskHeld->stepD >> 1) * 2 + (-1);
    turnAngles[0] = PsxSin(ownTaskHeld->frame * 256) / 40 * sweepSide;
    sweepAngles[0] = turnAngles[0];
    turnAngles[1] = (PsxSin(ownTaskHeld->frame * 128) >> 5) * sweepSide;
    sweepAngles[1] = turnAngles[1];
    angleZ = 0;
    sweepZWord = angleZ;
    turnAngles[0] -= 0x400;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)petrifyRayMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    curScaleY = ownTaskHeld->valueC;
    scaleZ = 0x3000;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shift + 2) = ownTaskHeld->x;
    *(int *)((char *)shift + 6) = ownTaskHeld->y;
    *(int *)((char *)shiftZRoom + 2) = ownTaskHeld->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    PsxSetFarColour(0, 0, 0);
    if (!(ownTaskHeld->stepD % 2)) {
        petrifyRayModel = GetDrawingOfSet(1, petrifyRaySet);
    } else {
        petrifyRayModel = GetDrawingOfSet(0, petrifyRaySet);
    }
    petrifyRayFade = !(ownTaskHeld->stepD % 2) ? 0x1000 - petrifyRayLight * 32 : 0x1000 - petrifyRayLight * 24;
    petrifyRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&petrifyRayModel, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (battlePaused) {
        return;
    }
    if (!(ownTaskHeld->stepD % 2)) {
        sparkHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPetrifyRayHit)];
        sparkHeld->x = ownTaskHeld->x;
        sparkHeld->y = ownTaskHeld->y;
        sparkHeld->z = ownTaskHeld->z;
        rayEnd[0] = 0;
        rayEnd[1] = 0;
        farEndZ = ownTaskHeld->valueD;
        PsxRotMatrixYXZ((EffectScratchVector *)sweepAngles, (PsxMatrix *)modelMatrix);
        PsxMulMatrix0((PsxMatrix *)petrifyRayMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)shift + 2) = sparkHeld->x;
        *(int *)((char *)shift + 6) = sparkHeld->y;
        *(int *)((char *)shiftZRoom + 2) = sparkHeld->z;
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        PsxRotTransSV((EffectScratchVector *)rayEnd, (EffectScratchVector *)((int)sparkHeld + 4), &flag);
        sparkHeld->stepX = 0;
        sparkHeld->stepY = ownTaskHeld->stepY;
        sparkHeld->stepZ = 0;
        sparkHeld->stepD = 0;
    }
    if (ownTaskHeld->frame < 8) {
        petrifyRayLight++;
    }
    if (ownTaskHeld->frame > 24) {
        petrifyRayLight--;
    }
    ownTaskHeld->frame++;
    if (ownTaskHeld->frame == 32) {
        ownTaskHeld->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the spark at the end of a petrifying ray and the explosion that follows
 *      it.
 * HOW: Shows the sprite of the spark once, then the one of the explosion, and ends after its
 *      last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051DFD8 ff7 DrawPetrifyRayHit */
void DrawPetrifyRayHit(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2400, 0);
    if (!task->pictureIndex) {
        petrifyRayHitAnimation = GetSecondOfSet(11, petrifyRaySet);
        petrifyRayHitTexture = GetSpriteOfSet(11, petrifyRaySet);
    } else {
        petrifyRayHitAnimation = GetSecondOfSet(12, petrifyRaySet);
        petrifyRayHitTexture = GetSpriteOfSet(12, petrifyRaySet);
    }
    petrifyRayHitFrame = task->frame;
    petrifyRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&petrifyRayHitAnimation, battleOrderingTable + 112, 12, petrifyRayPacketPointer);
    if (!battlePaused && petrifyRayHitAnimation) {
        task->frame++;
        if (task->frame >= petrifyRayHitAnimation->kind->frameCount) {
            if (!task->pictureIndex) {
                task->pictureIndex = 1;
                task->frame = 0;
            } else {
                task->state = 0xffff;
            }
        }
    }
}
