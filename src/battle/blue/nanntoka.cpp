#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Pandora's Box, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/nanntoka and asks for 6 drawings; pandorasBoxDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; pandorasBoxDrawings holds the set. */
/* @implements 0x005666B0 ff7 LoadPandorasBoxDrawings */
void LoadPandorasBoxDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !pandorasBoxDrawings) {
        fileCount = 6;
        theFileList = pandorasBoxFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/nanntoka", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&pandorasBoxDrawings, (void *)pool);
        LoadSoundSets(pandorasBoxSounds);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Pandora's Box.
 * HOW: Clears the memory of all streaks first.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00566751 ff7 StartPandorasBoxEffect */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartPandorasBoxEffect(int targets, int attacker)
{
    memset(&pandorasBoxStreaks[0].x, 0, 0x1f40);
    BeginPandorasBox(targets, attacker);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the drawings of Pandora's Box, starts its first task, notes the targets
 *      and plays its sounds.
 * HOW: The first task changes the packet buffer each frame. Notes that the screen is still to
 *      be broken. The actor that uses the skill is not used.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00566776 ff7 BeginPandorasBox */
void BeginPandorasBox(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadPandorasBoxDrawings();
    StartEffectTask((int)SetUpPandorasBox);
    pandorasBoxTargets = targets;
    pandorasBoxBreakPending = 1;
    pandorasBoxStarted = pandorasBoxBreakPending;
    PlayEffectSound(33, 64, 0);
}

/* WHAT IT DOES: Starts the two running tasks of Pandora's Box, the scene and the streaks, and
 *      lays out the tiles of the screen.
 * HOW: Ends itself at once.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x005667E1 ff7 SetUpPandorasBox */
void SetUpPandorasBox(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = &effectTasks[StartEffectTask((int)RunPandorasBox)];
    task->target = 0;
    task = &effectTasks[StartEffectTask((int)RunPandorasBoxStreaks)];
    CutPandorasBoxTiles();
    ClearPandorasBoxStreaks();
}

/* WHAT IT DOES: Cuts the screen into tiles of 8 by 8 pixels and gives each its speed, spin and
 *      texture place.
 * HOW: There are 21 rows of 40 tiles. The tiles fly apart from the middle and upwards, at
 *      random towards the viewer. The left 30 columns take their texture from the first copy of
 *      the screen, the right ten columns from three more copies, one for every seven rows.
 *      Fifteen random spins are shared by all tiles; they get wilder one after the other.
 * Entry: nothing.
 * Exit: nothing; pandorasBoxTiles, pandorasBoxAngles and pandorasBoxSpins are set. */
/* @implements 0x0056684E ff7 CutPandorasBoxTiles */
void CutPandorasBoxTiles(void)
{
    int ownPageBits;
    int randomValue;
    int curDepth;
    int middleY;
    int column;
    int oneMiddleX;
    int row;

    ownPageBits = 0;
    curDepth = PsxReadGeomScreen() * 4;
    PsxReadGeomOffset(&oneMiddleX, &middleY);
    oneMiddleX = 160;
    middleY = 120;
    for (row = 0; row < 21; row++) {
        for (column = 0; column < 40; column++) {
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24) = column * 8 + 4 - oneMiddleX;
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 2) = row * 8 + 4 - middleY;
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 4) = curDepth;
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 6) = rand() % 15;
            randomValue = rand();
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 8) = column * 2 + (-40) - (column - 20 >> 1);
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 10) = row * 2 + (-48) - (randomValue & 3);
            randomValue %= 5;
            *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 12) = -((32 - row) * 2 * randomValue);
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) = row * 0x800 | column * 8;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) = *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) + 8 | ownPageBits;
        }
    }
    row = 0;
    for (randomValue = 0; row < 7; row++, randomValue++) {
        column = 30;
        for (ownPageBits = 0; column < 40; column++, ownPageBits++) {
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) = randomValue * 0x800 | ownPageBits * 8;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) &= ~0xffff;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) |= *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) + 8;
        }
    }
    row = 7;
    for (randomValue = 0; row < 14; row++, randomValue++) {
        column = 30;
        for (ownPageBits = 0; column < 40; column++, ownPageBits++) {
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) = randomValue * 0x800 | ownPageBits * 8;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) &= ~0xffff;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) |= *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) + 8;
        }
    }
    row = 14;
    for (randomValue = 0; row < 21; row++, randomValue++) {
        column = 30;
        for (ownPageBits = 0; column < 40; column++, ownPageBits++) {
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) = randomValue * 0x800 | ownPageBits * 8;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) &= ~0xffff;
            *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20) |= *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16) + 8;
        }
    }
    for (row = 0; row < 15; row++) {
        pandorasBoxAngles[row].z = 0;
        pandorasBoxAngles[row].y = 0;
        pandorasBoxAngles[row].x = 0;
        column = row * 48 + 72;
        randomValue = column * 2;
        pandorasBoxSpins[row].x = rand() % randomValue - column;
        pandorasBoxSpins[row].y = rand() % randomValue - column;
        pandorasBoxSpins[row].z = rand() % randomValue - column;
    }
}

