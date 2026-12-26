#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that fires a rocket.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 13 files of the folder SPECIAL/ROKET with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the rocket is loaded. */
/* @implements 0x0052A4C0 ff7 LoadRocketEffect */
void LoadRocketEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !rocketSet) {
        myDrawingCount = 13;
        drawings = rocketFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/ROKET", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&rocketSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that fires a rocket.
 * HOW: Loads the files, sets the dome of the explosion to full brightness and its shape to the
 *      start, then starts the attack for the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052A550 ff7 StartRocketEffect */
void StartRocketEffect(int targets, int attacker)
{
    DrawingList *thinDome;
    DrawingList *wideDome;

    LoadRocketEffect();
    rocketDomeLight = 8;
    rocketDomeStep = 0;
    thinDome = GetDrawingOfSet(2, rocketSet);
    wideDome = GetDrawingOfSet(1, rocketSet);
    if (thinDome && wideDome) {
        ForEachVertexPair((int)BlendRocketDomeVertex, (DrawnPolygonSet *)wideDome->contents, (DrawnPolygonSet *)thinDome->contents);
    }
    StartRocketOnTargets(targets, attacker);
}

/* WHAT IT DOES: Sets one vertex of the dome of the rocket explosion between its two shapes.
 * HOW: The way from the second shape to the first is the step divided by 30. The division is
 *      done in whole numbers, so the way is 0 until the step reaches 30 and the dome does not
 *      change its shape little by little.
 * Entry: a value that is not used, the vertex of the wide shape, the vertex of the thin shape,
 *        and the vertex to set.
 * Exit: nothing. */
/* @implements 0x0052A5D0 ff7 BlendRocketDomeVertex */
void BlendRocketDomeVertex(int notUsed, FloatVector *wideVertex, FloatVector *thinVertex, FloatVector *result)
{
    float blend;

    blend = (float)(rocketDomeStep / 30);
    result->x = (wideVertex->x - thinVertex->x) * blend + thinVertex->x;
    result->y = (wideVertex->y - thinVertex->y) * blend + thinVertex->y;
    result->z = (wideVertex->z - thinVertex->z) * blend + thinVertex->z;
}

/* WHAT IT DOES: Fires a rocket at every target, with the sound of the shot.
 * HOW: Starts one rocket for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052A63D ff7 StartRocketOnTargets */
void StartRocketOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartRocketOnTarget);
    PlayBattleSoundAtActor(130, attacker, 64);
}

/* WHAT IT DOES: Starts the rocket for one target.
 * HOW: Notes the place of the muzzle on the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052A66D ff7 StartRocketOnTarget */
void StartRocketOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunRocketEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs one rocket from the muzzle to the explosion.
 * HOW: Frames 0 to 9 blow sparks out of the muzzle, four a frame. Frame 5 throws two puffs of
 *      smoke to the sides, frame 10 lets the rocket go in a high curve. Frame 30 starts the
 *      dome, the ring, twenty fragments and the sound of the explosion and turns the stage dark
 *      red. The hit is shown on frame 50. On frame 60 the stage gets its light back and the
 *      task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052A6E3 ff7 RunRocketEffect */
