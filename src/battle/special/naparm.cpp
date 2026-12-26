#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that fires a napalm missile.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 13 files of the folder SPECIAL/NAPARM with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the napalm is loaded. */
/* @implements 0x0051E100 ff7 LoadNapalmEffect */
void LoadNapalmEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !napalmSet) {
        myDrawingCount = 13;
        drawings = napalmFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/NAPARM", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&napalmSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that fires a napalm missile.
 * HOW: Loads the files, sets the dome of the explosion to full brightness and its shape to the
 *      start, then starts the attack for the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051E190 ff7 StartNapalmEffect */
void StartNapalmEffect(int targets, int attacker)
{
    DrawingList *thinDome;
    DrawingList *wideDome;

    LoadNapalmEffect();
    napalmDomeLight = 8;
    napalmDomeStep = 0;
    thinDome = GetDrawingOfSet(2, napalmSet);
    wideDome = GetDrawingOfSet(1, napalmSet);
    if (thinDome && wideDome) {
        ForEachVertexPair((int)BlendNapalmDomeVertex, (DrawnPolygonSet *)wideDome->contents, (DrawnPolygonSet *)thinDome->contents);
    }
    StartNapalmOnTargets(targets, attacker);
}

/* WHAT IT DOES: Sets one vertex of the dome of the napalm explosion between its two shapes.
 * HOW: The way from the second shape to the first is the step divided by 30. The division is
 *      done in whole numbers, so the way is 0 until the step reaches 30 and the dome does not
 *      change its shape little by little.
 * Entry: a value that is not used, the vertex of the wide shape, the vertex of the thin shape,
 *        and the vertex to set.
 * Exit: nothing. */
/* @implements 0x0051E210 ff7 BlendNapalmDomeVertex */
void BlendNapalmDomeVertex(int notUsed, FloatVector *wideVertex, FloatVector *thinVertex, FloatVector *result)
{
    float blend;

    blend = (float)(napalmDomeStep / 30);
    result->x = (wideVertex->x - thinVertex->x) * blend + thinVertex->x;
    result->y = (wideVertex->y - thinVertex->y) * blend + thinVertex->y;
    result->z = (wideVertex->z - thinVertex->z) * blend + thinVertex->z;
}

/* WHAT IT DOES: Sends a napalm missile to every target.
 * HOW: Starts one missile for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051E27D ff7 StartNapalmOnTargets */
void StartNapalmOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartNapalmOnTarget);
}

/* WHAT IT DOES: Starts the napalm for one target.
 * HOW: Notes the place of the muzzle on the attacker and the middle of the target, and plays
 *      the sound of the shot.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051E299 ff7 StartNapalmOnTarget */
void StartNapalmOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunNapalmEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
    PlayBattleSoundAtActor(130, attacker, 64);
}

/* WHAT IT DOES: Directs one napalm shot from the muzzle to the explosion.
 * HOW: Frames 0 to 9 blow sparks out of the muzzle, four a frame. Frame 5 throws two puffs of
 *      smoke to the sides, frame 10 lets the missile go. Frame 20 starts the dome, the ring,
 *      twenty fragments and the sound of the explosion; the hit is shown on frame 40. Ends on
 *      frame 55; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051E323 ff7 RunNapalmEffect */
