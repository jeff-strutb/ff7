#include "game.h"

/* WHAT IT DOES: Loads the model and pictures of the enemy attack that blows sand over the
 *      targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the five files of the folder SPECIAL/SUNA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the sand is loaded. */
/* @implements 0x0055A680 ff7 LoadSandBlastEffect */
void LoadSandBlastEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !sandBlastSet) {
        myDrawingCount = 5;
        drawings = sandBlastFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SUNA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&sandBlastSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Does nothing. Nothing calls it.
 * HOW: Its body is empty.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0055A710 ff7 DoNothingForSandBlast */
void DoNothingForSandBlast(void)
{
}

/* WHAT IT DOES: Starts the enemy attack that blows sand over the targets, with its sound.
 * HOW: Sets the packet pointer to the start of the packet buffer, the light of the cloud to 0
 *      and its size to the start, and frees the 200 grains. One blast serves all targets: it
 *      goes from a point on the attacker to the middle of the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055A715 ff7 StartSandBlastEffect */
void StartSandBlastEffect(int targets, int attacker)
{
    int newTask;
    s16 grain;

    LoadSandBlastEffect();
    sandBlastPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    sandCloudLight = 0;
    sandCloudScaleX = 0x1a00;
    sandCloudScaleY = 0x1000;
    sandCloudScaleZ = 0x1a00;
    for (grain = 0; grain < 200; grain++) {
        sandGrains[grain].used = 0;
    }
    sandBlastTargets = targets;
    newTask = StartEffectTask((int)RunSandBlast) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
    PlayBattleSoundAtActor(105, attacker, 64);
}

/* WHAT IT DOES: Directs the sand, the sparks on the targets and the hits.
 * HOW: Frame 0 starts the grains, which fly level and need 20 frames to the targets, and the
 *      cloud, which is as long as the way measured against 2800. Frames 32 to 38 show two
 *      sparks a frame on each target, frame 35 shows the hits. Ends on frame 50; halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055A7F3 ff7 RunSandBlast */
void RunSandBlast(void)
{
    MovingEffectTask *newTask;
    s16 i;
    int notUsed;
    s16 targetNow;
    s16 oneDistance;
    MovingEffectTask *self;
    s16 oneWayX;
    s16 wayZ;
    s16 direction;

    self = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!self->frame) {
            direction = PsxArcTan(self->stepX - self->x, self->stepZ - self->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSandGrains)];
            newTask->x = self->x;
            newTask->y = self->y;
            newTask->z = self->z;
            newTask->stepX = (self->stepX - self->x) / 20;
            newTask->stepY = 0;
            newTask->stepZ = (self->stepZ - self->z) / 20;
            newTask->valueC = direction;
            newTask->stepD = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSandCloud)];
            newTask->x = self->x;
            newTask->y = self->y;
            newTask->z = self->z;
            newTask->stepZ = 0x400;
            newTask->stepY = direction - 0x400;
            oneWayX = self->stepX - self->x;
            wayZ = self->stepZ - self->z;
            oneDistance = PsxSquareRoot0(oneWayX * oneWayX + wayZ * wayZ);
            newTask->valueD = oneDistance * 0x1500 / 0xaf0;
            newTask->stepD = 0;
        }
        if (self->frame == 35) {
            for (targetNow = 0; targetNow < 10; targetNow++) {
                if (sandBlastTargets & 1 << targetNow) {
                    ShowTargetHit(targetNow);
                }
            }
        }
        if (self->frame > 31 && self->frame < 39) {
            for (targetNow = 0; targetNow < 10; targetNow++) {
                if (sandBlastTargets & 1 << targetNow) {
                    for (i = 0; i < 2; i++) {
                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSandBlastSpark)];
                        GetActorBonePosition(targetNow, battleActorStates[targetNow].centerPart, (PointWork *)((int)newTask + 4));
                        newTask->x += rand() % 1000 - 500;
                        newTask->y += rand() % 1000 - 500;
                        newTask->z += rand() % 1000 - 500;
                        newTask->stepC = rand() & 3;
                    }
                }
            }
        }
        self->frame++;
        if (self->frame == 50) {
            self->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark on a target of the sand.
 * HOW: The kind picks one of four sprites; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055AB85 ff7 DrawSandBlastSpark */
void DrawSandBlastSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    sandBlastSparkFrame = task->frame;
    sandBlastSparkAnimation = GetSecondOfSet(sandBlastSparkSprites[task->stepC], sandBlastSet);
    sandBlastSparkTexture = GetSpriteOfSet(sandBlastSparkSprites[task->stepC], sandBlastSet);
    sandBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sandBlastSparkAnimation, battleOrderingTable + 112, 12, sandBlastPacketPointer);
    if (!battlePaused && sandBlastSparkAnimation) {
        task->frame++;
        if (task->frame >= sandBlastSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the grains of sand that fly from the attacker to the targets.
 * HOW: Frames 1 to 39 add eight grains each, at a random angle and distance around the way.
 *      Every grain turns by 128 a frame around the way and is freed after 25 frames. The cone
 *      they fill gets wider with time. The task ends when no grain is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055AC6F ff7 RunSandGrains */
void RunSandGrains(void)
{
    SandGrain *grain;
    s16 thisLiveCount;
    s16 i;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawSandGrains(ownTask);
    if (battlePaused) {
    } else {
        ownTask->stepD += 8;
        if (ownTask->frame > 0 && ownTask->frame < 40) {
            for (i = 0; i < 8; i++) {
                grain = TakeSandGrain();
                if (grain) {
                    grain->distance = rand() % 512;
                    grain->angle = rand() & 0xfff;
                }
            }
        }
        i = 0;
        for (thisLiveCount = 0; i < 200; i++) {
            if (sandGrains[i].used) {
                thisLiveCount++;
                sandGrains[i].angle -= 128;
                sandGrains[i].age++;
                if (sandGrains[i].age == 25) {
                    sandGrains[i].used = 0;
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame > 40 && !thisLiveCount) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free grain of sand and takes it.
 * HOW: Looks through the 200 grains from the start, marks the first free one as used and clears
 *      its age.
 * Entry: none.
 * Exit: the grain, or 0 when all are in use. */
/* @implements 0x0055ADF5 ff7 TakeSandGrain */
SandGrain *TakeSandGrain(void)
{
    s16 grain;

    for (grain = 0; grain < 200; grain++) {
        if (!sandGrains[grain].used) {
            sandGrains[grain].used = 1;
            sandGrains[grain].age = 0;
            return &sandGrains[grain];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws all grains of sand in flight as yellow dots.
 * HOW: Works out the place of each grain from its angle, its distance and its age: it goes away
 *      from the way as it gets older. Each grain is one blended dot that fades in the last
 *      eight of its 25 frames. The count of the grains drawn is not used.
 * Entry: the task of the grains, with the start, the movement, the direction and the width of
 *        the cone.
 * Exit: nothing. */
/* @implements 0x0055AE5A ff7 DrawSandGrains */
void DrawSandGrains(MovingEffectTask *grainTask)
{
    s16 turnAngles[2];
    s16 angleZ;
    int curFlag;
    s16 thisPlace[2];
    s16 grainZ;
    s16 myDrawnCount;
    PsxPacket *dot;
    int averageDepth;
    s16 brightness;
    int wayMatrix[4];
    int shift[2];
    int shiftZ[2];
    s16 theI;
    int interpolation;

    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = grainTask->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)wayMatrix);
    *(int *)((char *)shiftZ + 2) = 0;
    *(int *)((char *)shift + 6) = *(int *)((char *)shiftZ + 2);
    *(int *)((char *)shift + 2) = *(int *)((char *)shift + 6);
    theI = 0;
    for (myDrawnCount = 0; theI < 200; theI++) {
        if (sandGrains[theI].used) {
            myDrawnCount++;
            thisPlace[0] = PsxCos(sandGrains[theI].angle) * sandGrains[theI].distance * sandGrains[theI].age / 20 * (grainTask->stepD + 256) >> 20;
            thisPlace[1] = PsxSin(sandGrains[theI].angle) * sandGrains[theI].distance * sandGrains[theI].age / 20 * (grainTask->stepD + 256) >> 20;
            grainZ = 0;
            PsxSetRotMatrix((PsxTurnMatrix *)wayMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)wayMatrix);
            PsxRotTransSV((EffectScratchVector *)thisPlace, (EffectScratchVector *)thisPlace, &curFlag);
            thisPlace[0] += grainTask->x + grainTask->stepX * sandGrains[theI].age;
            thisPlace[1] += grainTask->y + grainTask->stepY * sandGrains[theI].age;
            grainZ += grainTask->z + grainTask->stepZ * sandGrains[theI].age;
            PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
            UpdateGteMatrices();
            dot = (PsxPacket *)sandBlastPacketPointer;
            dot->tag = dot->tag & 0xffffff | 0x2000000;
            dot->code = 104;
            dot->code = 106;
            averageDepth = PsxTransformCorner0((ScratchCorners *)thisPlace, (int)&interpolation, &curFlag);
            brightness = sandGrains[theI].age < 17 ? 8 : 25 - sandGrains[theI].age;
            dot->red = brightness * 128 >> 3;
            dot->green = brightness * 128 >> 3;
            dot->blue = 0 * interpolation >> 3;
            DrawPsxPrimitive(dot);
        }
    }
}

/* WHAT IT DOES: Draws the cloud of sand that reaches from the attacker to the targets.
 * HOW: The model turns around the way by 128 a frame, is as long as the way and gets wider with
 *      time. Its light goes up by eight steps and, after frame 45, down by seven. Ends on frame
 *      53.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055B113 ff7 DrawSandCloud */
void DrawSandCloud(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed[4];
    MovingEffectTask *ownTask;
    int screenMatrix[8];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    sandCloudModel = GetDrawingOfSet(0, sandBlastSet);
    ownTask->stepX = -ownTask->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ownTask + 12), (PsxMatrix *)turnMatrix);
    sandCloudScaleY = ownTask->valueD;
    sandCloudScaleZ = (ownTask->stepD + 256) * 0x1a00 >> 8;
    sandCloudScaleX = sandCloudScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&sandCloudScaleX);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    sandCloudFade = sandCloudLight * 16;
    sandBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sandCloudModel, battleOrderingTable + 112, 12, sandBlastPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->stepD += 8;
        if (ownTask->frame < 8) {
            sandCloudLight++;
        }
        if (ownTask->frame > 45) {
            sandCloudLight--;
        }
        ownTask->frame++;
        if (ownTask->frame == 53) {
            ownTask->state = 0xffff;
        }
    }
}
