#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Big Guard, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/mytyg and asks for 2 drawings; bigGuardDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; bigGuardDrawings holds the set. */
/* @implements 0x00568CA0 ff7 LoadBigGuardDrawings */
void LoadBigGuardDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !bigGuardDrawings) {
        fileCount = 2;
        theFileList = bigGuardFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/mytyg", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&bigGuardDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Big Guard.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00568D30 ff7 StartBigGuardEffect */
void StartBigGuardEffect(int targets, int attacker)
{
    LoadBigGuardDrawings();
    BeginBigGuard(targets, attacker);
}

/* WHAT IT DOES: Starts Big Guard for each target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other by
 *      three frames.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00568D4A ff7 BeginBigGuard */
void BeginBigGuard(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, attacker, 3, (int)StartBigGuardOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 368);
}

/* WHAT IT DOES: Sets up the task that runs Big Guard at one target.
 * HOW: The size is the radius of the target and 224, at most 1900. The task also gets the way
 *      the target looks and its number.
 * Entry: the target.
 * Exit: nothing; the running task is started. */
/* @implements 0x00568D9F ff7 StartBigGuardOnTarget */
void StartBigGuardOnTarget(int target)
{
    ShownEffectTask *task;
    int size;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBigGuard)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[target].bodyRadius + 224;
    if (size > 0x76c) {
        size = 0x76c;
    }
    task->valueD = size;
    task->stepD = battleActorStates[target].turnY;
    task->valueE = target;
}

/* WHAT IT DOES: Runs Big Guard at one target: sparks that rise, lights that tumble, and the
 *      shield in front.
 * HOW: Every second frame up to 44 starts three sparks. Frames 6, 12 and 18 each start a light
 *      with random turns. Frame 26 starts the shield. Frame 48 shows the hit and frame 55 ends
 *      the effect.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00568E3D ff7 RunBigGuard */
void RunBigGuard(void)
{
    ShownEffectTask *task;
    MovingEffectTask *partPointer;
    int randomValue;
    int theSparkSize;
    int spreadWidth;
    int spread;
    int theI;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame >= 1 && (task->frame <= 44 && task->frame & 1)) {
            spread = task->valueD;
            spreadWidth = spread * 2;
            theSparkSize = (spread << 12) / 350;
            for (theI = 0; theI < 3; theI++) {
                partPointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigGuardSpark)];
                *(Block8 *)((char *)partPointer + 4) = *(Block8 *)((char *)task + 4);
                partPointer->x += rand() % spreadWidth - spread;
                partPointer->y = -(rand() % spread);
                partPointer->z += rand() % spreadWidth - spread;
                randomValue = rand();
                partPointer->stepY = randomValue % 90 + 50;
                partPointer->valueD = randomValue % 0x1000 + 0x800;
                partPointer->valueD = partPointer->valueD * theSparkSize >> 12;
            }
        }
        if (task->frame >= 2 && (task->frame <= 18 && !(task->frame % 6))) {
            partPointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigGuardLight)];
            *(Block8 *)((char *)partPointer + 4) = *(Block8 *)((char *)task + 4);
            partPointer->stepX = 0;
            partPointer->stepY = rand() % 48 + 100;
            partPointer->stepZ = partPointer->stepY * task->frame;
            partPointer->valueB = rand() % 48 + 20;
            partPointer->valueC = 0;
            partPointer->stepC = -(rand() % 32 + 70);
            partPointer->valueD = 0;
            partPointer->stepD = (task->valueD << 12) / 750 / 3;
        }
        if (task->frame == 26) {
            partPointer = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigGuardShield)];
            *(Block8 *)((char *)partPointer + 4) = *(Block8 *)((char *)task + 4);
            partPointer->stepX = task->stepD;
            partPointer->stepZ = task->valueD;
            partPointer->valueD = 0;
            partPointer->stepD = (task->valueD << 12) / 700 / 10;
        }
        if (task->frame == 48) {
            ShowTargetHit(task->valueE);
        }
        if (task->frame >= 55) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the shield of Big Guard in front of the target.
 * HOW: The model stands one radius away from the target, the way the target looks, and grows by
 *      the same step each frame. It fades from frame 8 and ends at 16.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056916E ff7 DrawBigGuardShield */
void DrawBigGuardShield(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 offset[2];
    s16 oneOffsetZ;
    int modelMatrix[4];
    int theShiftX[1];
    int theShiftYZ[2];
    int unused;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)modelMatrix);
    offset[0] = 0;
    offset[1] = 0;
    oneOffsetZ = -task->stepZ;
    PsxApplyMatrix((PsxMatrix *)modelMatrix, (EffectScratchVector *)offset, (PsxVectorResult *)((char *)theShiftX + 2));
    *(int *)((char *)theShiftX + 2) += task->x;
    *(int *)((char *)theShiftYZ + 2) += task->y;
    *(int *)((char *)theShiftYZ + 6) += task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, bigGuardDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 8) {
        request->fade -= (task->frame - 8) * 16;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueD += task->stepD;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one tumbling light of Big Guard.
 * HOW: The model turns about all three axes and grows by the same step each frame. It fades
 *      from frame 2 and ends at 10.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00569353 ff7 DrawBigGuardLight */
void DrawBigGuardLight(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = task->stepX;
    turns[1] = task->stepZ;
    angleZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, bigGuardDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 2) {
        request->fade = (task->frame - 2) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 10) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one rising spark of Big Guard.
 * HOW: Moves through the eight pictures of the spark that stand side by side in the shared
 *      effect texture, one a frame.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056953C ff7 DrawBigGuardSpark */
void DrawBigGuardSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bigGuardSparkColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 4));
    bigGuardSparkTexture = GetBattleTexture(1, battleResources);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)bigGuardSparkPicture, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y -= task->stepY;
        task->frame++;
    }
}
