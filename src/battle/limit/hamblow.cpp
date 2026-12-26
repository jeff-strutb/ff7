#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/HAMBLOW.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00467400 ff7 LoadHammerblowDrawings */
void LoadHammerblowDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !hammerblowDrawings) {
        fileCount = 3;
        files = hammerblowFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/HAMBLOW", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&hammerblowDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Barret's limit break Hammerblow.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00467490 ff7 PlayHammerblow */
int PlayHammerblow(int targetMask, int actor)
{
    LoadHammerblowDrawings();
    StartHammerblow(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Hammerblow for every target.
 * HOW: Goes through the targets without a pause between them.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004674AC ff7 StartHammerblow */
void StartHammerblow(int targetMask, int actor)
{
    ForEachTarget(targetMask, actor, 0, (int)StartHammerblowOnTarget);
}

/* WHAT IT DOES: Remembers who strikes whom and starts the task that runs Hammerblow.
 * HOW: The two actors are kept in globals, so there can be only one target at a time.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x004674C8 ff7 StartHammerblowOnTarget */
void StartHammerblowOnTarget(int target, int actor)
{
    int taskAddress;

    hammerblowTarget = target;
    hammerblowActor = actor;
    taskAddress = StartEffectTask((int)RunHammerblow) * 32 + (int)&effectTasks[0].state;
}

/* WHAT IT DOES: Runs Hammerblow frame by frame; when the blow kills, the target is thrown out
 *      of the battle.
 * HOW: Everything happens in frame 15: the scene is laid at the middle of the actor's body and
 *      turned as he is, and the swirl, the rings and the sparks are started. A target that
 *      lives is reported as hit. One that dies gets a task that throws it away from the actor,
 *      500 units up and 500 units away per frame at first; its place, size and flags are kept,
 *      and its shadow is switched off. The task ends after frame 60.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004674FD ff7 RunHammerblow */
void RunHammerblow(void)
{
    MovingEffectTask *newTask;
    EffectTask *mainTask;
    s16 middle[2];
    s16 bodyPlaceZ;

    mainTask = &effectTasks[currentEffectTask];
    if (!(hammerblowActorPlaceReady & 1)) {
        hammerblowActorPlaceReady |= 1;
        hammerblowActorPlace = (PointWork *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, hammerblowSceneMatrix, (PsxMatrixNode *)hammerblowSceneViewMatrix);
    if (battlePaused) {
    } else {
        if (mainTask->frame == 15) {
            PsxRotMatrixYXZ((EffectScratchVector *)(hammerblowActor * 0x1aec + (int)&battleActorStates[0].turnX), (PsxMatrix *)hammerblowSceneMatrix);
            GetActorBonePosition(hammerblowActor, battleActorStates[hammerblowActor].centerPart, hammerblowActorPlace);
            hammerblowSceneX = hammerblowActorPlace->x;
            hammerblowSceneY = 0;
            hammerblowSceneZ = hammerblowActorPlace->z;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHammerblowSwirl)];
            newTask->x = 0;
            newTask->y = 0xfe0c;
            newTask->z = 0xfe0c;
            newTask->stepZ = 0;
            newTask->stepY = 0;
            newTask->stepX = 0;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)hammerblowActorPlace), 355);
        }
        if (mainTask->frame == 15) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartHammerblowSparks)];
        }
        if (mainTask->frame == 15) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartHammerblowRings)];
            newTask->state = 0;
        }
        if (mainTask->frame == 15) {
            if (deathTargets & 1 << hammerblowTarget) {
                GetActorBonePosition(hammerblowTarget, battleActorStates[hammerblowTarget].centerPart, (PointWork *)middle);
                *(Block8 *)hammerblowSavedPlace = *(Block8 *)((char *)battleActorStates + hammerblowTarget * 6892 + 358);
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)ThrowHammerblowTarget)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)battleActorStates + hammerblowTarget * 6892 + 358);
                newTask->stepX = PsxSin(battleActorStates[hammerblowActor].turnY) * -500 >> 12;
                newTask->stepY = 0xfe0c;
                newTask->stepZ = PsxCos(battleActorStates[hammerblowActor].turnY) * -500 >> 12;
                newTask->valueC = PsxSin(battleActorStates[hammerblowTarget].turnY) * (middle[0] - battleActorStates[hammerblowTarget].x) >> 12;
                newTask->stepC = middle[1] - battleActorStates[hammerblowTarget].y;
                newTask->valueD = PsxCos(battleActorStates[hammerblowTarget].turnY) * (bodyPlaceZ - battleActorStates[hammerblowTarget].z) >> 12;
                newTask->target = battleActorStates[hammerblowTarget].scale;
                hammerblowSavedFlags = battleActorStates[hammerblowTarget].displayFlags;
                battleActorStates[hammerblowTarget].displayFlags |= 0x10;
            } else {
                ShowTargetHit(hammerblowTarget);
            }
        }
        if (mainTask->frame == 60) {
            mainTask->state = 0xffff;
        }
        mainTask->frame++;
    }
}

