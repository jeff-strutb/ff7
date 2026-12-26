#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Magic Hammer, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/hanmmer and asks for one drawing; magicHammerDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; magicHammerDrawings holds the set. */
/* @implements 0x00571150 ff7 LoadMagicHammerDrawings */
void LoadMagicHammerDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !magicHammerDrawings) {
        fileCount = 1;
        theFileList = magicHammerFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/hanmmer", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&magicHammerDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Magic Hammer.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005711E0 ff7 StartMagicHammerEffect */
void StartMagicHammerEffect(int targets, int attacker)
{
    LoadMagicHammerDrawings();
    BeginMagicHammer(targets, attacker);
}

/* WHAT IT DOES: Starts a hammer for each target of Magic Hammer.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other by
 *      five frames.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005711FA ff7 BeginMagicHammer */
void BeginMagicHammer(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, attacker, 5, (int)StartMagicHammerOnTarget);
}

/* WHAT IT DOES: Starts the hammer and the dust for one target of Magic Hammer and plays the
 *      sound.
 * HOW: The size, the distance to the side and the height come from the radius of the target, at
 *      most 1900 for the hammer and 1266 for the dust.
 * Entry: the target.
 * Exit: nothing; the two tasks are started. */
/* @implements 0x00571233 ff7 StartMagicHammerOnTarget */
void StartMagicHammerOnTarget(int target)
{
    MovingEffectTask *hammerTask;
    MovingEffectTask *curDustTask;
    int radius;
    int sideWay;

    hammerTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMagicHammer)];
    GetActorBonePosition(target, battleActorStates[target].attachPart10, (PointWork *)((int)hammerTask + 4));
    radius = battleActorStates[target].bodyRadius + 288;
    if (radius > 0x76c) {
        radius = 0x76c;
    }
    hammerTask->stepX = 0;
    hammerTask->stepY = 0xff00;
    hammerTask->stepZ = battleActorStates[target].turnY;
    hammerTask->valueB = 0;
    hammerTask->valueC = (radius << 12) / 750 / 8;
    sideWay = radius * 750;
    hammerTask->stepC = sideWay / 650;
    hammerTask->valueD = sideWay / 900;
    hammerTask->stepD = target;
    curDustTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartMagicHammerDust)];
    if (radius > 0x4f2) {
        radius = 0x4f2;
    }
    *(Block8 *)((char *)curDustTask + 4) = *(Block8 *)((char *)hammerTask + 4);
    curDustTask->stepX = radius / 2;
    curDustTask->stepY = curDustTask->stepX / 2;
    curDustTask->valueB = (radius << 12) / 350;
    curDustTask->valueC = radius * 50 / 600;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)hammerTask + 4)), 164);
}

/* WHAT IT DOES: Draws the hammer above a target, swings it down and shows the hit.
 * HOW: The hammer stands at the side of the target, a quarter turn from the way the target
 *      looks. It grows for 8 frames, swings by a quarter turn in frames 10 to 13, shows the hit
 *      at 16 and ends at 26.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005713D8 ff7 DrawMagicHammer */
void DrawMagicHammer(void)
{
    s16 swingAnglesArea[2];
    s16 swingAngleZ;
    MovingEffectTask *running;
    int curUnused;
    s16 sideOffsetKept[2];
    s16 sideOffsetZ;
    int own_facing_matrix[8];
    int matrix[4];
    int shiftXNow[1];
    int placeYZ[2];
    int notUsed;
    s16 facingAngles[2];
    s16 theFacingAngleZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    running = (MovingEffectTask *)&effectTasks[currentEffectTask];
    swingAnglesArea[0] = 0;
    swingAnglesArea[1] = 0;
    swingAngleZ = running->stepX;
    PsxRotMatrix((EffectScratchVector *)swingAnglesArea, (PsxTurnMatrix *)matrix);
    sideOffsetKept[0] = running->stepC;
    sideOffsetKept[1] = 0;
    sideOffsetZ = 0;
    facingAngles[0] = 0;
    facingAngles[1] = running->stepZ + 0x400;
    theFacingAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)facingAngles, (PsxTurnMatrix *)own_facing_matrix);
    PsxMulMatrix0((PsxMatrix *)own_facing_matrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxApplyMatrix((PsxMatrix *)own_facing_matrix, (EffectScratchVector *)sideOffsetKept, (PsxVectorResult *)((char *)shiftXNow + 2));
    *(int *)((char *)shiftXNow + 2) += running->x;
    *(int *)((char *)placeYZ + 2) += running->y - running->valueD;
    *(int *)((char *)placeYZ + 6) += running->z;
    scaleZ = running->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, magicHammerDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (running->frame >= 26) {
        running->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (running->frame == 16) {
            ShowTargetHit(running->stepD);
        }
        if (running->frame >= 10 && running->frame < 14) {
            running->stepX += running->stepY;
        }
        if (running->frame < 8) {
            running->valueB += running->valueC;
        }
        running->frame++;
    }
}

/* WHAT IT DOES: Throws up dust around a target when the hammer hits.
 * HOW: Frames 14 to 17 each start nine clouds in random level directions, on a ring around the
 *      target, that drift outwards. The task ends at frame 26.
 * Entry: the running task, with the ring, the size and the speed.
 * Exit: nothing. */
/* @implements 0x00571622 ff7 StartMagicHammerDust */
void StartMagicHammerDust(void)
{
    MovingEffectTask *task;
    ShownEffectTask *cloud;
    int ringRadius;
    int thisSpeed;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame >= 14 && task->frame <= 17) {
            for (i = 0; i < 9; i++) {
                cloud = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawMagicHammerDust)];
                directionX = rand() % 0x4b0 - 600;
                directionY = 0;
                myDirectionZ = rand() % 0x4b0 - 600;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                ringRadius = task->stepX - task->stepY + rand() % (task->stepY * 2);
                cloud->x = task->x + (ringRadius * directionX >> 12);
                cloud->y = task->y;
                cloud->z = task->z + (ringRadius * myDirectionZ >> 12);
                cloud->valueB = task->valueB;
                thisSpeed = task->valueC + rand() % 32;
                cloud->stepC = thisSpeed * directionX >> 12;
                cloud->valueD = thisSpeed * myDirectionZ >> 12;
            }
        }
        if (task->frame >= 26) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one cloud of dust of Magic Hammer and moves it.
 * HOW: Moves through the eight pictures of the cloud that stand side by side in the shared
 *      effect texture, one a frame.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005717CC ff7 DrawMagicHammerDust */
void DrawMagicHammerDust(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    magicHammerDustTexture = GetBattleTexture(3, battleResources);
    magicHammerDustColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueB, 0);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)magicHammerDustPicture, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepC;
        task->z += task->valueD;
        task->frame++;
    }
}
