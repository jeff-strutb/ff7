#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that fires missiles one after
 *      the other.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the eight files of the folder SPECIAL/RENMISA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the missiles is loaded. */
/* @implements 0x0051B1C0 ff7 LoadMissileVolleyEffect */
void LoadMissileVolleyEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !missileVolleySet) {
        myDrawingCount = 8;
        drawings = missileVolleyFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/RENMISA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&missileVolleySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that fires missiles one after the other.
 * HOW: Loads the files, sets the packet pointer to the start of the packet buffer and the dome
 *      of the explosion to full brightness, then starts the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051B250 ff7 StartMissileVolleyEffect */
void StartMissileVolleyEffect(int targets, int attacker)
{
    LoadMissileVolleyEffect();
    missileVolleyPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    missileVolleyDomeLight = 16;
    StartMissileVolleyOnTargets(targets, attacker);
}

/* WHAT IT DOES: Fires the missiles at every target.
 * HOW: Starts the attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051B27D ff7 StartMissileVolleyOnTargets */
void StartMissileVolleyOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartMissileVolleyOnTarget);
}

/* WHAT IT DOES: Starts the missiles for one target.
 * HOW: Notes the point on the attacker where they come out, the middle of the target and both
 *      actors.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051B299 ff7 StartMissileVolleyOnTarget */
void StartMissileVolleyOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunMissileVolley)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
    newTask->otherActor = attacker;
}

/* WHAT IT DOES: Directs the two missiles and the explosion.
 * HOW: Frames 0 and 5 launch one missile each, the second 150 higher, with the sound of the
 *      launch. Frame 20 starts the dome, the ring, twenty fragments and the sound of the
 *      explosion, frame 50 shows the hit. Ends on frame 60; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051B31A ff7 RunMissileVolley */
void RunMissileVolley(void)
{
    int ownUnused[11];
    MovingEffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed[2];
    MovingEffectTask *ownTask;
    int unused[4];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownTask->frame <= 5 && !(ownTask->frame % 5)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawVolleyMissile)];
            newTask->x = ownTask->x;
            newTask->y = ownTask->y - ownTask->frame * 30;
            newTask->z = ownTask->z;
            newTask->valueC = PsxArcTan(ownTask->stepX - ownTask->x, ownTask->stepZ - ownTask->z);
            newTask->stepX = (ownTask->stepX - ownTask->x) / 15;
            newTask->stepY = (ownTask->stepY - ownTask->y) / 15;
            newTask->stepZ = (ownTask->stepZ - ownTask->z) / 15;
            newTask->stepD = 50;
            PlayBattleSoundAtActor(130, ownTask->otherActor, 64);
        }
        if (ownTask->frame == 50) {
            ShowTargetHit(ownTask->target);
        }
        if (ownTask->frame == 20) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMissileVolleyExplosion)];
            newTask->x = ownTask->stepX;
            newTask->y = 0;
            newTask->z = ownTask->stepZ;
            newTask->valueD = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMissileVolleyRing)];
            newTask->x = ownTask->stepX;
            newTask->y = 0xfed4;
            newTask->z = ownTask->stepZ;
            for (i = 0; i < 20; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMissileVolleyFragment)];
                newTask->x = ownTask->stepX;
                newTask->z = ownTask->stepZ;
                newTask->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
                newTask->valueD = rand() % 7;
            }
            PlayBattleSoundAtActor(374, ownTask->target, 64);
        }
        ownTask->frame++;
        if (ownTask->frame == 60) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burning fragment thrown out by the explosion of the missiles.
 * HOW: The fragment turns on the screen while it flies, is pulled down by 20 a frame and
 *      bounces off the ground at its full speed. In the last eight of its 30 frames it fades
 *      and is drawn with a blending packet. The matrix is set up by hand: its turn is cleared
 *      to twice the size on the diagonal.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051B5ED ff7 DrawMissileVolleyFragment */
