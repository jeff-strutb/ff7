#include "game.h"

/* WHAT IT DOES: Loads the pictures of the enemy attack that squirts ink at the target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the six files of the folder SPECIAL/SUMI with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the ink is loaded. */
/* @implements 0x00553550 ff7 LoadInkEffect */
void LoadInkEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !inkSet) {
        myDrawingCount = 6;
        drawings = inkFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SUMI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&inkSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that squirts ink at the target.
 * HOW: Loads the pictures, starts the attack for each target four frames apart and plays the
 *      sound.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005535E0 ff7 StartInkEffect */
void StartInkEffect(int targets, int attacker)
{
    LoadInkEffect();
    ForEachTarget(targets, attacker, 4, (int)StartInkOnTarget);
    PlayBattleSoundAtActor(138, attacker, 64);
}

/* WHAT IT DOES: Starts the ink for one target.
 * HOW: Takes a point on the attacker and works out the movement to the middle of the target,
 *      over twelve frames in the first form and ten in the second.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00553615 ff7 StartInkOnTarget */
void StartInkOnTarget(int target, int attacker)
{
    MovingEffectTask *newTask;
    s16 targetPlace[2];
    s16 targetPlaceZ;

    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunInkEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)targetPlace);
    switch (inkForm) {
    case 0:
        newTask->stepX = (targetPlace[0] - newTask->x) / 12;
        newTask->stepY = (targetPlace[1] - newTask->y) / 12;
        newTask->stepZ = (targetPlaceZ - newTask->z) / 12;
        break;
    case 1:
        newTask->stepX = (targetPlace[0] - newTask->x) / 10;
        newTask->stepY = (targetPlace[1] - newTask->y) / 10;
        newTask->stepZ = (targetPlaceZ - newTask->z) / 10;
    }
    newTask->valueD = target;
}

/* WHAT IT DOES: Directs the drops of ink, the splash and the hit.
 * HOW: The first form squirts three bursts within twelve frames, each of three frames with two
 *      drops a frame, and shows splash and hit on frame 12. The second form squirts one such
 *      burst and shows the splash on frame 8 and the hit on frame 10. Ends on frame 40; halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055374F ff7 RunInkEffect */
void RunInkEffect(void)
{
    MovingEffectTask *newTask;
    int notUsed;
    s16 i;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    switch (inkForm) {
    case 0:
        if (ownTask->frame < 12 && ownTask->frame % 4 != 3) {
            for (i = 0; i < 2; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawInkDrop)];
                newTask->x = ownTask->x - ownTask->stepX / 2 * i;
                newTask->y = ownTask->y - ownTask->stepY / 2 * i;
                newTask->z = ownTask->z - ownTask->stepZ / 2 * i;
                newTask->stepX = ownTask->stepX;
                newTask->stepY = ownTask->stepY;
                newTask->stepZ = ownTask->stepZ;
                newTask->valueC = ownTask->frame % 4 * 2 + i;
            }
        }
        if (ownTask->frame == 12) {
            ShowTargetHit(ownTask->valueD);
        }
        if (ownTask->frame == 12) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawInkSplash)];
            GetActorBonePosition(ownTask->valueD, battleActorStates[ownTask->valueD].centerPart, (PointWork *)((int)newTask + 4));
            newTask->valueC = 0;
        }
        ownTask->frame++;
        if (ownTask->frame == 40) {
            ownTask->state = 0xffff;
        }
        break;
    case 1:
        if (ownTask->frame < 3) {
            for (i = 0; i < 2; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawInkDrop)];
                newTask->x = ownTask->x - ownTask->stepX / 2 * i;
                newTask->y = ownTask->y - ownTask->stepY / 2 * i;
                newTask->z = ownTask->z - ownTask->stepZ / 2 * i;
                newTask->stepX = ownTask->stepX;
                newTask->stepY = ownTask->stepY;
                newTask->stepZ = ownTask->stepZ;
                newTask->valueC = ownTask->frame % 3 * 2 + i;
            }
        }
        if (ownTask->frame == 10) {
            ShowTargetHit(ownTask->valueD);
        }
        if (ownTask->frame == 8) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawInkSplash)];
            GetActorBonePosition(ownTask->valueD, battleActorStates[ownTask->valueD].centerPart, (PointWork *)((int)newTask + 4));
        }
        ownTask->frame++;
        if (ownTask->frame == 40) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the splash of ink on the target and starts its spots.
 * HOW: The splash grows and shrinks with a sine over 30 frames. Every frame starts one spot at
 *      a random place on a ball around it, whose size follows that of the splash. Nothing is
 *      drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00553AF8 ff7 DrawInkSplash */
