#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Cosmo Memory, the last limit break of Red
 *      XIII.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 32 entries from the folder `limit3/c_m` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004C4B50 ff7 LoadCosmoMemoryDrawings */
void LoadCosmoMemoryDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !cosmoMemoryDrawings) {
        fileCount = 32;
        theFileList = cosmoMemoryFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/C_M", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&cosmoMemoryDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Cosmo Memory; it stands in the table of limit break effects.
 * HOW: Loads the drawings, sets the brightness, size and flash values to where they begin, and
 *      starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004C4BE0 ff7 StartCosmoMemoryAction */
int StartCosmoMemoryAction(int targets, int attacker)
{
    LoadCosmoMemoryDrawings();
    cosmoMemoryWaveLight = 8;
    cosmoMemoryStarsLight = 0;
    cosmoMemoryScreenRed = 240;
    cosmoMemoryScreenGreen = 240;
    cosmoMemoryScreenBlue = 240;
    cosmoMemoryLightsSize = 0x400;
    cosmoMemoryBallSize = 0x400;
    StartCosmoMemory(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Cosmo Memory.
 * HOW: Everything starts 1000 above a body part of the attacker. The direction from there to
 *      the middle of the targets is made into a matrix. The stage goes dark in sixteen frames,
 *      two sounds start and the effect takes over the camera. The drawings are asked for once
 *      more, which does nothing when they are there.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004C4C3B ff7 StartCosmoMemory */
void StartCosmoMemory(int targets, int attacker)
{
    s16 aim[2];
    s16 wayZ;
    EffectTask *part;

    cosmoMemoryTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&cosmoMemoryTargetX);
    part = &effectTasks[StartEffectTask((int)DirectCosmoMemoryTask)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart10, (PointWork *)((int)part + 4));
    part->y -= 1000;
    aim[0] = cosmoMemoryTargetX - part->x;
    aim[1] = 0;
    wayZ = cosmoMemoryTargetZ - part->z;
    BuildDirectionMatrix((PsxMatrix *)aim, (PsxMatrix *)cosmoMemoryDirectionMatrix);
    part->otherActor = attacker;
    LoadCosmoMemoryDrawings();
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
    RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)part + 4)), 296, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(41, GetSoundPan((EffectScratchVector *)((int)part + 4)), 426, 0, 0, 0, 0, 0, 0);
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Directs Cosmo Memory from the gathering of the light to the blast on the
 *      targets.
 * HOW: At frame 20 the layers of stars and the ball of light start, at 50 three rings of
 *      lights, at 135 the flash and at 140 the wave that runs to the targets. At frame 170 come
 *      the blast and the flash of the whole screen, and until 200 a ring every fifth frame. The
 *      hit is told at frame 230. At frame 250 the light and the camera are given back.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C4D8D ff7 DirectCosmoMemoryTask */
