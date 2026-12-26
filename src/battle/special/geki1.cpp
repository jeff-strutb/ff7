#include "game.h"

/* WHAT IT DOES: Loads the drawings of the ground shock: one model and 4 sprites from the folder
 *      SPECIAL/GEKI1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0053B220 ff7 LoadGroundShockDrawings */
void LoadGroundShockDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !groundShockDrawings) {
        fileCount = 5;
        files = groundShockFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/GEKI1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&groundShockDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the ground shock, an attack of an enemy: a shock runs along the ground
 *      from the attacker to the target and bursts under it.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053B2B0 ff7 PlayGroundShock */
void PlayGroundShock(int targetMask, int attacker)
{
    LoadGroundShockDrawings();
    StartGroundShock(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and the sound of the ground shock.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053B2CA ff7 StartGroundShock */
void StartGroundShock(int targetMask, int attacker)
{
    ForEachTarget(targetMask, attacker, 4, (int)StartGroundShockOnTarget);
    RunSoundCommand(40, 64, 371, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts the task of the ground shock for one target.
 * HOW: The task keeps the middle of the target where other tasks hold their movement. The place
 *      of the attacker goes to a global that all targets share.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053B303 ff7 StartGroundShockOnTarget */
void StartGroundShockOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunGroundShock)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)&groundShockStartX);
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the ground shock on one target frame by frame.
 * HOW: Frame 0 starts the shock that runs along the ground, with a tenth of the way as its
 *      step. In frames 7 to 13 two explosions a frame show at the target and the camera jumps
 *      up and down. Frame 10 throws up eight fragments with a sound. Frame 12 tells the battle
 *      of the hit; the task ends at 35.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053B377 ff7 RunGroundShock */
void RunGroundShock(void)
{
    int ownUnused[13];
    MovingEffectTask *newTask;
    int spare;
    s16 count;
    s16 angle;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunGroundShockWave)];
            newTask->x = groundShockStartX;
            newTask->y = 0;
            newTask->z = groundShockStartZ;
            newTask->stepX = (oneTask->stepX - groundShockStartX) / 10;
            newTask->stepZ = (oneTask->stepZ - groundShockStartZ) / 10;
            newTask->stepY = 0;
        }
        if (oneTask->frame == 10) {
            for (count = 0; count < 8; count++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundShockFragment)];
                newTask->x = oneTask->stepX + rand() % 400 + (-200);
                newTask->z = oneTask->stepZ + rand() % 400 + (-200);
                newTask->y = 0;
                angle = rand() % 0x1000;
                newTask->stepX = PsxCos(angle) * 100 >> 12;
                newTask->stepZ = PsxSin(angle) * 100 >> 12;
                newTask->stepY = -rand() % 200 - 100;
                newTask->stepC = rand() % 20;
            }
            RunSoundCommand(41, 64, 20, 0, 0, 0, 0, 0, 0);
        }
        if (oneTask->frame > 6 && oneTask->frame < 14) {
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGroundShockExplosion)];
            newTask->x = oneTask->stepX + rand() % 0x4b0 + (-600);
            newTask->y = oneTask->stepY + rand() % 0x4b0 + (-600);
            newTask->z = oneTask->stepZ + rand() % 0x4b0 + (-600);
            newTask->stepC = 0;
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGroundShockExplosion)];
            newTask->x = oneTask->stepX + rand() % 0x640 + (-800);
            newTask->y = oneTask->stepY + rand() % 0x640 + (-800);
            newTask->z = oneTask->stepZ + rand() % 0x640 + (-800);
            newTask->stepC = 1;
            cameraTargetY += 32 - oneTask->frame % 2 * 64;
        }
        if (oneTask->frame == 12) {
            ShowTargetHit(oneTask->target);
        }
        oneTask->frame++;
        if (oneTask->frame == 35) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws an explosion of the ground shock at the target.
 * HOW: Picture 0 is one of its own, picture 1 uses the third of the battle's effect sheets.
 *      Runs as a draw task and ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0053B712 ff7 DrawGroundShockExplosion */
