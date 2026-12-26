#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sprays oil on the
 *      target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 12 files of the folder SPECIAL/OIL with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the oil is loaded. */
/* @implements 0x00549360 ff7 LoadOilEffect */
void LoadOilEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !oilSet) {
        myDrawingCount = 12;
        drawings = oilFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/OIL", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&oilSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sprays oil on the target.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005493F0 ff7 StartOilEffect */
void StartOilEffect(int targets, int attacker)
{
    StartOilOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the oil and sprays every target, with the sound of the spray.
 * HOW: Starts the attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00549405 ff7 StartOilOnTargets */
void StartOilOnTargets(int targets, int attacker)
{
    LoadOilEffect();
    ForEachTarget(targets, attacker, 4, (int)StartOilOnTarget);
    PlayBattleSoundAtActor(213, attacker, 0);
}

/* WHAT IT DOES: Starts the oil for one target.
 * HOW: Notes the middle of the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054943A ff7 StartOilOnTarget */
void StartOilOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;
    int unused;

    newTask = &effectTasks[StartEffectTask((int)RunOilEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs the spray of oil, the splashes and the puddle.
 * HOW: Frame 0 starts the jet, as long as the way to the target; the way is measured against
 *      2800, the length of the model. Frames 5 to 8 start two splashes and one spark a frame
 *      around the target, frame 15 the puddle on the ground with its sound. The hit is shown on
 *      frame 40. Ends on frame 50; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005494B2 ff7 RunOilEffect */
void RunOilEffect(void)
{
    int ownUnused[11];
    MovingEffectTask *newTask;
    int notUsed;
    s16 i;
    s16 distance;
    MovingEffectTask *taskNow;
    s16 curWay[2];
    s16 depth;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!taskNow->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOilJet)];
            newTask->valueC = PsxArcTan(taskNow->stepX - taskNow->x, taskNow->stepZ - taskNow->z);
            newTask->x = taskNow->x;
            newTask->y = taskNow->y;
            newTask->z = taskNow->z;
            newTask->stepX = taskNow->stepX - taskNow->x;
            curWay[0] = newTask->stepX;
            newTask->stepY = taskNow->stepY - taskNow->y;
            curWay[1] = newTask->stepY;
            newTask->stepZ = taskNow->stepZ - taskNow->z;
            depth = newTask->stepZ;
            distance = PsxSquareRoot0(curWay[0] * curWay[0] + curWay[1] * curWay[1] + depth * depth);
            newTask->valueD = (distance << 12) / 0xaf0;
        }
        if (taskNow->frame == 15) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOilPuddle)];
            newTask->x = taskNow->stepX;
            newTask->y = 0;
            newTask->z = taskNow->stepZ;
            PlayBattleSoundAtActor(10, taskNow->target, 0);
        }
        if (taskNow->frame == 40) {
            ShowTargetHit(taskNow->target);
        }
        if (taskNow->frame > 4 && taskNow->frame < 9) {
            for (i = 0; i < 2; i++) {
                newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawOilSplash)];
                GetActorBonePosition(taskNow->target, battleActorStates[taskNow->target].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 0x4b0 - 600;
                newTask->y += rand() % 0x4b0 - 600;
                newTask->z += rand() % 0x4b0 - 600;
                newTask->stepD = 0;
            }
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawOilSplash)];
            GetActorBonePosition(taskNow->target, battleActorStates[taskNow->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 600 - 300;
            newTask->y += rand() % 600 - 300;
            newTask->z += rand() % 600 - 300;
            newTask->stepD = 1;
        }
        taskNow->frame++;
        if (taskNow->frame == 50) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splash of oil or one spark on the target.
 * HOW: The number of the picture picks the sprite, and picture 0 is smaller. Only drawn in
 *      front of the camera. A picture 4 would be darker than the others, but it is never asked
 *      for. The task ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00549876 ff7 DrawOilSplash */
void DrawOilSplash(void)
{
    PsxTurnMatrix *placed;
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    placed = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->pictureIndex ? 0x2000 : 0x1800, 0);
    oilSplashFrame = task->frame;
    oilSplashBlue = task->pictureIndex - 4 ? 96 : 64;
    oilSplashGreen = oilSplashBlue;
    oilSplashRed = oilSplashGreen;
    oilSplashAnimation = GetSecondOfSet(oilSplashSprites[task->pictureIndex], oilSet);
    oilSplashTexture = GetSpriteOfSet(oilSplashSprites[task->pictureIndex], oilSet);
    if (placed->transZ > 0) {
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&oilSplashAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    }
    if (battlePaused) {
    } else if (oilSplashAnimation) {
        task->frame++;
        if (task->frame >= oilSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the jet of oil from the attacker to the target.
 * HOW: The model lies along the way. It gets longer in four steps, then loses a quarter of its
 *      thickness on every frame. The length step and the thickness are kept from one use to the
 *      next and are not set back here, so a second jet starts with what the first one left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005499B3 ff7 DrawOilJet */
void DrawOilJet(void)
{
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    ShownEffectTask *theSelf;
    int wayMatrixHere[8];
    int screenMatrix[8];

    theSelf = (ShownEffectTask *)&effectTasks[currentEffectTask];
    oilJetModel = GetDrawingOfSet(0, oilSet);
    BuildDirectionMatrix((PsxMatrix *)((int)theSelf + 12), (PsxMatrix *)wayMatrixHere);
    PsxRotMatrix((EffectScratchVector *)oilJetAngles, (PsxTurnMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrixHere, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    oilJetScaleY = theSelf->valueD * oilJetStep / 4;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&oilJetScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    oilPacketPointer = DrawEffectModel((ModelDrawRequest *)&oilJetModel, battleOrderingTable + 112, 12, oilPacketPointer);
    if (battlePaused) {
    } else {
        if (theSelf->frame < 4) {
            oilJetStep++;
        } else {
            oilJetScaleX -= 0x800;
            oilJetScaleZ -= 0x800;
        }
        theSelf->frame++;
        if (theSelf->frame == 8) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the oil that spreads on the ground below the target.
 * HOW: Shows eight models in turn, lying flat. The brightness goes up by eight steps and, after
 *      frame 12, down by seven; one step is left over each time, as nothing sets it back. Ends
 *      on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00549B40 ff7 DrawOilPuddle */
void DrawOilPuddle(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int spare[2];
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    int unused[4];
    EffectTask *taskNow;
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    taskNow = &effectTasks[currentEffectTask];
    turnAngles[0] = 0x400;
    angleZ = 0;
    turnAngles[1] = angleZ;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    curScaleZ = 0x2800;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    oilPuddleModel = GetDrawingOfSet(oilPuddleModels[taskNow->frame % 8], oilSet);
    oilPuddleFade = oilPuddleLight * 12;
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    oilPacketPointer = DrawEffectModel((ModelDrawRequest *)&oilPuddleModel, battleOrderingTable + 112, 12, oilPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame < 8) {
            oilPuddleLight++;
        }
        if (taskNow->frame > 12) {
            oilPuddleLight--;
        }
        taskNow->frame++;
        if (taskNow->frame == 20) {
            taskNow->state = 0xffff;
        }
    }
}
