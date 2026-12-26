#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Doom of the Living into the battle's drawings,
 *      unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources. Loads the sounds of the attack too.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004ACD90 ff7 LoadDoomOfTheLivingDrawings */
void LoadDoomOfTheLivingDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !doomOfTheLivingDrawings) {
        setSize = 10;
        fileTable = doomOfTheLivingFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/HITUMETU", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&doomOfTheLivingDrawings, (void *)owner);
        LoadSoundSets(doomOfTheLivingSounds);
    }
}

/* WHAT IT DOES: Starts the effect of Doom of the Living, the limit break of 15 quick blows at
 *      chance targets.
 * HOW: Starts the task and sets the number of the blow and its count of frames to 0.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004ACE31 ff7 StartDoomOfTheLiving */
int StartDoomOfTheLiving(int targetMask, int actor)
{
    StartDoomOfTheLivingTask(targetMask, actor);
    doomOfTheLivingHitDelay = 0;
    doomOfTheLivingBlow = doomOfTheLivingHitDelay;
    return 0;
}

/* WHAT IT DOES: Loads what Doom of the Living needs, starts its task and turns the stage dark
 *      blue.
 * HOW: The stage fades in 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004ACE5F ff7 StartDoomOfTheLivingTask */
void StartDoomOfTheLivingTask(int targetMask, int actor)
{
    EffectTask *task;

    LoadDoomOfTheLivingDrawings();
    doomOfTheLivingTargets = targetMask;
    GetTargetsCentre(targetMask, (PointWork *)doomOfTheLivingCentre);
    task = &effectTasks[StartEffectTask((int)RunDoomOfTheLiving)];
    task->otherActor = actor;
    stageColourGreen = 0;
    stageColourRed = stageColourGreen;
    stageColourBlue = 64;
    FadeStageBrightness(0x1000, 10);
}

/* WHAT IT DOES: Task that runs the 15 blows of Doom of the Living.
 * HOW: A table gives the frame of each blow. The attacker is put at a chance point round the
 *      target of that blow, 1500 beyond the edge of its body, turned to it, and its weapon gets
 *      a green trail. When the frames to the hit have run out, the target shows the hit with a
 *      hit mark, a burst of blood, 30 drops that fly off in all directions, a ring of light,
 *      the sound and a white flash. At frame 170 the stage gets its light back, the sounds are
 *      freed and the task ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004ACED7 ff7 RunDoomOfTheLiving */
void RunDoomOfTheLiving(void)
{
    int projectionUsed;
    s16 ownTurn[2];
    s16 myTurnZ;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *child;
    int notUsed;
    ImpactRecord *impact;
    s16 i;
    s16 oneDistance;
    EffectTask *effect;
    s16 side;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (doomOfTheLivingBlow < 15 && effect->frame == doomOfTheLivingStartFrames[doomOfTheLivingBlow]) {
            doomOfTheLivingActor = effect->otherActor;
            doomOfTheLivingTarget = effectTargetList[doomOfTheLivingBlow];
            doomOfTheLivingPointX = battleActorStates[doomOfTheLivingTarget].x;
            doomOfTheLivingPointY = battleActorStates[doomOfTheLivingTarget].y;
            doomOfTheLivingPointZ = battleActorStates[doomOfTheLivingTarget].z;
            side = rand() % 0x1000;
            oneDistance = battleActorStates[doomOfTheLivingTarget].bodyRadius + 0x5dc;
            doomOfTheLivingActorX = doomOfTheLivingPointX + (PsxSin(side) * oneDistance >> 12);
            doomOfTheLivingActorY = 0;
            doomOfTheLivingActorZ = doomOfTheLivingPointZ + (PsxCos(side) * oneDistance >> 12);
            battleActorStates[effect->otherActor].x = doomOfTheLivingActorX;
            battleActorStates[effect->otherActor].y = doomOfTheLivingActorY;
            battleActorStates[effect->otherActor].z = doomOfTheLivingActorZ;
            battleActorStates[effect->otherActor].turnX = 0;
            battleActorStates[effect->otherActor].turnY = side;
            battleActorStates[effect->otherActor].turnZ = 0;
            doomOfTheLivingHitDelay = doomOfTheLivingHitFrames[doomOfTheLivingBlow] - doomOfTheLivingStartFrames[doomOfTheLivingBlow];
            StartWeaponTrail(doomOfTheLivingActor, battleActorStates[doomOfTheLivingActor].attachPart6, 200, 0x208020, 4, doomOfTheLivingNextFrames[doomOfTheLivingBlow] - doomOfTheLivingStartFrames[doomOfTheLivingBlow]);
        }
        if (doomOfTheLivingHitDelay > 0) {
            doomOfTheLivingHitDelay--;
            if (!doomOfTheLivingHitDelay) {
                impact = NewEffectMessage(10);
                impact->target = doomOfTheLivingTarget;
                impact->angle = doomOfTheLivingBlow;
                StartHitMarkScaled(doomOfTheLivingTarget, 35, 0xc00);
                child = &effectTasks[StartEffectTask((int)UpdateDoomOfTheLivingBurst)];
                GetActorBonePosition(doomOfTheLivingTarget, battleActorStates[doomOfTheLivingTarget].centerPart, (PointWork *)((int)child + 4));
                child->pictureIndex = rand() % 3;
                for (i = 0; i < 30; i++) {
                    child = &effectTasks[StartEffectTask((int)UpdateDoomOfTheLivingDrop)];
                    GetActorBonePosition(doomOfTheLivingTarget, battleActorStates[doomOfTheLivingTarget].centerPart, (PointWork *)((int)child + 4));
                    doomOfTheLivingPointX = 0;
                    doomOfTheLivingPointY = 0;
                    doomOfTheLivingPointZ = rand() % 200 + 200;
                    ownTurn[0] = rand() % 0x1000;
                    ownTurn[1] = rand() % 0x1000;
                    myTurnZ = 0;
                    PsxRotMatrixZYX((ShownEffectTask *)ownTurn, (PsxMatrixNode *)turnMatrix);
                    *(int *)((char *)shiftDepth + 2) = 0;
                    *(int *)((char *)shiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                    *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
                    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                    PsxRotTransSV((EffectScratchVector *)&doomOfTheLivingPointX, (EffectScratchVector *)((int)child + 12), &projectionUsed);
                    child->pictureIndex = rand() % 3;
                }
                child = &effectTasks[StartEffectTask((int)RunDoomOfTheLivingRing)];
                GetActorBonePosition(doomOfTheLivingTarget, battleActorStates[doomOfTheLivingTarget].centerPart, (PointWork *)((int)child + 4));
                child->y = 0;
                PlaySoundSet(GetSoundPan((EffectScratchVector *)&doomOfTheLivingPointX), 0);
                battlePacketPointer = AddScreenColour(128, 128, 128);
                doomOfTheLivingBlow++;
            }
        }
        effect->frame++;
        if (effect->frame == 170) {
            FadeStageBrightness(0, 10);
            effect->state = 0xffff;
            UnloadSoundEffect(341, 15);
            UnloadSoundEffect(322, 15);
        }
    }
}