void DrawMissileVolleyFragment(void)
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
    missileVolleyFragmentAnimation = GetSecondOfSet(6, missileVolleySet);
    missileVolleyFragmentTexture = GetSpriteOfSet(6, missileVolleySet);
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
    missileVolleyFragmentFrame = oneTask->valueD;
    missileVolleyFragmentPacketCode = curBrightness - 8 ? 46 : 44;
    missileVolleyFragmentBlue = curBrightness * 16;
    missileVolleyFragmentGreen = missileVolleyFragmentBlue;
    missileVolleyFragmentRed = missileVolleyFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&missileVolleyFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Draws the ring of light of the missiles' explosion.
 * HOW: The ring grows with the frames and fades by 256 a frame until it is gone after 15
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051B867 ff7 DrawMissileVolleyRing */
void DrawMissileVolleyRing(void)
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
    missileVolleyRingModel = GetDrawingOfSet(1, missileVolleySet);
    PsxRotMatrix((EffectScratchVector *)missileVolleyRingAngles, (PsxTurnMatrix *)turnMatrix);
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
    missileVolleyRingFade = ownTask->frame * 256;
    missileVolleyPacketPointer = DrawEffectModel((ModelDrawRequest *)&missileVolleyRingModel, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of the missiles' explosion with its light, and shakes the
 *      camera.
 * HOW: Draws the dome with a light in it, then the dome once more, smaller and turning the
 *      other way. All grow, and fade after frame 14. For the first 22 frames six puffs of smoke
 *      a frame rise on a circle that gets wider. The point the camera looks at goes up and down
 *      by 8. Ends after 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051B98A ff7 DrawMissileVolleyExplosion */
void DrawMissileVolleyExplosion(void)
{
    int ownUnused;
    s16 turnAngles[2];
    s16 curAngleZ;
    int unusedHeld[3];
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    PictureEffectTask *puffHeld;
    s16 index;
    int curUnused[2];
    EffectTask *task;
    s16 smokeRadius;
    int viewMatrix[8];
    s16 angle;
    int unused[3];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    turnAngles[1] = task->frame * 64;
    curAngleZ = 0;
    turnAngles[0] = curAngleZ;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 300 + 0x1000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    missileVolleyDomeFlags = 40;
    missileVolleyDomeFade = missileVolleyDomeLight * 8;
    missileVolleyDomeModel = GetDrawingOfSet(2, missileVolleySet);
    missileVolleyPacketPointer = DrawEffectModel((ModelDrawRequest *)&missileVolleyDomeModel, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    missileVolleyDomeFlags = 168;
    missileVolleyDomeModel = GetDrawingOfSet(3, missileVolleySet);
    missileVolleyDomeFade = 0x1000 - missileVolleyDomeLight * 512;
    missileVolleyPacketPointer = DrawEffectModel((ModelDrawRequest *)&missileVolleyDomeModel, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    turnAngles[1] = -task->frame * 64;
    curAngleZ = 0;
    turnAngles[0] = curAngleZ;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 280 + 0x800;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    missileVolleyDomeFlags = 40;
    missileVolleyDomeFade = missileVolleyDomeLight * 8;
    missileVolleyDomeModel = GetDrawingOfSet(2, missileVolleySet);
    missileVolleyPacketPointer = DrawEffectModel((ModelDrawRequest *)&missileVolleyDomeModel, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 22) {
            smokeRadius = task->frame * 80;
            for (index = 0; index < 6; index++) {
                angle = rand() % 0x1000;
                puffHeld = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawMissileVolleySmoke)];
                puffHeld->x = task->x + (PsxCos(angle) * smokeRadius >> 12);
                puffHeld->z = task->z + (PsxSin(angle) * smokeRadius >> 12);
                puffHeld->y = 0xff6a;
                puffHeld->valueC = 2;
            }
        }
        cameraTargetY += task->frame % 2 * 16 - 8;
        if (task->frame > 14) {
            missileVolleyDomeLight--;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke at the edge of the missiles' explosion.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0051BD78 ff7 DrawMissileVolleySmoke */
void DrawMissileVolleySmoke(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    missileVolleySmokeAnimation = GetSecondOfSet(7, missileVolleySet);
    missileVolleySmokeTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2800, 0);
    missileVolleySmokeFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&missileVolleySmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && missileVolleySmokeAnimation) {
        task->frame++;
        if (task->frame >= missileVolleySmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flying missile with its flame, its tail of smoke and its sparks.
 * HOW: For six frames the missile goes at a quarter of its speed and is lifted, by 50 at first
 *      and 5 less on each frame; after that it flies at full speed. The flame stands 100 behind
 *      it. Once it is fast, twelve pictures of the smoke stand behind the flame, each two
 *      showing the same frame, with a distance that changes between 80 and 160 on every frame.
 *      Ten orange dots are drawn at random places around the flame, but not while the battle is
 *      paused; all of them use the same packet memory. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051BE49 ff7 DrawVolleyMissile */
void DrawVolleyMissile(void)
{
    int curDepthFlag;
    s16 turnAngles[2];
    s16 angleZ;
    s16 flame[2];
    s16 flameDepth;
    PsxPacket *dot;
    int depthHeld;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    int spare;
    s16 iNow;
    int depthPart;
    s16 tailStepX;
    s16 tailStepZ;
    MovingEffectTask *taskNow;
    int unusedNow;
    int screenMatrix[9];
    s16 curPlace[2];
    s16 placeZHeld;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    volleyMissileModel = GetDrawingOfSet(0, missileVolleySet);
    volleyFlameAnimation = GetSecondOfSet(4, missileVolleySet);
    volleyFlameTexture = GetSpriteOfSet(4, missileVolleySet);
    volleyTailAnimation = GetSecondOfSet(5, missileVolleySet);
    volleyTailTexture = GetSpriteOfSet(5, missileVolleySet);
    turnAngles[0] = 0xfc00;
    turnAngles[1] = 0xfc00;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    PsxRotMatrixY(taskNow->valueC, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)volleyMissileScale);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)shiftZRoom + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    missileVolleyPacketPointer = DrawEffectModel((ModelDrawRequest *)&volleyMissileModel, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    turnAngles[1] = taskNow->valueC;
    angleZ = 0;
    turnAngles[0] = angleZ;
    flame[1] = 0;
    flame[0] = flame[1];
    flameDepth = 0xff9c;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)shiftZRoom + 2) = taskNow->z;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    PsxRotTransSV((EffectScratchVector *)flame, (EffectScratchVector *)flame, &curDepthFlag);
    PlaceScaledBillboard((EffectScratchVector *)flame, 0x2000, 0);
    volleyFlameFrame = taskNow->frame % volleyFlameAnimation->kind->frameCount;
    missileVolleyPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&volleyFlameAnimation, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
    if (taskNow->frame >= 6) {
        curPlace[0] = flame[0];
        curPlace[1] = flame[1];
        placeZHeld = flameDepth;
        tailStepX = -PsxSin(taskNow->valueC) * (taskNow->frame % 2 * 80 + 80) >> 12;
        tailStepZ = -PsxCos(taskNow->valueC) * (taskNow->frame % 2 * 80 + 80) >> 12;
        for (iNow = 0; iNow < 12; iNow++) {
            PlaceScaledBillboard((EffectScratchVector *)curPlace, 0x2000, 0);
            volleyTailFrame = iNow >> 1;
            missileVolleyPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&volleyTailAnimation, battleOrderingTable + 112, 12, missileVolleyPacketPointer);
            curPlace[0] += tailStepX;
            placeZHeld += tailStepZ;
        }
    }
    if (battlePaused) {
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        for (iNow = 0; iNow < 10; iNow++) {
            curPlace[0] = flame[0] + rand() % 400 + (-200);
            curPlace[1] = flame[1] + rand() % 400 + (-200);
            placeZHeld = flameDepth + rand() % 400 + (-200);
            dot = (PsxPacket *)missileVolleyPacketPointer;
            dot->tag = dot->tag & 0xffffff | 0x2000000;
            dot->code = 104;
            dot->code = 106;
            depthHeld = PsxTransformCorner0((ScratchCorners *)curPlace, (int)&depthPart, &curDepthFlag);
            if (depthHeld > 0) {
                dot->red = 128;
                dot->green = 64;
                dot->blue = 32;
                DrawPsxPrimitive(dot);
            }
        }
        if (taskNow->frame < 6) {
            taskNow->x += taskNow->stepX >> 2;
            taskNow->y += (taskNow->stepY >> 2) + taskNow->stepD;
            taskNow->z += taskNow->stepZ >> 2;
            taskNow->stepD -= 5;
        }
        if (taskNow->frame >= 6) {
            taskNow->x += taskNow->stepX;
            taskNow->y += taskNow->stepY - 10;
            taskNow->z += taskNow->stepZ;
        }
        taskNow->frame++;
        if (taskNow->frame == 20) {
            taskNow->state = 0xffff;
        }
    }
}
