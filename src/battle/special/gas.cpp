#include "game.h"

/* WHAT IT DOES: Loads the drawings of the gas shell: 8 models and 5 sprites from the folder
 *      SPECIAL/GAS.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00524610 ff7 LoadGasShellDrawings */
void LoadGasShellDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !gasShellDrawings) {
        fileCount = 13;
        files = gasShellFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/GAS", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&gasShellDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the gas shell, an attack of an enemy: a shell is fired at the target and
 *      bursts there in a cloud.
 * HOW: Only passes the call on.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005246A0 ff7 PlayGasShell */
void PlayGasShell(int targetMask, int attacker)
{
    StartGasShell(targetMask, attacker);
}

/* WHAT IT DOES: Loads the drawings of the gas shell and starts it for every target.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005246B5 ff7 StartGasShell */
void StartGasShell(int targetMask, int attacker)
{
    LoadGasShellDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartGasShellOnTarget);
}

/* WHAT IT DOES: Starts the task of the gas shell for one target and plays the sound of the
 *      shot.
 * HOW: The task keeps the place where the shell leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x005246D6 ff7 StartGasShellOnTarget */
void StartGasShellOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunGasShell)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
    PlayBattleSoundAtActor(355, attacker, 0);
}

/* WHAT IT DOES: Runs the gas shell on one target frame by frame.
 * HOW: Frame 0 shows the shot at the attacker and starts the shell, which needs 8 frames to the
 *      target. Frame 8 throws up twelve fragments with a sound. Clouds burst at random places
 *      around the target in frames 12 to 18. Frame 15 tells the battle of the hit; the task
 *      ends at 45.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00524760 ff7 RunGasShell */
void RunGasShell(void)
{
    int ownUnused[13];
    MovingEffectTask *newTask;
    int spare;
    s16 count;
    int unused;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGasShellCloud)];
            newTask->x = oneTask->x;
            newTask->y = oneTask->y;
            newTask->z = oneTask->z;
            newTask->stepC = 2;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGasShell)];
            newTask->x = oneTask->x;
            newTask->y = oneTask->y;
            newTask->z = oneTask->z;
            newTask->stepX = (oneTask->stepX - oneTask->x) / 8;
            newTask->stepY = (oneTask->stepY - oneTask->y) / 8;
            newTask->stepZ = (oneTask->stepZ - oneTask->z) / 8;
        }
        if (oneTask->frame == 8) {
            for (count = 0; count < 12; count++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGasShellFragment)];
                newTask->x = oneTask->stepX + rand() % 400 + (-200);
                newTask->z = oneTask->stepZ + rand() % 400 + (-200);
                newTask->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
                newTask->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(250, oneTask->target, 0);
        }
        if (oneTask->frame > 11 && oneTask->frame < 19) {
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGasShellCloud)];
            newTask->x = oneTask->stepX + rand() % 0x4b0 + (-600);
            newTask->y = oneTask->stepY + rand() % 0x4b0 + (-600);
            newTask->z = oneTask->stepZ + rand() % 0x4b0 + (-600);
            newTask->stepC = 1;
        }
        if (oneTask->frame == 15) {
            ShowTargetHit(oneTask->target);
        }
        oneTask->frame++;
        if (oneTask->frame == 45) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a cloud of the gas shell.
 * HOW: Picture 0 is the burst of the shell, which uses the third of the battle's effect sheets,
 *      1 a cloud at the target, 2 the shot at the attacker, which is smaller. Runs as a draw
 *      task and ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00524A5E ff7 DrawGasShellCloud */
