#include "game.h"

/* WHAT IT DOES: Loads the two sprites and one model of the spell Bolt.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/THUNDER with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Bolt is loaded. */
/* @implements 0x005B8DA0 ff7 LoadBolt1Effect */
void LoadBolt1Effect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bolt1Drawings) {
        fileCount = 3;
        files = bolt1Files;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/THUNDER", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bolt1Drawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bolt.
 * HOW: Loads the drawings if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B8E30 ff7 StartBolt1Effect */
void StartBolt1Effect(int targets, int caster)
{
    LoadBolt1Effect();
    StartBolt1Tasks(targets, caster);
}

/* WHAT IT DOES: Starts Bolt on every target of the spell.
 * HOW: The targets follow each other with a pause of two frames.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B8E4A ff7 StartBolt1Tasks */
void StartBolt1Tasks(int targets, int caster)
{
    ForEachTarget(targets, caster, 2, (int)StartBolt1OnTarget);
}

/* WHAT IT DOES: Starts the lightning of Bolt on one target and plays its sound.
 * HOW: Aims at the body part effects are aimed at. The target's radius is kept, below 0, to
 *      bring the pictures nearer to the camera than the target. The sound comes from the side
 *      where the target stands.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005B8E66 ff7 StartBolt1OnTarget */
void StartBolt1OnTarget(int target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBolt1)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->valueC = target;
    task->valueE = -battleActorStates[target].bodyRadius;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 11);
}

/* WHAT IT DOES: Directs Bolt on one target: the flash, a ring on the ground and the sparks.
 * HOW: Frame 0 starts the flash and the ring on the ground and shows the hit. Frames 2 to 15
 *      each start a spark at a random place within 500 of the target, mirrored by chance. Then
 *      the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B8EED ff7 RunBolt1 */
void RunBolt1(void)
{
    ShownEffectTask *part;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (!theTask->frame) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt1Flash)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
            part->y = 0;
            part->valueE = theTask->valueE;
            ShowTargetHit(theTask->valueC);
        }
        if (!theTask->frame) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt1Ring)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
            part->y = 0;
            part->stepC = 0x1000;
            part->valueD = 512;
            part->valueE = theTask->valueE;
        }
        if (theTask->frame >= 2) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt1Spark)];
            part->x = theTask->x + rand() % 1000 + (-500);
            part->y = theTask->y + rand() % 1000 + (-500);
            part->z = theTask->z + rand() % 1000 + (-500);
            part->stepD = rand() & 3;
            part->valueE = theTask->valueE;
        }
        if (theTask->frame++ == 15) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring of light that spreads over the ground.
 * HOW: The matrix lays the model flat and holds its size, which grows by an eighth of the model
 *      each frame. Full light for 8 frames, then it fades by 16 each frame; the task ends on
 *      frame 16.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B90B1 ff7 DrawBolt1Ring */
void DrawBolt1Ring(void)
{
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bolt1RingModel = GetDrawingOfSet(2, bolt1Drawings);
    if (task->frame < 8) {
        bolt1RingFade = 128;
    } else if (task->frame < 16) {
        bolt1RingFade = 128 - (task->frame - 8) * 16;
    } else {
        task->state = 0xffff;
        return;
    }
    bolt1RingMatrixM21 = task->stepC;
    bolt1RingMatrix = bolt1RingMatrixM21;
    bolt1RingMatrixM12 = -task->stepC;
    bolt1RingMatrixX = task->x;
    bolt1RingMatrixY = task->y;
    bolt1RingMatrixZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&bolt1RingMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    bolt1PacketPointer = DrawEffectModel((ModelDrawRequest *)&bolt1RingModel, battleOrderingTable + 112, 12, bolt1PacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepC += task->valueD;
    }
}

/* WHAT IT DOES: Draws the lightning that strikes the target.
 * HOW: Shows the frames of the sprite, two frames of the battle each, at twice its size and
 *      facing the camera. The task ends after 9 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B9205 ff7 DrawBolt1Flash */
void DrawBolt1Flash(void)
{
    EffectTask *flash;

    flash = &effectTasks[currentEffectTask];
    bolt1FlashAnimation = GetSecondOfSet(0, bolt1Drawings);
    bolt1FlashTexture = GetSpriteOfSet(0, bolt1Drawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), 0x2000, flash->target);
    bolt1FlashFrame = flash->frame >> 1;
    bolt1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt1FlashAnimation, battleOrderingTable + 112, 12, bolt1PacketPointer);
    if (!battlePaused && flash->frame++ == 8) {
        flash->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark near the target.
 * HOW: Shows one picture of the sprite each frame at twice its size, mirrored to the side or
 *      upside down by two bits. The task ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B92CD ff7 DrawBolt1Spark */
void DrawBolt1Spark(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *spark;

    spark = &effectTasks[currentEffectTask];
    bolt1SparkAnimation = GetSecondOfSet(1, bolt1Drawings);
    bolt1SparkTexture = GetSpriteOfSet(1, bolt1Drawings);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)spark + 4), 0x2000, spark->target);
    if (spark->pictureIndex & 1) {
        matrix->m00 = -matrix->m00;
    }
    if (spark->pictureIndex & 2) {
        matrix->m11 = -matrix->m11;
    }
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    bolt1SparkFrame = spark->frame;
    bolt1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt1SparkAnimation, battleOrderingTable + 112, 12, bolt1PacketPointer);
    if (!battlePaused && spark->frame++ == 7) {
        spark->state = 0xffff;
    }
}
