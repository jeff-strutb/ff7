#include "game.h"

/* WHAT IT DOES: Loads the two pictures and two models of the spell Shield.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder magic/seald with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Shield is loaded. */
/* @implements 0x00532A80 ff7 LoadShieldEffect */
void LoadShieldEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !shieldDrawings) {
        fileCount = 4;
        files = shieldFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("magic/seald", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&shieldDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Shield.
 * HOW: Loads the drawings if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00532B10 ff7 StartShieldEffect */
void StartShieldEffect(int targets, int caster)
{
    LoadShieldEffect();
    StartShieldTasks(targets, caster);
}

/* WHAT IT DOES: Starts the effect of Shield on the first target and plays its sound.
 * HOW: Only the lowest actor in the mask gets the effect. One task changes the packet buffer of
 *      the effects each frame.
 * Entry: the mask of the targets and the actor that casts the spell; the actor is not used.
 * Exit: shieldTarget is set. */
/* @implements 0x00532B2A ff7 StartShieldTasks */
void StartShieldTasks(int targets, int caster)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                shieldTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpShield);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 365);
}

/* WHAT IT DOES: Task that prepares the shell of Shield, starts the task that directs it, and
 *      ends itself.
 * HOW: The shell is as large as the target's radius plus 288, 1900 at most. The shell that
 *      bursts at the end is 576 larger.
 * Entry: none; reads shieldTarget and the running effect task.
 * Exit: nothing. */
/* @implements 0x00532BC6 ff7 SetUpShield */
void SetUpShield(void)
{
    ShownEffectTask *task;
    EffectScratchWork *work;
    int theReach;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunShield)];
    GetActorBonePosition(shieldTarget, battleActorStates[shieldTarget].centerPart, (PointWork *)((int)task + 4));
    theReach = battleActorStates[shieldTarget].bodyRadius + 288;
    if (theReach > 0x76c) {
        theReach = 0x76c;
    }
    task->valueD = (theReach << 12) / 1000;
    theReach += 576;
    task->stepD = (theReach << 12) / 425;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)shieldShellModel;
    PrepareShieldPieces(work);
}

/* WHAT IT DOES: Prepares the way each triangle of the shell flies in.
 * HOW: The model is a list of corners with its length in front, then the triangles.
 * Entry: a work area whose x is the model.
 * Exit: shieldPieces is filled. */
/* @implements 0x00532CB2 ff7 PrepareShieldPieces */
void PrepareShieldPieces(EffectScratchWork *work)
{
    int corners;
    ShieldFaceCorners *faces;

    corners = work->x + 4;
    faces = (ShieldFaceCorners *)(corners + *(int *)work->x);
    work->thirdY = 0;
    faces = PrepareShieldTriangles(work, corners, (int *)faces);
}

/* WHAT IT DOES: Works out where each triangle of the shell starts and how far it moves per
 *      frame.
 * HOW: Two edges give the direction the triangle looks in; it is turned round for the first
 *      128. The start lies 1000 to 4999 away along that direction, and a twelfth of it is
 *      covered each frame.
 * Entry: the work area, the corners and the list of triangles with its count in front.
 * Exit: the end of the list; the number of the next piece is kept in the work area. */