/* WHAT IT DOES: Runs the scene of Pandora's Box: a light, a space with stars and meteors, a
 *      question mark, and the hits.
 * HOW: Works in steps by the frame. Frame 0 starts the light. Frame 23 hides the stage and the
 *      actors, and frame 24 starts two star fields. Frames 34, 35 and 37 each start a meteor,
 *      frame 90 the question mark. Frame 225 shows the stage and the actors again, frame 250
 *      the hits. Frame 255 frees the copies of the screen and the two sounds and ends the task.
 *      A part that would scroll one copy across the screen is switched off by a constant.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00566DD1 ff7 RunPandorasBox */
void RunPandorasBox(void)
{
    int height;
    int cornerDepth;
    int ownSecondX;
    int copyY;
    int firstXHere;
    int textureRow;
    int sourceX;
    int copyColourHere;
    int copyWidth;
    EffectTask *oneTask;
    MovingEffectTask *ownPart;
    int myWho;
    MovingEffectTask *meteorHere;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (0) {
            firstXHere = pandorasBoxScrollPlace % 512;
            ownSecondX = (firstXHere + 256) % 512;
            pandorasBoxScrollPlace++;
            copyY = 0;
            copyWidth = 256;
            height = 256;
            sourceX = 0;
            textureRow = 0;
            cornerDepth = 0;
            copyColourHere = -1;
            if (GetEffectTexture(pandorasBoxCopyMiddle)) {
                AddFlatTexturedRect(firstXHere, copyY, copyWidth, height, sourceX, textureRow, cornerDepth, 0x3f800000, copyColourHere, 0, GetEffectTexture(pandorasBoxCopyMiddle));
            }
            if (GetEffectTexture(pandorasBoxCopyMiddle)) {
                AddFlatTexturedRect(ownSecondX, copyY, copyWidth, height, sourceX, textureRow, cornerDepth, 0x3f800000, copyColourHere, 0, GetEffectTexture(pandorasBoxCopyMiddle));
            }
        }
        switch (oneTask->target) {
        case 0:
            ownPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxLight)];
            ownPart->valueC = 0;
            ownPart->stepC = 163;
            oneTask->target++;
            break;
        case 1:
            if (oneTask->frame == 23) {
                stageHideFlags |= 7;
                for (myWho = 0; myWho < 10; myWho++) {
                    battleActorStates[myWho].displayFlags |= 6;
                }
            }
            if (oneTask->frame == 24) {
                ownPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxStars)];
                ownPart->x = 0;
                ownPart->y = 0xfb8c;
                ownPart->z = 0x4bc8;
                ownPart->stepX = 256;
                ownPart->stepY = 4;
                ownPart->stepZ = 0;
                ownPart->valueB = 6;
                ownPart->valueC = 0xe66;
                ownPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxStars)];
                ownPart->x = 0;
                ownPart->y = 0xfba0;
                ownPart->z = 0x4a9c;
                ownPart->stepX = 0;
                ownPart->stepY = 3;
                ownPart->stepZ = 0;
                ownPart->valueB = 4;
                ownPart->valueC = 0xd99;
                oneTask->target++;
            }
            break;
        case 2:
            if (oneTask->frame == 34) {
                meteorHere = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxMeteor)];
                meteorHere->x = 0xfaec;
                meteorHere->y = 100;
                meteorHere->z = 0x7d0;
                meteorHere->stepX = 63;
                meteorHere->stepY = 0xfff5;
                meteorHere->stepZ = 0xffde;
                meteorHere->valueC = 0;
                meteorHere->stepC = 32;
                meteorHere->valueD = 0;
                meteorHere->stepD = 24;
                meteorHere->target = 512;
                meteorHere->otherActor = 0;
            }
            if (oneTask->frame == 35) {
                meteorHere = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxMeteor)];
                meteorHere->x = 0xfaec;
                meteorHere->y = 0xff9c;
                meteorHere->z = 0x898;
                meteorHere->stepX = 52;
                meteorHere->stepY = 3;
                meteorHere->stepZ = 0xffc0;
                meteorHere->valueC = 0;
                meteorHere->stepC = 20;
                meteorHere->valueD = 0;
                meteorHere->stepD = 38;
                meteorHere->target = 500;
                meteorHere->otherActor = 1;
            }
            if (oneTask->frame == 37) {
                meteorHere = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxMeteor)];
                meteorHere->x = 0x514;
                meteorHere->y = 80;
                meteorHere->z = 0x708;
                meteorHere->stepX = 0xffd9;
                meteorHere->stepY = 0xfffc;
                meteorHere->stepZ = 0xffea;
                meteorHere->valueC = 0;
                meteorHere->stepC = 28;
                meteorHere->valueD = 0;
                meteorHere->stepD = 36;
                meteorHere->target = 409;
                meteorHere->otherActor = 2;
                oneTask->target++;
            }
            break;
        case 3:
            if (oneTask->frame == 90) {
                meteorHere = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPandorasBoxQuestionMark)];
                meteorHere->x = 0xff38;
                meteorHere->y = 0xffd8;
                meteorHere->z = 512;
                meteorHere->valueC = 0xfc00;
                meteorHere->stepC = 17;
                meteorHere->target = 0xb60;
                oneTask->target++;
            }
            break;
        case 4:
            if (oneTask->frame == 225) {
                stageHideFlags &= 0xf8;
                for (myWho = 0; myWho < 10; myWho++) {
                    battleActorStates[myWho].displayFlags &= 0xf9;
                }
                oneTask->target++;
            }
        }
        if (oneTask->frame == 250) {
            for (myWho = 0; myWho < 10; myWho++) {
                if (pandorasBoxTargets & 1 << myWho) {
                    ShowTargetHit(myWho);
                }
            }
        }
        if (oneTask->frame >= 255) {
            oneTask->state = 0xffff;
            if (pandorasBoxCopyLeft >= 0) {
                ReleaseEffectTexture(pandorasBoxCopyLeft);
                pandorasBoxCopyLeft = -1;
            }
            if (pandorasBoxCopyUpper >= 0) {
                ReleaseEffectTexture(pandorasBoxCopyUpper);
                pandorasBoxCopyUpper = -1;
            }
            if (pandorasBoxCopyMiddle >= 0) {
                ReleaseEffectTexture(pandorasBoxCopyMiddle);
                pandorasBoxCopyMiddle = -1;
            }
            if (pandorasBoxCopyLower >= 0) {
                ReleaseEffectTexture(pandorasBoxCopyLower);
                pandorasBoxCopyLower = -1;
            }
            UnloadSoundEffect(295, 15);
            UnloadSoundEffect(296, 15);
        }
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Draws the question mark of Pandora's Box as it flies away from the viewer.
 * HOW: The model is placed straight on the camera. Each frame it goes 80 deeper and 3 up, moves
 *      to the middle, and turns for the first 60 frames. The task ends at 135.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005674A8 ff7 DrawPandorasBoxQuestionMark */