void DrawGasShellCloud(void)
{
    int pictures;
    int secondPicture;
    int thirdPicture;
    PictureEffectTask *oneTask;

    oneTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    pictures = 9;
    secondPicture = 10;
    thirdPicture = 11;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->pictureIndex - 2 ? 0x3000 : 0x2000, 0);
    gasShellCloudAnimation = GetSecondOfSet(*(int *)((char *)&pictures + oneTask->pictureIndex * 4), gasShellDrawings);
    if (oneTask->pictureIndex) {
        gasShellCloudTexture = GetSpriteOfSet(*(int *)((char *)&pictures + oneTask->pictureIndex * 4), gasShellDrawings);
    } else {
        gasShellCloudTexture = GetBattleTexture(3, battleResources);
    }
    gasShellCloudFrame = oneTask->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&gasShellCloudAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && gasShellCloudAnimation) {
        oneTask->frame++;
        if (oneTask->frame >= gasShellCloudAnimation->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment that the gas shell throws up.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture; the first four are smaller. Fades from
 *      frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00524B93 ff7 DrawGasShellFragment */
void DrawGasShellFragment(void)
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
    s16 index;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    gasShellFragmentAnimation = GetSecondOfSet(12, gasShellDrawings);
    gasShellFragmentTexture = GetSpriteOfSet(12, gasShellDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    ownLevel = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spinUsed = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleTail + 2), &projectionFlags);
    scaleTail[0] = oneTask->stepC < 4 ? 0x1400 : 0x2000;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    gasShellFragmentFrame = oneTask->stepC;
    gasShellFragmentCode = ownLevel - 8 ? 46 : 44;
    gasShellFragmentBlue = ownLevel * 16;
    gasShellFragmentGreen = gasShellFragmentBlue;
    gasShellFragmentRed = gasShellFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&gasShellFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
        oneTask->valueC += 512;
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the shell on its way to the target.
 * HOW: The model lies along its flight; eight models follow each other, one a frame, with a
 *      light over them. After 8 frames the shell ends in a burst at a random place near the
 *      target..
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00524E27 ff7 DrawGasShell */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawGasShell(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    PictureEffectTask *burst;
    int models;
    int modelB;
    int ownThirdModel;
    int fourthModel;
    int curFifthModel;
    int sixthModel;
    int curSeventhModel;
    int eighthModel;
    int spare[2];
    MovingEffectTask *shell;
    int thisAimMatrix[8];
    int curViewMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int oneClearedValue;

    shell = (MovingEffectTask *)&effectTasks[currentEffectTask];
    scale = 0x800;
    scaleY = 0x1200;
    curScaleZ = 0x800;
    memset(&oneClearedValue, 0, 4);
    gasShellLightAnimation = GetSecondOfSet(8, gasShellDrawings);
    gasShellLightTexture = GetSpriteOfSet(8, gasShellDrawings);
    models = 0;
    modelB = 1;
    ownThirdModel = 2;
    fourthModel = 3;
    curFifthModel = 4;
    sixthModel = 5;
    curSeventhModel = 6;
    eighthModel = 7;
    BuildDirectionMatrix((PsxMatrix *)((int)shell + 12), (PsxMatrix *)thisAimMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)gasShellTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)thisAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shiftXY + 2) = shell->x;
    *(int *)((char *)shiftXY + 6) = shell->y;
    *(int *)((char *)shiftZBuffer + 2) = shell->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    gasShellModel = GetDrawingOfSet(*(int *)((char *)&models + (shell->frame % 8) * 4), gasShellDrawings);
    gasShellPacketPointer = DrawEffectModel((ModelDrawRequest *)&gasShellModel, battleOrderingTable + 112, 12, gasShellPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)shell + 4), 0x1000, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&gasShellLightAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        shell->x += shell->stepX;
        shell->y += shell->stepY;
        shell->z += shell->stepZ;
        shell->frame++;
        if (shell->frame == 8) {
            burst = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawGasShellCloud)];
            burst->x = shell->x + rand() % 800 + (-400);
            burst->y = shell->y + rand() % 800 + (-400);
            burst->z = shell->z + rand() % 800 + (-400);
            burst->pictureIndex = 0;
            shell->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
