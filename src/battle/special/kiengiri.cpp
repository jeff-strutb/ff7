#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      KIENGIRI, unless they are there already.
 * HOW: Asks for the 8 files of the folder SPECIAL/KIENGIRI with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0055B9E0 ff7 LoadKiengiriDrawings */
void LoadKiengiriDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kiengiriSet) {
        fileCount = 8;
        drawings = kiengiriFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KIENGIRI", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kiengiriSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws a spinning blade at its
 *      target. The game's name for its files is KIENGIRI.
 * HOW: Loads the drawings, sets the fading of the blade to 0, starts the effect on each target
 *      with 4 frames between them and plays sound 103 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055BA70 ff7 StartKiengiriEffect */
void StartKiengiriEffect(int targets, int attacker)
{
    LoadKiengiriDrawings();
    kiengiriBladeFading = 0;
    ForEachTarget(targets, attacker, 4, (int)StartKiengiriOnTarget);
    PlayBattleSoundAtActor(103, attacker, 64);
}

/* WHAT IT DOES: Starts the blade of the Kiengiri attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and both numbers.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055BAAB ff7 StartKiengiriOnTarget */
void StartKiengiriOnTarget(int target, int attacker)
{
    ShownEffectTask *started;
    int unused[2];

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKiengiri)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)started + 12));
    started->valueC = target;
    started->stepC = attacker;
}

/* WHAT IT DOES: Runs the Kiengiri attack on one target frame by frame.
 * HOW: Frame 0 shows a flash 200 in front of the attacker's attach part, turned to the target.
 *      Frame 2 throws the blade, which moves a twelfth of the way a frame. From frame 11 to 15
 *      two sparks a frame appear at the target, which is hit on frame 16 with mark 9. Ends
 *      after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055BB2E ff7 RunKiengiri */
void RunKiengiri(void)
{
    int depthFlags;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare[3];
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKiengiriFlash)];
            child->stepX = 0;
            child->stepX = 0;
            child->stepY = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
            arm[1] = 0;
            arm[0] = arm[1];
            offsetZNow = 200;
            PsxRotMatrixYXZ((EffectScratchVector *)((int)child + 12), (PsxMatrix *)matrix);
            *(int *)((char *)shiftDepth + 2) = 0;
            *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
            *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)arm, &depthFlags);
            child->x = current->x + arm[0];
            child->y = current->y + arm[1];
            child->z = current->z + offsetZNow;
        }
        if (current->frame == 2) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKiengiriBlade)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 12;
            child->stepY = (current->stepY - current->y) / 12;
            child->stepZ = (current->stepZ - current->z) / 12;
            child->stepD = PsxArcTan(current->stepX - current->x, current->stepZ - current->z) + 0x400;
            child->stepC = current->stepC;
        }
        if (current->frame == 16) {
            StartHitMarkScaled(current->valueC, 9, 0x1000);
            ShowTargetHit(current->valueC);
        }
        if (current->frame > 10 && current->frame < 16) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKiengiriSpark)];
                GetActorBonePosition(current->valueC, battleActorStates[current->valueC].centerPart, (PointWork *)((int)child + 4));
                child->valueD = rand() % 6;
            }
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pictures of the flash at the attacker in the Kiengiri attack one
 *      after another, turned by three angles.
 * HOW: The picture is placed at the point of the task and turned by the task's own angles with
 *      a size of 0x1600, then drawn with the frame number. The slot is freed after the last
 *      picture. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055BE51 ff7 DrawKiengiriFlash */
