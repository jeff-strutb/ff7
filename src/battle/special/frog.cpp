#include "game.h"

/* WHAT IT DOES: Loads the drawings of the frog rays: 3 models and 3 sprites from the folder
 *      SPECIAL/FROG.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005197A0 ff7 LoadFrogRayDrawings */
void LoadFrogRayDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !frogRayDrawings) {
        fileCount = 6;
        files = frogRayFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/FROG", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&frogRayDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the frog rays, an attack of an enemy: four rays wind their way to the
 *      target, which is then covered by small pictures.
 * HOW: Loads the drawings when needed, sets the brightness of the rays to 0 and starts the
 *      effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00519830 ff7 PlayFrogRay */
void PlayFrogRay(int targetMask, int attacker)
{
    LoadFrogRayDrawings();
    frogRayBrightness = 0;
    StartFrogRay(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and turns the stage dark brown.
 * HOW: The targets follow each other with a pause of 4. The stage fades in 10 frames.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00519853 ff7 StartFrogRay */
void StartFrogRay(int targetMask, int attacker)
{
    int unused[3];

    ForEachTarget(targetMask, attacker, 4, (int)StartFrogRayOnTarget);
    FadeStageBrightness(0x1000, 10);
    stageColourRed = 24;
    stageColourGreen = 16;
    stageColourBlue = 0;
}

/* WHAT IT DOES: Starts the task of the frog rays for one target, aims them and plays the sound.
 * HOW: The task keeps the place where the rays leave the attacker, the middle of the target
 *      where other tasks hold their movement, and the size of the target's body and 200 more.
 *      The turn from one place to the other goes to the aiming matrix, which all targets share.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x00519898 ff7 StartFrogRayOnTarget */
void StartFrogRayOnTarget(int targetArg, int attacker)
{
    s16 thisDirection[2];
    s16 offsetZ;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFrogRay)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->valueC = battleActorStates[targetArg].bodyRadius + 200;
    task->target = targetArg;
    thisDirection[0] = task->stepX - task->x;
    thisDirection[1] = task->stepY - task->y;
    offsetZ = task->stepZ - task->z;
    BuildDirectionMatrix((PsxMatrix *)thisDirection, (PsxMatrix *)frogRayAimMatrix);
    PlayBattleSoundAtActor(98, attacker, 64);
}

/* WHAT IT DOES: Runs the frog rays on one target frame by frame.
 * HOW: Frame 0 starts four rays, long enough to reach the target. Frame 35 shows a flash at the
 *      target. In frames 45 to 64 five small pictures a frame show at random places within the
 *      size of the target, with a sound of their own. Frame 50 tells the battle of the hit with
 *      a message of its own: 6 when a barrier stops the attack, 4 otherwise, with an angle of 0
 *      when it hits. The task ends at 80 and the stage gets light again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051998B ff7 RunFrogRay */
void RunFrogRay(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int projectionFlagsKept;
    s16 offsetUsed[2];
    s16 curOffsetZ;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *piecePointer;
    s16 index;
    ImpactRecord *impact;
    MovingEffectTask *theTask;
    int unused;
    s16 distance;

    theTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!theTask->frame) {
            frogRayAlongX = theTask->stepX - theTask->x;
            frogRayAlongY = theTask->stepY - theTask->y;
            frogRayAlongZ = theTask->stepZ - theTask->z;
            distance = PsxSquareRoot0(frogRayAlongX * frogRayAlongX + frogRayAlongY * frogRayAlongY + frogRayAlongZ * frogRayAlongZ);
            for (index = 0; index < 4; index++) {
                piecePointer = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogRay)];
                piecePointer->x = theTask->x;
                piecePointer->y = theTask->y;
                piecePointer->z = theTask->z;
                piecePointer->stepY = PsxArcTan(theTask->stepX - theTask->x, theTask->stepZ - theTask->z);
                piecePointer->valueC = distance * 0x1500 / 0xaf0;
                piecePointer->stepD = index;
                piecePointer->valueD = distance;
            }
        }
        if (theTask->frame == 35) {
            piecePointer = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogRayFlash)];
            GetActorBonePosition(theTask->target, battleActorStates[theTask->target].centerPart, (PointWork *)((int)piecePointer + 4));
        }
        if (theTask->frame == 45) {
            PlayBattleSoundAtActor(308, theTask->target, 64);
        }
        if (theTask->frame >= 45 && theTask->frame < 65) {
            for (index = 0; index < 5; index++) {
                piecePointer = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogRayCover)];
                GetActorBonePosition(theTask->target, battleActorStates[theTask->target].centerPart, (PointWork *)((int)piecePointer + 4));
                offsetUsed[1] = rand() % theTask->valueC;
                curOffsetZ = 0;
                offsetUsed[0] = curOffsetZ;
                ownTurn[0] = rand() % 0x1000;
                myTurnZ = rand() % 0x1000;
                ownTurn[1] = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
                *(int *)((char *)shiftXY + 2) = piecePointer->x;
                *(int *)((char *)shiftXY + 6) = piecePointer->y;
                *(int *)((char *)shiftZBuffer + 2) = piecePointer->z;
                PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                PsxRotTransSV((EffectScratchVector *)offsetUsed, (EffectScratchVector *)((int)piecePointer + 4), &projectionFlagsKept);
            }
        }
        if (theTask->frame == 50) {
            if (barrierTargets & 1 << theTask->target) {
                impact = NewEffectMessage(6);
            } else if (hitTargetMask & 1 << theTask->target) {
                impact = NewEffectMessage(4);
                impact->angle = 0;
            } else {
                impact = NewEffectMessage(4);
            }
            impact->target = theTask->target;
        }
        theTask->frame++;
        if (theTask->frame == 80) {
            FadeStageBrightness(0, 10);
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the small pictures that cover the target.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00519D86 ff7 DrawFrogRayCover */
void DrawFrogRayCover(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    frogRayCoverAnimation = GetSecondOfSet(5, frogRayDrawings);
    frogRayCoverTexture = GetSpriteOfSet(5, frogRayDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    frogRayCoverFrame = task->frame;
    frogRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&frogRayCoverAnimation, battleOrderingTable + 112, 12, frogRayPacketPointer);
    if (battlePaused) {
    } else if (frogRayCoverAnimation) {
        task->frame++;
        if (task->frame == frogRayCoverAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash of light at the target.
 * HOW: The model faces the camera, grows by 1000 a frame and fades. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00519E59 ff7 DrawFrogRayFlash */
void DrawFrogRayFlash(void)
{
    int projectionFlagsKept;
    int turnMatrix[9];
    s16 thisMatrix;
    s16 myMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 scaleTail[8];
    s16 index;
    int notUsed;
    EffectTask *flash;
    int unused[2];

    flash = &effectTasks[currentEffectTask];
    frogRayFlashModel = GetDrawingOfSet(2, frogRayDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)flash + 4), (EffectScratchWork *)((char *)scaleTail + 2), &projectionFlagsKept);
    scaleTail[0] = flash->frame * 1000 + 0x400;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)frogRayFlashTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    PsxSetFarColour(0, 0, 0);
    frogRayFlashFade = flash->frame * 256;
    frogRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&frogRayFlashModel, battleOrderingTable + 112, 12, frogRayPacketPointer);
    if (battlePaused) {
    } else {
        flash->frame++;
        if (flash->frame == 15) {
            flash->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the four rays and lets sparks fly at its end.
 * HOW: Each ray swings around the line to the target, two to one side and two to the other. Of
 *      each two, one is bright and leaves a spark at its end every frame, the other is another,
 *      fainter model. All four count the same brightness up for 8 frames and down from frame 25
 *      on. Ends at 32.
 * Entry: none; reads the running effect task; stepD is the number of the ray, valueC its length
 *        as a size, valueD its length.
 * Exit: nothing. */
/* @implements 0x00519FD3 ff7 DrawFrogRay */
void DrawFrogRay(void)
{
    s16 theSwing[2];
    s16 swingZ;
    s16 thisRayEnd[2];
    s16 rayEndZ;
    int oneMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *spark;
    int spare[2];
    int projectionFlags;
    s16 theEndSwing[2];
    s16 sparkTurnZ;
    ShownEffectTask *taskUsed;
    int unused[8];
    s16 curSign;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    taskUsed = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curSign = (taskUsed->stepD >> 1) * 2 + (-1);
    theSwing[0] = PsxSin(taskUsed->frame * 256) / 40 * curSign;
    theEndSwing[0] = theSwing[0];
    theSwing[1] = (PsxSin(taskUsed->frame * 128) >> 5) * curSign;
    theEndSwing[1] = theSwing[1];
    swingZ = 0;
    sparkTurnZ = swingZ;
    theSwing[0] -= 0x400;
    PsxRotMatrixYXZ((EffectScratchVector *)theSwing, (PsxMatrix *)oneMatrix);
    PsxMulMatrix0((PsxMatrix *)frogRayAimMatrix, (PsxMatrix *)oneMatrix, (PsxTurnMatrix *)oneMatrix);
    curScaleY = taskUsed->valueC;
    scaleZ = 0x3000;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)oneMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = taskUsed->x;
    *(int *)((char *)shiftXY + 6) = taskUsed->y;
    *(int *)((char *)shiftZBuffer + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)oneMatrix, (PsxMatrixNode *)oneMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)oneMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)oneMatrix);
    PsxSetFarColour(0, 0, 0);
    if (!(taskUsed->stepD % 2)) {
        frogRayModel = GetDrawingOfSet(1, frogRayDrawings);
    } else {
        frogRayModel = GetDrawingOfSet(0, frogRayDrawings);
    }
    frogRayFade = !(taskUsed->stepD % 2) ? 0x1000 - frogRayBrightness * 96 : 0x1000 - frogRayBrightness * 32;
    frogRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&frogRayModel, battleOrderingTable + 112, 12, frogRayPacketPointer);
    if (battlePaused) {
        return;
    }
    if (!(taskUsed->stepD % 2)) {
        spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogRaySpark)];
        spark->x = taskUsed->x;
        spark->y = taskUsed->y;
        spark->z = taskUsed->z;
        thisRayEnd[0] = 0;
        thisRayEnd[1] = 0;
        rayEndZ = taskUsed->valueD;
        PsxRotMatrixYXZ((EffectScratchVector *)theEndSwing, (PsxMatrix *)oneMatrix);
        PsxMulMatrix0((PsxMatrix *)frogRayAimMatrix, (PsxMatrix *)oneMatrix, (PsxTurnMatrix *)oneMatrix);
        *(int *)((char *)shiftXY + 2) = spark->x;
        *(int *)((char *)shiftXY + 6) = spark->y;
        *(int *)((char *)shiftZBuffer + 2) = spark->z;
        PsxSetRotMatrix((PsxTurnMatrix *)oneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)oneMatrix);
        PsxRotTransSV((EffectScratchVector *)thisRayEnd, (EffectScratchVector *)((int)spark + 4), &projectionFlags);
        spark->stepX = 0;
        spark->stepY = taskUsed->stepY;
        spark->stepZ = 0;
        spark->stepD = 0;
    }
    if (taskUsed->frame < 8) {
        frogRayBrightness++;
    }
    if (taskUsed->frame > 24) {
        frogRayBrightness--;
    }
    taskUsed->frame++;
    if (taskUsed->frame == 32) {
        taskUsed->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws a spark at the end of a ray.
 * HOW: Plays one sprite to its end, then a second one, and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051A35A ff7 DrawFrogRaySpark */
void DrawFrogRaySpark(void)
{
    int pictures;
    int secondPicture;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    pictures = 3;
    secondPicture = 4;
    PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), 0x2400, 0);
    frogRaySparkAnimation = GetSecondOfSet(*(int *)((char *)&pictures + theTask->pictureIndex * 4), frogRayDrawings);
    frogRaySparkTexture = GetSpriteOfSet(*(int *)((char *)&pictures + theTask->pictureIndex * 4), frogRayDrawings);
    frogRaySparkFrame = theTask->frame;
    frogRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&frogRaySparkAnimation, battleOrderingTable + 112, 12, frogRayPacketPointer);
    if (!battlePaused && frogRaySparkAnimation) {
        theTask->frame++;
        if (theTask->frame >= frogRaySparkAnimation->kind->frameCount) {
            if (!theTask->pictureIndex) {
                theTask->pictureIndex = 1;
                theTask->frame = 0;
            } else {
                theTask->state = 0xffff;
            }
        }
    }
}
