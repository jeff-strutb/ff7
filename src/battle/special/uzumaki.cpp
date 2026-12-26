#include "game.h"

/* WHAT IT DOES: Loads the models and the sprite of the attacks Tornade Wave and Dragon Dance.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two models and a sprite of the folder SPECIAL/UZUMAKI with keep kind 0: two layers
 *      of the whirl and a line.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x0058AD20 ff7 LoadWaterSpoutEffect */
void LoadWaterSpoutEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !waterSpoutSet) {
        myDrawingCount = 3;
        drawings = waterSpoutFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/UZUMAKI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&waterSpoutSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Tornade Wave of the Diver Nest and Dragon
 *      Dance of the Serpent.
 * HOW: Loads the set if needed, sets the packet place to the start of the packet memory of the
 *      effects and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0058ADB0 ff7 StartWaterSpoutEffect */
void StartWaterSpoutEffect(int targets, int user)
{
    LoadWaterSpoutEffect();
    waterSpoutPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartWaterSpoutOnTargets(targets, user);
}

/* WHAT IT DOES: Starts a whirl for each target.
 * HOW: The targets follow each other after 90 frames, longer than a whirl lasts, because all of
 *      them share the same records.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0058ADD4 ff7 StartWaterSpoutOnTargets */
void StartWaterSpoutOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 90, (int)StartWaterSpoutAtTarget);
}

/* WHAT IT DOES: Starts the whirl at one target with its sound.
 * HOW: Frees all drops and streaks, notes the place of the target on the ground and sets the
 *      brightness to full. The sound comes from the side of the target.
 * Entry: the target and the actor that attacks.
 * Exit: the task holds the target and the attacker. */
/* @implements 0x0058ADF0 ff7 StartWaterSpoutAtTarget */
void StartWaterSpoutAtTarget(int target, s16 user)
{
    EffectTask *task;
    int i;

    for (i = 0; i < 100; i++) {
        waterSpoutDrops[i].state = 0xffff;
    }
    for (i = 0; i < 100; i++) {
        waterSpoutStreaks[i].state = 0xffff;
    }
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)&waterSpoutCentreX);
    waterSpoutCentreY = 0;
    waterSpoutBrightness = 0x1000;
    task = &effectTasks[StartEffectTask((int)RunWaterSpout)];
    task->x = target;
    task->y = user;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&waterSpoutCentreX), 78);
}

/* WHAT IT DOES: Runs the whirl at one target.
 * HOW: On the first frame the stage goes dark by a quarter. On frame 4 the tasks for the drops,
 *      the streaks and the whirl start. For 30 frames one drop starts each frame and one streak
 *      every five frames, 5000 to 6000 units away on the ground in a random direction. On frame
 *      34 the target shows its hit, and in 15 frames drops and streaks fade. On frame 49 their
 *      tasks and this one end. The light of the stage is not given back here. Halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058AECD ff7 RunWaterSpout */
void RunWaterSpout(void)
{
    WaterSpoutStreak *streak;
    EffectTask *task;
    WaterSpoutDrop *drop;
    int time;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 4) {
            waterSpoutDropsState = (s16 *)(StartEffectTask((int)RunWaterSpoutDrops) * 32 + (int)&effectTasks[0].state);
            *waterSpoutDropsState = 0;
            waterSpoutStreaksState = (s16 *)(StartEffectTask((int)RunWaterSpoutStreaks) * 32 + (int)&effectTasks[0].state);
            *waterSpoutStreaksState = 0;
            waterSpoutWhirlTask = StartEffectTask((int)DrawWaterSpoutWhirl) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)waterSpoutWhirlTask + 8) = *(Block8 *)&waterSpoutCentreX;
        }
        if (task->frame == 34) {
            ShowTargetHit(task->x);
        }
        if (!task->frame) {
            FadeStageBrightness(0x400, 4);
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
        }
        time = task->frame - 4;
        if (time >= 0) {
            if (time < 30) {
                if (!(time % 5)) {
                    streak = TakeWaterSpoutStreak();
                    if (streak) {
                        streak->radius = rand() % 1000 + 0x1388;
                        streak->height = 0;
                        streak->angle = rand() & 0xfff;
                    }
                }
                if (!(time % 1)) {
                    drop = TakeWaterSpoutDrop();
                    if (drop) {
                        drop->radius = rand() % 1000 + 0x1388;
                        drop->height = 0;
                        drop->angle = rand() & 0xfff;
                        drop->state = 0;
                    }
                }
            } else {
                time -= 30;
                if (time < 15) {
                    waterSpoutBrightness = time * -0x1000 / 15 + 0x1000;
                } else {
                    *waterSpoutDropsState = 0xffff;
                    *waterSpoutStreaksState = 0xffff;
                }
            }
        }
        if (task->frame == 49) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Takes a free drop out of the hundred.
 * HOW: A free one has the state -1. Its state, age and place in the list of points are set to
 *      0.
 * Entry: nothing.
 * Exit: the drop, or 0 when none is free. */