void DrawKiengiriFlash(void)
{
    FadeEffectTask *task;

    task = (FadeEffectTask *)&effectTasks[currentEffectTask];
    kiengiriFlashSprite = GetSecondOfSet(7, kiengiriSet);
    kiengiriFlashTexture = GetSpriteOfSet(7, kiengiriSet);
    PlaceKiengiriPicture((EffectScratchVector *)((int)task + 4), *(Block8 *)&task->script, 0x1600);
    kiengiriFlashFrame = task->frame;
    kiengiriPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kiengiriFlashSprite, battleOrderingTable + 112, 12, kiengiriPacketPointer);
    if (!battlePaused && kiengiriFlashSprite) {
        task->frame++;
        if (task->frame >= kiengiriFlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a picture of the Kiengiri attack that lies in space with
 *      its own turn.
 * HOW: Works out the place as the camera sees it, puts the size on the diagonal, turns that by
 *      the camera and by the angles and makes the matrix the present one. Only the diagonal is
 *      written; the other words of the matrix are taken as 0.
 * Entry: the point, the three angles and the size with 0x1000 for 1.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x0055BF2B ff7 PlaceKiengiriPicture */
int PlaceKiengiriPicture(EffectScratchVector *point, Block8 angles, s16 size)
{
    int spare[4];
    int projectionFlags;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(point, (EffectScratchWork *)kiengiriPictureShift, &projectionFlags);
    kiengiriPictureScaleZ = size;
    kiengiriPictureScaleY = kiengiriPictureScaleZ;
    kiengiriPictureMatrix = kiengiriPictureScaleY;
    PsxMulMatrix((PsxTurnMatrix *)&kiengiriPictureMatrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)&angles, (PsxMatrix *)kiengiriTurnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&kiengiriPictureMatrix, (PsxMatrix *)kiengiriTurnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&kiengiriPictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&kiengiriPictureMatrix);
    return (int)&kiengiriPictureMatrix;
}

/* WHAT IT DOES: Draws one spark at the target of the Kiengiri attack.
 * HOW: Shows one of six animations, 1 to 6, at three times its size and ends after the last
 *      frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055BFDD ff7 DrawKiengiriSpark */
void DrawKiengiriSpark(void)
{
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 1;
    drawingB = 2;
    thirdPicture = 3;
    fourthPicture = 4;
    drawingE = 5;
    drawingF = 6;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x3000, 0);
    kiengiriSparkFrame = oneTask->frame;
    kiengiriSparkSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->valueD * 4), kiengiriSet);
    kiengiriSparkTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->valueD * 4), kiengiriSet);
    kiengiriPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kiengiriSparkSprite, battleOrderingTable + 112, 12, kiengiriPacketPointer);
    if (!battlePaused && kiengiriSparkSprite) {
        oneTask->frame++;
        if (oneTask->frame >= kiengiriSparkSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blade of the Kiengiri attack and moves it on.
 * HOW: The blade turns by an eighth a frame and leans over by a quarter turn in the first 12
 *      frames, while it grows. Its size goes by the radius of the attacker. From frame 13 it
 *      fades to black; it ends after 18 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055C0ED ff7 DrawKiengiriBlade */
void DrawKiengiriBlade(void)
{
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    int notUsed;
    s16 growth;
    MovingEffectTask *current;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kiengiriBladeModel = GetDrawingOfSet(0, kiengiriSet);
    growth = current->frame < 12 ? current->frame : 12;
    spin[0] = growth * 0x400 / 12 + 0x400;
    spin[1] = current->stepD;
    angleZ = -current->frame * 512;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    scaleZ = (growth * 256 + 0x800) * battleActorStates[current->stepC].bodyRadius / 600;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)theShiftXY + 2) = current->x;
    *(int *)((char *)theShiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    kiengiriBladeFade = kiengiriBladeFading * 600;
    kiengiriBladeFlags = kiengiriBladeFading ? 136 : 128;
    kiengiriPacketPointer = DrawEffectModel((ModelDrawRequest *)&kiengiriBladeModel, battleOrderingTable + 112, 12, kiengiriPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        if (current->frame > 12) {
            kiengiriBladeFading++;
        }
        current->frame++;
        if (current->frame == 18) {
            current->state = 0xffff;
        }
    }
}