/* WHAT IT DOES: Task of the burst of blood at a hit of Doom of the Living.
 * HOW: Shows the pictures of one of three animations, chosen by chance when it was started,
 *      once from start to end, three times as large.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AD426 ff7 UpdateDoomOfTheLivingBurst */
void UpdateDoomOfTheLivingBurst(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    doomOfTheLivingBurstSprite = GetSecondOfSet(2, doomOfTheLivingDrawings);
    doomOfTheLivingBurstTexture = GetSpriteOfSet(2, doomOfTheLivingDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    doomOfTheLivingBurstSprite = GetSecondOfSet(doomOfTheLivingBursts[task->pictureIndex], doomOfTheLivingDrawings);
    doomOfTheLivingBurstTexture = GetSpriteOfSet(doomOfTheLivingBursts[task->pictureIndex], doomOfTheLivingDrawings);
    doomOfTheLivingBurstFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&doomOfTheLivingBurstSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && doomOfTheLivingBurstSprite) {
        task->frame++;
        if (task->frame >= doomOfTheLivingBurstSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of a drop of blood at a hit of Doom of the Living.
 * HOW: Flies straight on for 8 frames with one of three pictures, twice as large, while its
 *      colour goes to black.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AD53D ff7 UpdateDoomOfTheLivingDrop */
void UpdateDoomOfTheLivingDrop(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    doomOfTheLivingDropSprite = GetSecondOfSet(3, doomOfTheLivingDrawings);
    doomOfTheLivingDropTexture = GetSpriteOfSet(3, doomOfTheLivingDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    doomOfTheLivingDropFrame = task->stepD;
    doomOfTheLivingDropBlue = 128 - task->frame * 16;
    doomOfTheLivingDropGreen = doomOfTheLivingDropBlue;
    doomOfTheLivingDropRed = doomOfTheLivingDropGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&doomOfTheLivingDropSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that starts the ring of light at a hit of Doom of the Living and then
 *      waits.
 * HOW: Starts the ring at its own place on its first frame and ends after 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AD669 ff7 RunDoomOfTheLivingRing */
void RunDoomOfTheLivingRing(void)
{
    EffectTask *started;
    int unused[2];
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            started = &effectTasks[StartEffectTask((int)UpdateDoomOfTheLivingRing)];
            started->x = oneTask->x;
            started->y = oneTask->y;
            started->z = oneTask->z;
        }
        oneTask->frame++;
        if (oneTask->frame == 12) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the ring of light on the ground at a hit of Doom of the Living.
 * HOW: Two models are drawn with one matrix. For 10 frames they turn, get wide as a sine rises
 *      and sink as they do, and fade to black.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AD70A ff7 UpdateDoomOfTheLivingRing */
void UpdateDoomOfTheLivingRing(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int curUnused[3];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    doomOfTheLivingRingTurnY = task->frame * 512;
    PsxRotMatrix((EffectScratchVector *)doomOfTheLivingRingTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = PsxSin(task->frame * 102) * 0x7f00 >> 12;
    scaleX = scaleZ;
    curScaleY = 0x1800 - (PsxSin(task->frame * 102) << 12 >> 12);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    doomOfTheLivingRingFade = task->frame * 409;
    doomOfTheLivingRingRequest = GetDrawingOfSet(1, doomOfTheLivingDrawings);
    doomOfTheLivingPacket = DrawEffectModel((ModelDrawRequest *)&doomOfTheLivingRingRequest, battleOrderingTable + 112, 12, doomOfTheLivingPacket);
    doomOfTheLivingRingRequest = GetDrawingOfSet(0, doomOfTheLivingDrawings);
    doomOfTheLivingPacket = DrawEffectModel((ModelDrawRequest *)&doomOfTheLivingRingRequest, battleOrderingTable + 112, 12, doomOfTheLivingPacket);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}