/* @implements 0x00532CF5 ff7 PrepareShieldTriangles */
ShieldFaceCorners *PrepareShieldTriangles(EffectScratchWork *work, int corners, int *faceList)
{
    int myFaceCount;
    int stepLength;
    int myDistance;
    PsxShortVector *ownThirdCorner;
    int pieceNumber;
    PsxShortVector *theCornerB;
    int index;
    PsxShortVector *curCornerA;
    int unused[3];
    ShieldFaceCorners *face;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->thirdY;
    face = (ShieldFaceCorners *)((int)faceList + 4);
    for (index = 0; index < myFaceCount; index++) {
        curCornerA = (PsxShortVector *)(corners + face->corner0);
        theCornerB = (PsxShortVector *)(corners + face->corner1);
        ownThirdCorner = (PsxShortVector *)(corners + face->corner2);
        work->edgeAX = theCornerB->x - ownThirdCorner->x;
        work->edgeAY = theCornerB->y - ownThirdCorner->y;
        work->edgeAZ = theCornerB->z - ownThirdCorner->z;
        work->edgeBX = curCornerA->x - theCornerB->x;
        work->edgeBY = curCornerA->y - theCornerB->y;
        work->edgeBZ = curCornerA->z - theCornerB->z;
        myDistance = rand() % 0xfa0 + 1000;
        stepLength = myDistance / 12;
        PsxOuterProduct12((ScaleWork *)((int)work + 124), (ScaleWork *)((int)work + 140), (EffectScratchWork *)((int)work + 156));
        PsxVectorNormal((EffectScratchWork *)((int)work + 156), (EffectScratchWork *)((int)work + 156));
        if (index < 128) {
            work->normalX = -work->normalX;
            work->normalY = -work->normalY;
            work->normalZ = -work->normalZ;
        }
        shieldPieces[pieceNumber].offsetX = work->normalX * myDistance >> 12;
        shieldPieces[pieceNumber].offsetY = work->normalY * myDistance >> 12;
        shieldPieces[pieceNumber].offsetZ = work->normalZ * myDistance >> 12;
        shieldPieces[pieceNumber].stepX = work->normalX * stepLength >> 12;
        shieldPieces[pieceNumber].stepY = work->normalY * stepLength >> 12;
        shieldPieces[pieceNumber].stepZ = work->normalZ * stepLength >> 12;
        pieceNumber++;
        face += 2;
    }
    work->thirdY = pieceNumber;
    return face;
}

/* WHAT IT DOES: Directs Shield: the shell comes together, the screen flashes white, and a larger
 *      shell spins away.
 * HOW: Frame 1 starts the shell, frame 14 turns the screen white at once, frame 15 starts the
 *      larger shell with chance spins, frame 16 lets the white go over 3 frames, frame 32 shows
 *      the hit. The task ends on frame 44. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00532F75 ff7 RunShield */
void RunShield(void)
{
    ShownEffectTask *director;
    MovingEffectTask *shell;

    director = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (director->frame == 1) {
            shell = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShieldShell)];
            *(Block8 *)((char *)shell + 4) = *(Block8 *)((char *)director + 4);
            shell->valueD = director->valueD;
        }
        if (director->frame == 14) {
            FadeScreenToWhite(1);
        }
        if (director->frame == 16) {
            FadeScreenFromWhite(3);
        }
        if (director->frame == 15) {
            shell = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShieldBurst)];
            *(Block8 *)((char *)shell + 4) = *(Block8 *)((char *)director + 4);
            shell->stepX = 0;
            shell->stepY = rand() % 16 + 42;
            shell->stepZ = 16;
            shell->valueB = rand() % 8 + 8;
            shell->valueC = 4;
            shell->stepC = rand() % 24 + 32;
            shell->valueD = director->stepD;
        }
        if (director->frame == 32) {
            ShowTargetHit(shieldTarget);
        }
        if (director->frame >= 44) {
            director->state = 0xffff;
        }
        director->frame++;
    }
}

/* WHAT IT DOES: Draws the larger shell of Shield, which spins and fades.
 * HOW: Turns about all three axes by steps of its own. Fades to black from frame 12 to 24, when
 *      the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00533109 ff7 DrawShieldBurst */
void DrawShieldBurst(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    int thisModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = task->stepX;
    theTurn[1] = task->stepZ;
    angleZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)thisModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = task->x;
    *(int *)((char *)oneMatrixShift + 6) = task->y;
    *(int *)((char *)matrixDepth + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisModelMatrix, (PsxMatrixNode *)thisModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisModelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, shieldDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 12) {
        request->fade = (task->frame - 12) * 341;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 24) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the shell of Shield round the target while it comes together.
 * HOW: For 12 frames its triangles are drawn one by one as they fly in; then the whole model is
 *      shown for the rest of the 14 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005332E0 ff7 DrawShieldShell */
