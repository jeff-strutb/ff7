#include "game.h"

/* WHAT IT DOES: Loads the drawings of the single mortar: 5 models and 3 sprites from the folder
 *      SPECIAL/HAKUGEK2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00522A70 ff7 LoadSingleMortarDrawings */
void LoadSingleMortarDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !singleMortarDrawings) {
        fileCount = 8;
        files = singleMortarFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HAKUGEK2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&singleMortarDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the single mortar, an attack of an enemy: a gun fires and a shell bursts
 *      at the target.
 * HOW: Only passes the call on.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00522B00 ff7 PlaySingleMortar */
void PlaySingleMortar(int targetMask, int attacker)
{
    StartSingleMortar(targetMask, attacker);
}

/* WHAT IT DOES: Loads the drawings of the single mortar and starts it for every target.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00522B15 ff7 StartSingleMortar */
void StartSingleMortar(int targetMask, int attacker)
{
    LoadSingleMortarDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartSingleMortarOnTarget);
}

/* WHAT IT DOES: Starts the task of the single mortar for one target and plays the sound of the
 *      shot.
 * HOW: The task keeps the middle of the attacker, where other tasks hold their movement the
 *      middle of the target, and both actors.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x00522B36 ff7 StartSingleMortarOnTarget */
void StartSingleMortarOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunSingleMortar)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
    task->otherActor = attacker;
    PlayBattleSoundAtActor(20, attacker, 0);
}

/* WHAT IT DOES: Runs the single mortar on one target frame by frame.
 * HOW: Frame 0 shows the fire at the muzzle, a body part of the attacker. The shell itself is
 *      not seen. Frame 20 brings the burst at the target with 24 fragments, a blast and five
 *      rings over each other, the lowest the widest. Frame 35 tells the battle of the hit; the
 *      task ends at 45.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00522BC8 ff7 RunSingleMortar */
void RunSingleMortar(void)
{
    int ownUnused[13];
    MovingEffectTask *newTask;
    s16 index;
    int notUsed[2];
    s16 direction;
    MovingEffectTask *theTask;
    int unused;

    theTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!theTask->frame) {
            direction = PsxArcTan(theTask->stepX - theTask->x, theTask->stepZ - theTask->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSingleMortarMuzzle)];
            GetActorBonePosition(theTask->otherActor, battleActorStates[theTask->otherActor].attachPart8, (PointWork *)((int)newTask + 4));
            newTask->stepX = 0;
            newTask->stepY = direction + 0x400;
            newTask->stepZ = 0xfe00;
        }
        if (theTask->frame == 20) {
            for (index = 0; index < 24; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSingleMortarFragment)];
                newTask->x = theTask->stepX + rand() % 400 + (-200);
                newTask->z = theTask->stepZ + rand() % 400 + (-200);
                newTask->y = 0;
                RandomPointOnSphere(-300, 50, (PointWork *)((int)newTask + 12));
                newTask->stepC = rand() % 9;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSingleMortarBlast)];
            newTask->x = theTask->stepX;
            newTask->y = 0;
            newTask->z = theTask->stepZ;
            for (index = 0; index < 5; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSingleMortarRing)];
                newTask->x = theTask->stepX;
                newTask->y = theTask->stepY;
                newTask->z = theTask->stepZ;
                newTask->y = -(4 - index) * 80;
                newTask->valueD = singleMortarRingWidths[index];
                newTask->stepY = -(4 - index) * 10;
                newTask->valueC = rand() % 0x1000;
            }
            PlayBattleSoundAtActor(250, theTask->target, 0);
        }
        if (theTask->frame == 35) {
            ShowTargetHit(theTask->target);
        }
        theTask->frame++;
        if (theTask->frame == 45) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the fire at a muzzle.
 * HOW: The sprite is turned along the line of fire, tilted by an eighth of a turn and played
 *      frame by frame. Ends after its last frame.
 * Entry: none; reads the running effect task; the step values hold the angles.
 * Exit: nothing. */
