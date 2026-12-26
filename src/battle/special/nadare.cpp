#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named NADARE,
 *      avalanche, unless they are there already.
 * HOW: Asks for the 7 files of the folder SPECIAL/NADARE with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00528F60 ff7 LoadNadareDrawings */
void LoadNadareDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !nadareSet) {
        fileCount = 7;
        drawings = nadareFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/NADARE", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&nadareSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends an avalanche over all targets
 *      and leaves them in ice. The game's name for its files is NADARE, avalanche.
 * HOW: Makes the model of the ice whole again from a copy, since melting changes it. Loads the
 *      drawings, sets the size of the avalanche and the number of loose faces, and starts the
 *      task.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00528FF0 ff7 StartNadareEffect */
void StartNadareEffect(int targets, int attacker)
{
    *(Block756 *)&nadareIceModel = *(Block756 *)nadareIceOriginal;
    LoadNadareDrawings();
    nadareSide = 1;
    nadareWaveScaleX = 0x2000;
    nadareWaveScaleY = 0;
    nadareWaveScaleZ = 0x5000;
    nadareLooseCount = 0;
    StartNadareTask(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Nadare attack and notes its targets.
 * HOW: The task gets the place of the attacker's tenth attach part and the middle of the
 *      targets; they only decide from which side the avalanche comes. Sorts the faces of the
 *      ice and plays sound 395 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052904F ff7 StartNadareTask */
void StartNadareTask(int targets, int attacker)
{
    ShownEffectTask *started;

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunNadare)];
    started->valueE = attacker;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetTargetsCentre(targets, (PointWork *)((int)started + 12));
    if (started->z > started->stepZ) {
        nadareSide *= -1;
    }
    nadareTargets = targets;
    SortNadareIceFaces();
    PlayBattleSoundAtActor(395, attacker, 64);
}

/* WHAT IT DOES: Puts the 36 faces of the ice in the order in which they come loose, from the
 *      lowest up.
 * HOW: Goes by the height of the first corner of each face. Sets the shift of every face to 0
 *      and marks all as fast.
 * Entry: none.
 * Exit: nothing; the order is in a global. */
/* @implements 0x005290FC ff7 SortNadareIceFaces */
void SortNadareIceFaces(void)
{
    s16 j;
    s16 i;
    s16 *faceWords;
    s16 theLowest;
    int modelData;
    s16 best;
    NadareIceCorner *corner;

    for (i = 0; i < 36; i++) {
        nadareFaceLoose[i] = 0;
        nadareFaceShifts[i].z = 0;
        nadareFaceShifts[i].y = 0;
        nadareFaceShifts[i].x = 0;
    }
    modelData = (int)nadareIceData;
    faceWords = (s16 *)(modelData + nadareIceModel);
    faceWords += 2;
    for (i = 0; i < 36; i++) {
        theLowest = 0x8000;
        for (j = 0; j < 36; j++) {
            if (!nadareFaceLoose[j]) {
                corner = (NadareIceCorner *)(modelData + faceWords[j * 8]);
                if (corner->y > theLowest) {
                    theLowest = corner->y;
                    best = j;
                }
            }
        }
        nadareFaceOrder[i] = best;
        nadareFaceLoose[best] = 1;
    }
    for (i = 0; i < 36; i++) {
        nadareFaceLoose[i] = 0;
    }
}

/* WHAT IT DOES: Runs the Nadare attack frame by frame.
 * HOW: Frame 0 starts the avalanche behind the attacker's side. Frame 40 covers each target in
 *      ice, starts the task that melts it and plays sound 393. From frame 87 to 93 a spark a
 *      frame appears at each target. All targets are hit on frame 90 and the task ends after
 *      100. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00529257 ff7 RunNadare */
void RunNadare(void)
{
    int curUnused[13];
    ShownEffectTask *child;
    int notUsed;
    s16 i;
    int spare[3];
    EffectTask *current;
    int unused[2];

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawNadareWave)];
            child->x = 0;
            child->z = nadareSide * -0x2000;
            child->y = 0;
            child->stepZ = nadareSide * 1000;
        }
        if (current->frame > 86 && current->frame < 94) {
            for (i = 0; i < 10; i++) {
                if (nadareTargets & 1 << i) {
                    child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawNadareSpark)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                    child->x += rand() % 600 - 300;
                    child->y += rand() % 600 - 300;
                    child->z += rand() % 600 - 300;
                }
            }
        }
        if (current->frame == 40) {
            for (i = 0; i < 10; i++) {
                if (nadareTargets & 1 << i) {
                    child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawNadareIce)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                }
            }
            StartEffectTask((int)MeltNadareIce);
            PlayBattleSoundAtActor(393, -1, 64);
        }
        if (current->frame == 90) {
            for (i = 0; i < 10; i++) {
                if (nadareTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        current->frame++;
        if (current->frame == 100) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the ice of the Nadare attack fall apart.
 * HOW: Waits 30 frames and plays sound 394. From then on two more faces a frame come loose. A
 *      loose face sinks by 40 a frame and gets darker; the light is changed in the model
 *      itself, which all targets share. Ends after 60 frames. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00529512 ff7 MeltNadareIce */
void MeltNadareIce(void)
{
    s16 i;
    s16 *faceWords;
    EffectTask *effect;
    int modelData;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 30) {
            PlayBattleSoundAtActor(394, -1, 64);
        }
        if (effect->frame >= 30) {
            if (nadareLooseCount != 36) {
                for (i = 0; i < 2; i++, nadareLooseCount++) {
                    nadareFaceLoose[nadareFaceOrder[nadareLooseCount]] = 1;
                }
            }
            modelData = (int)nadareIceData;
            faceWords = (s16 *)(modelData + nadareIceModel);
            faceWords += 2;
            for (i = 0; i < 36; i++) {
                if (nadareFaceLoose[i] == 1) {
                    nadareFaceShifts[i].y += 40;
                    if (faceWords[i * 8 + 3]) {
                        faceWords[i * 8 + 3] -= 16;
                    }
                }
            }
        }
        effect->frame++;
        if (effect->frame == 60) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ice round one target of the Nadare attack.
 * HOW: From frame 30 to 47 a puff of mist a frame appears round it, higher each time. Ends
 *      after 60 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00529685 ff7 DrawNadareIce */
void DrawNadareIce(void)
{
    int faceTurn[8];
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *mist;
    int notUsed;
    s16 side;
    s16 age;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)nadareIceTurn, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)nadareIceScale);
    *(int *)((char *)theShiftXY + 2) = effect->x;
    *(int *)((char *)theShiftXY + 6) = effect->y;
    *(int *)((char *)shiftDepth + 2) = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxRotMatrixYXZ((EffectScratchVector *)nadareIceTurn, (PsxMatrix *)faceTurn);
    PsxSetFarColour(0, 0, 0);
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(5, nadareSet));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(6, nadareSet));
    nadarePacketPointer = DrawNadareIceFaces((NadareIceRequest *)nadareIceRequest, battleOrderingTable + 112, 12, (int)nadarePacketPointer, (NadareFaceShift *)&nadareFaceShifts[0].x, (PsxMatrix *)matrix, (PsxMatrix *)faceTurn);
    if (battlePaused) {
    } else {
        if (effect->frame >= 30 && effect->frame < 48) {
            age = effect->frame - 30;
            mist = &effectTasks[StartEffectTask((int)DrawNadareMist)];
            side = rand() % 0x1000;
            mist->x = effect->x + (PsxSin(side) * 700 >> 12);
            mist->z = effect->z + (PsxCos(side) * 700 >> 12);
            mist->y = -age * 90 + rand() % 400 + (-200);
        }
        effect->frame++;
        if (effect->frame == 60) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model of triangles whose faces can each be shifted by themselves.
 * HOW: Each face is moved to its middle and its shift there, turned by the matrix of the faces
 *      and then by that of the model. First come the faces with a picture, then those with a
 *      colour at each corner. Faces the projection cannot place are left out. The light of a
 *      face comes from the model or, without flag 0x80, from the request.
 * Entry: the request, the depth table and its shift, the packet pointer, the shifts of the
 *        faces, the matrix of the model and the matrix of the faces. The depth table, its shift
 *        and the packet pointer are not used.
 * Exit: where the next drawing packet goes. */
/* @implements 0x0052988B ff7 DrawNadareIceFaces */
PsxTexturedPacket *DrawNadareIceFaces(NadareIceRequest *request, int depthTable, int depthShift, int packets, NadareFaceShift *faceShift, PsxMatrix *modelMatrix, PsxMatrix *faceMatrix)
{
    int theDepth;
    PsxTurnMatrix *viewMatrix;
    int theSpare;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    NadareIceFace *faceWords;
    s16 myShade;
    int projectionFlags[2];
    PsxTexturedPacket *thisColourPacket;
    int spare;
    int count;
    PsxShortVector *cornerCHeld;
    int modelData;
    s16 myTexturePage;
    PsxShortVector *thisCornerB;
    int unused;
    PsxShortVector *cornerA;

    curCorners = GetScratchpad(192);
    viewMatrix = (PsxTurnMatrix *)((int)curCorners + 40);
    modelData = (int)request->model + 4;
    faceWords = (NadareIceFace *)(modelData + *request->model);
    texturedPacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceWords->cornerA;
    *(int *)&faceWords += 2;
    myTexturePage = faceWords->cornerA & 0x19f | request->texturePage;
    *(int *)&faceWords += 2;
    cornerA = (PsxShortVector *)(modelData + faceWords->cornerA);
    thisCornerB = (PsxShortVector *)(modelData + faceWords->cornerB);
    cornerCHeld = (PsxShortVector *)(modelData + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (cornerA->x + thisCornerB->x + cornerCHeld->x) / 3;
        curCorners->centerY = (cornerA->y + thisCornerB->y + cornerCHeld->y) / 3;
        curCorners->centerZ = (cornerA->z + thisCornerB->z + cornerCHeld->z) / 3;
        curCorners->corner0X = cornerA->x - curCorners->centerX;
        curCorners->corner0Y = cornerA->y - curCorners->centerY;
        curCorners->corner0Z = cornerA->z - curCorners->centerZ;
        curCorners->corner1X = thisCornerB->x - curCorners->centerX;
        curCorners->corner1Y = thisCornerB->y - curCorners->centerY;
        curCorners->corner1Z = thisCornerB->z - curCorners->centerZ;
        curCorners->corner2X = cornerCHeld->x - curCorners->centerX;
        curCorners->corner2Y = cornerCHeld->y - curCorners->centerY;
        curCorners->corner2Z = cornerCHeld->z - curCorners->centerZ;
        faceMatrix->transX = curCorners->centerX + faceShift->x;
        faceMatrix->transY = curCorners->centerY + faceShift->y;
        faceMatrix->transZ = curCorners->centerZ + faceShift->z;
        faceShift++;
        PsxCompMatrix(modelMatrix, (char *)faceMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix(viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        cornerA = (PsxShortVector *)(modelData + faceWords->nextCornerA);
        thisCornerB = (PsxShortVector *)(modelData + faceWords->nextCornerB);
        cornerCHeld = (PsxShortVector *)(modelData + faceWords->nextCornerC);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            texturedPacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            texturedPacket->uv0 = faceWords->texturePlaceA;
            texturedPacket->uv1 = faceWords->texturePlaceB;
            texturedPacket->uv2 = faceWords->texturePlaceC;
            texturedPacket->texturePage = myTexturePage;
            if (request->flags & 0x80) {
                myShade = faceWords->shade & 0xff;
                texturedPacket->colour = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
            } else {
                myShade = request->fade;
                texturedPacket->colour = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
            }
            *(u8 *)((char *)texturedPacket + 7) |= request->flags & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)texturedPacket);
        }
        *(int *)&faceWords += 16;
    }
    *(int *)&faceWords += 4;
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    thisColourPacket = texturedPacket;
    cornerA = (PsxShortVector *)(modelData + faceWords->cornerA);
    thisCornerB = (PsxShortVector *)(modelData + faceWords->cornerB);
    cornerCHeld = (PsxShortVector *)(modelData + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (cornerA->x + thisCornerB->x + cornerCHeld->x) / 3;
        curCorners->centerY = (cornerA->y + thisCornerB->y + cornerCHeld->y) / 3;
        curCorners->centerZ = (cornerA->z + thisCornerB->z + cornerCHeld->z) / 3;
        curCorners->corner0X = cornerA->x - curCorners->centerX;
        curCorners->corner0Y = cornerA->y - curCorners->centerY;
        curCorners->corner0Z = cornerA->z - curCorners->centerZ;
        curCorners->corner1X = thisCornerB->x - curCorners->centerX;
        curCorners->corner1Y = thisCornerB->y - curCorners->centerY;
        curCorners->corner1Z = thisCornerB->z - curCorners->centerZ;
        curCorners->corner2X = cornerCHeld->x - curCorners->centerX;
        curCorners->corner2Y = cornerCHeld->y - curCorners->centerY;
        curCorners->corner2Z = cornerCHeld->z - curCorners->centerZ;
        faceMatrix->transX = curCorners->centerX + faceShift->x;
        faceMatrix->transY = curCorners->centerY + faceShift->y;
        faceMatrix->transZ = curCorners->centerZ + faceShift->z;
        faceShift++;
        PsxCompMatrix(modelMatrix, (char *)faceMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix(viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        cornerA = (PsxShortVector *)(modelData + faceWords->nextCornerC);
        thisCornerB = (PsxShortVector *)(modelData + faceWords->nextColouredCornerB);
        cornerCHeld = (PsxShortVector *)(modelData + faceWords->nextColouredCornerC);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            thisColourPacket->tag = 0x6000000;
            GteStoreAverageDepth(&theDepth);
            PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)thisColourPacket + 4), (ColourBytes *)((int)thisColourPacket + 12), (ColourBytes *)((int)thisColourPacket + 20));
            *(u8 *)((char *)thisColourPacket + 7) = request->flags & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)thisColourPacket);
        }
        *(int *)&faceWords += 20;
    }
    return thisColourPacket;
}

