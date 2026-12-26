#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Hyper Jump, one of Cid's limit breaks.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 10 entries from the folder `limit3/h_jump` of the battle data, with keep kind
 *      0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004AFC90 ff7 LoadHyperJumpDrawings */
void LoadHyperJumpDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !hyperJumpDrawings) {
        fileCount = 10;
        theFileList = hyperJumpFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/H_JUMP", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&hyperJumpDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Works out one point of the dome's model between its first and its last shape.
 * HOW: Goes a number of twentieths from the one list of points to the other. Which lists are
 *      used is set before.
 * Entry: the number of the point; its normal, which is not used; where the point goes.
 * Exit: nothing; the point is set. */
/* @implements 0x004AFD20 ff7 ShapeHyperJumpDome */
void ShapeHyperJumpDome(int index, int normal, FloatVector *point)
{
    PsxShortVector *firstPoint;
    float part;
    PsxShortVector *toPoint;

    part = (float)hyperJumpShapeStep / 20.0f;
    firstPoint = (PsxShortVector *)(hyperJumpShapeFrom + index * 8);
    toPoint = (PsxShortVector *)(hyperJumpShapeTo + index * 8);
    point->x = (float)firstPoint->x + (float)(toPoint->x - firstPoint->x) * part;
    point->y = (float)firstPoint->y + (float)(toPoint->y - firstPoint->y) * part;
    point->z = (float)firstPoint->z + (float)(toPoint->z - firstPoint->z) * part;
}

/* WHAT IT DOES: Starts Hyper Jump; it stands in the table of limit break effects.
 * HOW: Loads the drawings, brings both models of the dome to their first shape and starts the
 *      effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004AFDDD ff7 StartHyperJumpAction */
int StartHyperJumpAction(int targets, int attacker)
{
    DrawingList *domeModel;

    LoadHyperJumpDrawings();
    hyperJumpShapeStep = 0;
    domeModel = GetDrawingOfSet(5, hyperJumpDrawings);
    hyperJumpShapeFrom = (int)hyperJumpDomeFrom;
    hyperJumpShapeTo = (int)hyperJumpDomeTo;
    if (domeModel) {
        ForEachVertexWithNormal((int)ShapeHyperJumpDome, (DrawnPolygonSet *)domeModel->contents);
    }
    domeModel = GetDrawingOfSet(6, hyperJumpDrawings);
    hyperJumpShapeFrom = (int)hyperJumpInnerDomeFrom;
    hyperJumpShapeTo = (int)hyperJumpInnerDomeTo;
    if (domeModel) {
        ForEachVertexWithNormal((int)ShapeHyperJumpDome, (DrawnPolygonSet *)domeModel->contents);
    }
    StartHyperJump(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Hyper Jump.
 * HOW: Notes the targets and their middle, starts the directing task with the attacker, and
 *      gets the shards of the dome ready.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004AFE88 ff7 StartHyperJump */
void StartHyperJump(int targets, int attacker)
{
    EffectTask *newTask;

    hyperJumpTargets = targets;
    GetTargetsCentre(targets, (PointWork *)hyperJumpTargetsMiddle);
    newTask = &effectTasks[StartEffectTask((int)DirectHyperJumpTask)];
    newTask->otherActor = attacker;
    PrepareHyperJumpShards();
}

/* WHAT IT DOES: Gives each of the 176 shards of the dome a start.
 * HOW: All start where they belong in the model. Each gets a random direction and a speed up to
 *      199 over the ground, and 100 to 199 upward.
 * Entry: nothing.
 * Exit: nothing; places and speeds are set. */
/* @implements 0x004AFED7 ff7 PrepareHyperJumpShards */
void PrepareHyperJumpShards(void)
{
    s16 index;
    s16 pace;
    s16 angle;

    for (index = 0; index < 176; index++) {
        pace = rand() % 200;
        angle = rand() % 0x1000;
        hyperJumpShardPlaces[index].z = 0;
        hyperJumpShardPlaces[index].y = 0;
        hyperJumpShardPlaces[index].x = 0;
        hyperJumpShardSpeeds[index].stepX = PsxCos(angle) * pace >> 12;
        hyperJumpShardSpeeds[index].stepZ = PsxSin(angle) * pace >> 12;
        hyperJumpShardSpeeds[index].stepY = -rand() % 100 - 100;
    }
}

/* WHAT IT DOES: Directs Hyper Jump: the jump, the air before the falling Cid, the dome of
 *      force, the rings, rays and dust, and the hit.
 * HOW: In every frame it notes how far the attacker has moved, for the turn of the air before
 *      him. The jump sounds at frame 28, the air starts at frame 54, and at frame 60 he lands:
 *      a ring, a burst, eight rays, the dome and a sound. More rings follow at the frames 60,
 *      62 and 64 at three heights, and three puffs of dust a frame until 79. The hit is told at
 *      frame 80. The task ends at frame 100 and frees the sounds.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AFFC0 ff7 DirectHyperJumpTask */
void DirectHyperJumpTask(void)
{
    int ownUnused[3];
    MovingEffectTask *newTask;
    int spareUsed[2];
    s16 i;
    s16 directionValue;
    int notUsed[2];
    EffectTask *effect;
    s16 place[2];
    s16 placeZ;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    GetActorBonePosition(effect->otherActor, battleActorStates[effect->otherActor].centerPart, (PointWork *)place);
    hyperJumpMoveX = place[0] - hyperJumpLastX;
    hyperJumpMoveY = place[1] - hyperJumpLastY;
    hyperJumpMoveZ = placeZ - hyperJumpLastZ;
    hyperJumpLastX = place[0];
    hyperJumpLastY = place[1];
    hyperJumpLastZ = placeZ;
    if (!effect->frame) {
        LoadSoundEffect(48, 0);
        LoadSoundEffect(212, 0);
        LoadSoundEffect(152, 0);
        LoadSoundEffect(250, 0);
    }
    if (effect->frame == 28) {
        PlayBattleSoundAtActor(48, effect->otherActor, 0);
    }
    if (effect->frame == 54) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpForceTask)];
        newTask->otherActor = effect->otherActor;
        PlayBattleSoundAtActor(212, effect->otherActor, 0);
    }
    if (effect->frame == 60) {
        GetActorBonePosition(effect->otherActor, battleActorStates[effect->otherActor].centerPart, (PointWork *)((int)effect + 4));
        effect->y = 0;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpRingTask)];
        newTask->x = effect->x;
        newTask->y = effect->y;
        newTask->z = effect->z;
        newTask->stepD = 0;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpBurstTask)];
        newTask->x = effect->x;
        newTask->y = effect->y;
        newTask->z = effect->z;
        for (i = 0; i < 8; i++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpRayTask)];
            newTask->x = effect->x;
            newTask->y = effect->y;
            newTask->z = effect->z;
            newTask->stepX = i / 4 * 256 + 512;
            newTask->stepY = i * 0x400;
            newTask->valueC = 256;
            newTask->valueD = 1000;
            newTask->stepD = i / 4 * 2 + (-1);
        }
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpDomeTask)];
        newTask->x = effect->x;
        newTask->y = effect->y;
        newTask->z = effect->z;
        PlayBattleSoundAtActor(152, effect->otherActor, 0);
    }
    if (effect->frame >= 60 && (effect->frame < 66 && !(effect->frame % 2))) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpRingTask)];
        newTask->x = effect->x;
        newTask->y = effect->y;
        newTask->z = effect->z;
        newTask->y += hyperJumpRingHeights[(effect->frame - 60) / 2];
        newTask->stepD = 1;
    }
    if (effect->frame >= 60 && effect->frame < 80) {
        for (i = 0; i < 3; i++) {
            directionValue = rand() % 0x1000;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHyperJumpDustTask)];
            newTask->x = effect->x;
            newTask->y = effect->y;
            newTask->z = effect->z;
            newTask->stepX = PsxSin(directionValue) * 300 >> 12;
            newTask->stepZ = PsxCos(directionValue) * 300 >> 12;
            newTask->stepY = -rand() % 100;
        }
    }
    if (effect->frame == 80) {
        for (i = 0; i < 10; i++) {
            if (hyperJumpTargets & 1 << i) {
                ShowTargetHit(i);
            }
        }
        PlayBattleSoundAtActor(250, effect->otherActor, 0);
    }
    effect->frame++;
    if (effect->frame == 100) {
        effect->state = 0xffff;
        UnloadSoundEffect(48, 15);
        UnloadSoundEffect(212, 15);
        UnloadSoundEffect(152, 15);
        UnloadSoundEffect(250, 15);
    }
}