void DrawGroundShockExplosion(void)
{
    int pictures;
    int secondPicture;
    PictureEffectTask *theTask;

    theTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    pictures = 1;
    secondPicture = 2;
    PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), 0x2000, 0);
    groundShockExplosionAnimation = GetSecondOfSet(*(int *)((char *)&pictures + theTask->pictureIndex * 4), groundShockDrawings);
    if (theTask->pictureIndex != 1) {
        groundShockExplosionTexture = GetSpriteOfSet(*(int *)((char *)&pictures + theTask->pictureIndex * 4), groundShockDrawings);
    } else {
        groundShockExplosionTexture = GetBattleTexture(3, battleResources);
    }
    groundShockExplosionFrame = theTask->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundShockExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && groundShockExplosionAnimation) {
        theTask->frame++;
        if (theTask->frame >= groundShockExplosionAnimation->kind->frameCount) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment that the ground shock throws up.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture; the first four are smaller. Fades from
 *      frame 8 on and ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053B82A ff7 DrawGroundShockFragment */
void DrawGroundShockFragment(void)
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
    groundShockFragmentAnimation = GetSecondOfSet(3, groundShockDrawings);
    groundShockFragmentTexture = GetSpriteOfSet(3, groundShockDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    ownLevel = oneTask->frame < 7 ? 8 : 15 - oneTask->frame;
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
    groundShockFragmentFrame = oneTask->stepC;
    groundShockFragmentCode = ownLevel - 8 ? 46 : 44;
    groundShockFragmentBlue = ownLevel * 16;
    groundShockFragmentGreen = groundShockFragmentBlue;
    groundShockFragmentRed = groundShockFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundShockFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
        if (oneTask->frame == 15) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Runs the shock along the ground from the attacker to the target.
 * HOW: Leaves a flare, a fragment and a cloud of smoke behind at every step. Goes on for 12
 *      frames, so that it runs a little past the target.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053BABE ff7 RunGroundShockWave */
void RunGroundShockWave(void)
{
    MovingEffectTask *newTask;
    s16 direction;
    MovingEffectTask *wave;

    wave = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundShockFlare)];
        newTask->stepX = wave->x;
        newTask->stepZ = wave->z;
        newTask->stepY = 0;
        newTask->stepC = wave->frame;
        wave->x += wave->stepX;
        wave->z += wave->stepZ;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundShockFragment)];
        newTask->x = wave->x;
        newTask->z = wave->z;
        newTask->y = 0;
        direction = rand() % 0x1000;
        newTask->stepX = PsxCos(direction) * 100 >> 12;
        newTask->stepZ = PsxSin(direction) * 100 >> 12;
        newTask->stepY = -rand() % 200 - 100;
        newTask->stepC = rand() % 16 + 4;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundShockSmoke)];
        newTask->x = wave->x + rand() % 600 + (-300);
        newTask->z = wave->z + rand() % 600 + (-300);
        newTask->y = 0;
        wave->frame++;
        if (wave->frame == 12) {
            wave->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a cloud of smoke behind the shock.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053BCB4 ff7 DrawGroundShockSmoke */
void DrawGroundShockSmoke(void)
{
    int curUnused;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    groundShockSmokeAnimation = GetSecondOfSet(4, groundShockDrawings);
    groundShockSmokeTexture = GetSpriteOfSet(4, groundShockDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    groundShockSmokeFrame = task->frame;
    groundShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundShockSmokeAnimation, battleOrderingTable + 112, 12, groundShockPacketPointer);
    if (!battlePaused && groundShockSmokeAnimation) {
        task->frame++;
        if (task->frame >= groundShockSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flare on the ground where the shock has just been.
 * HOW: Turned along the way from the attacker. A flare is larger the later it starts. Fades by
 *      24 a frame and ends at 4.
 * Entry: none; reads the running effect task; stepX and stepZ hold the place, stepC the frame
 *        it started in.
 * Exit: nothing. */
/* @implements 0x0053BD87 ff7 DrawGroundShockFlare */
void DrawGroundShockFlare(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    s16 myDirection[2];
    s16 offsetZ;
    MovingEffectTask *task;
    int oneAimMatrix[8];
    int viewMatrix[9];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    groundShockFlareModel = GetDrawingOfSet(0, groundShockDrawings);
    myDirection[0] = task->stepX - groundShockStartX;
    myDirection[1] = 0;
    offsetZ = task->stepZ - groundShockStartZ;
    BuildDirectionMatrix((PsxMatrix *)myDirection, (PsxMatrix *)oneAimMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)groundShockFlareTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)oneAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    scaleZ = task->stepC * 384 + 0xe00;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->stepX;
    *(int *)((char *)shiftXY + 6) = 0;
    *(int *)((char *)shiftZBuffer + 2) = task->stepZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    groundShockFlareFade = 96 - task->frame * 24;
    groundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&groundShockFlareModel, battleOrderingTable + 112, 12, groundShockPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 4) {
            task->state = 0xffff;
        }
    }
}