void DrawPandorasBoxQuestionMark(void)
{
    s16 turns[2];
    s16 angleZ;
    int notUsed;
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
    turns[0] = 0x400;
    turns[1] = effect->valueC;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = effect->x;
    *(int *)((char *)placeXY + 6) = effect->y;
    *(int *)((char *)placeZ + 2) = effect->z;
    scaleZ = effect->valueE;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, pandorasBoxDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 135) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (effect->x < 0) {
            effect->x += 2;
        }
        effect->y -= 3;
        effect->z += 80;
        if (effect->frame < 60) {
            effect->valueC += effect->stepC;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one meteor of Pandora's Box.
 * HOW: The model is placed straight on the camera, moves in a straight line and turns about two
 *      axes. The task ends at frame 65.
 * Entry: the running task, with the number of the meteor.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00567653 ff7 DrawPandorasBoxMeteor */
void DrawPandorasBoxMeteor(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = task->valueC;
    turns[1] = task->valueD;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->target;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(pandorasBoxMeteorModels[task->otherActor], pandorasBoxDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 65) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one turning star field of Pandora's Box; the first that ends breaks the
 *      screen.
 * HOW: The model is placed straight on the camera and turns about two axes. At frame 201 the
 *      task ends. The first of the two to get there starts the flying tiles and has the screen
 *      copied for them.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00567815 ff7 DrawPandorasBoxStars */
void DrawPandorasBoxStars(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int tileTask;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepZ;
    angleZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, pandorasBoxDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 48;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 201) {
        task->state = 0xffff;
        if (pandorasBoxBreakPending) {
            tileTask = StartEffectTask((int)RunPandorasBoxTiles) * 32 + (int)&effectTasks[0].state;
            pandorasBoxBreakPending = 0;
            CopyPandorasBoxScreen(6);
        }
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->frame++;
    }
}

/* WHAT IT DOES: Asks for four copies of parts of the screen, as textures for the flying tiles.
 * HOW: The large part has the left 240 columns, the three small ones lie below each other to
 *      the right of it. The places depend on the screen mode; in the highest mode every second
 *      pixel is taken. The number that is given is not used.
 * Entry: a number.
 * Exit: nothing; the four places are kept in pandorasBoxCopyLeft and the three after it. */
/* @implements 0x005679C7 ff7 CopyPandorasBoxScreen */
void CopyPandorasBoxScreen(int copyNumber)
{
    PictureCopyRequest *thisCopyRequest;
    s16 lowerPlace[2];
    s16 lowerSize[2];
    s16 curLeftPlace[2];
    s16 leftSize[2];
    s16 middlePlace[2];
    s16 middleSize[2];
    s16 upperPlaceRoom[2];
    s16 thisUpperSize[2];
    int pixelStepKept;

    curLeftPlace[0] = 0;
    curLeftPlace[1] = 0;
    leftSize[0] = 240;
    leftSize[1] = 168;
    upperPlaceRoom[0] = 480;
    upperPlaceRoom[1] = 0;
    thisUpperSize[0] = 80;
    thisUpperSize[1] = 56;
    middlePlace[0] = 480;
    middlePlace[1] = 112;
    middleSize[0] = 80;
    middleSize[1] = 56;
    lowerPlace[0] = 480;
    lowerPlace[1] = 224;
    lowerSize[0] = 80;
    lowerSize[1] = 56;
    pixelStepKept = 1;
    switch (battleResolutionMode) {
    case 0:
        curLeftPlace[0] = 0;
        curLeftPlace[1] = 0;
        upperPlaceRoom[0] = 240;
        upperPlaceRoom[1] = 0;
        middlePlace[0] = 240;
        middlePlace[1] = 56;
        lowerPlace[0] = 240;
        lowerPlace[1] = 112;
        pixelStepKept = 1;
        break;
    case 1:
        curLeftPlace[0] = 160;
        curLeftPlace[1] = 120;
        upperPlaceRoom[0] = 400;
        upperPlaceRoom[1] = 120;
        middlePlace[0] = 400;
        middlePlace[1] = 176;
        lowerPlace[0] = 400;
        lowerPlace[1] = 232;
        pixelStepKept = 1;
        break;
    case 2:
        curLeftPlace[0] = 0;
        curLeftPlace[1] = 0;
        upperPlaceRoom[0] = 480;
        upperPlaceRoom[1] = 0;
        middlePlace[0] = 480;
        middlePlace[1] = 112;
        lowerPlace[0] = 480;
        lowerPlace[1] = 224;
        pixelStepKept = 2;
    }
    if (battleResources) {
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 0;
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 12;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = curLeftPlace[0];
            thisCopyRequest->top = curLeftPlace[1];
            thisCopyRequest->width = leftSize[0];
            thisCopyRequest->height = leftSize[1];
            thisCopyRequest->stepX = pixelStepKept;
            thisCopyRequest->stepY = pixelStepKept;
            pandorasBoxCopyLeft = thisCopyRequest->slot;
        }
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 0;
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 12;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = upperPlaceRoom[0];
            thisCopyRequest->top = upperPlaceRoom[1];
            thisCopyRequest->width = thisUpperSize[0];
            thisCopyRequest->height = thisUpperSize[1];
            thisCopyRequest->stepX = pixelStepKept;
            thisCopyRequest->stepY = pixelStepKept;
            pandorasBoxCopyUpper = thisCopyRequest->slot;
        }
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 0;
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 12;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = middlePlace[0];
            thisCopyRequest->top = middlePlace[1];
            thisCopyRequest->width = middleSize[0];
            thisCopyRequest->height = middleSize[1];
            thisCopyRequest->stepX = pixelStepKept;
            thisCopyRequest->stepY = pixelStepKept;
            pandorasBoxCopyMiddle = thisCopyRequest->slot;
        }
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 0;
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 12;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = lowerPlace[0];
            thisCopyRequest->top = lowerPlace[1];
            thisCopyRequest->width = lowerSize[0];
            thisCopyRequest->height = lowerSize[1];
            thisCopyRequest->stepX = pixelStepKept;
            thisCopyRequest->stepY = pixelStepKept;
            pandorasBoxCopyLower = thisCopyRequest->slot;
        }
    }
}