/* WHAT IT DOES: Draws the burst where Cid lands.
 * HOW: The picture faces the camera at a fixed size and runs until its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B057B ff7 DrawHyperJumpBurstTask */
void DrawHyperJumpBurstTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hyperJumpBurstAnimation = GetSecondOfSet(9, hyperJumpDrawings);
    hyperJumpBurstTexture = GetSpriteOfSet(9, hyperJumpDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    hyperJumpBurstFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hyperJumpBurstAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && hyperJumpBurstAnimation) {
        task->frame++;
        if (task->frame == hyperJumpBurstAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of dust of Hyper Jump and moves it on.
 * HOW: The picture faces the camera at a fixed size, moves in a straight line and runs until
 *      its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B064C ff7 DrawHyperJumpDustTask */
void DrawHyperJumpDustTask(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    hyperJumpDustAnimation = GetSecondOfSet(8, hyperJumpDrawings);
    hyperJumpDustTexture = GetSpriteOfSet(8, hyperJumpDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    hyperJumpDustFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hyperJumpDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (hyperJumpDustAnimation) {
            task->frame++;
            if (task->frame == hyperJumpDustAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws a ring that spreads from where Cid lands.
 * HOW: There are two models. The ring grows evenly and fades to black in twenty frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B075C ff7 DrawHyperJumpRingTask */
void DrawHyperJumpRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = &effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)hyperJumpRingAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZNow = task->frame * 0x4b0;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    hyperJumpRingFade = task->frame * 200;
    hyperJumpRingModel = GetDrawingOfSet(hyperJumpRingModels[task->pictureIndex], hyperJumpDrawings);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpRingModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the eight rays that turn round the dome.
 * HOW: It turns evenly and tilts a little to and fro. It gets longer for twenty frames and
 *      fades to black in the next twenty.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B089D ff7 DrawHyperJumpRayTask */
void DrawHyperJumpRayTask(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    MovingEffectTask *current;
    int screenMatrix[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    hyperJumpRayModel = GetDrawingOfSet(1, hyperJumpDrawings);
    hyperJumpRayFade = current->frame < 20 ? 0 : (current->frame - 20) * 200;
    turns[0] = current->stepX + (PsxSin(current->frame * 512) * 64 >> 12) * current->stepD;
    turns[1] = current->stepY;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    hyperJumpRayLength = current->valueD;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)hyperJumpRayScale);
    *(int *)((char *)placeXY + 2) = current->x;
    *(int *)((char *)placeXY + 6) = current->y;
    *(int *)((char *)placeZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpRayModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame < 20) {
            current->valueD += 120;
        }
        current->stepY += current->valueC;
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of force that rises where Cid lands.
 * HOW: Two models of the dome and a light are drawn, a little larger each frame. The points of
 *      both domes are worked out for the next frame. After twenty frames the breaking dome
 *      takes its place with a sound; the actor that sound is placed by is never given to this
 *      task.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B0A56 ff7 DrawHyperJumpDomeTask */
void DrawHyperJumpDomeTask(void)
{
    int ownUnused[9];
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    EffectTask *part;
    int spare[2];
    EffectTask *current;
    int screenMatrix[15];

    current = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)hyperJumpDomeAngles, (PsxMatrix *)turnMatrix);
    hyperJumpDomeScaleZ = current->frame * 200 + 0x2000;
    hyperJumpDomeScaleY = hyperJumpDomeScaleZ;
    hyperJumpDomeScaleX = hyperJumpDomeScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&hyperJumpDomeScaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)moveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    hyperJumpDomeModel = GetDrawingOfSet(5, hyperJumpDrawings);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpDomeModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    hyperJumpDomeModel = GetDrawingOfSet(6, hyperJumpDrawings);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpDomeModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    hyperJumpDomeModel = GetDrawingOfSet(2, hyperJumpDrawings);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpDomeModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    if (battlePaused) {
        return;
    }
    hyperJumpShapeStep = current->frame + 1;
    hyperJumpDomeModel = GetDrawingOfSet(5, hyperJumpDrawings);
    hyperJumpShapeFrom = (int)hyperJumpDomeFrom;
    hyperJumpShapeTo = (int)hyperJumpDomeTo;
    if (hyperJumpDomeModel) {
        ForEachVertexWithNormal((int)ShapeHyperJumpDome, (DrawnPolygonSet *)hyperJumpDomeModel->contents);
    }
    hyperJumpDomeModel = GetDrawingOfSet(6, hyperJumpDrawings);
    hyperJumpShapeFrom = (int)hyperJumpInnerDomeFrom;
    hyperJumpShapeTo = (int)hyperJumpInnerDomeTo;
    if (hyperJumpDomeModel) {
        ForEachVertexWithNormal((int)ShapeHyperJumpDome, (DrawnPolygonSet *)hyperJumpDomeModel->contents);
    }
    current->frame++;
    if (current->frame == 20) {
        part = &effectTasks[StartEffectTask((int)DrawHyperJumpBreakTask)];
        part->x = current->x;
        part->y = current->y;
        part->z = current->z;
        PlayBattleSoundAtActor(152, current->otherActor, 0);
        current->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the dome as it breaks into its faces.
 * HOW: All shards turn about one axis by the same angle, for twenty frames. The model of the
 *      set and a brightness that sinks are written to hyperJumpBreakModel and
 *      hyperJumpBreakFade, but the drawing routine is given hyperJumpShardRequest, which has
 *      its own model and keeps its brightness.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B0D03 ff7 DrawHyperJumpBreakTask */
void DrawHyperJumpBreakTask(void)
{
    int otherMatrix[8];
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    EffectTask *effect;
    int screenMatrix[8];

    effect = &effectTasks[currentEffectTask];
    hyperJumpBreakModel = GetDrawingOfSet(7, hyperJumpDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)hyperJumpBreakAngles, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)hyperJumpShardScale);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)hyperJumpBreakAngles, (PsxMatrix *)otherMatrix);
    PsxRotMatrixX(effect->frame * 256, (PsxMatrix *)otherMatrix);
    PsxSetFarColour(0, 0, 0);
    hyperJumpBreakFade = 128 - effect->frame * 6;
    hyperJumpPacketPointer = DrawHyperJumpShards((HyperJumpShardRequest *)hyperJumpShardRequest, battleOrderingTable + 112, 12, (int)hyperJumpPacketPointer, (HyperJumpShardPlace *)&hyperJumpShardPlaces[0].x, (PsxMatrix *)screenMatrix, (PsxMatrix *)otherMatrix);
    if (battlePaused) {
    } else {
        MoveHyperJumpShards();
        effect->frame++;
        if (effect->frame == 20) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model with each of its triangles moved and turned by itself.
 * HOW: For each triangle the middle of its corners is worked out and the corners are taken from
 *      there. So the common turn goes about the middle, and the shard's own place is added.
 *      Textured triangles come first and shaded ones after them; the entry of the next triangle
 *      is read before the present one is drawn. Triangles that leave the screen too far are
 *      left out.
 * Entry: what is to be drawn; the depth table and its shift, not used; the place for packets,
 *        not used; the places of the shards; the matrix of the camera; the turn of the shards.
 * Exit: the place of the last packet. */
/* @implements 0x004B0E41 ff7 DrawHyperJumpShards */
PsxTexturedPacket *DrawHyperJumpShards(HyperJumpShardRequest *request, int orderingTable, int depthShift, int packetPlace, HyperJumpShardPlace *shardPlaces, PsxMatrix *viewMatrix, PsxMatrix *shardTurn)
{
    int theDepth;
    PsxTurnMatrix *placedMatrix;
    int theSpare;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    HyperJumpFaceEntry *entry;
    s16 myShade;
    int clipFlags[2];
    PsxTexturedPacket *colourPacket;
    int unused;
    int thisFaceCount;
    PsxShortVector *cornerC;
    int pointList;
    s16 myPageBits;
    PsxShortVector *ownCornerB;
    int unusedKept;
    PsxShortVector *cornerA;

    curCorners = GetScratchpad(192);
    placedMatrix = (PsxTurnMatrix *)((int)curCorners + 40);
    pointList = (int)request->modelData + 4;
    entry = (HyperJumpFaceEntry *)(pointList + *request->modelData);
    texturedPacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    thisFaceCount = entry->cornerA;
    *(int *)&entry += 2;
    myPageBits = entry->cornerA & 0x19f | request->texturePage;
    *(int *)&entry += 2;
    cornerA = (PsxShortVector *)(pointList + entry->cornerA);
    ownCornerB = (PsxShortVector *)(pointList + entry->cornerB);
    cornerC = (PsxShortVector *)(pointList + entry->cornerC);
    for (i = 0; i < thisFaceCount; i++) {
        curCorners->centerX = (cornerA->x + ownCornerB->x + cornerC->x) / 3;
        curCorners->centerY = (cornerA->y + ownCornerB->y + cornerC->y) / 3;
        curCorners->centerZ = (cornerA->z + ownCornerB->z + cornerC->z) / 3;
        curCorners->corner0X = cornerA->x - curCorners->centerX;
        curCorners->corner0Y = cornerA->y - curCorners->centerY;
        curCorners->corner0Z = cornerA->z - curCorners->centerZ;
        curCorners->corner1X = ownCornerB->x - curCorners->centerX;
        curCorners->corner1Y = ownCornerB->y - curCorners->centerY;
        curCorners->corner1Z = ownCornerB->z - curCorners->centerZ;
        curCorners->corner2X = cornerC->x - curCorners->centerX;
        curCorners->corner2Y = cornerC->y - curCorners->centerY;
        curCorners->corner2Z = cornerC->z - curCorners->centerZ;
        shardTurn->transX = curCorners->centerX + shardPlaces->x;
        shardTurn->transY = curCorners->centerY + shardPlaces->y;
        shardTurn->transZ = curCorners->centerZ + shardPlaces->z;
        shardPlaces++;
        PsxCompMatrix(viewMatrix, (char *)shardTurn, (PsxMatrixNode *)placedMatrix);
        PsxSetRotMatrix(placedMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)placedMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        cornerA = (PsxShortVector *)(pointList + entry->nextCornerA);
        ownCornerB = (PsxShortVector *)(pointList + entry->nextCornerB);
        cornerC = (PsxShortVector *)(pointList + entry->nextCornerC);
        GteStoreFlag(clipFlags);
        if (!(clipFlags[0] & 0x60000)) {
            texturedPacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            texturedPacket->uv0 = entry->texture0;
            texturedPacket->uv1 = entry->texture1;
            texturedPacket->uv2 = entry->texture2;
            texturedPacket->texturePage = myPageBits;
            if (request->flags & 0x80) {
                myShade = entry->brightness & 0xff;
                texturedPacket->colour = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
            } else {
                myShade = request->fade;
                texturedPacket->colour = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
            }
            *(u8 *)((char *)texturedPacket + 7) |= request->flags & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)texturedPacket);
        }
        *(int *)&entry += 16;
    }
    *(int *)&entry += 4;
    thisFaceCount = entry->cornerA;
    *(int *)&entry += 4;
    colourPacket = texturedPacket;
    cornerA = (PsxShortVector *)(pointList + entry->cornerA);
    ownCornerB = (PsxShortVector *)(pointList + entry->cornerB);
    cornerC = (PsxShortVector *)(pointList + entry->cornerC);
    for (i = 0; i < thisFaceCount; i++) {
        curCorners->centerX = (cornerA->x + ownCornerB->x + cornerC->x) / 3;
        curCorners->centerY = (cornerA->y + ownCornerB->y + cornerC->y) / 3;
        curCorners->centerZ = (cornerA->z + ownCornerB->z + cornerC->z) / 3;
        curCorners->corner0X = cornerA->x - curCorners->centerX;
        curCorners->corner0Y = cornerA->y - curCorners->centerY;
        curCorners->corner0Z = cornerA->z - curCorners->centerZ;
        curCorners->corner1X = ownCornerB->x - curCorners->centerX;
        curCorners->corner1Y = ownCornerB->y - curCorners->centerY;
        curCorners->corner1Z = ownCornerB->z - curCorners->centerZ;
        curCorners->corner2X = cornerC->x - curCorners->centerX;
        curCorners->corner2Y = cornerC->y - curCorners->centerY;
        curCorners->corner2Z = cornerC->z - curCorners->centerZ;
        shardTurn->transX = curCorners->centerX + shardPlaces->x;
        shardTurn->transY = curCorners->centerY + shardPlaces->y;
        shardTurn->transZ = curCorners->centerZ + shardPlaces->z;
        shardPlaces++;
        PsxCompMatrix(viewMatrix, (char *)shardTurn, (PsxMatrixNode *)placedMatrix);
        PsxSetRotMatrix(placedMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)placedMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        cornerA = (PsxShortVector *)(pointList + entry->nextCornerC);
        ownCornerB = (PsxShortVector *)(pointList + entry->nextShadedB);
        cornerC = (PsxShortVector *)(pointList + entry->nextShadedC);
        GteStoreFlag(clipFlags);
        if (!(clipFlags[0] & 0x60000)) {
            colourPacket->tag = 0x6000000;
            GteStoreAverageDepth(&theDepth);
            PsxDpqColour3((ColourBytes *)((int)entry + 8), (ColourBytes *)((int)entry + 12), (ColourBytes *)((int)entry + 16), request->fade, (ColourBytes *)((int)colourPacket + 4), (ColourBytes *)((int)colourPacket + 12), (ColourBytes *)((int)colourPacket + 20));
            *(u8 *)((char *)colourPacket + 7) = request->flags & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)colourPacket);
        }
        *(int *)&entry += 20;
    }
    return colourPacket;
}