void DirectCosmoMemoryTask(void)
{
    int ownUnused[13];
    EffectTask *newTask;
    int notUsed;
    s16 i;
    int spare;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame == 20) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryStarsTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
        }
        if (current->frame == 20) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryBallTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
        }
        if (current->frame == 50) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryLightsTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
        }
        if (current->frame == 135) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryFlashTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
        }
        if (current->frame >= 170 && (current->frame < 200 && !(current->frame % 5))) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryRingTask)];
            newTask->x = cosmoMemoryTargetX;
            newTask->y = cosmoMemoryTargetY;
            newTask->z = cosmoMemoryTargetZ;
        }
        if (current->frame == 140) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryWaveTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)newTask + 4)), 386, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame == 170) {
            StartEffectTask((int)FlashCosmoMemoryScreenTask);
        }
        if (current->frame == 170) {
            newTask = &effectTasks[StartEffectTask((int)DrawCosmoMemoryBlastTask)];
            newTask->x = cosmoMemoryTargetX;
            newTask->y = cosmoMemoryTargetY;
            newTask->z = cosmoMemoryTargetZ;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)newTask + 4)), 525, 0, 0, 0, 0, 0, 0);
            RunSoundCommand(41, GetSoundPan((EffectScratchVector *)((int)newTask + 4)), 602, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame == 230) {
            for (i = 0; i < 10; i++) {
                if (cosmoMemoryTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        current->frame++;
        if (current->frame == 250) {
            FadeStageBrightness(0, 12);
            cinematicEffectActive = 0;
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Brightens the whole screen when the blast of Cosmo Memory comes.
 * HOW: Green and blue lose 10 a frame for 24 frames, red 4 a frame for 60, so the white light
 *      turns red before it is gone.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5151 ff7 FlashCosmoMemoryScreenTask */
void FlashCosmoMemoryScreenTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(cosmoMemoryScreenRed, cosmoMemoryScreenGreen, cosmoMemoryScreenBlue);
    if (battlePaused) {
    } else {
        if (task->frame < 24) {
            cosmoMemoryScreenGreen -= 10;
            cosmoMemoryScreenBlue -= 10;
        }
        cosmoMemoryScreenRed -= 4;
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash from which the wave of Cosmo Memory comes.
 * HOW: It lies across the direction to the targets, grows evenly and fades to black in thirty
 *      frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5200 ff7 DrawCosmoMemoryFlashTask */
void DrawCosmoMemoryFlashTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = &effectTasks[currentEffectTask];
    cosmoMemoryFlashModel = GetDrawingOfSet(4, cosmoMemoryDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryFlashAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)cosmoMemoryDirectionMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZNow = task->frame * 0x5dc;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryFlashFade = task->frame * 256;
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryFlashModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring that spreads from the middle of the targets.
 * HOW: It grows evenly and fades to black in thirty frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5346 ff7 DrawCosmoMemoryRingTask */
void DrawCosmoMemoryRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = &effectTasks[currentEffectTask];
    cosmoMemoryRingModel = GetDrawingOfSet(14, cosmoMemoryDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryRingAngles, (PsxMatrix *)turnMatrix);
    scaleZNow = task->frame * 0x7d0;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryRingFade = task->frame * 256;
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryRingModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave of light that runs from the ball to the targets.
 * HOW: A steady model is drawn together with one of eight others, which follow each other frame
 *      by frame. It gets narrower while its length stays. In the last eight of its thirty
 *      frames it fades to black.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5477 ff7 DrawCosmoMemoryWaveTask */
void DrawCosmoMemoryWaveTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    int unusedHere;
    int waveModelAUsed;
    int curWaveModelB;
    int waveModelCNow;
    int fourthModel;
    int fifthModel;
    int thisWaveModelF;
    int waveModelG;
    int eighthModel;
    EffectTask *current;
    int viewMatrixRoom[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = &effectTasks[currentEffectTask];
    waveModelAUsed = 6;
    curWaveModelB = 7;
    waveModelCNow = 8;
    fourthModel = 9;
    fifthModel = 10;
    thisWaveModelF = 11;
    waveModelG = 12;
    eighthModel = 13;
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryWaveAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)cosmoMemoryDirectionMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = 0x5000 - current->frame * 600;
    scaleX = scaleZ;
    curScaleY = 0x4000;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)moveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryWaveFade = 0x1000 - cosmoMemoryWaveLight * 256;
    cosmoMemoryWaveModel = GetDrawingOfSet(5, cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryWaveModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    cosmoMemoryWaveModel = GetDrawingOfSet(*(int *)((char *)&waveModelAUsed + (current->frame % 8) * 4), cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryWaveModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame >= 22) {
            cosmoMemoryWaveLight--;
        }
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blast on the targets and starts the rocks and the smoke round it.
 * HOW: A steady light is drawn together with one of eight models, which follow each other frame
 *      by frame. It gets wider while its height stays and fades to black. Each frame starts a
 *      rock, for the first 50 frames, and four puffs of smoke on its edge, which moves outward.
 *      The point the camera looks at jumps up and down by 64.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C566F ff7 DrawCosmoMemoryBlastTask */
void DrawCosmoMemoryBlastTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    ShownEffectTask *ownNewTask;
    s16 i;
    int myBlastModelA;
    int curBlastModelB;
    int curBlastModelC;
    int fourthModel;
    int curFifthModel;
    int sixthModel;
    int theBlastModelG;
    int eighthModel;
    EffectTask *current;
    int cameraMatrixHere[8];
    s16 thisReach;
    s16 angle;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = &effectTasks[currentEffectTask];
    myBlastModelA = 19;
    curBlastModelB = 20;
    curBlastModelC = 21;
    fourthModel = 22;
    curFifthModel = 23;
    sixthModel = 24;
    theBlastModelG = 25;
    eighthModel = 26;
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryBlastAngles, (PsxMatrix *)turnMatrix);
    scaleZ = current->frame * 400 + 0x1000;
    scaleX = scaleZ;
    curScaleY = 0x7f00;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)curMoveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)cameraMatrixHere);
    PsxSetRotMatrix((PsxTurnMatrix *)cameraMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrixHere);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryBlastFade = current->frame * 68;
    cosmoMemoryBlastModel = GetDrawingOfSet(27, cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryBlastModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    cosmoMemoryBlastModel = GetDrawingOfSet(*(int *)((char *)&myBlastModelA + (current->frame % 8) * 4), cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryBlastModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        thisReach = current->frame * 70 + 400;
        if (current->frame < 50) {
            ownNewTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawCosmoMemoryRockTask)];
            angle = rand() % 0x1000;
            ownNewTask->x = current->x + (PsxSin(angle) * thisReach >> 12);
            ownNewTask->z = current->z + (PsxCos(angle) * thisReach >> 12);
            ownNewTask->y = 0;
            ownNewTask->stepC = rand() % 4;
            ownNewTask->valueC = rand() % 0x1000;
        }
        for (i = 0; i < 4; i++) {
            ownNewTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawCosmoMemorySmokeTask)];
            angle = rand() % 0x1000;
            ownNewTask->x = current->x + (PsxSin(angle) * thisReach >> 12);
            ownNewTask->z = current->z + (PsxCos(angle) * thisReach >> 12);
            ownNewTask->y = 0;
        }
        cameraTargetY += 64 - current->frame % 2 * 128;
        current->frame++;
        if (current->frame == 60) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of smoke at the edge of the blast.
 * HOW: The picture faces the camera at a fixed size and runs until its animation is over. It
 *      runs in the list of draw tasks, not in that of the effect tasks.
 * Entry: none; reads the running task (currentDrawTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C59FA ff7 DrawCosmoMemorySmokeTask */
void DrawCosmoMemorySmokeTask(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    cosmoMemorySmokeAnimation = GetSecondOfSet(31, cosmoMemoryDrawings);
    cosmoMemorySmokeTexture = GetSpriteOfSet(31, cosmoMemoryDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    cosmoMemorySmokeFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cosmoMemorySmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && cosmoMemorySmokeAnimation) {
        task->frame++;
        if (task->frame >= cosmoMemorySmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a rock that the blast throws up.
 * HOW: There are four models; the first two are drawn at half size and the others at double
 *      size. It rises by 400 a frame, turns and is gone after ten frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5ACB ff7 DrawCosmoMemoryRockTask */
void DrawCosmoMemoryRockTask(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int thisMoveXY[2];
    int moveZ[2];
    int rock_model_a_used;
    int rockModelBUsed;
    int rockModelCValue;
    int fourthModel;
    ShownEffectTask *effect;
    int myViewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    rock_model_a_used = 15;
    rockModelBUsed = 16;
    rockModelCValue = 17;
    fourthModel = 18;
    scaleZNow = effect->stepC < 2 ? 0x800 : 0x2000;
    heightY = scaleZNow;
    widthX = heightY;
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = effect->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&widthX);
    *(int *)((char *)thisMoveXY + 2) = effect->x;
    *(int *)((char *)thisMoveXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)myViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myViewMatrix);
    cosmoMemoryRockModel = GetDrawingOfSet(*(int *)((char *)&rock_model_a_used + effect->stepC * 4), cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryRockModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        effect->y -= 400;
        effect->valueC += 256;
        effect->frame++;
        if (effect->frame == 10) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of light that gathers over the attacker, and starts the rays
 *      that fly into it.
 * HOW: Two models and a picture that flickers between two frames make up the ball. It grows by
 *      64 a frame for 120 frames and then shrinks by 256. From frame 20 to 109 a ray starts in
 *      each frame 4000 away in a random direction and reaches the ball in ten steps.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5C4E ff7 DrawCosmoMemoryBallTask */
void DrawCosmoMemoryBallTask(void)
{
    int clip_flags_local;
    s16 curStart[2];
    s16 awayZ;
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    MovingEffectTask *ownNewTask;
    s16 rotation[2];
    s16 angleZ;
    EffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = &effectTasks[currentEffectTask];
    cosmoMemoryGlowAnimation = GetSecondOfSet(30, cosmoMemoryDrawings);
    cosmoMemoryGlowTexture = GetSpriteOfSet(30, cosmoMemoryDrawings);
    scaleZNow = cosmoMemoryBallSize;
    heightY = scaleZNow;
    widthX = heightY;
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryBallAngles, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryBallModel = GetDrawingOfSet(1, cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryBallModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    cosmoMemoryBallModel = GetDrawingOfSet(2, cosmoMemoryDrawings);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryBallModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), cosmoMemoryBallSize, 0);
    cosmoMemoryGlowFrame = task->frame % 2;
    cosmoMemoryPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cosmoMemoryGlowAnimation, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame >= 20 && task->frame < 110) {
            ownNewTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCosmoMemoryRayTask)];
            curStart[0] = 0;
            curStart[1] = 0;
            awayZ = 0xfa0;
            rotation[0] = rand() % 0x1000;
            rotation[1] = rand() % 0x1000;
            angleZ = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)rotation, (PsxMatrix *)turnMatrix);
            *(int *)((char *)curMoveZ + 2) = 0;
            *(int *)((char *)shiftXY + 6) = *(int *)((char *)curMoveZ + 2);
            *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
            PsxRotTransSV((EffectScratchVector *)curStart, (EffectScratchVector *)curStart, &clip_flags_local);
            ownNewTask->x = task->x + curStart[0];
            ownNewTask->y = task->y + curStart[1];
            ownNewTask->z = task->z + awayZ;
            ownNewTask->stepX = -curStart[0] / 10;
            ownNewTask->stepY = -curStart[1] / 10;
            ownNewTask->stepZ = -awayZ / 10;
        }
        if (task->frame < 120) {
            cosmoMemoryBallSize += 64;
        } else {
            cosmoMemoryBallSize -= 256;
        }
        task->frame++;
        if (task->frame == 150) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ray of light that flies into the ball.
 * HOW: The model points along its way. After nine frames it starts a spark in its place and
 *      ends.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C5FA6 ff7 DrawCosmoMemoryRayTask */