void DrawInkSplash(void)
{
    s16 turnAngles[2];
    s16 curAngleZ;
    int curDepthFlag;
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    s16 theOffset[2];
    s16 offsetZ;
    PsxTurnMatrix *placedMatrix;
    ShownEffectTask *spot;
    ShownEffectTask *ownTask;
    s16 angle;

    ownTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    inkSplashAnimation = GetSecondOfSet(1, inkSet);
    inkSplashTexture = GetSpriteOfSet(1, inkSet);
    inkSplashFrame = 0;
    ownTask->valueC = PsxSin(ownTask->frame * 68) * 40 >> 12;
    placedMatrix = PlaceScaledBillboard((EffectScratchVector *)((int)ownTask + 4), ownTask->valueC * 400, 0);
    if (placedMatrix->transZ > 0) {
        inkPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&inkSplashAnimation, battleOrderingTable + 112, 12, inkPacketPointer);
    }
    if (battlePaused) {
    } else {
        if (ownTask->frame < 10) {
            ownTask->valueC += 4;
        } else {
            ownTask->valueC--;
        }
        spot = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawInkSpot)];
        angle = rand() & 0xfff;
        theOffset[0] = PsxCos(angle) * ownTask->valueC * 10 >> 12;
        theOffset[1] = PsxSin(angle) * ownTask->valueC * 10 >> 12;
        offsetZ = 0;
        curAngleZ = 0;
        turnAngles[0] = curAngleZ;
        turnAngles[1] = rand() & 0xfff;
        PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)turnMatrix);
        *(int *)((char *)myShift + 2) = ownTask->x;
        *(int *)((char *)myShift + 6) = ownTask->y;
        *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
        PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
        PsxRotTransSV((EffectScratchVector *)theOffset, (EffectScratchVector *)((int)spot + 4), &curDepthFlag);
        spot->stepC = rand() % 4;
        spot->valueC = ownTask->valueC;
        ownTask->frame++;
        if (ownTask->frame == 30) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spot of ink around the splash.
 * HOW: The kind picks one of four sprites; the size is that of the splash when the spot
 *      started. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00553D31 ff7 DrawInkSpot */
void DrawInkSpot(void)
{
    int notUsed;
    ShownEffectTask *ownTask;

    ownTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)ownTask + 4), ownTask->valueC * 200, 0);
    inkSpotFrame = ownTask->frame;
    inkSpotAnimation = GetSecondOfSet(inkSpotSprites[ownTask->stepC], inkSet);
    inkSpotTexture = GetSpriteOfSet(inkSpotSprites[ownTask->stepC], inkSet);
    inkPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&inkSpotAnimation, battleOrderingTable + 112, 12, inkPacketPointer);
    if (!battlePaused && inkSpotAnimation) {
        ownTask->frame++;
        if (ownTask->frame >= inkSpotAnimation->kind->frameCount) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one drop of ink that flies to the target.
 * HOW: Its place in the burst gives its size. Nothing is drawn behind the camera. Ends after
 *      twelve frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00553E26 ff7 DrawInkDrop */
void DrawInkDrop(void)
{
    PsxTurnMatrix *placed;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    inkDropAnimation = GetSecondOfSet(0, inkSet);
    inkDropTexture = GetSpriteOfSet(0, inkSet);
    placed = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), inkDropSizes[task->valueC] * 6 >> 2, 0);
    if (placed->transZ > 0) {
        inkPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&inkDropAnimation, battleOrderingTable + 112, 12, inkPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 12) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the short form of the enemy attack that squirts ink at the target.
 * HOW: Does the same as the first form and then sets the form to 1. Nothing sets it back to 0,
 *      so from then on both starts give the short form.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00553F38 ff7 StartShortInkEffect */
void StartShortInkEffect(int targets, int attacker)
{
    LoadInkEffect();
    ForEachTarget(targets, attacker, 4, (int)StartInkOnTarget);
    PlayBattleSoundAtActor(138, attacker, 64);
    inkForm = 1;
}