/* WHAT IT DOES: Moves the 176 shards of the broken dome.
 * HOW: Each goes on by its speed and is pulled down by 20 a frame. One that comes below its old
 *      height is put back on it and jumps up again.
 * Entry: nothing.
 * Exit: nothing; places and speeds are changed. */
/* @implements 0x004B1527 ff7 MoveHyperJumpShards */
void MoveHyperJumpShards(void)
{
    s16 i;

    for (i = 0; i < 176; i++) {
        hyperJumpShardPlaces[i].x += hyperJumpShardSpeeds[i].stepX;
        hyperJumpShardPlaces[i].y += hyperJumpShardSpeeds[i].stepY;
        hyperJumpShardPlaces[i].z += hyperJumpShardSpeeds[i].stepZ;
        hyperJumpShardSpeeds[i].stepY += 20;
        if (hyperJumpShardPlaces[i].y > 0) {
            hyperJumpShardPlaces[i].y = 0;
            hyperJumpShardSpeeds[i].stepY = -hyperJumpShardSpeeds[i].stepY;
        }
    }
}

/* WHAT IT DOES: Draws the air that is pressed together before the falling Cid.
 * HOW: The model hangs at a body part of his and points along the way he moved in this frame.
 *      It is shown for six frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B1618 ff7 DrawHyperJumpForceTask */
