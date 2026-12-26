#include "game.h"

/* WHAT IT DOES: Loads the four sprites and one model of the spell Bolt2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/THUNDERA with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Bolt2 is loaded. */
/* @implements 0x005B84E0 ff7 LoadBolt2Effect */
void LoadBolt2Effect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bolt2Drawings) {
        fileCount = 5;
        files = bolt2Files;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/THUNDERA", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bolt2Drawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bolt2.
 * HOW: Loads the drawings if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B8570 ff7 StartBolt2Effect */
void StartBolt2Effect(int targets, int caster)
{
    LoadBolt2Effect();
    StartBolt2Tasks(targets, caster);
}

/* WHAT IT DOES: Starts Bolt2 on every target of the spell and plays its sound.
 * HOW: The targets follow each other with a pause of two frames. One sound comes from the side
 *      where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B858A ff7 StartBolt2Tasks */
void StartBolt2Tasks(int targets, int caster)
{
    ForEachTarget(targets, caster, 2, (int)StartBolt2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 12);
}

/* WHAT IT DOES: Starts the lightning of Bolt2 on one target.
 * HOW: Aims at the body part effects are aimed at. The target's radius is kept, below 0, to
 *      bring the pictures nearer to the camera than the target.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005B85BF ff7 StartBolt2OnTarget */
void StartBolt2OnTarget(int target)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBolt2)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->valueC = -battleActorStates[target].bodyRadius;
    task->stepX = target;
}

/* WHAT IT DOES: Directs Bolt2 on one target: the flash, rings on the ground, sparks and
 *      electricity on the body.
 * HOW: Frame 1 starts the flash and shows the hit. Every second frame up to frame 20 starts a
 *      ring on the ground within 1000 of the target. Frame 8 starts the electricity. Each frame
 *      up to 15 starts a spark within 500, of a chance kind. The task ends after frame 20.
 *      Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B862A ff7 RunBolt2 */
