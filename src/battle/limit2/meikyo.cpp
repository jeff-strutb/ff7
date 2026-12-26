#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Clear Tranquil into the battle's drawings,
 *      unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004B4620 ff7 LoadClearTranquilDrawings */
void LoadClearTranquilDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !clearTranquilDrawings) {
        setSize = 3;
        fileTable = clearTranquilFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/MEIKYO", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&clearTranquilDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Clear Tranquil, the limit break in which water heals the
 *      party.
 * HOW: Loads the drawings, sets the packet pointer to the effects' memory and starts the task.
 * Entry: the mask of the targets and the actor that uses it.
 * Exit: 0. */
/* @implements 0x004B46B0 ff7 StartClearTranquil */
int StartClearTranquil(int targetMask, int actor)
{
    LoadClearTranquilDrawings();
    clearTranquilPacket = (PsxTexturedPacket *)psxPacketBuffer;
    StartClearTranquilTask(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Clear Tranquil and frees its 300 particles.
 * HOW: The actor is not used.
 * Entry: the mask of the targets and the actor that uses it.
 * Exit: nothing. */
/* @implements 0x004B46D6 ff7 StartClearTranquilTask */
void StartClearTranquilTask(int targetMask, int actor)
{
    s16 index;

    clearTranquilTargets = targetMask;
    StartEffectTask((int)RunClearTranquil);
    for (index = 0; index < 300; index++) {
        clearTranquilParticles[index].kind = 0;
    }
}

/* WHAT IT DOES: Task that runs Clear Tranquil and draws its particles each frame.
 * HOW: Frame 60: each target gets a ball of water, sized by half its radius and 800 at the
 *      most. Frame 100: the targets show the effect. The task ends at frame 110.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004B4727 ff7 RunClearTranquil */
void RunClearTranquil(void)
{
    int notUsed[13];
    ShownEffectTask *ball;
    int thisUnused[2];
    s16 slot;
    int unused;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    DrawClearTranquilParticles();
    if (battlePaused) {
    } else {
        if (oneTask->frame == 60) {
            for (slot = 0; slot < 10; slot++) {
                if (clearTranquilTargets & 1 << slot) {
                    ball = (ShownEffectTask *)&effectTasks[StartEffectTask((int)UpdateClearTranquilBall)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)ball + 4));
                    ball->valueD = battleActorStates[slot].bodyRadius / 2;
                    if (ball->valueD > 800) {
                        ball->valueD = 800;
                    }
                }
            }
            PlayBattleSoundAtActor(304, -1, 64);
        }
        if (oneTask->frame == 100) {
            for (slot = 0; slot < 10; slot++) {
                if (clearTranquilTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
            PlayBattleSoundAtActor(108, -1, 64);
        }
        oneTask->frame++;
        if (oneTask->frame == 110) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws and moves all particles of Clear Tranquil.
 * HOW: Kind 1 is a streak, kind 2 a drop; 0 is a free place.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x004B48B1 ff7 DrawClearTranquilParticles */
void DrawClearTranquilParticles(void)
{
    s16 index;
    ClearTranquilParticle *particle;

    index = 0;
    for (particle = (ClearTranquilParticle *)&clearTranquilParticles[0].kind; index < 300; index++, particle++) {
        switch (particle->kind) {
        case 1:
            UpdateClearTranquilStreak(particle);
            break;
        case 2:
            UpdateClearTranquilDrop(particle);
        }
    }
}

/* WHAT IT DOES: Draws one drop of water of Clear Tranquil and moves it by one frame.
 * HOW: The picture has half its size, faces the camera and goes to black over 16 frames, after
 *      which the place is free again.
 * Entry: the particle.
 * Exit: nothing. */
/* @implements 0x004B491E ff7 UpdateClearTranquilDrop */
void UpdateClearTranquilDrop(ClearTranquilParticle *drop)
{
    clearTranquilDropSprite = GetSecondOfSet(2, clearTranquilDrawings);
    clearTranquilDropTexture = GetSpriteOfSet(2, clearTranquilDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)drop + 4), 0x800, 0);
    clearTranquilDropBlue = 128 - drop->age * 8;
    clearTranquilDropGreen = clearTranquilDropBlue;
    clearTranquilDropRed = clearTranquilDropGreen;
    clearTranquilPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&clearTranquilDropSprite, battleOrderingTable + 112, 12, clearTranquilPacket);
    if (battlePaused) {
    } else {
        drop->x += drop->motionX;
        drop->y += drop->motionY;
        drop->z += drop->motionZ;
        drop->age++;
        if (drop->age == 16) {
            drop->kind = 0;
        }
    }
}

/* WHAT IT DOES: Draws one streak of Clear Tranquil that runs to the target.
 * HOW: A line from black to blue-green on a chance direction. For 10 frames both ends come
 *      nearer, the outer one from 6000 and the inner one from 2000. The packet is always
 *      blended; the other way was left in the code but never runs.
 * Entry: the particle.
 * Exit: nothing. */
/* @implements 0x004B4A28 ff7 UpdateClearTranquilStreak */
void UpdateClearTranquilStreak(ClearTranquilParticle *streak)
{
    u8 colourBytes[4];
    int projectionFlagsNow;
    s16 innerEnd[2];
    s16 curInnerDistance;
    s16 outerEnd[2];
    s16 outerDistance;
    int thisAverageDepth;
    int matrixNow[4];
    int shiftXYBuffer[2];
    int matrixDepth[2];
    int screenPlace;
    PsxShadedQuadBytes *line;

    PsxRotMatrixYXZ((EffectScratchVector *)((int)streak + 12), (PsxMatrix *)matrixNow);
    *(int *)((char *)shiftXYBuffer + 2) = streak->x;
    *(int *)((char *)shiftXYBuffer + 6) = streak->y;
    *(int *)((char *)matrixDepth + 2) = streak->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    UpdateGteMatrices();
    outerDistance = (10 - streak->age) * 600;
    outerEnd[1] = 0;
    outerEnd[0] = outerEnd[1];
    PsxRotTransSV((EffectScratchVector *)outerEnd, (EffectScratchVector *)outerEnd, &projectionFlagsNow);
    curInnerDistance = (10 - streak->age) * 200;
    innerEnd[1] = 0;
    innerEnd[0] = innerEnd[1];
    PsxRotTransSV((EffectScratchVector *)innerEnd, (EffectScratchVector *)innerEnd, &projectionFlagsNow);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    line = (PsxShadedQuadBytes *)clearTranquilPacket;
    line->tag = line->tag & 0xffffff | 0x4000000;
    line->code = 80;
    if (1) {
        line->code = line->code | 2;
        colourBytes[3] = line->code;
    } else {
        line->code = line->code & ~0x2;
        colourBytes[3] = line->code;
    }
    thisAverageDepth = PsxTransformCorner0((ScratchCorners *)outerEnd, (int)&screenPlace, &projectionFlagsNow);
    if (thisAverageDepth > 0) {
        line->blue0 = 0;
        line->green0 = 0;
        line->red0 = 0;
        line->red1 = 0;
        line->blue1 = 128;
        line->green1 = 128;
        PsxTransformCorner1((EffectScratchVector *)innerEnd, (int)&screenPlace, &projectionFlagsNow);
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (battlePaused) {
    } else {
        streak->age++;
        if (streak->age == 10) {
            streak->kind = 0;
        }
    }
}

/* WHAT IT DOES: Task of the ball of water that grows over a target of Clear Tranquil and
 *      bursts.
 * HOW: The ball and its picture on the ground are drawn 3 above the ground with the same
 *      matrix; they grow evenly and fade to black. For 20 frames streaks run to the target, six
 *      a frame at first and one at the end; the result of the search for a free place is not
 *      tested there. On frame 35 two rings of 16 drops, leaning 45 degrees to either side, fly
 *      off. The task ends at 40.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004B4C11 ff7 UpdateClearTranquilBall */
void UpdateClearTranquilBall(void)
{
    int projectionUsed;
    s16 speedUsed[2];
    s16 ringPointZ;
    int ownUnused;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    s16 side;
    s16 theIndex;
    s16 curTurn[2];
    s16 leanZ;
    ShownEffectTask *taskUsed;
    int unused;
    int viewMatrixRoom[9];
    ClearTranquilParticle *oneStarted;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    taskUsed = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)clearTranquilBallTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = taskUsed->valueD * taskUsed->frame;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = taskUsed->x;
    *(int *)((char *)shiftXY + 6) = -3;
    *(int *)((char *)shiftDepth + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    clearTranquilBallFade = taskUsed->frame * 100;
    clearTranquilBallRequest = GetDrawingOfSet(0, clearTranquilDrawings);
    clearTranquilPacket = DrawEffectModel((ModelDrawRequest *)&clearTranquilBallRequest, battleOrderingTable + 112, 12, clearTranquilPacket);
    PsxRotMatrix((EffectScratchVector *)clearTranquilBallTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = taskUsed->valueD * taskUsed->frame;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = taskUsed->x;
    *(int *)((char *)shiftXY + 6) = -3;
    *(int *)((char *)shiftDepth + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    clearTranquilBallRequest = GetDrawingOfSet(1, clearTranquilDrawings);
    clearTranquilPacket = DrawEffectModel((ModelDrawRequest *)&clearTranquilBallRequest, battleOrderingTable + 112, 12, clearTranquilPacket);
    if (battlePaused) {
    } else {
        if (taskUsed->frame < 20) {
            for (theIndex = 0; theIndex < (20 - taskUsed->frame) / 4 + 1; theIndex++) {
                oneStarted = TakeClearTranquilParticle(1);
                oneStarted->x = taskUsed->x;
                oneStarted->y = taskUsed->y;
                oneStarted->z = taskUsed->z;
                oneStarted->motionX = rand() % 0x1000;
                oneStarted->motionY = rand() % 0x1000;
                oneStarted->motionZ = 0;
            }
        }
        if (taskUsed->frame == 35) {
            for (theIndex = 0; theIndex < 2; theIndex++) {
                for (side = 0; side < 16; side++) {
                    oneStarted = TakeClearTranquilParticle(2);
                    if (oneStarted) {
                        oneStarted->x = taskUsed->x;
                        oneStarted->y = taskUsed->y;
                        oneStarted->z = taskUsed->z;
                        speedUsed[0] = PsxSin(side * 256) * 200 >> 12;
                        speedUsed[1] = 0;
                        ringPointZ = PsxCos(side * 256) * 200 >> 12;
                        curTurn[1] = 0;
                        curTurn[0] = curTurn[1];
                        leanZ = theIndex * 0x400 - 512;
                        PsxRotMatrixZYX((ShownEffectTask *)curTurn, (PsxMatrixNode *)turnMatrix);
                        *(int *)((char *)shiftDepth + 2) = 0;
                        *(int *)((char *)shiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                        *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
                        PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                        PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                        PsxRotTransSV((EffectScratchVector *)speedUsed, (EffectScratchVector *)((int)oneStarted + 12), &projectionUsed);
                    }
                }
            }
        }
        taskUsed->frame++;
        if (taskUsed->frame == 40) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free place for a particle of Clear Tranquil and marks it as used.
 * HOW: Looks through all 300 places from the start.
 * Entry: the kind of the particle.
 * Exit: the particle, or 0 when none is free. */
/* @implements 0x004B501B ff7 TakeClearTranquilParticle */
ClearTranquilParticle *TakeClearTranquilParticle(s16 kind)
{
    s16 index;

    for (index = 0; index < 300; index++) {
        if (!clearTranquilParticles[index].kind) {
            clearTranquilParticles[index].kind = kind;
            clearTranquilParticles[index].age = 0;
            return &clearTranquilParticles[index];
        }
    }
    return 0;
}