/* WHAT IT DOES: Has the tiles of the broken screen drawn for 30 frames.
 * HOW: Fetches the work memory and calls the drawing routine.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00567DB4 ff7 RunPandorasBoxTiles */
void RunPandorasBoxTiles(void)
{
    EffectTask *task;
    EffectScratchWork *work;

    task = &effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    DrawPandorasBoxTiles((PandorasBoxTileWork *)work);
    if (task->frame >= 30) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws all tiles of the broken screen and moves them.
 * HOW: Works out the matrices of the fifteen spins and turns them on. Each tile is a textured
 *      quad with the matrix of its spin, moved to its own place. It falls a little faster each
 *      frame, and its speed in depth dies down by a sixteenth. The texture depends on the
 *      column and the row. A tile that cannot be shown is left out.
 * Entry: the work area.
 * Exit: nothing; the tiles are drawn. */
/* @implements 0x00567E1D ff7 DrawPandorasBoxTiles */
void DrawPandorasBoxTiles(PandorasBoxTileWork *work)
{
    int textureBits;
    int column;
    int row;
    PsxShadedQuad *quad;

    work->corner0X = 0xfff0;
    work->corner0Y = 0xfff0;
    work->corner0Z = 0;
    work->corner1X = 16;
    work->corner1Y = 0xfff0;
    work->corner1Z = 0;
    work->corner2X = 0xfff0;
    work->corner2Y = 16;
    work->corner2Z = 0;
    work->corner3X = 16;
    work->corner3Y = 16;
    work->corner3Z = 0;
    for (row = 0; row < 15; row++) {
        PsxRotMatrix((EffectScratchVector *)((int)&pandorasBoxAngles[0].x + row * 8), (PsxTurnMatrix *)((int)work + row * 30 + 78));
        if (!battlePaused) {
            pandorasBoxAngles[row].x += pandorasBoxSpins[row].x;
            pandorasBoxAngles[row].y += pandorasBoxSpins[row].y;
            pandorasBoxAngles[row].z += pandorasBoxSpins[row].z;
        }
    }
    quad = GetPrimitiveBuffer();
    for (row = 0; row < 21; row++) {
        for (column = 0; column < 40; column++) {
            work->placeX = *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24) * 4;
            work->placeY = *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 2) * 4;
            work->placeZ = *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 4);
            PsxSetRotMatrix((PsxTurnMatrix *)((int)work + *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 6) * 30 + 78));
            PsxSetTransMatrix((PsxMatrixNode *)((int)work + 48));
            UpdateGteMatrices();
            GteLoadVertices((ScratchCorners *)((int)work + 16), (TracedPoint *)((int)work + 24), (TracedPoint *)((int)work + 32));
            GteTransformTriangle();
            if (!battlePaused) {
                textureBits = *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 12);
                *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24) += *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 8);
                *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 2) += *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 10);
                *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 4) += textureBits;
                *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 10) += 5;
                textureBits -= textureBits >> 4;
                *(s16 *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 12) = textureBits;
            }
            GteStoreFlag((int *)((int)work + 12));
            if (work->projectionFlags & 0x60000) {
                continue;
            }
            GteLoadVertex3((ScratchCorners *)((int)work + 40));
            GteTransformVertex3();
            textureBits = *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 16);
            quad->colour0 = 0x808080;
            quad->colour1 = textureBits;
            quad->colour2 = *(int *)((char *)pandorasBoxTiles + row * 960 + column * 24 + 20);
            quad->colour3 = textureBits + 0x800;
            quad->uv3 = textureBits + 0x808;
            quad->tag = quad->tag & 0xffffff | 0x9000000;
            *(u8 *)((char *)quad + 7) = 44;
            if (column < 30) {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(pandorasBoxCopyLeft));
            } else if (row < 7) {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(pandorasBoxCopyUpper));
            } else if (row < 14) {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(pandorasBoxCopyMiddle));
            } else {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(pandorasBoxCopyLower));
            }
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
    effectPacketPointer = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Draws the light that opens Pandora's Box, in the upper left of the screen.
 * HOW: The model is placed straight on the camera. It grows for 20 frames, shrinks from frame
 *      31 and ends at 50.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005682E1 ff7 DrawPandorasBoxLight */