/* WHAT IT DOES: Draws the turning swirl of the blow in front of the actor.
 * HOW: The model grows evenly to an eighth of its size, turns by 32 per frame and fades to
 *      black in 15 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004678F7 ff7 DrawHammerblowSwirl */
void DrawHammerblowSwirl(void)
{
    int theProgress;
    ShownEffectTask *task;
    int frames;
    int size;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(hammerblowSwirlWorkReady & 1)) {
        hammerblowSwirlWorkReady |= 1;
        hammerblowSwirlWork = (ScaleWork *)GetScratchpad(0);
    }
    hammerblowSwirlModel = GetDrawingOfSet(0, hammerblowDrawings);
    frames = task->frame;
    if (frames < 0) {
    } else {
        frames = frames;
        if (frames < 0) {
        } else {
            frames = frames;
            if (frames < 15) {
                theProgress = (frames << 12) / 15;
                hammerblowSwirlFade = theProgress;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    frames = task->frame;
    if (frames < 15) {
        theProgress = (frames << 12) / 15;
        size = theProgress * 512 >> 12;
    } else {
        frames -= 15;
        if (frames < 0) {
        } else {
            frames = frames;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)hammerblowSwirlWork + 16));
    hammerblowSwirlWork->transX = task->x;
    hammerblowSwirlWork->transY = task->y;
    hammerblowSwirlWork->transZ = task->z;
    hammerblowSwirlWork->scaleZ = size;
    hammerblowSwirlWork->scaleY = size;
    hammerblowSwirlWork->scaleX = size;
    PsxScaleMatrix((PsxMatrix *)((int)hammerblowSwirlWork + 16), hammerblowSwirlWork);
    PsxCompMatrix((PsxMatrix *)hammerblowSceneViewMatrix, (char *)((int)hammerblowSwirlWork + 16), (PsxMatrixNode *)((int)hammerblowSwirlWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)hammerblowSwirlWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)hammerblowSwirlWork + 16));
    PsxSetFarColour(0, 0, 0);
    hammerblowPacketPointer = DrawEffectModel((ModelDrawRequest *)&hammerblowSwirlModel, battleOrderingTable + 112, 12, hammerblowPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepZ += 32;
    }
}

/* WHAT IT DOES: Starts three rings, one every 3 frames, each 300 units further from the actor.
 * HOW: The state of the task is the number of the ring.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00467B18 ff7 StartHammerblowRings */
