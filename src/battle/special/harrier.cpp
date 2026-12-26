#include "game.h"

/* WHAT IT DOES: Loads the drawings of the harrier shots: 2 models and 4 sprites from the folder
 *      SPECIAL/HARRIER.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0054E640 ff7 LoadHarrierShotDrawings */
void LoadHarrierShotDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !harrierShotDrawings) {
        fileCount = 6;
        files = harrierShotFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HARRIER", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&harrierShotDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the harrier shots, an attack of an enemy: a gun fires a long burst at
 *      the target.
 * HOW: Only passes the call on.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054E6D0 ff7 PlayHarrierShot */
void PlayHarrierShot(int targetMask, int attacker)
{
    StartHarrierShot(targetMask, attacker);
}

/* WHAT IT DOES: Loads the drawings of the harrier shots, starts them for every target and plays
 *      the sound.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054E6E5 ff7 StartHarrierShot */
void StartHarrierShot(int targetMask, int attacker)
{
    LoadHarrierShotDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartHarrierShotOnTarget);
    PlayBattleSoundAtActor(101, attacker, 64);
}

/* WHAT IT DOES: Starts the task of the harrier shots for one target and aims the gun.
 * HOW: The task keeps the place of the gun and, where other tasks hold their movement, the
 *      middle of the target. The turn from one to the other goes to the aiming matrix, which
 *      all targets share.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054E717 ff7 StartHarrierShotOnTarget */
void StartHarrierShotOnTarget(int targetArg, int attacker)
{
    MovingEffectTask *task;
    s16 direction[2];
    s16 alongZ;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHarrierShot)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
    direction[0] = (task->stepX - task->x) / 8;
    direction[1] = (task->stepY - task->y) / 8;
    alongZ = (task->stepZ - task->z) / 8;
    BuildDirectionMatrix((PsxMatrix *)direction, (PsxMatrix *)harrierShotAimMatrix);
}

/* WHAT IT DOES: Runs the harrier shots on one target frame by frame.
 * HOW: Frame 0 moves the muzzle 200 along the line of fire and starts its flame. In each of the
 *      first 15 frames three bullets start on a small circle that turns, 8 frames away from the
 *      target. Hits show in frames 5 to 14, two a frame; the body part of the first one is read
 *      from the one target of the action, not from this one. Frame 15 tells the battle of the
 *      hit. Explosions fly apart in frames 16 to 18. The task ends at 40.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054E7F7 ff7 RunHarrierShot */
void RunHarrierShot(void)
{
    int ownUnused[2];
    int projectionFlagsKept;
    s16 ownMuzzleShift[2];
    s16 muzzleShiftZ;
    int unusedRoom[8];
    MovingEffectTask *piecePointer;
    int spareNow;
    s16 index;
    s16 stepNow[2];
    s16 stepAlongZ;
    MovingEffectTask *task;
    s16 place[2];
    s16 placeZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            ownMuzzleShift[0] = 0;
            ownMuzzleShift[1] = 0;
            muzzleShiftZ = 200;
            harrierShotAimPlaceX = task->x;
            harrierShotAimPlaceY = task->y;
            harrierShotAimPlaceZ = task->z;
            PsxSetRotMatrix((PsxTurnMatrix *)harrierShotAimMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)harrierShotAimMatrix);
            PsxRotTransSV((EffectScratchVector *)ownMuzzleShift, (EffectScratchVector *)((int)task + 4), &projectionFlagsKept);
            piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHarrierShotFlame)];
            piecePointer->x = task->x;
            piecePointer->y = task->y;
            piecePointer->z = task->z;
        }
        if (task->frame < 15) {
            harrierShotAimPlaceX = task->x;
            harrierShotAimPlaceY = task->y;
            harrierShotAimPlaceZ = task->z;
            PsxSetRotMatrix((PsxTurnMatrix *)harrierShotAimMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)harrierShotAimMatrix);
            stepNow[0] = (task->stepX - task->x) / 8;
            stepNow[1] = (task->stepY - task->y) / 8;
            stepAlongZ = (task->stepZ - task->z) / 8;
            for (index = 0; index < 3; index++) {
                piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHarrierShotBullet)];
                place[0] = PsxCos(task->frame * 512 + index * 0x555) >> 5;
                place[1] = PsxSin(task->frame * 512 + index * 0x555) >> 5;
                placeZ = rand() % 100 - 50;
                PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)((int)piecePointer + 4), &projectionFlagsKept);
                piecePointer->stepX = stepNow[0];
                piecePointer->stepY = stepNow[1];
                piecePointer->stepZ = stepAlongZ;
            }
        }
        if (task->frame >= 5 && task->frame < 15) {
            piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHarrierShotHit)];
            GetActorBonePosition(task->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)piecePointer + 4));
            piecePointer->x += rand() % 800 - 400;
            piecePointer->y += rand() % 800 - 400;
            piecePointer->z += rand() % 800 - 400;
            piecePointer->stepD = 1;
            piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHarrierShotHit)];
            GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)piecePointer + 4));
            piecePointer->x += rand() % 800 - 400;
            piecePointer->y += rand() % 800 - 400;
            piecePointer->z += rand() % 800 - 400;
            piecePointer->stepD = 2;
        }
        if (task->frame > 15 && task->frame < 19) {
            for (index = 0; index < 2; index++) {
                piecePointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHarrierShotHit)];
                GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)piecePointer + 4));
                piecePointer->x += rand() % 800 - 400;
                piecePointer->y += rand() % 800 - 400;
                piecePointer->z += rand() % 800 - 400;
                harrierShotSplinterAngle = rand() % 0x1000;
                piecePointer->stepX = PsxCos(harrierShotSplinterAngle) * 50 >> 12;
                piecePointer->stepZ = PsxSin(harrierShotSplinterAngle) * 50 >> 12;
                piecePointer->stepY = -rand() % 100;
                piecePointer->stepD = 0;
            }
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flame at the muzzle of the gun.
 * HOW: The sprite is laid along the line of fire and plays over and over. Ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054EDAA ff7 DrawHarrierShotFlame */
