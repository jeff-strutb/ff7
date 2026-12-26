#include "game.h"

/* WHAT IT DOES: Loads the drawings of the spray of needles: 2 models and 2 sprites from the
 *      folder SPECIAL/HARI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0055D9D0 ff7 LoadNeedleSprayDrawings */
void LoadNeedleSprayDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !needleSprayDrawings) {
        fileCount = 4;
        files = needleSprayFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HARI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&needleSprayDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the spray of needles, an attack of an enemy: thirty needles fly at the
 *      target and bounce off it.
 * HOW: Loads the drawings when needed, starts the effect for every target with a pause of 4 and
 *      plays the sound.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055DA60 ff7 PlayNeedleSpray */
void PlayNeedleSpray(int targetMask, int attacker)
{
    LoadNeedleSprayDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartNeedleSprayOnTarget);
    PlayBattleSoundAtActor(99, attacker, 64);
}

/* WHAT IT DOES: Starts the task of the spray of needles for one target.
 * HOW: The task keeps the middle of the attacker and, where other tasks hold their movement,
 *      the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055DA92 ff7 StartNeedleSprayOnTarget */
void StartNeedleSprayOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunNeedleSpray)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the spray of needles on one target frame by frame.
 * HOW: Frame 0 starts all 30 needles on a disc that faces the target, each one further out than
 *      the last and with a random shift along z that is smaller the further out it is. They
 *      need 8 frames. Frame 8 tells the battle of the hit. In frames 9 to 11 a splash shows at
 *      the target; its body part and its shift are read from the one target of the action, not
 *      from this one. The task ends at 40.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055DB08 ff7 RunNeedleSpray */
void RunNeedleSpray(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int projectionFlagsKept;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *piecePointer;
    int spareNow;
    s16 index;
    s16 stepNow[2];
    s16 stepAlongZ;
    MovingEffectTask *task;
    int notUsed;
    s16 place[2];
    s16 placeZ;
    s16 angle;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            ownTurn[1] = PsxArcTan(task->stepX - task->x, task->stepZ - task->z);
            myTurnZ = 0;
            ownTurn[0] = myTurnZ;
            PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
            *(int *)((char *)shiftZBuffer + 2) = 0;
            *(int *)((char *)shiftXY + 6) = *(int *)((char *)shiftZBuffer + 2);
            *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
            stepNow[0] = (task->stepX - task->x) / 8;
            stepNow[1] = (task->stepY - task->y) / 8;
            stepAlongZ = (task->stepZ - task->z) / 8;
            for (index = 0; index < 30; index++) {
                piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNeedleSprayNeedle)];
                angle = rand() & 0xfff;
                place[0] = PsxCos(angle) * index / 30 * 320 >> 12;
                place[1] = PsxSin(angle) * index / 30 * 320 >> 12;
                placeZ = rand() % (PsxCos(index * 0x400 / 30) / 6);
                placeZ = rand() & 1 ? placeZ : -placeZ;
                PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)place, &projectionFlagsKept);
                piecePointer->x = task->x + place[0];
                piecePointer->y = task->y + place[1];
                piecePointer->z = task->z + placeZ;
                piecePointer->stepX = stepNow[0];
                piecePointer->stepY = stepNow[1];
                piecePointer->stepZ = stepAlongZ;
                piecePointer->valueD = ownTurn[1];
                piecePointer->stepD = 0xfc00;
            }
        }
        if (task->frame == 8) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 8 && task->frame < 12) {
            piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawNeedleSpraySplash)];
            GetActorBonePosition(task->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)piecePointer + 4));
            piecePointer->x += rand() % 1000 - 500;
            piecePointer->y += rand() % 1000 - 500;
            piecePointer->z += rand() % 1000 - 500;
            piecePointer->valueC = 0x3000;
            piecePointer->stepC = -battleActorStates[singleTargetActor].bodyRadius;
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a splash at the target where the needles hit.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task; valueC is the size, stepC the shift towards the
 *        camera.
 * Exit: nothing. */
/* @implements 0x0055DECF ff7 DrawNeedleSpraySplash */
void DrawNeedleSpraySplash(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    needleSpraySplashAnimation = GetSecondOfSet(3, needleSprayDrawings);
    needleSpraySplashTexture = GetSpriteOfSet(3, needleSprayDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, task->stepC);
    needleSpraySplashFrame = task->frame;
    needleSprayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&needleSpraySplashAnimation, battleOrderingTable + 112, 12, needleSprayPacketPointer);
    if (!battlePaused && needleSpraySplashAnimation) {
        task->frame++;
        if (task->frame >= needleSpraySplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one needle.
 * HOW: Flies straight for 8 frames, then gets a random way off the target, tumbles by 128 a
 *      frame and falls, faster by 32 a frame. From frame 18 on a second model that can fade
 *      takes its place. Ends at 26.
 * Entry: none; reads the running effect task; stepD and valueD are the angles.
 * Exit: nothing. */
/* @implements 0x0055DFA7 ff7 DrawNeedleSprayNeedle */
void DrawNeedleSprayNeedle(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    int theSpare[4];
    MovingEffectTask *task;
    s16 ownSpeed;
    int viewMatrix[8];
    s16 angle;
    DrawingList *request;
    int modelFlags;
    s16 thisModelFade[2];
    s16 texturePage[2];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    request = 0;
    modelFlags = 0;
    thisModelFade[0] = 0;
    thisModelFade[1] = 128;
    texturePage[0] = 32;
    texturePage[1] = 0;
    theTurn[0] = task->stepD;
    theTurn[1] = task->valueD;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)needleSprayNeedleScale);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (task->frame >= 18) {
        thisModelFade[1] = (26 - task->frame) * 16;
        modelFlags = 8;
        request = GetDrawingOfSet(1, needleSprayDrawings);
    } else {
        request = GetDrawingOfSet(0, needleSprayDrawings);
    }
    needleSprayPacketPointer = DrawEffectModel((ModelDrawRequest *)&request, battleOrderingTable + 112, 12, needleSprayPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame == 8) {
            angle = rand() & 0xfff;
            ownSpeed = rand() % 16;
            task->stepX = PsxCos(angle) * ownSpeed >> 8;
            task->stepZ = PsxSin(angle) * ownSpeed >> 8;
            RandomPointOnSphere(-256, 50, (PointWork *)((int)task + 12));
            task->stepD = rand() % 0x1000;
            task->valueD = rand() % 0x1000;
        }
        if (task->frame > 8) {
            task->stepD += 128;
            task->stepY += 32;
        }
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 26) {
            task->state = 0xffff;
        }
    }
}