void RunRocketEffect(void)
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
        return;
    }
    if (ownTaskHeld->frame < 10) {
        for (i = 0; i < 4; i++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocketSmokePuff)];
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
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunRocketSideSmoke)];
            newTask->x = ownTaskHeld->x;
            newTask->y = ownTaskHeld->y;
            newTask->z = ownTaskHeld->z;
            newTask->stepX = PsxSin(angle + i * 600 + (-300)) * 150 >> 12;
            newTask->stepZ = PsxCos(angle + i * 600 + (-300)) * 150 >> 12;
            newTask->stepY = -rand() % 200 - 200;
        }
    }
    if (ownTaskHeld->frame == 10) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocket)];
        newTask->x = ownTaskHeld->x;
        newTask->y = ownTaskHeld->y;
        newTask->z = ownTaskHeld->z;
        newTask->stepX = (ownTaskHeld->stepX - ownTaskHeld->x) / 20;
        newTask->stepY = 0xfed4;
        newTask->stepZ = (ownTaskHeld->stepZ - ownTaskHeld->z) / 20;
    }
    if (ownTaskHeld->frame == 50) {
        ShowTargetHit(ownTaskHeld->target);
    }
    if (ownTaskHeld->frame == 30) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocketExplosion)];
        newTask->x = ownTaskHeld->stepX;
        newTask->y = 0;
        newTask->z = ownTaskHeld->stepZ;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocketRing)];
        newTask->x = ownTaskHeld->stepX;
        newTask->y = 0xfed4;
        newTask->z = ownTaskHeld->stepZ;
        for (i = 0; i < 20; i++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocketFragment)];
            newTask->x = ownTaskHeld->stepX;
            newTask->z = ownTaskHeld->stepZ;
            newTask->y = 0;
            RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
            newTask->stepD = rand() % 7;
        }
        FadeStageBrightness(0x1000, 10);
        stageColourRed = 32;
        stageColourGreen = 0;
        stageColourBlue = 0;
        PlayBattleSoundAtActor(374, ownTaskHeld->target, 64);
    }
    ownTaskHeld->frame++;
    if (ownTaskHeld->frame == 60) {
        FadeStageBrightness(0, 10);
        ownTaskHeld->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws a puff of smoke at the muzzle or behind the rocket.
 * HOW: Picks one of four sprites and its size by the kind of the puff. Only the first kind
 *      moves. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052AB59 ff7 DrawRocketSmokePuff */
void DrawRocketSmokePuff(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), rocketPuffSizes[task->stepD], 0);
    rocketPuffFrame = task->frame;
    rocketPuffAnimation = GetSecondOfSet(rocketPuffSprites[task->stepD], rocketSet);
    rocketPuffTexture = GetSpriteOfSet(rocketPuffSprites[task->stepD], rocketSet);
    rocketPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rocketPuffAnimation, battleOrderingTable + 112, 12, rocketPacketPointer);
    if (!battlePaused) {
        if (task->stepD < 1) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
        }
        if (rocketPuffAnimation) {
            task->frame++;
            if (task->frame == rocketPuffAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves the point that leaves smoke beside the rocket launcher.
 * HOW: Leaves a puff of the second kind on every frame, with half of its own speed, which that
 *      kind does not use. The point is pulled down by 40 a frame and ends after ten frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052AC9D ff7 RunRocketSideSmoke */
void RunRocketSideSmoke(void)
{
    MovingEffectTask *newPuff;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        ownTask->x += ownTask->stepX;
        ownTask->y += ownTask->stepY;
        ownTask->z += ownTask->stepZ;
        ownTask->stepY += 40;
        newPuff = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRocketSmokePuff)];
        newPuff->x = ownTask->x;
        newPuff->y = ownTask->y;
        newPuff->z = ownTask->z;
        newPuff->stepX = ownTask->stepX >> 1;
        newPuff->stepY = ownTask->stepY >> 1;
        newPuff->stepZ = ownTask->stepZ >> 1;
        newPuff->stepD = 1;
        ownTask->frame++;
        if (ownTask->frame == 10) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flying rocket with its flame and leaves smoke behind it.
 * HOW: The rocket points along its way, which goes up by 300 a frame at first and is bent down
 *      by 30 a frame. Every frame leaves a puff of the fourth kind. Reaches the target after 20
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052ADC0 ff7 DrawRocket */
void DrawRocket(void)
{
    int spare[2];
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    EffectTask *thisPuff;
    int thisUnused[2];
    MovingEffectTask *ownTaskHeld;
    int unused;
    int thisWayMatrix[8];
    int screenMatrix[9];

    ownTaskHeld = (MovingEffectTask *)&effectTasks[currentEffectTask];
    rocketBodyModel = GetDrawingOfSet(0, rocketSet);
    rocketFlameAnimation = GetSecondOfSet(6, rocketSet);
    rocketFlameTexture = GetSpriteOfSet(6, rocketSet);
    BuildDirectionMatrix((PsxMatrix *)((int)ownTaskHeld + 12), (PsxMatrix *)thisWayMatrix);
    PsxRotMatrix((EffectScratchVector *)rocketBodyAngles, (PsxTurnMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)thisWayMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)rocketBodyScale);
    *(int *)((char *)shift + 2) = ownTaskHeld->x;
    *(int *)((char *)shift + 6) = ownTaskHeld->y;
    *(int *)((char *)curShiftZ + 2) = ownTaskHeld->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    rocketPacketPointer = DrawEffectModel((ModelDrawRequest *)&rocketBodyModel, battleOrderingTable + 112, 12, rocketPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)ownTaskHeld + 4), 0x2000, 0);
    rocketFlameFrame = ownTaskHeld->frame % 3;
    rocketPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rocketFlameAnimation, battleOrderingTable + 112, 12, rocketPacketPointer);
    if (battlePaused) {
    } else {
        thisPuff = &effectTasks[StartEffectTask((int)DrawRocketSmokePuff)];
        thisPuff->x = ownTaskHeld->x;
        thisPuff->y = ownTaskHeld->y;
        thisPuff->z = ownTaskHeld->z;
        thisPuff->pictureIndex = 3;
        ownTaskHeld->x += ownTaskHeld->stepX;
        ownTaskHeld->y += ownTaskHeld->stepY;
        ownTaskHeld->z += ownTaskHeld->stepZ;
        ownTaskHeld->stepY += 30;
        ownTaskHeld->frame++;
        if (ownTaskHeld->frame == 20) {
            ownTaskHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burning fragment thrown out by the rocket explosion.
 * HOW: The fragment turns on the screen while it flies, is pulled down by 20 a frame and
 *      bounces off the ground at its full speed. In the last eight of its 30 frames it fades
 *      and takes the sprite that blends. The matrix is set up by hand: its turn is cleared to
 *      twice the size on the diagonal.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052B00D ff7 DrawRocketFragment */
void DrawRocketFragment(void)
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
    rocketFragmentFrame = oneTask->stepD;
    if (curBrightness == 8) {
        rocketFragmentAnimation = GetSecondOfSet(11, rocketSet);
        rocketFragmentTexture = GetSpriteOfSet(11, rocketSet);
    } else {
        rocketFragmentAnimation = GetSecondOfSet(12, rocketSet);
        rocketFragmentTexture = GetSpriteOfSet(12, rocketSet);
    }
    rocketFragmentBlue = curBrightness * 16;
    rocketFragmentGreen = rocketFragmentBlue;
    rocketFragmentRed = rocketFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rocketFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Draws the ring of light of the rocket explosion.
 * HOW: The ring grows with the frames and fades by 256 a frame until it is gone after 15
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052B2A7 ff7 DrawRocketRing */
void DrawRocketRing(void)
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
    rocketRingModel = GetDrawingOfSet(5, rocketSet);
    PsxRotMatrix((EffectScratchVector *)rocketRingAngles, (PsxTurnMatrix *)turnMatrix);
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
    rocketRingFade = ownTask->frame * 256;
    rocketPacketPointer = DrawEffectModel((ModelDrawRequest *)&rocketRingModel, battleOrderingTable + 112, 12, rocketPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of the rocket explosion with its fire, light and flash, and
 *      shakes the camera.
 * HOW: Three models are drawn one in the other. They turn, grow and fade after frame 22. Up to
 *      that frame four puffs of black smoke rise on a circle that gets wider. The point the
 *      camera looks at goes up and down by 8. The shape of the dome is worked out anew on each
 *      frame. Ends after 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052B3D8 ff7 DrawRocketExplosion */
void DrawRocketExplosion(void)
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
    rocketDomeFlags = 0;
    rocketDomeFade = rocketDomeLight * 16;
    rocketDomeModel = GetDrawingOfSet(2, rocketSet);
    rocketPacketPointer = DrawEffectModel((ModelDrawRequest *)&rocketDomeModel, battleOrderingTable + 112, 12, rocketPacketPointer);
    rocketDomeFlags = 40;
    rocketDomeModel = GetDrawingOfSet(3, rocketSet);
    rocketPacketPointer = DrawEffectModel((ModelDrawRequest *)&rocketDomeModel, battleOrderingTable + 112, 12, rocketPacketPointer);
    rocketDomeFlags = 168;
    rocketDomeModel = GetDrawingOfSet(4, rocketSet);
    rocketDomeFade = 0x1000 - rocketDomeLight * 512;
    rocketPacketPointer = DrawEffectModel((ModelDrawRequest *)&rocketDomeModel, battleOrderingTable + 112, 12, rocketPacketPointer);
    if (battlePaused) {
    } else {
        rocketDomeStep = task->frame + 1;
        firstDome = GetDrawingOfSet(2, rocketSet);
        secondDomeRef = GetDrawingOfSet(1, rocketSet);
        if (firstDome && secondDomeRef) {
            ForEachVertexPair((int)BlendRocketDomeVertex, (DrawnPolygonSet *)secondDomeRef->contents, (DrawnPolygonSet *)firstDome->contents);
        }
        if (task->frame < 22) {
            smokeRadius = task->frame * 80;
            for (index = 0; index < 4; index++) {
                angle = rand() % 0x1000;
                puffHeld = &drawTasks[StartDrawTask((int)DrawRocketBlackSmoke)];
                puffHeld->framesLeft = task->x + (PsxCos(angle) * smokeRadius >> 12);
                puffHeld->valueA = task->z + (PsxSin(angle) * smokeRadius >> 12);
                puffHeld->actor = 0xff6a;
                puffHeld->pictureIndex = 2;
            }
        }
        cameraTargetY += task->frame % 2 * 16 - 8;
        if (task->frame > 22) {
            rocketDomeLight--;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke at the edge of the rocket explosion.
 * HOW: The puff gets darker by four on every frame. The task ends after the last frame of the
 *      sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0052B783 ff7 DrawRocketBlackSmoke */
void DrawRocketBlackSmoke(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    rocketBlackSmokeAnimation = GetSecondOfSet(9, rocketSet);
    rocketBlackSmokeTexture = GetSpriteOfSet(9, rocketSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    rocketBlackSmokeFrame = task->frame;
    rocketBlackSmokeBlue = 64 - task->frame * 4;
    rocketBlackSmokeGreen = rocketBlackSmokeBlue;
    rocketBlackSmokeRed = rocketBlackSmokeGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rocketBlackSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && rocketBlackSmokeAnimation) {
        task->frame++;
        if (task->frame >= rocketBlackSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