void DrawHarrierShotFlame(void)
{
    int flameMatrix[4];
    int shiftXY[2];
    int shiftZ[2];
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    harrierShotFlameAnimation = GetSecondOfSet(5, harrierShotDrawings);
    harrierShotFlameTexture = GetSpriteOfSet(5, harrierShotDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)harrierShotFlameTurn, (PsxMatrix *)flameMatrix);
    PsxMulMatrix0((PsxMatrix *)harrierShotAimMatrix, (PsxMatrix *)flameMatrix, (PsxTurnMatrix *)flameMatrix);
    PsxScaleMatrix((PsxMatrix *)flameMatrix, (ScaleWork *)harrierShotFlameScale);
    *(int *)((char *)shiftXY + 2) = oneTask->x;
    *(int *)((char *)shiftXY + 6) = oneTask->y;
    *(int *)((char *)shiftZ + 2) = oneTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)flameMatrix, (PsxMatrixNode *)flameMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)flameMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)flameMatrix);
    if (harrierShotFlameAnimation) {
        harrierShotFlameFrame = oneTask->frame % harrierShotFlameAnimation->kind->frameCount;
    }
    harrierShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&harrierShotFlameAnimation, battleOrderingTable + 112, 12, harrierShotPacketPointer);
    if (!battlePaused) {
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a hit or an explosion of the harrier shots at the target.
 * HOW: Picture 0 is an explosion that flies, 1 a spark, 2 a smaller one from the third of the
 *      battle's effect sheets. Ends after the last frame of the sprite.
 * Entry: none; reads the running effect task; stepD is the picture.
 * Exit: nothing. */
/* @implements 0x0054EEED ff7 DrawHarrierShotHit */
void DrawHarrierShotHit(void)
{
    int pictures;
    int secondPicture;
    int thirdPicture;
    MovingEffectTask *hit;

    hit = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pictures = 2;
    secondPicture = 3;
    thirdPicture = 4;
    PlaceScaledBillboard((EffectScratchVector *)((int)hit + 4), harrierShotHitSizes[hit->stepD], 0);
    harrierShotHitAnimation = GetSecondOfSet(*(int *)((char *)&pictures + hit->stepD * 4), harrierShotDrawings);
    if (hit->stepD != 2) {
        harrierShotHitTexture = GetSpriteOfSet(*(int *)((char *)&pictures + hit->stepD * 4), harrierShotDrawings);
    } else {
        harrierShotHitTexture = GetBattleTexture(3, battleResources);
    }
    harrierShotHitFrame = hit->frame;
    harrierShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&harrierShotHitAnimation, battleOrderingTable + 112, 12, harrierShotPacketPointer);
    if (battlePaused) {
    } else {
        if (!hit->stepD) {
            hit->x += hit->stepX;
            hit->y += hit->stepY;
            hit->z += hit->stepZ;
        }
        if (harrierShotHitAnimation) {
            hit->frame++;
            if (hit->frame >= harrierShotHitAnimation->kind->frameCount) {
                hit->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves and draws one bullet on its way to the target.
 * HOW: Two models, laid along the line of fire. Ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054F066 ff7 DrawHarrierShotBullet */
void DrawHarrierShotBullet(void)
{
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int thisUnused[4];
    MovingEffectTask *ownBullet;
    int unused[8];

    ownBullet = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)harrierShotBulletTurn, (PsxTurnMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)harrierShotAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)harrierShotBulletScale);
    *(int *)((char *)matrixPlace + 2) = ownBullet->x;
    *(int *)((char *)matrixPlace + 6) = ownBullet->y;
    *(int *)((char *)curShiftZ + 2) = ownBullet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    harrierShotBulletModel = GetDrawingOfSet(0, harrierShotDrawings);
    harrierShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&harrierShotBulletModel, battleOrderingTable + 112, 12, harrierShotPacketPointer);
    harrierShotBulletModel = GetDrawingOfSet(1, harrierShotDrawings);
    harrierShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&harrierShotBulletModel, battleOrderingTable + 112, 12, harrierShotPacketPointer);
    if (battlePaused) {
    } else {
        ownBullet->x += ownBullet->stepX;
        ownBullet->y += ownBullet->stepY;
        ownBullet->z += ownBullet->stepZ;
        ownBullet->frame++;
        if (ownBullet->frame == 8) {
            ownBullet->state = 0xffff;
        }
    }
}