void RunNapalmEffect(void)
{
    int ownUnused[11];
    MovingEffectTask *newTask;
    int notUsed;
    s16 i;
    s16 angle;
    int thisUnused[2];
    MovingEffectTask *ownTaskHeld;
    int unused[4];

    ownTaskHeld = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownTaskHeld->frame < 10) {
            for (i = 0; i < 4; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNapalmSmokePuff)];
                newTask->x = ownTaskHeld->x;
                newTask->y = ownTaskHeld->y;
                newTask->z = ownTaskHeld->z;
                angle = rand() % 0x1000;
                newTask->stepX = PsxCos(angle) * 80 >> 12;
                newTask->stepZ = PsxSin(angle) * 80 >> 12;
                newTask->stepY = -rand() % 80;
                newTask->stepD = 0;
            }
        }
        if (ownTaskHeld->frame == 5) {
            angle = PsxArcTan(ownTaskHeld->stepX - ownTaskHeld->x, ownTaskHeld->stepZ - ownTaskHeld->z);
            for (i = 0; i < 2; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNapalmSideSmoke)];
                newTask->x = ownTaskHeld->x;
                newTask->y = ownTaskHeld->y;
                newTask->z = ownTaskHeld->z;
                newTask->stepX = PsxSin(angle + i * 600 + (-300)) * 150 >> 12;
                newTask->stepZ = PsxCos(angle + i * 600 + (-300)) * 150 >> 12;
                newTask->stepY = -rand() % 50 - 50;
            }
        }
        if (ownTaskHeld->frame == 10) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNapalmMissile)];
            newTask->x = ownTaskHeld->x;
            newTask->y = ownTaskHeld->y;
            newTask->z = ownTaskHeld->z;
            newTask->stepX = (ownTaskHeld->stepX - ownTaskHeld->x) / 10;
            newTask->stepY = (ownTaskHeld->stepY - ownTaskHeld->y) / 10;
            newTask->stepZ = (ownTaskHeld->stepZ - ownTaskHeld->z) / 10;
            newTask->valueC = PsxArcTan(ownTaskHeld->stepX - ownTaskHeld->x, ownTaskHeld->stepZ - ownTaskHeld->z);
        }
        if (ownTaskHeld->frame == 40) {
            ShowTargetHit(ownTaskHeld->target);
        }
        if (ownTaskHeld->frame == 20) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNapalmExplosion)];
            newTask->x = ownTaskHeld->stepX;
            newTask->y = 0;
            newTask->z = ownTaskHeld->stepZ;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNapalmRing)];
            newTask->x = ownTaskHeld->stepX;
            newTask->y = 0xfed4;
            newTask->z = ownTaskHeld->stepZ;
            for (i = 0; i < 20; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNapalmFragment)];
                newTask->x = ownTaskHeld->stepX;
                newTask->z = ownTaskHeld->stepZ;
                newTask->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
                newTask->stepD = rand() % 7;
            }
            PlayBattleSoundAtActor(374, ownTaskHeld->target, 64);
        }
        ownTaskHeld->frame++;
        if (ownTaskHeld->frame == 55) {
            ownTaskHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of smoke at the muzzle or behind the shot of the napalm.
 * HOW: Picks one of two sprites and its size by the kind of the puff. Only the first kind
 *      moves. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051E7AD ff7 DrawNapalmSmokePuff */
void DrawNapalmSmokePuff(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), napalmPuffSizes[task->stepD], 0);
    napalmPuffFrame = task->frame;
    napalmPuffAnimation = GetSecondOfSet(napalmPuffSprites[task->stepD], napalmSet);
    napalmPuffTexture = GetSpriteOfSet(napalmPuffSprites[task->stepD], napalmSet);
    napalmPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&napalmPuffAnimation, battleOrderingTable + 112, 12, napalmPacketPointer);
    if (!battlePaused) {
        if (!task->stepD) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
        }
        if (napalmPuffAnimation) {
            task->frame++;
            if (task->frame == napalmPuffAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves the point that leaves smoke beside the napalm launcher.
 * HOW: Leaves a puff of the second kind on every frame. The point is pulled down by 10 a frame
 *      and ends after ten frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051E8F0 ff7 RunNapalmSideSmoke */
void RunNapalmSideSmoke(void)
{
    EffectTask *newPuff;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        ownTask->x += ownTask->stepX;
        ownTask->y += ownTask->stepY;
        ownTask->z += ownTask->stepZ;
        ownTask->stepY += 10;
        newPuff = &effectTasks[StartEffectTask((int)DrawNapalmSmokePuff)];
        newPuff->x = ownTask->x;
        newPuff->y = ownTask->y;
        newPuff->z = ownTask->z;
        newPuff->pictureIndex = 1;
        ownTask->frame++;
        if (ownTask->frame == 10) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flying napalm missile with its flame and its tail of smoke.
 * HOW: The missile lies along its way. Behind it stand twelve pictures of the smoke screen,
 *      each two showing the same frame of it, with a distance that changes between 80 and 160
 *      on every frame. Reaches the target after ten frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051E9E3 ff7 DrawNapalmMissile */
void DrawNapalmMissile(void)
{
    int notUsed;
    s16 place[2];
    s16 placeZ;
    int spare;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    int thisUnused;
    s16 ownI;
    int unused;
    s16 tailStepX;
    s16 tailStepZ;
    MovingEffectTask *taskNow;
    int unusedNow;
    int screenMatrix[9];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    napalmMissileModel = GetDrawingOfSet(0, napalmSet);
    napalmFlameAnimation = GetSecondOfSet(7, napalmSet);
    napalmFlameTexture = GetSpriteOfSet(7, napalmSet);
    napalmTailAnimation = GetSecondOfSet(11, napalmSet);
    napalmTailTexture = GetSpriteOfSet(11, napalmSet);
    napalmMissileAngleX = 0xfc00;
    napalmMissileAngleY = 0xfc00;
    napalmMissileAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)&napalmMissileAngleX, (PsxTurnMatrix *)modelMatrix);
    PsxRotMatrixY(taskNow->valueC, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)napalmMissileScale);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    napalmPacketPointer = DrawEffectModel((ModelDrawRequest *)&napalmMissileModel, battleOrderingTable + 112, 12, napalmPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), 0x2000, 0);
    napalmFlameFrame = taskNow->frame % 3;
    napalmPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&napalmFlameAnimation, battleOrderingTable + 112, 12, napalmPacketPointer);
    place[0] = taskNow->x;
    place[1] = taskNow->y;
    placeZ = taskNow->z;
    tailStepX = -PsxSin(taskNow->valueC) * (taskNow->frame % 2 * 80 + 80) >> 12;
    tailStepZ = -PsxCos(taskNow->valueC) * (taskNow->frame % 2 * 80 + 80) >> 12;
    for (ownI = 0; ownI < 12; ownI++) {
        PlaceScaledBillboard((EffectScratchVector *)place, 0x2000, 0);
        napalmTailFrame = ownI >> 1;
        napalmPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&napalmTailAnimation, battleOrderingTable + 112, 12, napalmPacketPointer);
        place[0] += tailStepX;
        placeZ += tailStepZ;
    }
    if (battlePaused) {
    } else {
        taskNow->x += taskNow->stepX;
        taskNow->y += taskNow->stepY;
        taskNow->z += taskNow->stepZ;
        taskNow->frame++;
        if (taskNow->frame == 10) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burning fragment thrown out by the napalm explosion.
 * HOW: The fragment turns on the screen while it flies, is pulled down by 20 a frame and
 *      bounces off the ground at its full speed. In the last eight of its 30 frames it fades
 *      and is drawn with a blending packet. The matrix is set up by hand: its turn is cleared
 *      to twice the size on the diagonal.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051ED07 ff7 DrawNapalmFragment */
void DrawNapalmFragment(void)
{
    s16 turnAngles[2];
    s16 rollAngle;
    int theSpinMatrix[8];
    s16 curBrightness;
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    s16 i;
    int flag;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    napalmFragmentAnimation = GetSecondOfSet(12, napalmSet);
    napalmFragmentTexture = GetSpriteOfSet(12, napalmSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    curBrightness = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    rollAngle = oneTask->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = 0x2000;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)theSpinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)theSpinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    napalmFragmentFrame = oneTask->stepD;
    napalmFragmentPacketCode = curBrightness - 8 ? 46 : 44;
    napalmFragmentBlue = curBrightness * 16;
    napalmFragmentGreen = napalmFragmentBlue;
    napalmFragmentRed = napalmFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&napalmFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (oneTask->y > 0) {
            oneTask->y = 0;
            oneTask->stepY *= -1;
        }
        oneTask->stepY += 20;
        oneTask->stepC += 512;
        oneTask->frame++;
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring of light of the napalm explosion.
 * HOW: The ring grows with the frames and fades by 256 a frame until it is gone after 15
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051EF81 ff7 DrawNapalmRing */
void DrawNapalmRing(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed;
    EffectTask *ownTask;
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    ownTask = &effectTasks[currentEffectTask];
    napalmRingModel = GetDrawingOfSet(6, napalmSet);
    PsxRotMatrix((EffectScratchVector *)napalmRingAngles, (PsxTurnMatrix *)turnMatrix);
    curScaleZ = ownTask->frame * 0x5dc;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scale);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    napalmRingFade = ownTask->frame * 256;
    napalmPacketPointer = DrawEffectModel((ModelDrawRequest *)&napalmRingModel, battleOrderingTable + 112, 12, napalmPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of the napalm explosion with its fire, light and flash, and
 *      shakes the camera.
 * HOW: Three models are drawn one in the other. They turn, grow and fade after frame 22. Up to
 *      that frame four puffs of black smoke rise on a circle that gets wider. The point the
 *      camera looks at goes up and down by 8. The shape of the dome is worked out anew on each
 *      frame. Ends after 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051F0B2 ff7 DrawNapalmExplosion */
void DrawNapalmExplosion(void)
{
    DrawingList *firstDome;
    DrawingList *secondDomeRef;
    int mySpare;
    s16 turnAngles[2];
    s16 curAngleZ;
    int unusedHeld[3];
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    OverlayTask *puffHeld;
    s16 index;
    int curUnused[2];
    EffectTask *task;
    s16 smokeRadius;
    int viewMatrix[9];
    s16 angle;
    int unused[6];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[3];

    task = &effectTasks[currentEffectTask];
    turnAngles[1] = task->frame * 32;
    curAngleZ = 0;
    turnAngles[0] = curAngleZ;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 400 + 0x1000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    napalmDomeFlags = 40;
    napalmDomeFade = napalmDomeLight * 16;
    napalmDomeModel = GetDrawingOfSet(2, napalmSet);
    napalmPacketPointer = DrawEffectModel((ModelDrawRequest *)&napalmDomeModel, battleOrderingTable + 112, 12, napalmPacketPointer);
    napalmDomeFlags = 40;
    napalmDomeModel = GetDrawingOfSet(3, napalmSet);
    napalmPacketPointer = DrawEffectModel((ModelDrawRequest *)&napalmDomeModel, battleOrderingTable + 112, 12, napalmPacketPointer);
    napalmDomeFlags = 168;
    napalmDomeModel = GetDrawingOfSet(4, napalmSet);
    napalmDomeFade = 0x1000 - napalmDomeLight * 512;
    napalmPacketPointer = DrawEffectModel((ModelDrawRequest *)&napalmDomeModel, battleOrderingTable + 112, 12, napalmPacketPointer);
    if (battlePaused) {
    } else {
        napalmDomeStep = task->frame + 1;
        firstDome = GetDrawingOfSet(2, napalmSet);
        secondDomeRef = GetDrawingOfSet(1, napalmSet);
        if (firstDome && secondDomeRef) {
            ForEachVertexPair((int)BlendNapalmDomeVertex, (DrawnPolygonSet *)secondDomeRef->contents, (DrawnPolygonSet *)firstDome->contents);
        }
        if (task->frame < 22) {
            smokeRadius = task->frame * 80;
            for (index = 0; index < 4; index++) {
                angle = rand() % 0x1000;
                puffHeld = &drawTasks[StartDrawTask((int)DrawNapalmBlackSmoke)];
                puffHeld->framesLeft = task->x + (PsxCos(angle) * smokeRadius >> 12);
                puffHeld->valueA = task->z + (PsxSin(angle) * smokeRadius >> 12);
                puffHeld->actor = 0xff6a;
                puffHeld->pictureIndex = 2;
            }
        }
        cameraTargetY += task->frame % 2 * 16 - 8;
        if (task->frame > 22) {
            napalmDomeLight--;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke at the edge of the napalm explosion.
 * HOW: The puff gets darker by four on every frame. The task ends after the last frame of the
 *      sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0051F45D ff7 DrawNapalmBlackSmoke */
void DrawNapalmBlackSmoke(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    napalmBlackSmokeAnimation = GetSecondOfSet(10, napalmSet);
    napalmBlackSmokeTexture = GetSpriteOfSet(10, napalmSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    napalmBlackSmokeFrame = task->frame;
    napalmBlackSmokeBlue = 64 - task->frame * 4;
    napalmBlackSmokeGreen = napalmBlackSmokeBlue;
    napalmBlackSmokeRed = napalmBlackSmokeGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&napalmBlackSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && napalmBlackSmokeAnimation) {
        task->frame++;
        if (task->frame >= napalmBlackSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