void DrawShieldShell(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *shell;
    int unused[2];
    PieceDrawWork *work;
    int curModelMatrix[4];
    int thisMatrixShift[2];
    int curShiftZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    shell = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curModelMatrix);
    *(int *)((char *)thisMatrixShift + 2) = shell->x;
    *(int *)((char *)thisMatrixShift + 6) = shell->y;
    *(int *)((char *)curShiftZ + 2) = shell->z;
    scaleZ = shell->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curModelMatrix, (PsxMatrixNode *)curModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curModelMatrix);
    if (shell->frame >= 12) {
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(2, shieldDrawings);
        request->flags = 8;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, shieldDrawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, shieldDrawings));
        work = (PieceDrawWork *)GetScratchpad(0);
        work->model = (DrawingList *)shieldShellModel;
        work->orderingTable = battleOrderingTable + 112;
        work->depthShift = 12;
        work->packet = (PsxFacePacket *)GetPrimitiveBuffer();
        effectPacketPointer = DrawShieldPieces(work, shell->frame);
    }
    if (shell->frame >= 14) {
        shell->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        shell->frame++;
    }
}

/* WHAT IT DOES: Draws all triangles of the shell while they fly in.
 * HOW: Takes the texture page of the model, then draws the triangles.
 * Entry: the work area with the model, and the frame.
 * Exit: the next free packet. */
/* @implements 0x005334DC ff7 DrawShieldPieces */
PsxTexturedPacket *DrawShieldPieces(PieceDrawWork *work, int time)
{
    int corners;
    int *faces;

    corners = (int)work->model + 4;
    faces = (int *)(corners + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    faces = DrawShieldTriangles(work, corners, faces, time);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the triangles of the shell.
 * HOW: Each corner is moved by what is left of the triangle's way, and a twelfth of the way is
 *      taken off each frame. The triangles are see-through and get brighter by 15 each frame
 *      until frame 8. They stand still while the battle is paused.
 * Entry: the work area, the corners, the list of triangles with its count in front, and the
 *        frame.
 * Exit: the end of the list; the work area keeps the next packet and the next piece. */
/* @implements 0x00533539 ff7 DrawShieldTriangles */
int *DrawShieldTriangles(PieceDrawWork *work, int corners, int *faceList, int time)
{
    int myFaceCount;
    int unusedHeld[2];
    int pieceNumber;
    int index;
    s16 offsetZ;
    s16 wayY;
    PsxFacePacket *onePacket;
    s16 wayX;
    ShieldTriangle *face;
    int thisTableShift;
    int colourWord;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->pieceIndex;
    thisTableShift = 14 - work->depthShift;
    if (time < 8) {
        colourWord = time * 0xf0f0f;
        colourWord |= 0x26000000;
    } else {
        colourWord = 0x26808080;
    }
    face = (ShieldTriangle *)((int)faceList + 4);
    onePacket = work->packet;
    for (index = 0; index < myFaceCount; index++, pieceNumber++, face++) {
        *(Block8 *)((char *)work + 180) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 188) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 196) = *(Block8 *)((char *)corners + face->corner2);
        *(int *)&wayX = shieldPieces[pieceNumber].offsetX;
        *(int *)&wayY = shieldPieces[pieceNumber].offsetY;
        *(int *)&offsetZ = shieldPieces[pieceNumber].offsetZ;
        if (!battlePaused) {
            shieldPieces[pieceNumber].offsetX -= shieldPieces[pieceNumber].stepX;
            shieldPieces[pieceNumber].offsetY -= shieldPieces[pieceNumber].stepY;
            shieldPieces[pieceNumber].offsetZ -= shieldPieces[pieceNumber].stepZ;
        }
        work->corner0Pad += wayX;
        work->corner1X += wayY;
        work->corner1Y += offsetZ;
        work->corner1Pad += wayX;
        work->corner2X += wayY;
        work->corner2Y += offsetZ;
        work->corner2Pad += wayX;
        work->corner3X += wayY;
        work->corner3Y += offsetZ;
        GteLoadVertices((ScratchCorners *)((int)work + 180), (TracedPoint *)((int)work + 188), (TracedPoint *)((int)work + 196));
        GteTransformTriangle();
        onePacket->tag = onePacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)onePacket + 7) = 36;
        onePacket->colour = colourWord;
        onePacket->uv1 = face->uv1 | work->textureBits;
        onePacket->uv0 = face->uv0;
        onePacket->uv2 = face->uv2;
        GteStoreFacing((int *)((int)work + 20));
        GteStoreAverageDepth((int *)((int)work + 28));
        DrawPsxPrimitive((PsxPacket *)onePacket);
    }
    work->pieceIndex = pieceNumber;
    work->packet = onePacket;
    return (int *)face;
}