/* @implements 0x00522EC7 ff7 DrawSingleMortarMuzzle */
void DrawSingleMortarMuzzle(void)
{
    int turnMatrix[8];
    s16 matrix[2];
    s16 theMatrixColumn;
    s16 scaleMiddle;
    int notUsed;
    s16 matrixTail[8];
    s16 row;
    int flags;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    singleMortarMuzzleAnimation = GetSecondOfSet(7, singleMortarDrawings);
    singleMortarMuzzleTexture = GetSpriteOfSet(7, singleMortarDrawings);
    for (row = 0; row < 3; row++) {
        *(s16 *)((char *)&theMatrixColumn + row * 6) = 0;
        *(s16 *)((char *)matrix + row * 6 + 2) = 0;
        *(s16 *)((char *)matrix + row * 6) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)matrixTail + 2), &flags);
    matrixTail[0] = 0x3000;
    scaleMiddle = matrixTail[0];
    matrix[0] = scaleMiddle;
    PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    singleMortarMuzzleFrame = oneTask->frame;
    singleMortarPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&singleMortarMuzzleAnimation, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    if (!battlePaused && singleMortarMuzzleAnimation) {
        oneTask->frame++;
        if (oneTask->frame >= singleMortarMuzzleAnimation->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment of a shell.
 * HOW: It faces the camera, spins by 512 a frame and falls, faster by 20 a frame. stepC picks
 *      one of nine pictures, three of each of three sprites; the first two sprites are the same
 *      one. Fades from frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052305E ff7 DrawSingleMortarFragment */
void DrawSingleMortarFragment(void)
{
    s16 theTurn[2];
    s16 spinUsed;
    int turnMatrix[8];
    s16 ownLevel;
    s16 thisMatrix;
    s16 myMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 scaleTail[8];
    int myDrawings;
    int pictureB;
    int thirdSprite;
    s16 row;
    int flags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myDrawings = 6;
    pictureB = 6;
    thirdSprite = 5;
    for (row = 0; row < 3; row++) {
        *(s16 *)((char *)&matrixRowC + row * 2) = 0;
        myMatrixRowA[row + 1] = 0;
        *(s16 *)((char *)&thisMatrix + row * 2) = 0;
    }
    ownLevel = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spinUsed = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleTail + 2), &flags);
    scaleTail[0] = 0x2000;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    singleMortarFragmentFrame = oneTask->stepC % 3;
    singleMortarFragmentAnimation = GetSecondOfSet(*(int *)((char *)&myDrawings + (oneTask->stepC / 3) * 4), singleMortarDrawings);
    singleMortarFragmentTexture = GetSpriteOfSet(*(int *)((char *)&myDrawings + (oneTask->stepC / 3) * 4), singleMortarDrawings);
    singleMortarFragmentBlue = ownLevel * 16;
    singleMortarFragmentGreen = singleMortarFragmentBlue;
    singleMortarFragmentRed = singleMortarFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&singleMortarFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->stepY += 20;
        oneTask->valueC += 512;
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring of the burst.
 * HOW: Gets wider by 512 a frame, turns, rises, the highest one the fastest, and fades. Ends at
 *      20.
 * Entry: none; reads the running effect task; valueD is the width, valueC the angle.
 * Exit: nothing. */
/* @implements 0x005232DD ff7 DrawSingleMortarRing */
void DrawSingleMortarRing(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int ringMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    singleMortarRingModel = GetDrawingOfSet(3, singleMortarDrawings);
    myTurnZ = 0;
    ownTurn[0] = myTurnZ;
    ownTurn[1] = task->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)ringMatrix);
    curScaleY = 0x1000;
    scaleZ = task->valueD;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    singleMortarRingFade = task->frame * 200;
    singleMortarPacketPointer = DrawEffectModel((ModelDrawRequest *)&singleMortarRingModel, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    if (battlePaused) {
    } else {
        task->valueD += 512;
        task->valueC += 128;
        task->y += task->stepY;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blast of a shell on the ground.
 * HOW: Four models that grow and turn: a cloud, a ring that grows faster, a cover over the
 *      cloud and the flash of the impact. Cloud and ring get darker by 6 a frame, the other two
 *      fade by a full fade level. Ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00523451 ff7 DrawSingleMortarBlast */
void DrawSingleMortarBlast(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    EffectTask *blast;
    int ownViewMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    blast = &effectTasks[currentEffectTask];
    angleZ = 0;
    theTurn[0] = angleZ;
    theTurn[1] = blast->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    curScaleZ = blast->frame * 240 + 0x600;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = blast->x;
    *(int *)((char *)matrixPlace + 6) = 0;
    *(int *)((char *)shiftZ + 2) = blast->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    singleMortarBlastModelFlags = 40;
    singleMortarBlastModel = GetDrawingOfSet(0, singleMortarDrawings);
    singleMortarBlastFade = 128 - blast->frame * 6;
    singleMortarPacketPointer = DrawEffectModel((ModelDrawRequest *)&singleMortarBlastModel, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    curScaleZ = blast->frame * 320 + 0x800;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = blast->x;
    *(int *)((char *)matrixPlace + 6) = 0;
    *(int *)((char *)shiftZ + 2) = blast->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    singleMortarBlastModelFlags = 40;
    singleMortarBlastModel = GetDrawingOfSet(2, singleMortarDrawings);
    singleMortarBlastFade = 128 - blast->frame * 6;
    singleMortarPacketPointer = DrawEffectModel((ModelDrawRequest *)&singleMortarBlastModel, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    curScaleZ = blast->frame * 240 + 0x600;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = blast->x;
    *(int *)((char *)matrixPlace + 6) = 0;
    *(int *)((char *)shiftZ + 2) = blast->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    singleMortarBlastModelFlags = 168;
    singleMortarBlastModel = GetDrawingOfSet(1, singleMortarDrawings);
    singleMortarBlastFade = blast->frame * 48 + 0xc00;
    singleMortarPacketPointer = DrawEffectModel((ModelDrawRequest *)&singleMortarBlastModel, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    singleMortarBlastModelFlags = 168;
    singleMortarBlastModel = GetDrawingOfSet(4, singleMortarDrawings);
    singleMortarBlastFade = blast->frame * 96;
    singleMortarPacketPointer = DrawEffectModel((ModelDrawRequest *)&singleMortarBlastModel, battleOrderingTable + 112, 12, singleMortarPacketPointer);
    if (battlePaused) {
    } else {
        blast->frame++;
        if (blast->frame == 20) {
            blast->state = 0xffff;
        }
    }
}
