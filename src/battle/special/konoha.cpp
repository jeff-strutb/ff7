#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KONOHA,
 *      leaves, unless they are there already.
 * HOW: Asks for the 6 files of the folder SPECIAL/KONOHA with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0055B2C0 ff7 LoadKonohaDrawings */
void LoadKonohaDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !konohaSet) {
        fileCount = 6;
        drawings = konohaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KONOHA", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&konohaSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a whirl of leaves. The game's name
 *      for its files is KONOHA, leaves.
 * HOW: Sets the brightness of the leaves to 0 and starts the task.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055B350 ff7 StartKonohaEffect */
void StartKonohaEffect(int targets, int attacker)
{
    konohaBrightness = 0;
    StartKonohaTask(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Konoha attack and notes its targets.
 * HOW: The task gets the middle of the attacker and the middle of the targets. Loads the
 *      drawings and plays sound 104 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055B36E ff7 StartKonohaTask */
void StartKonohaTask(int targets, int attacker)
{
    int started;

    LoadKonohaDrawings();
    konohaTargets = targets;
    started = StartEffectTask((int)RunKonoha) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)(started + 4));
    GetTargetsCentre(targets, (PointWork *)(started + 12));
    PlayBattleSoundAtActor(104, attacker, 64);
}

/* WHAT IT DOES: Runs the Konoha attack frame by frame.
 * HOW: Frame 0 starts 60 leaves round the attacker, one above the other, on wide circles below
 *      and narrow ones in the middle. On frame 40 all targets are hit and get a large mark 39.
 *      The leaves get brighter for 8 frames and darker from frame 43. Ends after 50 frames.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055B3E7 ff7 RunKonoha */
void RunKonoha(void)
{
    int ownUnused[11];
    MovingEffectTask *leaf;
    int notUsed[2];
    s16 i;
    s16 flight[2];
    s16 flightZ;
    MovingEffectTask *oneEffect;
    int unused[4];

    oneEffect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneEffect->frame) {
            flight[0] = (oneEffect->stepX - oneEffect->x) / 15;
            flight[1] = 0;
            flightZ = (oneEffect->stepZ - oneEffect->z) / 15;
            for (i = 0; i < 60; i++) {
                leaf = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKonohaLeaf)];
                leaf->valueD = rand() % 0x1000;
                leaf->valueC = rand() % 3;
                leaf->stepD = rand() % 0x1000;
                leaf->stepC = rand() % (0xbb8 - (PsxSin(i * 25 + 500) * 0x9c4 >> 12));
                leaf->x = oneEffect->x;
                leaf->y = -i * 40;
                leaf->z = oneEffect->z;
                leaf->stepX = flight[0];
                leaf->stepY = flight[1];
                leaf->stepZ = flightZ;
            }
        }
        if (oneEffect->frame == 40) {
            for (i = 0; i < 10; i++) {
                if (konohaTargets & 1 << i) {
                    ShowTargetHit(i);
                    StartHitMarkScaled(i, 39, 0x1800);
                }
            }
        }
        if (oneEffect->frame < 8) {
            konohaBrightness++;
        }
        if (oneEffect->frame > 42) {
            konohaBrightness--;
        }
        oneEffect->frame++;
        if (oneEffect->frame == 50) {
            oneEffect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one leaf of the Konoha attack and moves it on.
 * HOW: The leaf circles round a middle and turns over. From frame 10 to 24 the middle flies to
 *      the targets, from frame 25 to 34 the leaves draw together and rise, and on frame 35 each
 *      flies off in a random direction. At full brightness one of three solid models is shown,
 *      otherwise the see-through one that goes with it. Ends after 45 frames. Stands still
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055B637 ff7 DrawKonohaLeaf */
void DrawKonohaLeaf(void)
{
    int depthFlags;
    s16 turnNow[2];
    s16 spinZ;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    int notUsed;
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    MovingEffectTask *taskNow;
    int unusedNow;
    int screenMatrix[9];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 0;
    drawingB = 1;
    thirdPicture = 2;
    fourthPicture = 3;
    drawingE = 4;
    drawingF = 5;
    arm[0] = PsxSin(taskNow->valueD) * taskNow->stepC >> 12;
    offsetZNow = PsxCos(taskNow->valueD) * taskNow->stepC >> 12;
    turnNow[0] = taskNow->stepD;
    turnNow[1] = taskNow->stepD * 2;
    spinZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnNow, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)konohaLeafScale);
    *(int *)((char *)theShiftXY + 2) = taskNow->x + arm[0];
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z + offsetZNow;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    konohaLeafFade = konohaBrightness * 16;
    if (konohaBrightness == 8) {
        konohaLeafModel = GetDrawingOfSet(*(int *)((char *)&firstDrawing + taskNow->valueC * 4), konohaSet);
    } else {
        konohaLeafModel = GetDrawingOfSet(*(int *)((char *)&fourthPicture + taskNow->valueC * 4), konohaSet);
    }
    konohaPacketPointer = DrawEffectModel((ModelDrawRequest *)&konohaLeafModel, battleOrderingTable + 112, 12, konohaPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame >= 10 && taskNow->frame < 25) {
            taskNow->x += taskNow->stepX;
            taskNow->z += taskNow->stepZ;
        }
        if (taskNow->frame >= 25 && taskNow->frame < 35) {
            taskNow->y += (-0x640 - taskNow->y) / 8;
            taskNow->stepC -= taskNow->stepC / 6;
        }
        if (taskNow->frame == 35) {
            arm[0] = 0;
            arm[1] = 0;
            offsetZNow = 400;
            turnNow[0] = rand() % 0x1000;
            turnNow[1] = rand() % 0x1000;
            spinZ = 0;
            PsxRotMatrix((EffectScratchVector *)turnNow, (PsxTurnMatrix *)matrix);
            *(int *)((char *)shiftDepth + 2) = 0;
            *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
            *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)taskNow + 12), &depthFlags);
        }
        if (taskNow->frame >= 35) {
            taskNow->stepC += 200;
            taskNow->x += taskNow->stepX;
            taskNow->z += taskNow->stepZ;
            taskNow->y += taskNow->stepY;
        }
        taskNow->valueD += 256;
        taskNow->stepD += 128;
        taskNow->frame++;
        if (taskNow->frame == 45) {
            taskNow->state = 0xffff;
        }
    }
}