void DrawHyperJumpForceTask(void)
{
    int ownUnused[2];
    int otherMatrix[4];
    int theOtherMoveXY[2];
    int otherMoveZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int modelMatrix[8];

    task = &effectTasks[currentEffectTask];
    hyperJumpForceModel = GetDrawingOfSet(0, hyperJumpDrawings);
    GetActorBonePosition(task->otherActor, battleActorStates[task->otherActor].attachPart7, (PointWork *)((int)task + 4));
    BuildDirectionMatrix((PsxMatrix *)&hyperJumpMoveX, (PsxMatrix *)modelMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)hyperJumpForceAngles, (PsxMatrix *)otherMatrix);
    PsxMulMatrix0((PsxMatrix *)modelMatrix, (PsxMatrix *)otherMatrix, (PsxTurnMatrix *)otherMatrix);
    PsxScaleMatrix((PsxMatrix *)otherMatrix, (ScaleWork *)hyperJumpForceScale);
    *(int *)((char *)theOtherMoveXY + 2) = task->x;
    *(int *)((char *)theOtherMoveXY + 6) = task->y;
    *(int *)((char *)otherMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)otherMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    hyperJumpPacketPointer = DrawEffectModel((ModelDrawRequest *)&hyperJumpForceModel, battleOrderingTable + 112, 12, hyperJumpPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 6) {
            task->state = 0xffff;
        }
    }
}