void DrawPandorasBoxLight(void)
{
    s16 turns[2];
    s16 angleZ;
    ShownEffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = -170;
    *(int *)((char *)placeXY + 6) = -130;
    *(int *)((char *)placeZ + 2) = 512;
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, pandorasBoxDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            task->valueC += task->stepC;
        }
        if (task->frame == 30) {
            task->stepC = task->valueC / 20;
        }
        if (task->frame > 30) {
            task->valueC -= task->stepC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Has the streaks of Pandora's Box drawn and starts new ones.
 * HOW: Frames 30 to 215 start 7, later 10, 14 and 18 streaks a frame, in the first free of 300
 *      records. They start at one far point and fly towards the viewer in random directions,
 *      faster, longer and in random light colours as time goes on. The task ends at frame 225.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x0056847F ff7 RunPandorasBoxStreaks */
void RunPandorasBoxStreaks(void)
{
    EffectTask *task;
    int range;
    int thisSpeed;
    int streakValue;
    int search;
    EffectScratchWork *area;
    int number;
    int length;
    int count;

    task = &effectTasks[currentEffectTask];
    area = (EffectScratchWork *)GetScratchpad(0);
    DrawPandorasBoxStreaks((PandorasBoxStreakWork *)area, task->frame);
    if (battlePaused) {
    } else {
        if (task->frame >= 30 && task->frame <= 215) {
            if (task->frame < 100) {
                count = 7;
                length = task->frame;
            } else if (task->frame < 140) {
                count = 10;
                length = task->frame * 4;
            } else if (task->frame < 160) {
                count = 14;
                length = task->frame * 8;
            } else {
                count = 18;
                length = task->frame * 16 + task->frame;
            }
            for (number = 0; number < count; number++) {
                search = 0;
                for (streakValue = -1; search < 300; search++) {
                    if (!pandorasBoxStreaks[search].age) {
                        streakValue = search;
                        break;
                    }
                }
                if (streakValue < 0) {
                    break;
                }
                pandorasBoxStreaks[streakValue].x = 0;
                pandorasBoxStreaks[streakValue].y = 0xfbb4;
                pandorasBoxStreaks[streakValue].z = 0x4e20;
                pandorasBoxStreaks[streakValue].age = 1;
                thisSpeed = 0xaaa;
                range = thisSpeed * 2;
                area->streakWayX = rand() % range - thisSpeed;
                area->streakWayY = rand() % range - thisSpeed;
                area->streakWayZ = -(rand() % 0x1000);
                PsxVectorNormal((EffectScratchWork *)((int)area + 544), (EffectScratchWork *)((int)area + 544));
                thisSpeed = task->frame + (task->frame >> 1) + rand() % 170 + 100;
                pandorasBoxStreaks[streakValue].speedX = thisSpeed * area->streakWayX >> 12;
                pandorasBoxStreaks[streakValue].speedY = thisSpeed * area->streakWayY >> 12;
                pandorasBoxStreaks[streakValue].speedZ = thisSpeed * area->streakWayZ >> 12;
                pandorasBoxStreaks[streakValue].length = length;
                *(u8 *)((char *)pandorasBoxStreaks + streakValue * 20 + 16) = (area->streakWayX & 0x3f) + 72;
                *(u8 *)((char *)pandorasBoxStreaks + streakValue * 20 + 17) = (area->streakWayY & 0x3f) + 74;
                *(u8 *)((char *)pandorasBoxStreaks + streakValue * 20 + 18) = (area->streakWayZ & 0x3f) + 68;
            }
        }
        if (task->frame >= 225) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the 300 streaks of the effect.
 * HOW: Streaks younger than 10 frames only move. The others are projected at their place and at
 *      a second point on the line from there to a fixed far point, and drawn as one line
 *      between the two. One that leaves the screen is switched off. The speed along z and the
 *      length of the streak grow.
 * Entry: the work memory, the frame number.
 * Exit: nothing. */
/* @implements 0x00568797 ff7 DrawPandorasBoxStreaks */
void DrawPandorasBoxStreaks(PandorasBoxStreakWork *work, int frame)
{
    float screenX;
    float screenYValue;
    int tailCorner[5];
    int theLength;
    int streak;
    PsxTexturedPacket *myLine;
    float cornerX;
    float cornerY;
    int theUnused;
    float cornerW;

    work->m22 = 0x1000;
    work->m11 = 0x1000;
    work->m00 = 0x1000;
    work->m21 = 0;
    work->m20 = 0;
    work->m12 = 0;
    work->m10 = 0;
    work->m02 = 0;
    work->m01 = 0;
    work->shiftZ = 0;
    work->shiftY = 0;
    work->shiftX = 0;
    work->farX = 0;
    work->farY = 0xfbb4;
    work->farZ = 0x4e20;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 48));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 48));
    UpdateGteMatrices();
    myLine = (PsxTexturedPacket *)GetPrimitiveBuffer();
    for (streak = 0; streak < 300; streak++) {
        if (!pandorasBoxStreaks[streak].age) {
            continue;
        }
        if (pandorasBoxStreaks[streak].age < 10) {
            if (!battlePaused) {
                pandorasBoxStreaks[streak].x += pandorasBoxStreaks[streak].speedX;
                pandorasBoxStreaks[streak].y += pandorasBoxStreaks[streak].speedY;
                pandorasBoxStreaks[streak].z += pandorasBoxStreaks[streak].speedZ;
                pandorasBoxStreaks[streak].age++;
            }
            continue;
        }
        *(Block8 *)((char *)work + 16) = *(Block8 *)((char *)pandorasBoxStreaks + streak * 20);
        work->wayX = work->farX - work->headX;
        work->wayY = work->farY - work->headY;
        work->wayZ = work->farZ - work->headZ;
        GteLoadVertex0((ScratchCorners *)((int)work + 16));
        GteTransformVertex();
        ReadClipCorner(0, (int)&cornerX);
        theLength = pandorasBoxStreaks[streak].length;
        work->tailX = work->headX + (theLength * work->wayX >> 12);
        work->tailY = work->headY + (theLength * work->wayY >> 12);
        work->tailZ = work->headZ + (theLength * work->wayZ >> 12);
        GteStoreFlag((int *)((int)work + 12));
        if (cornerW > 0.0f) {
            screenX = cornerX / cornerW;
            screenYValue = cornerY / cornerW;
            if (screenX < -80.0f || (screenX > 720.0f || (screenYValue < -80.0f || (screenYValue > 400.0f || work->projectionFlags & 0x60000)))) {
                pandorasBoxStreaks[streak].age = 0;
                continue;
            }
        } else {
            pandorasBoxStreaks[streak].age = 0;
            continue;
        }
        GteLoadVertex0((ScratchCorners *)((int)work + 24));
        GteTransformVertex();
        ReadClipCorner(0, (int)tailCorner);
        myLine->colour = pandorasBoxStreaks[streak].colour;
        myLine->uv0 = 0x10304;
        if (!battlePaused) {
            pandorasBoxStreaks[streak].x += pandorasBoxStreaks[streak].speedX;
            pandorasBoxStreaks[streak].y += pandorasBoxStreaks[streak].speedY;
            pandorasBoxStreaks[streak].z += pandorasBoxStreaks[streak].speedZ;
            pandorasBoxStreaks[streak].speedZ += pandorasBoxStreaks[streak].speedZ >> 2;
            pandorasBoxStreaks[streak].speedZ -= frame >> 1;
            theLength += (theLength >> 5) + (frame >> 1);
        }
        pandorasBoxStreaks[streak].length = theLength;
        myLine->tag = myLine->tag & 0xffffff | 0x4000000;
        *(u8 *)((char *)myLine + 7) = 82;
        StoreClipCorner(0, (int)&cornerX);
        StoreClipCorner(1, (int)tailCorner);
        DrawPsxPrimitive((PsxPacket *)myLine);
    }
    effectPacketPointer = myLine;
}

/* WHAT IT DOES: Marks all streaks of Pandora's Box as free.
 * HOW: Clears the age in 400 records, 100 more than are used.
 * Entry: nothing.
 * Exit: nothing; pandorasBoxStreaks is cleared. */
/* @implements 0x00568C6C ff7 ClearPandorasBoxStreaks */
void ClearPandorasBoxStreaks(void)
{
    int i;

    for (i = 0; i < 400; i++) {
        pandorasBoxStreaks[i].age = 0;
    }
}