/* @implements 0x0058B115 ff7 TakeWaterSpoutDrop */
WaterSpoutDrop *TakeWaterSpoutDrop(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        if (waterSpoutDrops[i].state == -1) {
            waterSpoutDrops[i].state = 0;
            waterSpoutDrops[i].age = 0;
            waterSpoutDrops[i].pointIndex = 0;
            return &waterSpoutDrops[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Takes a free streak out of the hundred.
 * HOW: A free one has the state -1. Its state, age and place in the list of points are set to
 *      0.
 * Entry: nothing.
 * Exit: the streak, or 0 when none is free. */
/* @implements 0x0058B185 ff7 TakeWaterSpoutStreak */
WaterSpoutStreak *TakeWaterSpoutStreak(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        if (waterSpoutStreaks[i].state == -1) {
            waterSpoutStreaks[i].state = 0;
            waterSpoutStreaks[i].age = 0;
            waterSpoutStreaks[i].pointIndex = 0;
            return &waterSpoutStreaks[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Moves and draws all drops of the whirl.
 * HOW: Goes through the hundred records. When its state is set to 1 it would end by itself
 *      after the last drop; the attack ends it with -1 instead.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058B1F5 ff7 RunWaterSpoutDrops */
void RunWaterSpoutDrops(void)
{
    int liveCount;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    liveCount = 0;
    for (index = 0; index < 100; index++) {
        if (waterSpoutDrops[index].state != -1) {
            RunWaterSpoutDrop(&waterSpoutDrops[index]);
            liveCount++;
        }
    }
    if (*taskState == 1 && !liveCount) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Moves one drop around the target and draws it with its tail.
 * HOW: Three steps are made each frame. In each step the angle grows faster the closer it is to
 *      the middle, it rises faster the closer it is, and it comes 100 units closer less a
 *      sixteenth of its height; high up it goes slowly outward again. It never comes closer
 *      than 400 units. The last eight points are kept in a ring. Up to four of the last points
 *      are drawn as squares that face the camera, the later ones brighter, all dimmed by the
 *      brightness of the attack. The drop is freed when it is more than 50 frames old. Nothing
 *      moves while the battle is paused.
 * Entry: the drop.
 * Exit: nothing. */
/* @implements 0x0058B27B ff7 RunWaterSpoutDrop */
void RunWaterSpoutDrop(WaterSpoutDrop *drop)
{
    EffectScratchVector *turns;
    PsxMatrix *matrix;
    int pointIndex;
    int i;
    int count;
    PointWork *work;

    work = (PointWork *)GetScratchpad(0);
    turns = (EffectScratchVector *)((int)work + 8);
    matrix = (PsxMatrix *)((int)turns + 8);
    waterSpoutDropTexture = GetSpriteOfSet(2, waterSpoutSet);
    if (!battlePaused) {
        for (i = 0; i < 3; i++) {
            drop->angle += 0x25000 / drop->radius;
            drop->height -= 0x3a98 / (drop->radius - 300);
            drop->radius -= (drop->height >> 3 > -110 ? drop->height >> 4 : -110) + 100;
            if (drop->radius < 400) {
                drop->radius = 400;
            }
            work->x = drop->radius;
            work->y = drop->height;
            work->z = 0;
            turns->x = 0;
            turns->z = 0;
            turns->y = drop->angle;
            PsxRotMatrixYXZ(turns, matrix);
            PsxApplyMatrixSV(matrix, (EffectScratchVector *)work, work);
            *(s16 *)((char *)drop + drop->pointIndex * 8 + 12) = work->x + waterSpoutCentreX;
            *(s16 *)((char *)drop + drop->pointIndex * 8 + 14) = work->y;
            *(s16 *)((char *)drop + drop->pointIndex * 8 + 16) = work->z + waterSpoutCentreZ;
            drop->pointIndex = drop->pointIndex + 1 & 7;
        }
    }
    count = drop->age < 5 ? drop->age : 5;
    pointIndex = drop->pointIndex - count & 7;
    for (i = 1; i < count; i++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)drop + pointIndex * 8 + 12), 0x1000, 0);
        waterSpoutDropBlue = i * 128 / 5 * waterSpoutBrightness >> 12;
        waterSpoutDropGreen = waterSpoutDropBlue;
        waterSpoutDropRed = waterSpoutDropGreen;
        waterSpoutPacketPointer = DrawEffectSprite((SpriteRectRequest *)waterSpoutDropRequest, battleOrderingTable + 112, 12, waterSpoutPacketPointer);
        pointIndex = pointIndex + 1 & 7;
    }
    if (!battlePaused) {
        drop->age++;
        if (drop->age > 50) {
            drop->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws all streaks of the whirl.
 * HOW: Goes through the hundred records. When its state is set to 1 it would end by itself
 *      after the last streak; the attack ends it with -1 instead. It also counts its frames,
 *      which nothing reads.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058B559 ff7 RunWaterSpoutStreaks */
void RunWaterSpoutStreaks(void)
{
    int liveCount;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    liveCount = 0;
    for (index = 0; index < 100; index++) {
        if (waterSpoutStreaks[index].state != -1) {
            RunWaterSpoutStreak(&waterSpoutStreaks[index]);
            liveCount++;
        }
    }
    if (*taskState == 1 && !liveCount) {
        *taskState = 0xffff;
    }
    if (!battlePaused) {
        waterSpoutStreakFrames++;
    }
}

/* WHAT IT DOES: Moves one streak around the target and draws it as a band.
 * HOW: Three steps are made each frame. In each step the angle grows faster the closer it is to
 *      the middle, it rises faster the closer it is, and it comes 100 units closer less a
 *      sixteenth of its height; high up it goes slowly outward again. It never comes closer
 *      than 400 units. The last eight points are kept in a ring. Up to seven faces join the
 *      last points, each 50 units high and added to the picture. The band is black at its end,
 *      gets lighter along its length and is black again at its head. The streak is freed when
 *      it is more than 50 frames old. Nothing moves while the battle is paused.
 * Entry: the streak.
 * Exit: nothing. */
/* @implements 0x0058B5F9 ff7 RunWaterSpoutStreak */
void RunWaterSpoutStreak(WaterSpoutStreak *streak)
{
    EffectScratchVector *turns;
    PsxMatrix *matrix;
    DrawingList *thisDepth;
    int pointIndex;
    int i;
    int nextPoint;
    int count;
    PsxShadedQuad *myPacket;
    SmokeEffectTask *cornerD;
    int projectionFlags;
    int ownColour;
    PointWork *work;
    TrailEdge *cornerC;
    SmokeEffectTask *theLower;
    QuadCorners *cornerA;
    int depthCue;

    ownColour = 0x3a000000;
    work = (PointWork *)GetScratchpad(0);
    turns = (EffectScratchVector *)((int)work + 8);
    cornerA = (QuadCorners *)((int)turns + 8);
    theLower = (SmokeEffectTask *)((int)cornerA + 8);
    cornerC = (TrailEdge *)((int)theLower + 8);
    cornerD = (SmokeEffectTask *)((int)cornerC + 8);
    matrix = (PsxMatrix *)((int)cornerD + 8);
    if (!battlePaused) {
        for (i = 0; i < 3; i++) {
            streak->angle += 0x25000 / streak->radius;
            streak->height -= 0x3a98 / (streak->radius - 300);
            streak->radius -= (streak->height >> 3 > -110 ? streak->height >> 4 : -110) + 100;
            if (streak->radius < 400) {
                streak->radius = 400;
            }
            work->x = streak->radius;
            work->y = streak->height;
            work->z = 0;
            turns->x = 0;
            turns->z = 0;
            turns->y = streak->angle;
            PsxRotMatrixYXZ(turns, matrix);
            PsxApplyMatrixSV(matrix, (EffectScratchVector *)work, work);
            *(s16 *)((char *)streak + streak->pointIndex * 8 + 12) = work->x + waterSpoutCentreX;
            *(s16 *)((char *)streak + streak->pointIndex * 8 + 14) = work->y;
            *(s16 *)((char *)streak + streak->pointIndex * 8 + 16) = work->z + waterSpoutCentreZ;
            streak->pointIndex = streak->pointIndex + 1 & 7;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    count = streak->age < 8 ? streak->age : 8;
    pointIndex = streak->pointIndex - count & 7;
    for (i = 1; i < count; i++) {
        myPacket = (PsxShadedQuad *)waterSpoutPacketPointer;
        theLower->state = *(s16 *)((char *)streak + pointIndex * 8 + 12);
        cornerA->corner0X = theLower->state;
        cornerA->corner0Y = *(s16 *)((char *)streak + pointIndex * 8 + 14) - 25;
        theLower->frame = *(s16 *)((char *)streak + pointIndex * 8 + 14) + 25;
        theLower->x = *(s16 *)((char *)streak + pointIndex * 8 + 16);
        cornerA->corner0Z = theLower->x;
        nextPoint = pointIndex + 1 & 7;
        cornerD->state = *(s16 *)((char *)streak + nextPoint * 8 + 12);
        cornerC->point0X = cornerD->state;
        cornerC->point0Y = *(s16 *)((char *)streak + nextPoint * 8 + 14) - 25;
        cornerD->frame = *(s16 *)((char *)streak + nextPoint * 8 + 14) + 25;
        cornerD->x = *(s16 *)((char *)streak + nextPoint * 8 + 16);
        cornerC->point0Z = cornerD->x;
        thisDepth = PsxRotAverage4(cornerA, theLower, cornerC, cornerD, (int)&depthCue, &projectionFlags);
        if (!(projectionFlags & 0x60000)) {
            myPacket->tag = 0x8000000;
            myPacket->colour1 = ownColour;
            myPacket->colour0 = ownColour;
            if (i == count - 1) {
                ownColour = 0x3a000000;
            } else {
                ownColour += waterSpoutBrightness * 16 >> 12 << 16 | (waterSpoutBrightness * 16 >> 12) * 256 | waterSpoutBrightness * 16 >> 12;
            }
            myPacket->colour3 = ownColour;
            myPacket->colour2 = ownColour;
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
        pointIndex = nextPoint;
    }
    if (!battlePaused) {
        streak->age++;
        if (streak->age > 50) {
            streak->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the two layers of the whirl that stands over the target.
 * HOW: For 15 frames it gets wider and brighter up to 1.3 times its size. Then it grows by its
 *      normal size in 30 frames and fades. A stage between them, in which it would stand still,
 *      has a length of 0. It turns by 128 a frame. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058BA2A ff7 DrawWaterSpoutWhirl */
void DrawWaterSpoutWhirl(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;
    int time;
    ScaleWork *scale;

    task = &effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    time = task->frame;
    if (time < 15) {
        waterSpoutWhirlFade = time * 128 / 15;
        scale->scaleZ = time * 0x1500 / 15;
        scale->scaleX = scale->scaleZ;
        scale->scaleY = 0 * time / 15 + 0x1500;
    } else {
        time -= 15;
        if (time < 0) {
            waterSpoutWhirlFade = 128;
            scale->scaleZ = 0x1500;
            scale->scaleX = 0x1500;
            scale->scaleY = 0x1500;
        } else {
            time = time;
            if (time < 30) {
                waterSpoutWhirlFade = time * -128 / 30 + 128;
                scale->scaleZ = (time << 12) / 30 + 0x1500;
                scale->scaleX = scale->scaleZ;
                scale->scaleY = (time << 12) / 30 + 0x1500;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)waterSpoutWhirlAngles, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    matrix->transX = task->z;
    matrix->transY = 0;
    matrix->transZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    waterSpoutWhirlRequest = GetDrawingOfSet(0, waterSpoutSet);
    waterSpoutPacketPointer = DrawEffectModel((ModelDrawRequest *)&waterSpoutWhirlRequest, battleOrderingTable + 112, 12, waterSpoutPacketPointer);
    waterSpoutWhirlRequest = GetDrawingOfSet(1, waterSpoutSet);
    waterSpoutPacketPointer = DrawEffectModel((ModelDrawRequest *)&waterSpoutWhirlRequest, battleOrderingTable + 112, 12, waterSpoutPacketPointer);
    if (!battlePaused) {
        waterSpoutWhirlAngleY -= -128;
        task->frame++;
    }
}
