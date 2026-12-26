#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 4 models and sprites from the folder
 *      LIMIT/A_MAX.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00465EE0 ff7 LoadAngermaxDrawings */
void LoadAngermaxDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !angermaxDrawings) {
        fileCount = 4;
        files = angermaxFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/A_MAX", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&angermaxDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Barret's limit break Angermax.
 * HOW: Loads the drawings when they are not there yet, sets the packet memory back to its
 *      beginning and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0; one effect task is running. */
/* @implements 0x00465F70 ff7 PlayAngermax */
int PlayAngermax(int targetMask, int actor)
{
    LoadAngermaxDrawings();
    angermaxPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartAngermax(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Remembers who shoots at whom and starts the task that runs Angermax.
 * HOW: The state of the new task is used as the number of the next shot, so it is set to 0. The
 *      mask of the targets is stored but no routine of the effect reads it.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00465F96 ff7 StartAngermax */
void StartAngermax(int targetMask, int actor)
{
    s16 *shotNumber;

    angermaxTargetMask = targetMask;
    angermaxActor = actor;
    shotNumber = (s16 *)(StartEffectTask((int)RunAngermax) * 32 + (int)&effectTasks[0].state);
    *shotNumber = 0;
}

/* WHAT IT DOES: Runs Angermax frame by frame: each shot flashes at the gun, bursts on its
 *      target and gives the damage of that hit.
 * HOW: Nothing moves on while the battle is paused. The first sound is played in frame 8. A
 *      table gives the frame of every shot; the targets come one after the other from the
 *      target list. For each shot the flash at the gun and the burst are started and the battle
 *      is told which hit it is. The entry 255 of the target list ends the task, and the sound
 *      of the shots is stopped.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the number of
 *        the next shot.
 * Exit: nothing. */
/* @implements 0x00465FD3 ff7 RunAngermax */
void RunAngermax(void)
{
    ImpactRecord *message;
    EffectTask *theTask;
    int unused;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (theTask->frame == 8) {
            PlayEffectSound(40, GetSoundPan((EffectScratchVector *)(angermaxActor * 0x1aec + (int)&battleActorStates[0].x)), 273);
        }
        if (theTask->frame == angermaxShotFrames[theTask->state]) {
            angermaxTarget = effectTargetList[theTask->state];
            if (angermaxTarget != 255) {
                StartEffectTask((int)DrawAngermaxMuzzleFlash);
                StartAngermaxBurst(angermaxTarget);
                message = NewEffectMessage(10);
                message->target = angermaxTarget;
                message->angle = theTask->state;
                theTask->state++;
                PlayEffectSound(41, GetSoundPan((EffectScratchVector *)(angermaxTarget * 0x1aec + (int)&battleActorStates[0].x)), 15);
            } else {
                PlayEffectSound(40, 64, 0);
                theTask->state = 0xffff;
            }
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Starts the burst of one Angermax shot on its target: a flash, a cloud and 15
 *      sparks.
 * HOW: The burst stands at the part of the body that effects are aimed at, moved by up to half
 *      the radius of the body along each axis. Flash and cloud are drawn nearer to the camera
 *      by the radius. Each spark has full red, no blue and a random green part, and flies at
 *      300 to 499 units per frame in a direction that is turned towards the shooter. The two
 *      tests of a constant 0 keep a second, unused speed and angle in the code.
 * Entry: the actor that is hit.
 * Exit: nothing; 17 effect tasks are started. */
/* @implements 0x00466119 ff7 StartAngermaxBurst */
void StartAngermaxBurst(int target)
{
    int speedUsed;
    int rollUsed;
    FadeEffectTask *newTask;
    int index;
    int radius;

    if (!(angermaxHitPointReady & 1)) {
        angermaxHitPointReady |= 1;
        angermaxHitPoint = (PointWork *)GetScratchpad(0);
    }
    GetActorBonePosition(target, battleActorStates[target].centerPart, angermaxHitPoint);
    radius = battleActorStates[target].bodyRadius;
    angermaxHitPoint->x += rand() % (radius / 2 * 2) - radius / 2;
    angermaxHitPoint->y += rand() % (radius / 2 * 2) - radius / 2;
    angermaxHitPoint->z += rand() % (radius / 2 * 2) - radius / 2;
    newTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)DrawAngermaxFlash)];
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)angermaxHitPoint;
    newTask->size = -radius;
    newTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)DrawAngermaxCloud)];
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)angermaxHitPoint;
    newTask->size = -radius;
    for (index = 0; index < 15; index++) {
        newTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)DrawAngermaxSpark)];
        *(Block8 *)((char *)newTask + 4) = *(Block8 *)angermaxHitPoint;
        newTask->sparkRed = 255;
        newTask->sparkGreen = rand() & 0xff;
        newTask->sparkBlue = 0;
        newTask->sparkCode = 98;
        angermaxHitPoint->secondX = rand() & 0xfff;
        angermaxHitPoint->secondY = battleActorStates[angermaxActor].turnY - 0x400;
        if (0) {
            rollUsed = 0x400;
        } else {
            rollUsed = rand() % 256 + 768;
        }
        angermaxHitPoint->secondZ = rollUsed;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)angermaxHitPoint + 8), (PsxMatrix *)((int)angermaxHitPoint + 16));
        if (0) {
            speedUsed = 500;
        } else {
            speedUsed = rand() % 200 + 300;
        }
        angermaxHitPoint->secondX = speedUsed;
        angermaxHitPoint->secondY = 0;
        angermaxHitPoint->secondZ = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)angermaxHitPoint + 16), (EffectScratchVector *)((int)angermaxHitPoint + 8), (PointWork *)((int)newTask + 12));
    }
}