/* WHAT IT DOES: Draws one puff of mist round the melting ice of the Nadare attack.
 * HOW: Uses a picture of the battle's own at twice its size. It sinks by 80 a frame and ends
 *      after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00529F71 ff7 DrawNadareMist */
void DrawNadareMist(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    nadareMistSprite = GetSecondOfSet(4, nadareSet);
    nadareMistTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    nadareMistFrame = task->frame;
    nadarePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&nadareMistSprite, battleOrderingTable + 112, 12, nadarePacketPointer);
    if (battlePaused) {
    } else {
        task->y += 80;
        if (nadareMistSprite) {
            task->frame++;
            if (task->frame >= nadareMistSprite->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one spark at a target of the Nadare attack.
 * HOW: The picture faces the camera at one and a half times its size and ends after the last
 *      frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052A056 ff7 DrawNadareSpark */
void DrawNadareSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    nadareSparkSprite = GetSecondOfSet(3, nadareSet);
    nadareSparkTexture = GetSpriteOfSet(3, nadareSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    nadareSparkFrame = task->frame;
    nadarePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&nadareSparkSprite, battleOrderingTable + 112, 12, nadarePacketPointer);
    if (battlePaused) {
    } else if (nadareSparkSprite) {
        task->frame++;
        if (task->frame >= nadareSparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the avalanche of the Nadare attack and moves it on.
 * HOW: The model rolls along z, a little slower each frame, and gets higher and wider. For 15
 *      frames six clouds a frame start along its front. The point the camera looks at jumps by
 *      64 up and down. From frame 42 a see-through model that gets darker takes its place. Ends
 *      after 50 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052A129 ff7 DrawNadareWave */
void DrawNadareWave(void)
{
    s16 spin[2];
    s16 angleZ;
    int curUnused[2];
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *cloud;
    s16 i;
    int notUsed[2];
    ShownEffectTask *wave;
    int unused[9];

    wave = (ShownEffectTask *)&effectTasks[currentEffectTask];
    angleZ = 0;
    spin[0] = angleZ;
    spin[1] = nadareSide * -0x400;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&nadareWaveScaleX);
    *(int *)((char *)theShiftXY + 2) = wave->x;
    *(int *)((char *)theShiftXY + 6) = wave->y;
    *(int *)((char *)shiftDepth + 2) = wave->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    nadareWaveFade = wave->frame < 42 ? 128 : (50 - wave->frame) * 16;
    nadareWaveFlags = nadareWaveFade - 128 ? 8 : 0;
    if (nadareWaveFade == 128) {
        nadareWaveModel = GetDrawingOfSet(0, nadareSet);
    } else {
        nadareWaveModel = GetDrawingOfSet(1, nadareSet);
    }
    nadarePacketPointer = DrawEffectModel((ModelDrawRequest *)&nadareWaveModel, battleOrderingTable + 112, 12, nadarePacketPointer);
    if (battlePaused) {
    } else {
        nadareWaveScaleX += 300;
        nadareWaveScaleY += 400;
        if (wave->frame < 15) {
            for (i = 0; i < 6; i++) {
                cloud = &effectTasks[StartEffectTask((int)DrawNadareCloud)];
                cloud->x = rand() % 0x4000 - 0x2000;
                cloud->z = wave->z;
                cloud->y = 0;
            }
        }
        wave->z += wave->stepZ;
        wave->stepZ -= nadareSide * 15;
        cameraTargetY += 64 - wave->frame % 2 * 128;
        wave->frame++;
        if (wave->frame == 50) {
            wave->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one cloud of snow in front of the avalanche of the Nadare attack.
 * HOW: The picture is three times its size, rises by 100 a frame, runs along with the avalanche
 *      and ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052A3B0 ff7 DrawNadareCloud */
void DrawNadareCloud(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    nadareCloudSprite = GetSecondOfSet(2, nadareSet);
    nadareCloudTexture = GetSpriteOfSet(2, nadareSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    nadareCloudFrame = task->frame;
    nadarePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&nadareCloudSprite, battleOrderingTable + 112, 12, nadarePacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 100;
        task->z += nadareSide * 900;
        if (nadareCloudSprite) {
            task->frame++;
            if (task->frame >= nadareCloudSprite->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}
