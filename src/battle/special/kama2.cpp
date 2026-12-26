#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KAMA2,
 *      sickle, unless they are there already.
 * HOW: Asks for the 7 files of the folder SPECIAL/KAMA2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00552C60 ff7 LoadKama2Drawings */
void LoadKama2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kama2Set) {
        fileCount = 7;
        drawings = kama2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KAMA2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kama2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws six sickles at its target.
 *      The game's name for its files is KAMA2, sickle.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 131 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00552CF0 ff7 StartKama2Effect */
void StartKama2Effect(int targets, int attacker)
{
    LoadKama2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKama2OnTarget);
    PlayBattleSoundAtActor(131, attacker, 64);
}

/* WHAT IT DOES: Starts the sickles of the Kama2 attack for one target.
 * HOW: The task gets the place of the attacker's seventh attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00552D25 ff7 StartKama2OnTarget */
void StartKama2OnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKama2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Kama2 attack on one target frame by frame.
 * HOW: Frame 0 shows six puffs at the attacker and throws six sickles, every second one the
 *      other way round. The path of each is a circle round the point half way to the target.
 *      From frame 14 to 16 two sparks a frame appear at the target, which is hit on frame 17
 *      with a large mark 9. Ends after 40 frames. The mark and the sparks go to the single
 *      target, so the attack only works for one. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00552D9B ff7 RunKama2 */
void RunKama2(void)
{
    int curUnused[11];
    MovingEffectTask *child;
    int notUsed[2];
    s16 i;
    int spare[2];
    MovingEffectTask *current;
    int unused[2];
    s16 difference[2];
    s16 gapZ;
    int unusedNow;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            for (i = 0; i < 6; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKama2Puff)];
                child->x = current->x + rand() % 800 + (-400);
                child->y = current->y + rand() % 800 + (-400);
                child->z = current->z + rand() % 800 + (-400);
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKama2Sickle)];
                child->x = (current->x + current->stepX) / 2;
                child->y = (current->y + current->stepY) / 2;
                child->z = (current->z + current->stepZ) / 2;
                child->stepX = 0;
                child->stepY = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
                child->stepZ = rand() % 0x400;
                difference[0] = current->stepX - current->x;
                difference[1] = current->stepY - current->y;
                gapZ = current->stepZ - current->z;
                child->stepD = PsxSquareRoot0(difference[0] * difference[0] + difference[1] * difference[1] + gapZ * gapZ) >> 1;
                child->stepC = 0;
                child->valueD = i % 2 ? -1 : 1;
            }
        }
        if (current->frame == 17) {
            StartHitMarkScaled(singleTargetActor, 9, 0x1800);
            ShowTargetHit(current->target);
        }
        if (current->frame > 13 && current->frame < 17) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKama2Spark)];
                GetActorBonePosition(current->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 1000 - 500;
                child->y += rand() % 1000 - 500;
                child->z += rand() % 1000 - 500;
                child->valueD = rand() % 5;
            }
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark at the target of the Kama2 attack.
 * HOW: Shows one of five animations, 2 to 6, at three times its size and ends after the last
 *      frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00553147 ff7 DrawKama2Spark */
void DrawKama2Spark(void)
{
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 2;
    drawingB = 3;
    thirdPicture = 4;
    fourthPicture = 5;
    drawingE = 6;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x3000, 0);
    kama2SparkFrame = oneTask->frame;
    kama2SparkSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->valueD * 4), kama2Set);
    kama2SparkTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->valueD * 4), kama2Set);
    kama2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kama2SparkSprite, battleOrderingTable + 112, 12, kama2PacketPointer);
    if (!battlePaused && kama2SparkSprite) {
        oneTask->frame++;
        if (oneTask->frame >= kama2SparkSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff at the attacker when the sickles of the Kama2 attack are thrown.
 * HOW: Rises by 50 a frame, shows one frame after the other and ends after the last. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00553250 ff7 DrawKama2Puff */
void DrawKama2Puff(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    kama2PuffSprite = GetSecondOfSet(1, kama2Set);
    kama2PuffTexture = GetSpriteOfSet(1, kama2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1600, 0);
    kama2PuffFrame = task->frame;
    kama2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kama2PuffSprite, battleOrderingTable + 112, 12, kama2PacketPointer);
    if (!battlePaused) {
        task->y -= 50;
        task->frame++;
        if (task->frame >= kama2PuffSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one sickle of the Kama2 attack and moves it on.
 * HOW: The sickle goes once round its circle in 35 frames, from the attacker to the target and
 *      back. It turns a quarter a frame and has a random lean. The request for the model is
 *      kept in loose words. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055332A ff7 DrawKama2Sickle */
void DrawKama2Sickle(void)
{
    int depthFlags;
    s16 spin[2];
    s16 angleZ;
    s16 offsetNow[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    int curUnused[3];
    ShownEffectTask *task;
    int viewMatrix[9];
    DrawingList *requestModel;
    int drawFlags;
    s16 requestFade[2];
    s16 pageAndPalette[2];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    requestModel = 0;
    drawFlags = 0;
    requestFade[0] = 0;
    requestFade[1] = 128;
    pageAndPalette[0] = 32;
    pageAndPalette[1] = 0;
    requestModel = GetDrawingOfSet(0, kama2Set);
    offsetNow[0] = PsxSin((task->stepC << 12) / 35 + 0x800) * task->stepD >> 12;
    offsetZNow = PsxCos((task->stepC << 12) / 35 + 0x800) * task->stepD >> 12;
    offsetNow[1] = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxRotTransSV((EffectScratchVector *)offsetNow, (EffectScratchVector *)offsetNow, &depthFlags);
    spin[0] = 0;
    spin[1] = task->frame * 0x400;
    angleZ = task->stepZ;
    PsxRotMatrixZYX((ShownEffectTask *)spin, (PsxMatrixNode *)matrix);
    PsxRotMatrixY(task->stepY, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)kama2SickleScale);
    *(int *)((char *)theShiftXY + 2) = offsetNow[0];
    *(int *)((char *)theShiftXY + 6) = offsetNow[1];
    *(int *)((char *)shiftDepth + 2) = offsetZNow;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    kama2PacketPointer = DrawEffectModel((ModelDrawRequest *)&requestModel, battleOrderingTable + 112, 12, kama2PacketPointer);
    if (battlePaused) {
    } else {
        task->stepC += task->valueD;
        task->frame++;
        if (task->frame == 35) {
            task->state = 0xffff;
        }
    }
}
