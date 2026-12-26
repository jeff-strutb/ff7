#include "game.h"

/* WHAT IT DOES: Loads the drawings of the breath of snow: 2 models and one sprite from the
 *      folder SPECIAL/COLD1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0054C850 ff7 LoadSnowBreathDrawings */
void LoadSnowBreathDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !snowBreathDrawings) {
        fileCount = 3;
        files = snowBreathFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/COLD1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&snowBreathDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the breath of snow, an attack of an enemy: a stream of snow blows at the
 *      target and ice forms there.
 * HOW: Loads the drawings when needed, sets the packet memory back to its beginning and size,
 *      brightness and fade to their first values. The targets follow each other with a pause of
 *      4. All 200 snowflakes are marked as free.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054C8E0 ff7 PlaySnowBreath */
void PlaySnowBreath(int targetMask, int attacker)
{
    s16 index;

    LoadSnowBreathDrawings();
    snowBreathPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    snowBreathSwirlBrightness = 0;
    snowBreathSwirlScaleX = 0x1a00;
    snowBreathSwirlScaleY = 0x1000;
    snowBreathSwirlScaleZ = 0x1a00;
    snowBreathIceFadeSteps = 0;
    ForEachTarget(targetMask, attacker, 4, (int)StartSnowBreathOnTarget);
    PlayBattleSoundAtActor(176, attacker, 64);
    for (index = 0; index < 200; index++) {
        snowBreathFlakes[index].active = 0;
    }
}

/* WHAT IT DOES: Starts the task of the breath of snow for one target.
 * HOW: The task keeps the place where the breath leaves the attacker and, where other tasks
 *      hold their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054C982 ff7 StartSnowBreathOnTarget */
void StartSnowBreathOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunSnowBreath)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the breath of snow on one target frame by frame.
 * HOW: Frame 0 starts the snowflakes, which need 20 frames to the target, and the swirl around
 *      them, stretched to the distance. Frame 20 starts the ice behind the target. Hits show in
 *      frames 37 to 43. Frame 40 tells the battle of the hit; the task ends at 50.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054C9F8 ff7 RunSnowBreath */
void RunSnowBreath(void)
{
    MovingEffectTask *newTask;
    int ownUnused;
    s16 index;
    s16 theLength;
    MovingEffectTask *task;
    s16 offsetX;
    s16 thisOffsetZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            snowBreathDirection = PsxArcTan(task->stepX - task->x, task->stepZ - task->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSnowBreathStream)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->stepX = (task->stepX - task->x) / 20;
            newTask->stepY = 0;
            newTask->stepZ = (task->stepZ - task->z) / 20;
            newTask->valueC = snowBreathDirection;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSnowBreathSwirl)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->stepZ = 0x400;
            newTask->stepY = snowBreathDirection - 0x400;
            offsetX = task->stepX - task->x;
            thisOffsetZ = task->stepZ - task->z;
            theLength = PsxSquareRoot0(offsetX * offsetX + thisOffsetZ * thisOffsetZ);
            newTask->valueD = theLength * 0x1500 / 0xaf0;
            newTask->stepD = theLength * 0x1500 / 0xaf0;
        }
        if (task->frame == 20) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSnowBreathIce)];
            newTask->stepX = PsxSin(snowBreathDirection + 0x800) * 30 >> 12;
            newTask->stepZ = PsxCos(snowBreathDirection + 0x800) * 30 >> 12;
            newTask->x = task->stepX - newTask->stepX * 10;
            newTask->y = task->stepY + 400;
            newTask->z = task->stepZ - newTask->stepZ * 10;
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(149, task->target, 64);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (index = 0; index < 2; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSnowBreathHit)];
                GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 1000 - 500;
                newTask->y += rand() % 1000 - 500;
                newTask->z += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a hit of the breath of snow at the target.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054CDEB ff7 DrawSnowBreathHit */
