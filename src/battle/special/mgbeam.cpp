#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named MGBEAM,
 *      unless they are there already.
 * HOW: Asks for the 3 files of the folder SPECIAL/MGBEAM with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0055C8B0 ff7 LoadMgbeamDrawings */
void LoadMgbeamDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !mgbeamSet) {
        fileCount = 3;
        drawings = mgbeamFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MGBEAM", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&mgbeamSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots a twisted bundle of rays at
 *      its target. The game's name for its files is MGBEAM.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055C940 ff7 StartMgbeamEffect */
void StartMgbeamEffect(int targets, int attacker)
{
    StartMgbeamTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Mgbeam attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 101 for the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055C955 ff7 StartMgbeamTargets */
void StartMgbeamTargets(int targets, int attacker)
{
    LoadMgbeamDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartMgbeamOnTarget);
    PlayBattleSoundAtActor(101, attacker, 0);
}

/* WHAT IT DOES: Starts the rays of the Mgbeam attack for one target.
 * HOW: The task gets the place of the attacker's seventh attach part, the middle of the target
 *      and its number. The matrix that points from one to the other is shared by all targets.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055C987 ff7 StartMgbeamOnTarget */
void StartMgbeamOnTarget(int victim, int attacker)
{
    MovingEffectTask *started;
    s16 direction[2];
    s16 gapZ;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunMgbeam)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
    direction[0] = (started->stepX - started->x) / 8;
    direction[1] = (started->stepY - started->y) / 8;
    gapZ = (started->stepZ - started->z) / 8;
    BuildDirectionMatrix((PsxMatrix *)direction, (PsxMatrix *)mgbeamMatrix);
}

/* WHAT IT DOES: Runs the Mgbeam attack on one target frame by frame.
 * HOW: Frame 0 moves the start 500 towards the target and shows a flash there. For 15 frames
 *      three rays a frame start on a circle that turns by an eighth a frame. From frame 9 to 27
 *      a spark a frame appears at the target, which is hit on frame 15. Ends after 40 frames.
 *      The sparks use the middle and the radius of the single target. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055CA67 ff7 RunMgbeam */
void RunMgbeam(void)
{
    int ownUnused[2];
    int depthFlags;
    s16 arm[2];
    s16 offsetZ;
    int spareUsed[8];
    MovingEffectTask *thisStarted;
    int notUsed;
    s16 i;
    s16 stepRoom[2];
    s16 wayZ;
    MovingEffectTask *effect;
    s16 place[2];
    s16 pointZ;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            arm[0] = 0;
            arm[1] = 0;
            offsetZ = 500;
            mgbeamMatrixX = effect->x;
            mgbeamMatrixY = effect->y;
            mgbeamMatrixZ = effect->z;
            PsxSetRotMatrix((PsxTurnMatrix *)mgbeamMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)mgbeamMatrix);
            PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)effect + 4), &depthFlags);
            thisStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMgbeamFlash)];
            thisStarted->x = effect->x;
            thisStarted->y = effect->y;
            thisStarted->z = effect->z;
        }
        if (effect->frame < 15) {
            mgbeamMatrixX = effect->x;
            mgbeamMatrixY = effect->y;
            mgbeamMatrixZ = effect->z;
            PsxSetRotMatrix((PsxTurnMatrix *)mgbeamMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)mgbeamMatrix);
            stepRoom[0] = (effect->stepX - effect->x) / 8;
            stepRoom[1] = (effect->stepY - effect->y) / 8;
            wayZ = (effect->stepZ - effect->z) / 8;
            for (i = 0; i < 3; i++) {
                thisStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMgbeamRay)];
                place[0] = PsxCos(effect->frame * 512 + i * 0x555) >> 5;
                place[1] = PsxSin(effect->frame * 512 + i * 0x555) >> 5;
                pointZ = rand() % 100 - 50;
                PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)((int)thisStarted + 4), &depthFlags);
                thisStarted->stepX = stepRoom[0];
                thisStarted->stepY = stepRoom[1];
                thisStarted->stepZ = wayZ;
            }
        }
        if (effect->frame > 8 && effect->frame < 28) {
            thisStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMgbeamSpark)];
            GetActorBonePosition(effect->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)thisStarted + 4));
            thisStarted->x += rand() % 800 - 400;
            thisStarted->y += rand() % 800 - 400;
            thisStarted->z += rand() % 800 - 400;
            thisStarted->valueC = 0x3000;
            thisStarted->stepC = -battleActorStates[singleTargetActor].bodyRadius;
        }
        if (effect->frame == 15) {
            ShowTargetHit(effect->target);
        }
        effect->frame++;
        if (effect->frame == 40) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash where the rays of the Mgbeam attack leave the attacker.
 * HOW: The picture is turned towards the target and ends after the last frame. Stands still
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055CE0E ff7 DrawMgbeamFlash */
void DrawMgbeamFlash(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    mgbeamFlashSprite = GetSecondOfSet(2, mgbeamSet);
    mgbeamFlashTexture = GetSpriteOfSet(2, mgbeamSet);
    PsxRotMatrixYXZ((EffectScratchVector *)mgbeamFlashTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)mgbeamMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)mgbeamFlashScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    if (mgbeamFlashSprite) {
        mgbeamFlashFrame = task->frame % mgbeamFlashSprite->kind->frameCount;
    }
    mgbeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mgbeamFlashSprite, battleOrderingTable + 112, 12, mgbeamPacketPointer);
    if (!battlePaused) {
        if (mgbeamFlashSprite) {
            task->frame++;
            if (task->frame >= mgbeamFlashSprite->kind->frameCount) {
                task->state = 0xffff;
            }
        } else {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark at the target of the Mgbeam attack.
 * HOW: The picture faces the camera, is brought nearer by the radius of the target and ends
 *      after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055CF6C ff7 DrawMgbeamSpark */
void DrawMgbeamSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    mgbeamSparkSprite = GetSecondOfSet(1, mgbeamSet);
    mgbeamSparkTexture = GetSpriteOfSet(1, mgbeamSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, task->stepC);
    mgbeamSparkFrame = task->frame;
    mgbeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mgbeamSparkSprite, battleOrderingTable + 112, 12, mgbeamPacketPointer);
    if (!battlePaused) {
        if (mgbeamSparkSprite) {
            task->frame++;
            if (task->frame >= mgbeamSparkSprite->kind->frameCount) {
                task->state = 0xffff;
            }
        } else {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of the Mgbeam attack and moves it on.
 * HOW: The model points to the target, moves an eighth of the way a frame and ends after 7
 *      frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055D04D ff7 DrawMgbeamRay */
void DrawMgbeamRay(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int spare[4];
    MovingEffectTask *current;
    int unused[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mgbeamRayModel = GetDrawingOfSet(0, mgbeamSet);
    PsxRotMatrix((EffectScratchVector *)mgbeamRayTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)mgbeamMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)mgbeamRayScale);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    mgbeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&mgbeamRayModel, battleOrderingTable + 112, 12, mgbeamPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->frame++;
        if (current->frame == 7) {
            current->state = 0xffff;
        }
    }
}
