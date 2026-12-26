#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Toy Box, the limit break of Cait Sith's slots
 *      that drops things on the enemies.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 5 entries from the folder `limit2/toybox` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004CBD60 ff7 LoadToyBoxDrawings */
void LoadToyBoxDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !toyBoxDrawings) {
        fileCount = 5;
        theFileList = toyBoxFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT2/TOYBOX", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&toyBoxDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Toy Box with the hammer; it stands in the table of limit break effects.
 * HOW: Starts the shared routine with the number 0.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004CBDF0 ff7 StartToyBoxHammerAction */
int StartToyBoxHammerAction(int targets, int attacker)
{
    StartToyBox(targets, attacker, 0);
    return 0;
}

/* WHAT IT DOES: Starts Toy Box with the model of a question mark; it stands in the table of
 *      limit break effects.
 * HOW: Starts the shared routine with the number 1.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004CBE09 ff7 StartToyBoxQuestionAction */
int StartToyBoxQuestionAction(int targets, int attacker)
{
    StartToyBox(targets, attacker, 1);
    return 0;
}

/* WHAT IT DOES: Starts Toy Box with the Fat Chocobo; it stands in the table of limit break
 *      effects.
 * HOW: Starts the shared routine with the number 2.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004CBE22 ff7 StartToyBoxFatChocoboAction */
int StartToyBoxFatChocoboAction(int targets, int attacker)
{
    StartToyBox(targets, attacker, 2);
    return 0;
}

/* WHAT IT DOES: Starts Toy Box with the Hell House; it stands in the table of limit break
 *      effects.
 * HOW: Starts the shared routine with the number 3.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004CBE3B ff7 StartToyBoxHellHouseAction */
int StartToyBoxHellHouseAction(int targets, int attacker)
{
    StartToyBox(targets, attacker, 3);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Toy Box.
 * HOW: Starts the task that swaps the packet buffers, loads the drawings, notes who is hit and
 *      who attacks, and starts the task that sets up the hammer, the question mark, the Fat
 *      Chocobo or the Hell House.
 * Entry: the targets, one bit each; the attacker; which thing falls, 0 to 3.
 * Exit: nothing; the tasks run. */
/* @implements 0x004CBE54 ff7 StartToyBox */
void StartToyBox(int targets, int attacker, int toy)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadToyBoxDrawings();
    toyBoxTargets = targets;
    toyBoxAttacker = attacker;
    switch (toy) {
    case 0:
        StartEffectTask((int)SetUpToyBoxHammerTask);
        break;
    case 1:
        StartEffectTask((int)SetUpToyBoxQuestionTask);
        break;
    case 2:
        StartEffectTask((int)SetUpToyBoxFatChocoboTask);
        break;
    case 3:
        StartEffectTask((int)SetUpToyBoxHellHouseTask);
    }
}

/* WHAT IT DOES: Sets up the hammer that strikes the targets.
 * HOW: Runs once. The hammer stands on the ground in the middle of the targets and is turned
 *      towards the attacker. Its size, its swing and its height follow a fixed size of 1728;
 *      the puffs take 1266 at most. The sound starts here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the tasks of the hammer and the puffs run and this one ends. */
/* @implements 0x004CBEF0 ff7 SetUpToyBoxHammerTask */
void SetUpToyBoxHammerTask(void)
{
    MovingEffectTask *task;
    int directionX;
    int directionY;
    int wayZ;
    int spare;
    int angle;
    int thisSize;
    int myAxisX;
    int oneAxisY;
    int unused[2];
    int lengthUnits;
    s16 ownPlace[2];
    s16 thePlaceZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetTargetsCentre(toyBoxTargets, (PointWork *)ownPlace);
    ownPlace[1] = 0;
    GetActorBonePosition(toyBoxAttacker, battleActorStates[toyBoxAttacker].centerPart, (PointWork *)&toyBoxAttackerX);
    directionX = toyBoxAttackerX - ownPlace[0];
    directionY = 0;
    wayZ = toyBoxAttackerZ - thePlaceZ;
    PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    angle = AngleBetweenVectors((ScaleWork *)toyBoxHammerAxis, (ScaleWork *)&directionX, (EffectScratchWork *)&myAxisX);
    if (oneAxisY < 0) {
        angle = -angle;
    }
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawToyBoxHammerTask)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)ownPlace;
    thisSize = 0x6c0;
    task->stepX = 0;
    task->stepY = 0xff00;
    task->stepZ = angle;
    task->valueB = 0;
    task->valueC = (thisSize << 12) / 750 / 8;
    lengthUnits = thisSize * 750;
    task->stepC = lengthUnits / 650;
    task->valueD = lengthUnits / 900;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartToyBoxHammerPuffsTask)];
    if (thisSize > 0x4f2) {
        thisSize = 0x4f2;
    }
    *(Block8 *)((char *)task + 4) = *(Block8 *)ownPlace;
    task->stepX = thisSize / 2;
    task->stepY = task->stepX / 2;
    task->valueB = (thisSize << 12) / 350;
    task->valueC = thisSize * 55 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toyBoxTargets), 164);
}