void DrawSnowBreathHit(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    snowBreathHitAnimation = GetSecondOfSet(2, snowBreathDrawings);
    snowBreathHitTexture = GetSpriteOfSet(2, snowBreathDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    snowBreathHitFrame = task->frame;
    snowBreathPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&snowBreathHitAnimation, battleOrderingTable + 112, 12, snowBreathPacketPointer);
    if (!battlePaused && snowBreathHitAnimation) {
        task->frame++;
        if (task->frame >= snowBreathHitAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Runs the stream of snowflakes from the attacker to the target.
 * HOW: Draws them, then lets eight more start in each of the frames 1 to 19, each at a random
 *      angle and distance around the stream. A flake lives 25 frames and turns by 128 a frame.
 *      The task ends when no flake is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054CEBC ff7 RunSnowBreathStream */
void RunSnowBreathStream(void)
{
    SnowBreathFlake *newFlakeAt;
    s16 liveCount;
    s16 index;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawSnowBreathFlakes(task);
    if (battlePaused) {
    } else {
        if (task->stepD) {
            task->stepD += 8;
        }
        if (task->frame > 0 && task->frame < 20) {
            for (index = 0; index < 8; index++) {
                newFlakeAt = NewSnowBreathFlake();
                if (newFlakeAt) {
                    newFlakeAt->radius = rand() % 512;
                    newFlakeAt->angle = rand() & 0xfff;
                }
            }
        }
        index = 0;
        for (liveCount = 0; index < 200; index++) {
            if (snowBreathFlakes[index].active) {
                liveCount++;
                snowBreathFlakes[index].angle -= 128;
                snowBreathFlakes[index].age++;
                if (snowBreathFlakes[index].age == 25) {
                    snowBreathFlakes[index].active = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > 20 && !liveCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free place in the list of snowflakes.
 * HOW: Looks through the 200 places, marks the first free one as used and sets its age to 0.
 * Entry: nothing.
 * Exit: the snowflake, or 0 when all places are taken. */
/* @implements 0x0054D04D ff7 NewSnowBreathFlake */
SnowBreathFlake *NewSnowBreathFlake(void)
{
    s16 index;

    for (index = 0; index < 200; index++) {
        if (!snowBreathFlakes[index].active) {
            snowBreathFlakes[index].active = 1;
            snowBreathFlakes[index].age = 0;
            return &snowBreathFlakes[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws all snowflakes of the stream as single dots.
 * HOW: A flake is put on a circle that gets wider with its age, the circle is turned to face
 *      the target, and the flake moves along the stream with its age. It fades from an age of
 *      17 on.
 * Entry: the task of the stream, with its start, its movement per frame and its direction.
 * Exit: nothing. */
/* @implements 0x0054D0B2 ff7 DrawSnowBreathFlakes */
void DrawSnowBreathFlakes(MovingEffectTask *stream)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int projectionFlagsKept;
    s16 point[2];
    s16 pointZUsed;
    s16 drawnCount;
    PsxPacket *dot;
    int depthHeld;
    s16 brightness;
    int streamMatrix[8];
    s16 slot;
    int interpolation;

    myTurnZ = 0;
    ownTurn[0] = myTurnZ;
    ownTurn[1] = stream->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)streamMatrix);
    slot = 0;
    for (drawnCount = 0; slot < 200; slot++) {
        if (snowBreathFlakes[slot].active) {
            drawnCount++;
            point[0] = PsxCos(snowBreathFlakes[slot].angle) * snowBreathFlakes[slot].radius * snowBreathFlakes[slot].age / 20 * 256 >> 20;
            point[1] = PsxSin(snowBreathFlakes[slot].angle) * snowBreathFlakes[slot].radius * snowBreathFlakes[slot].age / 20 * 256 >> 20;
            pointZUsed = 0;
            PsxApplyMatrixSV((PsxMatrix *)streamMatrix, (EffectScratchVector *)point, (PointWork *)point);
            point[0] += stream->x + stream->stepX * snowBreathFlakes[slot].age;
            point[1] += stream->y + stream->stepY * snowBreathFlakes[slot].age;
            pointZUsed += stream->z + stream->stepZ * snowBreathFlakes[slot].age;
            PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
            UpdateGteMatrices();
            dot = (PsxPacket *)snowBreathPacketPointer;
            dot->tag = dot->tag & 0xffffff | 0x2000000;
            dot->code = 104;
            dot->code = 106;
            depthHeld = PsxTransformCorner0((ScratchCorners *)point, (int)&interpolation, &projectionFlagsKept);
            brightness = snowBreathFlakes[slot].age < 17 ? 8 : 25 - snowBreathFlakes[slot].age;
            dot->red = brightness * 128 >> 3;
            dot->green = brightness * 128 >> 3;
            dot->blue = brightness * 128 >> 3;
            DrawPsxPrimitive(dot);
        }
    }
}

/* WHAT IT DOES: Draws the swirl of cold air that lies around the stream of snow.
 * HOW: Turns by 128 a frame. Its size along the stream is the distance to the target. It fades
 *      in for 8 frames, fades out from frame 26 on and ends at 33.
 * Entry: none; reads the running effect task; valueD is the length.
 * Exit: nothing. */
/* @implements 0x0054D32C ff7 DrawSnowBreathSwirl */
void DrawSnowBreathSwirl(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int curUnused[4];
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    snowBreathSwirlModel = GetDrawingOfSet(0, snowBreathDrawings);
    task->stepX = -task->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)thisMatrix);
    snowBreathSwirlScaleY = task->valueD;
    snowBreathSwirlScaleZ = 0x1a00;
    snowBreathSwirlScaleX = snowBreathSwirlScaleZ;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&snowBreathSwirlScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    snowBreathSwirlFade = snowBreathSwirlBrightness * 16;
    snowBreathPacketPointer = DrawEffectModel((ModelDrawRequest *)&snowBreathSwirlModel, battleOrderingTable + 112, 12, snowBreathPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 8) {
            snowBreathSwirlBrightness++;
        }
        if (task->frame > 25) {
            snowBreathSwirlBrightness--;
        }
        task->frame++;
        if (task->frame == 33) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ice that forms at the target.
 * HOW: Grows by 480 a frame while it moves from behind the target towards the attacker and
 *      sinks by 40 a frame. Fades from frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054D4A1 ff7 DrawSnowBreathIce */
void DrawSnowBreathIce(void)
{
    int theSpare[4];
    MovingEffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    Matrix matrix = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    snowBreathIceModel = GetDrawingOfSet(1, snowBreathDrawings);
    scaleZ = task->frame * 480;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)&matrix + 18) = task->x;
    *(int *)((char *)&matrix + 22) = task->y;
    *(int *)((char *)&matrix + 26) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    snowBreathIceFade = snowBreathIceFadeSteps * 512;
    PsxSetFarColour(0, 0, 0);
    snowBreathPacketPointer = DrawEffectModel((ModelDrawRequest *)&snowBreathIceModel, battleOrderingTable + 112, 12, snowBreathPacketPointer);
    if (battlePaused) {
        return;
    }
    task->y += 40;
    task->x += task->stepX;
    task->z += task->stepZ;
    if (task->frame > 12) {
        snowBreathIceFadeSteps++;
    }
    task->frame++;
    if (task->frame == 20) {
        task->state = 0xffff;
    }
}