void DrawCosmoMemoryRayTask(void)
{
    int ownUnused;
    int otherMatrix[4];
    int theOtherMoveXY[2];
    int otherMoveZ[2];
    OverlayTask *part;
    MovingEffectTask *current;
    int modelMatrix[8];
    int screenMatrix[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    cosmoMemoryRayModel = GetDrawingOfSet(3, cosmoMemoryDrawings);
    BuildDirectionMatrix((PsxMatrix *)((int)current + 12), (PsxMatrix *)modelMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)cosmoMemoryRayAngles, (PsxMatrix *)otherMatrix);
    PsxMulMatrix0((PsxMatrix *)modelMatrix, (PsxMatrix *)otherMatrix, (PsxTurnMatrix *)otherMatrix);
    PsxScaleMatrix((PsxMatrix *)otherMatrix, (ScaleWork *)cosmoMemoryRayScale);
    *(int *)((char *)theOtherMoveXY + 2) = current->x;
    *(int *)((char *)theOtherMoveXY + 6) = current->y;
    *(int *)((char *)otherMoveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)otherMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryRayModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->frame++;
        if (current->frame == 9) {
            part = &drawTasks[StartDrawTask((int)DrawCosmoMemorySparkTask)];
            part->framesLeft = current->x;
            part->actor = current->y;
            part->valueA = current->z;
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a spark where a ray reached the ball.
 * HOW: Two frames of a picture from the shared effect sheet are shown, darker each frame, for
 *      eight frames.
 * Entry: none; reads the running task (currentDrawTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C6159 ff7 DrawCosmoMemorySparkTask */
void DrawCosmoMemorySparkTask(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    cosmoMemorySparkAnimation = GetSecondOfSet(29, cosmoMemoryDrawings);
    cosmoMemorySparkTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    cosmoMemorySparkFrame = task->frame ? 1 : 0;
    cosmoMemorySparkBlue = 128 - task->frame * 16;
    cosmoMemorySparkGreen = cosmoMemorySparkBlue;
    cosmoMemorySparkRed = cosmoMemorySparkGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cosmoMemorySparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the three rings of lights that turn round the ball.
 * HOW: Each ring has sixteen lights. The rings stand a third of a turn apart and tilt while
 *      they turn. They widen for 40 frames and then close.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C624C ff7 DrawCosmoMemoryLightsTask */
void DrawCosmoMemoryLightsTask(void)
{
    int theClipFlags;
    s16 turns[2];
    s16 angleZ;
    s16 place[2];
    s16 lightZNow;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    s16 iHeld;
    s16 curRing;
    s16 shift;
    EffectTask *current;
    int unused[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = &effectTasks[currentEffectTask];
    cosmoMemoryLightAnimation = GetSecondOfSet(28, cosmoMemoryDrawings);
    cosmoMemoryLightTexture = GetSpriteOfSet(28, cosmoMemoryDrawings);
    scaleZ = cosmoMemoryLightsSize;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    shift = current->frame * 128;
    for (curRing = 0; curRing < 3; curRing++) {
        for (iHeld = 0; iHeld < 16; iHeld++) {
            place[0] = PsxCos(iHeld * 256 + shift) * 600 >> 12;
            place[1] = PsxSin(iHeld * 256 + shift) * 600 >> 12;
            lightZNow = 0;
            turns[0] = current->frame * 64;
            turns[1] = curRing * 0x555;
            angleZ = 0;
            PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrixNow);
            PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
            *(int *)((char *)placeXY + 2) = current->x;
            *(int *)((char *)placeXY + 6) = current->y;
            *(int *)((char *)placeZ + 2) = current->z;
            PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
            PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
            PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)place, &theClipFlags);
            PlaceScaledBillboard((EffectScratchVector *)place, 0x1000, 0);
            cosmoMemoryPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cosmoMemoryLightAnimation, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (current->frame < 40) {
            cosmoMemoryLightsSize += 128;
        } else {
            cosmoMemoryLightsSize -= 72;
        }
        current->frame++;
        if (current->frame == 120) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the three layers of stars that turn round the ball at the start of Cosmo
 *      Memory.
 * HOW: The layers stand 800 apart in front of each other, each turns faster than the one
 *      before, and the outer two are smaller. All shrink and move together over 120 frames. The
 *      stars come out of black in the first sixteen.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C647A ff7 DrawCosmoMemoryStarsTask */
void DrawCosmoMemoryStarsTask(void)
{
    int theClipFlags;
    s16 turns[2];
    s16 angleZ;
    s16 place[2];
    s16 layerPlaceZNow;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    int oneNotUsed;
    s16 iNow;
    int spare[2];
    EffectTask *current;
    int otherMatrixNow[8];
    int viewMatrixRoom[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = &effectTasks[currentEffectTask];
    cosmoMemoryStarsModel = GetDrawingOfSet(0, cosmoMemoryDrawings);
    cosmoMemoryStarsAnimation = GetSecondOfSet(28, cosmoMemoryDrawings);
    cosmoMemoryStarsTexture = GetSpriteOfSet(28, cosmoMemoryDrawings);
    PsxSetFarColour(0, 0, 0);
    cosmoMemoryStarsFade = 0x1000 - cosmoMemoryStarsLight * 256;
    for (iNow = 0; iNow < 3; iNow++) {
        scaleZ = 0x1000 - current->frame * 40;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        place[0] = 0;
        place[1] = 0;
        layerPlaceZNow = (iNow - 1) * 800;
        angleZ = 0;
        turns[1] = current->frame * 16 + 0x400;
        turns[0] = current->frame * 16;
        PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrixNow);
        PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
        *(int *)((char *)placeXY + 2) = current->x;
        *(int *)((char *)placeXY + 6) = current->y;
        *(int *)((char *)placeZ + 2) = current->z;
        PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
        PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
        PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)place, &theClipFlags);
        cosmoMemoryLayerSpin = current->frame * ((iNow + 1) * 16 + 32);
        PsxRotMatrix((EffectScratchVector *)cosmoMemoryLayerAngles, (PsxTurnMatrix *)otherMatrixNow);
        angleZ = 0;
        turns[1] = current->frame * 16 + 0x400;
        turns[0] = current->frame * 16;
        PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrixNow);
        PsxMulMatrix0((PsxMatrix *)matrixNow, (PsxMatrix *)otherMatrixNow, (PsxTurnMatrix *)matrixNow);
        scaleZ = 0x7f00 - current->frame * 270;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
        if (iNow != 1) {
            PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)cosmoMemoryOuterLayerScale);
        }
        *(int *)((char *)placeXY + 2) = place[0];
        *(int *)((char *)placeXY + 6) = place[1];
        *(int *)((char *)placeZ + 2) = layerPlaceZNow;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)viewMatrixRoom);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
        cosmoMemoryPacketPointer = DrawEffectModel((ModelDrawRequest *)&cosmoMemoryStarsModel, battleOrderingTable + 112, 12, cosmoMemoryPacketPointer);
    }
    if (battlePaused) {
    } else {
        if (current->frame < 16) {
            cosmoMemoryStarsLight++;
        }
        current->frame++;
        if (current->frame == 120) {
            current->state = 0xffff;
        }
    }
}