/* WHAT IT DOES: Draws the hammer as it grows and strikes.
 * HOW: It grows for eight frames and swings down in four, at the frames 10 to 13. The swing
 *      goes about a point beside it; the turn towards the attacker is laid over it. The hit is
 *      told at frame 16 and the task ends at frame 26.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CC0FA ff7 DrawToyBoxHammerTask */
void DrawToyBoxHammerTask(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int spare;
    s16 handleOffset[2];
    s16 handleOffsetZ;
    int thisActor;
    int thisTurnBase[8];
    int matrixSpace[4];
    int moveXY[1];
    int moveYZKept[2];
    int unused;
    s16 secondAngles[2];
    s16 otherTurnZ;
    ModelDrawRequest *theDrawing;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = 0;
    angleZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrixSpace);
    handleOffset[0] = task->stepC;
    handleOffset[1] = 0;
    handleOffsetZ = 0;
    secondAngles[0] = 0;
    secondAngles[1] = task->stepZ + 0x400;
    otherTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)secondAngles, (PsxTurnMatrix *)thisTurnBase);
    PsxMulMatrix0((PsxMatrix *)thisTurnBase, (PsxMatrix *)matrixSpace, (PsxTurnMatrix *)matrixSpace);
    PsxApplyMatrix((PsxMatrix *)thisTurnBase, (EffectScratchVector *)handleOffset, (PsxVectorResult *)((char *)moveXY + 2));
    *(int *)((char *)moveXY + 2) += task->x;
    *(int *)((char *)moveYZKept + 2) += task->y - task->valueD;
    *(int *)((char *)moveYZKept + 6) += task->z;
    scaleZ = task->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixSpace, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixSpace, (PsxMatrixNode *)matrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
    theDrawing = (ModelDrawRequest *)toyBoxModelRequest;
    theDrawing->model = GetDrawingOfSet(1, toyBoxDrawings);
    theDrawing->flags = 128;
    theDrawing->textureScroll = 0;
    theDrawing->fade = 0;
    theDrawing->texturePage = 0;
    theDrawing->palette = 0;
    effectPacketPointer = DrawEffectModel(theDrawing, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 26) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 16) {
            for (thisActor = 0; thisActor < 10; thisActor++) {
                if (toyBoxTargets & 1 << thisActor) {
                    ShowTargetHit(thisActor);
                }
            }
        }
        if (task->frame >= 10 && task->frame < 14) {
            task->stepX += task->stepY;
        }
        if (task->frame < 8) {
            task->valueB += task->valueC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the puffs that burst out where the hammer strikes.
 * HOW: Frames 14 to 17 start twelve each, in random directions over the ground. They start
 *      between a quarter and three quarters of the size away from the middle.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CC36C ff7 StartToyBoxHammerPuffsTask */
void StartToyBoxHammerPuffsTask(void)
{
    MovingEffectTask *thisTask;
    ShownEffectTask *newTask;
    int reach;
    int pace;
    int i;
    int directionX;
    int directionY;
    int wayZ;
    int unused;

    thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (thisTask->frame >= 14 && thisTask->frame <= 17) {
            for (i = 0; i < 12; i++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawToyBoxHammerPuffTask)];
                directionX = rand() % 0x1000 - 0x800;
                directionY = 0;
                wayZ = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                reach = thisTask->stepX - thisTask->stepY + rand() % (thisTask->stepY * 2);
                newTask->x = thisTask->x + (reach * directionX >> 12);
                newTask->y = thisTask->y;
                newTask->z = thisTask->z + (reach * wayZ >> 12);
                newTask->valueB = thisTask->valueB;
                pace = thisTask->valueC + rand() % 32;
                newTask->stepC = pace * directionX >> 12;
                newTask->valueD = pace * wayZ >> 12;
            }
        }
        if (thisTask->frame >= 26) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws a puff thrown out by the hammer.
 * HOW: Shows one of eight pictures of 32 pixels that stand side by side and moves on over the
 *      ground.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CC520 ff7 DrawToyBoxHammerPuffTask */
void DrawToyBoxHammerPuffTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    toyBoxHammerPuffTexture = GetSpriteOfSet(0, toyBoxDrawings);
    toyBoxHammerPuffColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueB, 0);
    UpdateGteMatrices();
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)toyBoxHammerPuffRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepC;
        task->z += task->valueD;
        task->frame++;
    }
}

/* WHAT IT DOES: Sets up the model of a question mark that falls on the targets.
 * HOW: Runs once. It starts 3500 above the middle of the targets, turned at random. The sound
 *      starts here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the tasks of the model and the puffs run and this one ends. */
/* @implements 0x004CC5FF ff7 SetUpToyBoxQuestionTask */
void SetUpToyBoxQuestionTask(void)
{
    MovingEffectTask *task;
    int extent;
    s16 place[2];
    int placeZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetTargetsCentre(toyBoxTargets, (PointWork *)place);
    place[1] = 0;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DropToyBoxModelTask)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = rand() % 0x1000;
    extent = 0x6a4;
    task->valueB = (extent << 12) / 0x41a;
    task->stepC = 0xf254;
    task->valueD = 583;
    toyBoxFallingModel = GetDrawingOfSet(2, toyBoxDrawings);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartToyBoxDropPuffsTask)];
    if (extent > 0x4f2) {
        extent = 0x4f2;
    }
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = 0xa28;
    task->stepY = 0x6a4;
    task->valueB = (extent << 12) / 350;
    task->valueC = extent * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toyBoxTargets), 133);
}

/* WHAT IT DOES: Drops the model of Toy Box that was chosen on the targets and draws it.
 * HOW: It falls for six frames at an even speed and lies until frame 26. The sound of the
 *      impact comes at frame 6 and the hit is told at frame 16.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CC758 ff7 DropToyBoxModelTask */
void DropToyBoxModelTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    MovingEffectTask *task;
    int i;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = task->stepX;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y + task->stepC;
    *(int *)((char *)curMoveZ + 2) = task->z;
    scaleZ = task->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)toyBoxModelRequest;
    request->model = toyBoxFallingModel;
    request->flags = 384;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 26) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 16) {
            for (i = 0; i < 10; i++) {
                if (toyBoxTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame < 6) {
            task->stepC += task->valueD;
        }
        if (task->frame == 6) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 166);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the puffs that burst out where a model of Toy Box lands.
 * HOW: Frames 6 to 9 start twelve each, in random directions over the ground, between the two
 *      distances the task gives.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CC940 ff7 StartToyBoxDropPuffsTask */
void StartToyBoxDropPuffsTask(void)
{
    MovingEffectTask *thisTask;
    ShownEffectTask *newTask;
    int reach;
    int pace;
    int i;
    int directionX;
    int directionY;
    int wayZ;
    int unused;

    thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (thisTask->frame >= 6 && thisTask->frame <= 9) {
            for (i = 0; i < 12; i++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawToyBoxDropPuffTask)];
                directionX = rand() % 0x1000 - 0x800;
                directionY = 0;
                wayZ = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                reach = thisTask->stepY + rand() % (thisTask->stepX - thisTask->stepY + 100);
                newTask->x = thisTask->x + (reach * directionX >> 12);
                newTask->y = thisTask->y;
                newTask->z = thisTask->z + (reach * wayZ >> 12);
                newTask->valueB = thisTask->valueB;
                pace = thisTask->valueC + rand() % 32;
                newTask->stepC = pace * directionX >> 12;
                newTask->valueD = pace * wayZ >> 12;
            }
        }
        if (thisTask->frame >= 26) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws a puff thrown out by a model that landed.
 * HOW: Runs through twelve frames of the animation and moves on over the ground.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CCAF5 ff7 DrawToyBoxDropPuffTask */
void DrawToyBoxDropPuffTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    toyBoxDropPuffAnimation = GetSecondOfSet(0, toyBoxDrawings);
    toyBoxDropPuffTexture = GetSpriteOfSet(0, toyBoxDrawings);
    toyBoxDropPuffFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueB, 0);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&toyBoxDropPuffAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepC;
        task->z += task->valueD;
        task->frame++;
    }
}

/* WHAT IT DOES: Sets up the Fat Chocobo that falls on the targets.
 * HOW: Runs once. It starts 3500 above the middle of the targets, turned at random. The sound
 *      starts here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the tasks of the model and the puffs run and this one ends. */
/* @implements 0x004CCBE4 ff7 SetUpToyBoxFatChocoboTask */
void SetUpToyBoxFatChocoboTask(void)
{
    MovingEffectTask *task;
    int extent;
    s16 place[2];
    int placeZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetTargetsCentre(toyBoxTargets, (PointWork *)place);
    place[1] = 0;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DropToyBoxModelTask)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = rand() % 0x1000;
    extent = 0x5dc;
    task->valueB = (extent << 12) / 0x578;
    task->stepC = 0xf254;
    task->valueD = 583;
    toyBoxFallingModel = GetDrawingOfSet(3, toyBoxDrawings);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartToyBoxDropPuffsTask)];
    if (extent > 0x4f2) {
        extent = 0x4f2;
    }
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = 0x8fc;
    task->stepY = 0x578;
    task->valueB = (extent << 12) / 350;
    task->valueC = extent * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toyBoxTargets), 133);
}

/* WHAT IT DOES: Sets up the Hell House that falls on the targets.
 * HOW: Runs once. It starts 3500 above the middle of the targets, turned at random. The sound
 *      starts here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the tasks of the model and the puffs run and this one ends. */
/* @implements 0x004CCD3D ff7 SetUpToyBoxHellHouseTask */
void SetUpToyBoxHellHouseTask(void)
{
    MovingEffectTask *task;
    int extent;
    s16 place[2];
    int placeZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetTargetsCentre(toyBoxTargets, (PointWork *)place);
    place[1] = 0;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DropToyBoxModelTask)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = rand() % 0x1000;
    extent = 900;
    task->valueB = (extent << 12) / 800;
    task->stepC = 0xf254;
    task->valueD = 583;
    toyBoxFallingModel = GetDrawingOfSet(4, toyBoxDrawings);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartToyBoxDropPuffsTask)];
    if (extent > 0x4f2) {
        extent = 0x4f2;
    }
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepX = 0x578;
    task->stepY = 900;
    task->valueB = (extent << 12) / 350;
    task->valueC = extent * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toyBoxTargets), 133);
}