/* WHAT IT DOES: Draws the bright flash of a hit for one frame.
 * HOW: The model faces the camera at half size. The task ends at once when the battle is not
 *      paused.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00466419 ff7 DrawAngermaxFlash */
void DrawAngermaxFlash(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    angermaxFlashModel = GetDrawingOfSet(0, angermaxDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x800, task->valueD);
    angermaxPacketPointer = DrawEffectModel((ModelDrawRequest *)&angermaxFlashModel, battleOrderingTable + 112, 12, angermaxPacketPointer);
    if (!battlePaused) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the cloud of the explosion on a target.
 * HOW: Plays the sprite frame by frame, facing the camera at twice its size, and ends the task
 *      after the last frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046649D ff7 DrawAngermaxCloud */
void DrawAngermaxCloud(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    angermaxCloudAnimation = GetSecondOfSet(3, angermaxDrawings);
    angermaxCloudTexture = GetSpriteOfSet(3, angermaxDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, task->valueD);
    angermaxCloudFrame = task->frame;
    angermaxPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&angermaxCloudAnimation, battleOrderingTable + 112, 12, angermaxPacketPointer);
    if (!battlePaused && angermaxCloudAnimation) {
        task->frame++;
        if (task->frame >= angermaxCloudAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark of a hit and moves it on.
 * HOW: The spark is a small rectangle of 2 by 2 pixels that fades to black in 5 frames. Each
 *      frame it keeps seven eighths of its speed and gets 10 more downwards. It is not drawn
 *      when the projection fails.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; the task ends after 5 frames. */
/* @implements 0x00466574 ff7 DrawAngermaxSpark */
void DrawAngermaxSpark(void)
{
    PsxFaceBytes *packet;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(angermaxSparkWorkReady & 1)) {
        angermaxSparkWorkReady |= 1;
        angermaxSparkWork = (EffectScratchWork *)GetScratchpad(0);
    }
    packet = (PsxFaceBytes *)GetPrimitiveBuffer();
    packet->tag = packet->tag & 0xffffff | 0x3000000;
    packet->code = 96;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    angermaxSparkWork->x = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)task + 4), (ScratchCorners *)((int)packet + 8), (EffectScratchWork *)((int)angermaxSparkWork + 4), (int *)((int)angermaxSparkWork + 8));
    if (!(angermaxSparkWork->z & 0x60000)) {
        packet->tag = 0x3000000;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour((ColourBytes *)((int)task + 20), (task->frame << 12) / 5, (ColourBytes *)((int)packet + 4));
        packet->uv0 = 0x20002;
        SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = 0xffff;
        } else {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepX = task->stepX * 0xe00 >> 12;
            task->stepY = (task->stepY * 0xe00 >> 12) + 10;
            task->stepZ = task->stepZ * 0xe00 >> 12;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the mouth of Barret's gun for one frame.
 * HOW: Two models are drawn, each with its own fixed place on the weapon. The matrix of the
 *      weapon is fetched again before each of them. The task ends in the same frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00466777 ff7 DrawAngermaxMuzzleFlash */
void DrawAngermaxMuzzleFlash(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (!(angermaxMuzzleWorkReady & 1)) {
        angermaxMuzzleWorkReady |= 1;
        angermaxMuzzleWork = (EffectScratchWork *)GetScratchpad(0);
    }
    angermaxMuzzleModelA = GetDrawingOfSet(2, angermaxDrawings);
    angermaxMuzzleModelB = GetDrawingOfSet(1, angermaxDrawings);
    GetActorBoneMatrix(angermaxActor, -1, (PsxTurnMatrix *)(angermaxActor * 64 + (int)actorWeaponMatrices));
    PsxCompMatrix((PsxMatrix *)(angermaxActor * 64 + (int)actorWeaponMatrices), angermaxMuzzleMatrixA, (PsxMatrixNode *)angermaxMuzzleWork);
    PsxSetRotMatrix((PsxTurnMatrix *)angermaxMuzzleWork);
    PsxSetTransMatrix((PsxMatrixNode *)angermaxMuzzleWork);
    angermaxPacketPointer = DrawEffectModel((ModelDrawRequest *)&angermaxMuzzleModelA, battleOrderingTable + 112, 12, angermaxPacketPointer);
    GetActorBoneMatrix(angermaxActor, -1, (PsxTurnMatrix *)(angermaxActor * 64 + (int)actorWeaponMatrices));
    PsxCompMatrix((PsxMatrix *)(angermaxActor * 64 + (int)actorWeaponMatrices), angermaxMuzzleMatrixB, (PsxMatrixNode *)angermaxMuzzleWork);
    PsxSetRotMatrix((PsxTurnMatrix *)angermaxMuzzleWork);
    PsxSetTransMatrix((PsxMatrixNode *)angermaxMuzzleWork);
    angermaxPacketPointer = DrawEffectModel((ModelDrawRequest *)&angermaxMuzzleModelB, battleOrderingTable + 112, 12, angermaxPacketPointer);
    *taskState = 0xffff;
}
