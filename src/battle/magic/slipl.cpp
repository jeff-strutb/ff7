#include "game.h"

/* WHAT IT DOES: Loads the one model of the spell Sleepel.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/SLIPL with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Sleepel is loaded. */
/* @implements 0x00588C80 ff7 LoadSleepelEffect */
void LoadSleepelEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !sleepelDrawings) {
        fileCount = 1;
        files = sleepelFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/SLIPL", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&sleepelDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Sleepel.
 * HOW: Hands over to the routine that starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00588D10 ff7 StartSleepelEffect */
void StartSleepelEffect(int targets, int caster)
{
    StartSleepelTasks(targets, caster);
}

/* WHAT IT DOES: Starts Sleepel on every target of the spell and plays its sound.
 * HOW: Loads the model if needed. The targets follow each other with a pause of one frame. One
 *      task changes the packet buffer of the effects each frame. The sound comes from the side
 *      where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00588D25 ff7 StartSleepelTasks */
void StartSleepelTasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadSleepelEffect();
    ForEachTarget(targets, caster, 1, (int)StartSleepelOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 73);
}

/* WHAT IT DOES: Starts the rising sign and the sparkles of Sleepel for one target.
 * HOW: The sign starts at half the height of the body part effects are aimed at, twice the
 *      target's radius away, 1900 at most. It comes in by a 38th of that each frame and rises
 *      by at least 22. It begins at a quarter of its size and grows by 188 each frame. The
 *      sparkles are as large as the two sizes of the target's shadow together, 0x1000 at least.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x00588D7C ff7 StartSleepelOnTarget */
void StartSleepelOnTarget(int target)
{
    MovingEffectTask *sign;
    ShownEffectTask *sparkles;
    int unused[3];
    int value;

    sign = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSleepelSign)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)sign + 4));
    sign->y -= sign->y >> 1;
    sign->stepY = 0;
    sign->stepX = 0;
    sign->stepZ = battleActorStates[target].bodyRadius * 2;
    if (sign->stepZ > 0x76c) {
        sign->stepZ = 0x76c;
    }
    value = sign->stepZ / 38;
    sign->valueB = value <= 0 ? 1 : value;
    value = -(sign->y * 3 / 55);
    sign->valueC = value < 22 ? 22 : value;
    sign->stepC = 0x400;
    value = 188;
    sign->valueD = value < 32 ? 32 : value;
    sign->stepD = target;
    sparkles = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSleepelSparkles)];
    *(Block8 *)((char *)sparkles + 4) = *(Block8 *)((char *)sign + 4);
    sparkles->stepZ = battleActorStates[target].bodyRadius;
    sparkles->valueB = sparkles->stepZ * 2;
    sparkles->valueC = battleActorStates[target].shadowScaleX + battleActorStates[target].shadowScaleZ;
    sparkles->valueC = sparkles->valueC < 0x1000 ? 0x1000 : sparkles->valueC;
}

/* WHAT IT DOES: Draws the sign of Sleepel, which circles the target, comes nearer and rises
 *      above it.
 * HOW: Goes round by a sixteenth of a circle each frame and turns about itself as fast, more
 *      slowly from frame 32. Gets brighter over the first 6 frames. From frame 38, when the hit
 *      is shown, it rises twice as fast, grows faster and fades. The task ends on frame 55.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00588F75 ff7 DrawSleepelSign */
void DrawSleepelSign(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 offsetHere[2];
    s16 offsetZ;
    int orbitMatrix[8];
    int modelMatrix[4];
    int theMatrixShift[1];
    int theShiftYZ[2];
    int unused;
    s16 thisOrbitTurn[2];
    s16 orbitTurnZHeld;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    request = (ModelDrawRequest *)GetScratchpad(0);
    theTurn[0] = 0x800;
    theTurn[1] = task->stepX + 0x400;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)modelMatrix);
    thisOrbitTurn[0] = 0;
    thisOrbitTurn[1] = task->stepY;
    orbitTurnZHeld = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)thisOrbitTurn, (PsxMatrix *)orbitMatrix);
    offsetHere[0] = task->stepZ;
    offsetHere[1] = 0;
    offsetZ = 0;
    PsxApplyMatrix((PsxMatrix *)orbitMatrix, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)theMatrixShift + 2));
    *(int *)((char *)theMatrixShift + 2) += task->x;
    *(int *)((char *)theShiftYZ + 2) += task->y;
    *(int *)((char *)theShiftYZ + 6) += task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)orbitMatrix);
    scaleZ = task->stepC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)orbitMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)orbitMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)orbitMatrix);
    request->model = GetDrawingOfSet(0, sleepelDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame < 6) {
        request->fade -= (6 - task->frame) * 21;
    } else if (task->frame >= 38) {
        request->fade -= (task->frame - 38) * 7;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 55) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 38) {
            ShowTargetHit(task->stepD);
        }
        task->stepX -= 256;
        if (task->frame >= 32) {
            task->stepX += (task->frame - 32) * 11;
        }
        task->stepY -= 256;
        task->stepZ -= task->valueB;
        if (task->stepZ <= 0) {
            task->stepZ = 0;
        }
        task->y -= task->valueC;
        if (task->frame >= 38) {
            task->y -= task->valueC;
        }
        task->stepC += task->valueD;
        if (task->frame >= 38) {
            task->stepC += task->valueD >> 1;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the sparkles of Sleepel round the target.
 * HOW: From frame 9 to 31 it starts two sparkles a frame at random places within the target's
 *      radius, then it ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058929B ff7 RunSleepelSparkles */
void RunSleepelSparkles(void)
{
    ShownEffectTask *thisTask;
    ShownEffectTask *sparkle;
    int index;

    if (battlePaused) {
    } else {
        thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame > 8) {
            for (index = 0; index < 2; index++) {
                sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSleepelSparkle)];
                sparkle->x = thisTask->x + rand() % thisTask->valueB - thisTask->stepZ;
                sparkle->y = thisTask->y + rand() % thisTask->valueB - thisTask->stepZ;
                sparkle->z = thisTask->z + rand() % thisTask->valueB - thisTask->stepZ;
                sparkle->valueC = thisTask->valueC;
                sparkle->valueB = sparkle->valueC;
            }
        }
        if (thisTask->frame > 30) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws one sparkle of Sleepel.
 * HOW: Shows seven pictures of the first effect sheet, one each frame, each 32 to the right of
 *      the last. The picture faces the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005893D1 ff7 DrawSleepelSparkle */
void DrawSleepelSparkle(void)
{
    ShownEffectTask *sparkle;
    int unused;

    sparkle = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sleepelSparkleTextureLeft = sparkle->frame * 32;
    sleepelSparkleMatrix = sparkle->valueB;
    sleepelSparkleHeight = sparkle->valueC;
    PlaceBillboard((EffectScratchVector *)((int)sparkle + 4), -(sparkle->valueB >> 4), (PsxMatrix *)&sleepelSparkleMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&sleepelSparkleMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&sleepelSparkleMatrix);
    sleepelSparkleTexture = GetBattleTexture(1, battleResources);
    DrawEffectSprite((SpriteRectRequest *)sleepelSparkleRequest, battleOrderingTable + 112, 12, 0);
    if (!battlePaused) {
        sparkle->frame++;
        if (sparkle->frame >= 7) {
            sparkle->state = 0xffff;
        }
    }
}