void StartHammerblowRings(void)
{
    MovingEffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(task->frame % 3)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHammerblowRing)];
            newTask->x = 0;
            newTask->y = 0xfe0c;
            newTask->z = task->state * -300 - 500;
            newTask->stepZ = 0;
            newTask->stepY = 0;
            newTask->stepX = 0;
            newTask->target = 512;
            task->state++;
            if (task->state >= 3) {
                task->state = 0xffff;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one ring of the blow.
 * HOW: It grows fast at first and then slower, by a quarter of a sine wave put on its time
 *      twice, and fades to black in 10 frames.
 * Entry: the task slot of the running effect (currentEffectTask); target is the full size.
 * Exit: nothing. */
/* @implements 0x00467BFB ff7 DrawHammerblowRing */
void DrawHammerblowRing(void)
{
    int theProgress;
    int pass;
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    if (!(hammerblowRingWorkReady & 1)) {
        hammerblowRingWorkReady |= 1;
        hammerblowRingWork = (ScaleWork *)GetScratchpad(0);
    }
    hammerblowRingModel = GetDrawingOfSet(1, hammerblowDrawings);
    frames = task->frame;
    if (frames < 0) {
    } else {
        frames = frames;
        if (frames < 0) {
        } else {
            frames = frames;
            if (frames < 10) {
                theProgress = (frames << 12) / 10;
                hammerblowRingFade = theProgress;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    frames = task->frame;
    if (frames < 10) {
        theProgress = (frames << 12) / 10;
        for (pass = 0; pass < 2; pass++) {
            theProgress = PsxSin(theProgress / 4);
        }
        size = task->target * theProgress >> 12;
    } else {
        frames -= 10;
        if (frames < 0) {
        } else {
            frames = frames;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)hammerblowRingWork + 16));
    hammerblowRingWork->transX = task->x;
    hammerblowRingWork->transY = task->y;
    hammerblowRingWork->transZ = task->z;
    hammerblowRingWork->scaleZ = size;
    hammerblowRingWork->scaleY = size;
    hammerblowRingWork->scaleX = size;
    PsxScaleMatrix((PsxMatrix *)((int)hammerblowRingWork + 16), hammerblowRingWork);
    PsxCompMatrix((PsxMatrix *)hammerblowSceneViewMatrix, (char *)((int)hammerblowRingWork + 16), (PsxMatrixNode *)((int)hammerblowRingWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)hammerblowRingWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)hammerblowRingWork + 16));
    PsxSetFarColour(0, 0, 0);
    hammerblowPacketPointer = DrawEffectModel((ModelDrawRequest *)&hammerblowRingModel, battleOrderingTable + 112, 12, hammerblowPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts two sparks per frame for 5 frames round the point of the blow.
 * HOW: They start on a circle of radius 100 and are turned outwards. The test of a constant 0
 *      keeps a second, unused angle in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00467E44 ff7 StartHammerblowSparks */
void StartHammerblowSparks(void)
{
    int tilt;
    MovingEffectTask *spark;
    int curAmount;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    curAmount = (task->frame * 512 & 0xff) + 512;
    while (curAmount >= 256) {
        spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHammerblowSpark)];
        angle = rand() & 0xfff;
        spark->x = PsxSin(angle) * 100 >> 12;
        spark->y = (PsxCos(angle) * 100 >> 12) - 500;
        spark->z = 0xfe0c;
        if (0) {
            tilt = -448;
        } else {
            tilt = rand() % 128 - 576;
        }
        spark->stepX = tilt;
        spark->stepY = 0;
        spark->stepZ = angle;
        spark->target = 0x2000;
        curAmount -= 256;
    }
    task->frame++;
    if (task->frame >= 5) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark of the blow.
 * HOW: It leans by its own angle and is turned to its place on the circle; the sprite is played
 *      frame by frame.
 * Entry: the task slot of the running effect (currentEffectTask); stepX and stepZ are the
 *        turns, target the size.
 * Exit: nothing; the task ends after the last frame of the sprite. */
/* @implements 0x00467F85 ff7 DrawHammerblowSpark */
void DrawHammerblowSpark(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(hammerblowSparkWorkReady & 1)) {
        hammerblowSparkWorkReady |= 1;
        hammerblowSparkWork = (EffectScratchVector *)GetScratchpad(0);
    }
    hammerblowSparkAnimation = GetSecondOfSet(2, hammerblowDrawings);
    hammerblowSparkTexture = GetSpriteOfSet(2, hammerblowDrawings);
    hammerblowSparkWork->x = task->stepX;
    hammerblowSparkWork->y = 0;
    hammerblowSparkWork->z = 0;
    PsxRotMatrixYXZ(hammerblowSparkWork, (PsxMatrix *)((int)hammerblowSparkWork + 24));
    PsxRotMatrixZ(task->stepZ, (PsxMatrix *)((int)hammerblowSparkWork + 24));
    hammerblowSparkWork->farMatrixX = task->x;
    hammerblowSparkWork->farMatrixY = task->y;
    hammerblowSparkWork->farMatrixZ = task->z;
    hammerblowSparkWork->scaleZ = task->target;
    hammerblowSparkWork->scaleY = hammerblowSparkWork->scaleZ;
    hammerblowSparkWork->scaleX = hammerblowSparkWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)hammerblowSparkWork + 24), (ScaleWork *)((int)hammerblowSparkWork + 8));
    PsxCompMatrix((PsxMatrix *)hammerblowSceneViewMatrix, (char *)((int)hammerblowSparkWork + 24), (PsxMatrixNode *)((int)hammerblowSparkWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)hammerblowSparkWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)hammerblowSparkWork + 24));
    hammerblowSparkFrame = task->frame;
    hammerblowPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hammerblowSparkAnimation, battleOrderingTable + 112, 12, hammerblowPacketPointer);
    if (!battlePaused && hammerblowSparkAnimation) {
        task->frame++;
        if (task->frame >= hammerblowSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Throws the target away, turns and shrinks it, and puts it back at the end.
 * HOW: For 20 frames the place moves by its speed, 30 more is added to the speed down each
 *      frame, the unit turns by 512 of 4096, and its size goes to 0. The turn is made about the
 *      point in valueC, stepC and valueD, the middle of the body. At frame 20 the saved place,
 *      size and state are restored. A flat model is drawn on the ground under the unit, its
 *      shadow.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00468186 ff7 ThrowHammerblowTarget */
void ThrowHammerblowTarget(void)
{
    int spare;
    MovingEffectTask *flight;

    flight = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(hammerblowThrowWorkReady & 1)) {
        hammerblowThrowWorkReady |= 1;
        hammerblowThrowWork = (PointWork *)GetScratchpad(0);
    }
    if (battleResources) {
        hammerblowShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        hammerblowShadowModel = 0;
    }
    if (!battlePaused) {
        flight->frame++;
        if (flight->frame >= 20) {
            battleActorStates[hammerblowTarget].scale = flight->target;
            *(Block8 *)((char *)battleActorStates + hammerblowTarget * 6892 + 358) = *(Block8 *)hammerblowSavedPlace;
            battleActorStates[hammerblowTarget].turnZ = 0;
            battleActorStates[hammerblowTarget].displayFlags = hammerblowSavedFlags;
            EndActorSpecialLook(hammerblowTarget);
            flight->state = 0xffff;
            return;
        }
        flight->x += flight->stepX;
        flight->y += flight->stepY;
        flight->z += flight->stepZ;
        flight->stepY += 30;
        battleActorStates[hammerblowTarget].turnZ += 512;
    }
    hammerblowThrowWork->x = flight->valueC;
    hammerblowThrowWork->y = flight->stepC;
    hammerblowThrowWork->z = flight->valueD;
    PsxRotMatrixYXZ((EffectScratchVector *)(hammerblowTarget * 0x1aec + (int)&battleActorStates[0].turnX), (PsxMatrix *)((int)hammerblowThrowWork + 8));
    PsxApplyMatrixSV((PsxMatrix *)((int)hammerblowThrowWork + 8), (EffectScratchVector *)hammerblowThrowWork, hammerblowThrowWork);
    battleActorStates[hammerblowTarget].x = flight->x - hammerblowThrowWork->x + flight->valueC;
    battleActorStates[hammerblowTarget].y = flight->y - hammerblowThrowWork->y + flight->stepC;
    battleActorStates[hammerblowTarget].z = flight->z - hammerblowThrowWork->z + flight->valueD;
    battleActorStates[hammerblowTarget].scale = flight->target + (0 - flight->target) * flight->frame / 20;
    hammerblowShadowScaleX = battleActorStates[hammerblowTarget].shadowScaleX * battleActorStates[hammerblowTarget].scale >> 12;
    hammerblowShadowScaleZ = battleActorStates[hammerblowTarget].shadowScaleZ * battleActorStates[hammerblowTarget].scale >> 12;
    hammerblowShadowX = flight->x;
    hammerblowShadowY = 0;
    hammerblowShadowZ = flight->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&hammerblowShadowScaleX, (PsxMatrixNode *)((int)hammerblowThrowWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)hammerblowThrowWork + 8));
    PsxSetTransMatrix((PsxMatrixNode *)((int)hammerblowThrowWork + 8));
    hammerblowPacketPointer = DrawEffectModel((ModelDrawRequest *)&hammerblowShadowModel, battleOrderingTable + 0x4078, 0, hammerblowPacketPointer);
}