void RunBolt2(void)
{
    ShownEffectTask *part;
    MovingEffectTask *theTask;

    theTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (theTask->frame == 1) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt2Flash)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
            part->y = 0;
            part->valueC = theTask->valueC;
            ShowTargetHit(theTask->stepX);
        }
        if (theTask->frame >= 0 && (theTask->frame <= 20 && !(theTask->frame & 1))) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt2Ring)];
            part->x = theTask->x + rand() % 0x7d0 + (-1000);
            part->y = 0;
            part->z = theTask->z + rand() % 0x7d0 + (-1000);
            part->stepY = 0x1000;
            part->stepZ = 0x800;
        }
        if (theTask->frame == 8) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt2BodySparks)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
            part->valueC = theTask->valueC;
        }
        if (theTask->frame >= 0 && theTask->frame <= 15) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt2Spark)];
            part->x = theTask->x + rand() % 1000 + (-500);
            part->y = theTask->y + rand() % 1000 + (-500);
            part->z = theTask->z + rand() % 1000 + (-500);
            part->valueB = rand() & 7;
            part->valueC = theTask->valueC;
        }
        if (theTask->frame++ == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring of light that spreads over the ground.
 * HOW: The matrix lays the model flat and holds its size. The ring grows by half the model at
 *      first, by a quarter less each frame, and fades by 16 each frame. The task ends after 8
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B888C ff7 DrawBolt2Ring */
void DrawBolt2Ring(void)
{
    s16 brightness;
    s16 theRingMatrix[2];
    s16 thisMatrixTerms1[2];
    s16 termsC[2];
    s16 matrixTerms3[2];
    s16 matrixShift[4];
    int shiftZ[2];
    ShownEffectTask *ringUsed;
    ModelDrawRequest *curDrawRequest;

    ringUsed = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curDrawRequest = (ModelDrawRequest *)GetScratchpad(0);
    brightness = 128 - ringUsed->frame * 16;
    matrixTerms3[1] = ringUsed->stepY;
    theRingMatrix[0] = matrixTerms3[1];
    termsC[1] = -ringUsed->stepY;
    matrixShift[0] = 0;
    matrixTerms3[0] = matrixShift[0];
    termsC[0] = matrixTerms3[0];
    thisMatrixTerms1[1] = termsC[0];
    thisMatrixTerms1[0] = thisMatrixTerms1[1];
    theRingMatrix[1] = thisMatrixTerms1[0];
    *(int *)((char *)matrixShift + 2) = ringUsed->x;
    *(int *)((char *)matrixShift + 6) = ringUsed->y;
    *(int *)((char *)shiftZ + 2) = ringUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)theRingMatrix, (PsxMatrixNode *)theRingMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)theRingMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)theRingMatrix);
    curDrawRequest->flags = 8;
    curDrawRequest->textureScroll = 0;
    curDrawRequest->fade = brightness;
    curDrawRequest->texturePage = 32;
    curDrawRequest->palette = 0;
    curDrawRequest->model = GetDrawingOfSet(4, bolt2Drawings);
    bolt2PacketPointer = DrawEffectModel(curDrawRequest, battleOrderingTable + 112, 12, bolt2PacketPointer);
    if (!battlePaused) {
        ringUsed->stepY += ringUsed->stepZ;
        ringUsed->stepZ -= ringUsed->stepZ >> 2;
        if (ringUsed->frame++ == 7) {
            ringUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the lightning that strikes the target.
 * HOW: Shows the first frame of the sprite at twice its size, facing the camera, and lets it
 *      fade by 64 each frame. The task ends after 4 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B8A2D ff7 DrawBolt2Flash */
void DrawBolt2Flash(void)
{
    SpriteFrameRequest *drawRequest;
    ShownEffectTask *flash;

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    drawRequest = (SpriteFrameRequest *)GetScratchpad(0);
    drawRequest->animation = GetSecondOfSet(0, bolt2Drawings);
    drawRequest->texture = GetSpriteOfSet(0, bolt2Drawings);
    drawRequest->frame = 0;
    drawRequest->blue = 255 - flash->frame * 64;
    drawRequest->green = drawRequest->blue;
    drawRequest->red = drawRequest->green;
    drawRequest->code = 44;
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), 0x2000, flash->valueC);
    bolt2PacketPointer = DrawEffectSpriteFrame(drawRequest, battleOrderingTable + 112, 12, bolt2PacketPointer);
    if (!battlePaused && flash->frame++ == 3) {
        flash->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the electricity that runs over the target.
 * HOW: Shows the frames of the sprite, two frames of the battle each, at three times its size
 *      and facing the camera. The task ends after 16 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B8B32 ff7 DrawBolt2BodySparks */
void DrawBolt2BodySparks(void)
{
    ShownEffectTask *sparks;

    sparks = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bolt2BodySparksAnimation = GetSecondOfSet(3, bolt2Drawings);
    bolt2BodySparksTexture = GetSpriteOfSet(3, bolt2Drawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)sparks + 4), 0x3000, sparks->valueC);
    bolt2BodySparksFrame = sparks->frame >> 1;
    bolt2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt2BodySparksAnimation, battleOrderingTable + 112, 12, bolt2PacketPointer);
    if (!battlePaused && sparks->frame++ == 15) {
        sparks->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark near the target.
 * HOW: Three chance bits choose the picture: one mirrors it to the side, one upside down, and
 *      one chooses between two sprites. It is drawn at twice its size, moved towards the camera
 *      by the target's radius along the depth. The task ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B8BFA ff7 DrawBolt2Spark */
void DrawBolt2Spark(void)
{
    EffectScratchWork *request;
    int clipFlag;
    ShownEffectTask *theSpark;

    theSpark = (ShownEffectTask *)&effectTasks[currentEffectTask];
    request = (EffectScratchWork *)GetScratchpad(0);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)theSpark + 4), (EffectScratchWork *)bolt2SparkPlace, &clipFlag);
    bolt2SparkDepth += theSpark->valueC;
    if (theSpark->valueB & 1) {
        bolt2SparkMatrix = 0xe000;
    } else {
        bolt2SparkMatrix = 0x2000;
    }
    if (theSpark->valueB & 2) {
        bolt2SparkHeight = 0xe000;
    } else {
        bolt2SparkHeight = 0x2000;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&bolt2SparkMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bolt2SparkMatrix);
    if (theSpark->valueB & 4) {
        request->x = (int)GetSecondOfSet(1, bolt2Drawings);
        request->y = (int)GetSpriteOfSet(1, bolt2Drawings);
    } else {
        request->x = (int)GetSecondOfSet(2, bolt2Drawings);
        request->y = (int)GetSpriteOfSet(2, bolt2Drawings);
    }
    request->z = 0x2c808080;
    request->spriteFrame = theSpark->frame;
    bolt2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)request, battleOrderingTable + 112, 12, bolt2PacketPointer);
    if (!battlePaused && theSpark->frame++ == 7) {
        theSpark->state = 0xffff;
    }
}
