#include "game.h"

/* WHAT IT DOES: Loads the drawings of the vacuum: one model and one sprite from the folder
 *      SPECIAL/BAKYU.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0055EA50 ff7 LoadVacuumDrawings */
void LoadVacuumDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !vacuumDrawings) {
        fileCount = 2;
        files = vacuumFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/BAKYU", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&vacuumDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the vacuum, an attack of an enemy: a funnel stands before the attacker
 *      and balls and streaks of light are sucked in to it.
 * HOW: Loads the drawings when needed, sets the packet memory back to its beginning and starts
 *      the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055EAE0 ff7 PlayVacuum */
void PlayVacuum(int targetMask, int attacker)
{
    LoadVacuumDrawings();
    vacuumPacketPointer = (PsxShadedQuad *)psxPacketBuffer;
    vacuumFunnelBrightness = 0;
    StartVacuum(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target, the sound and the darkening of the stage.
 * HOW: The targets follow each other with a pause of 4. All 200 streaks are marked as free. The
 *      stage fades to three quarters black in 8 frames.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055EB0D ff7 StartVacuum */
void StartVacuum(int targetMask, int attacker)
{
    s16 index;

    ForEachTarget(targetMask, attacker, 4, (int)StartVacuumOnTarget);
    for (index = 0; index < 200; index++) {
        vacuumStreaks[index].active = 0;
    }
    PlayBattleSoundAtActor(97, attacker, 64);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 8);
}

/* WHAT IT DOES: Starts the task of the vacuum for one target.
 * HOW: The task keeps the place at the attacker where things are sucked in and, where other
 *      tasks hold their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055EB9A ff7 StartVacuumOnTarget */
void StartVacuumOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunVacuum)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the vacuum on one target frame by frame.
 * HOW: Draws the streaks each frame, also while the battle is paused. Frame 0 puts the funnel
 *      2400 in front of the attacker, facing the target. In frames 1 to 23 one streak and two
 *      balls start 5000 ahead on a circle of 3000. Frame 20 shows the hit mark at four times
 *      its size and tells the battle of the hit. The task ends from frame 30 on when no streak
 *      is left, and the stage gets light again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055EC10 ff7 RunVacuum */
void RunVacuum(void)
{
    int projectionFlagsKept;
    MovingEffectTask *newTask;
    int spare;
    s16 count;
    s16 streakCount;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    streakCount = DrawVacuumStreaks();
    if (battlePaused) {
        return;
    }
    if (!oneTask->frame) {
        vacuumTurnY = PsxArcTan(oneTask->stepX - oneTask->x, oneTask->stepZ - oneTask->z);
        vacuumTurnZ = 0;
        vacuumTurnX = vacuumTurnZ;
        PsxRotMatrixYXZ((EffectScratchVector *)&vacuumTurnX, (PsxMatrix *)vacuumMatrix);
        vacuumMatrixZ = 0;
        vacuumMatrixY = vacuumMatrixZ;
        vacuumMatrixX = vacuumMatrixY;
        PsxSetRotMatrix((PsxTurnMatrix *)vacuumMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)vacuumMatrix);
        vacuumFunnelX = 0;
        vacuumFunnelY = 0;
        vacuumFunnelZ = 0x960;
        PsxRotTransSV((EffectScratchVector *)&vacuumFunnelX, (EffectScratchVector *)&vacuumFunnelX, &projectionFlagsKept);
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawVacuumFunnel)];
        newTask->x = oneTask->x + vacuumFunnelX;
        newTask->y = oneTask->y + vacuumFunnelY;
        newTask->z = oneTask->z + vacuumFunnelZ;
        newTask->stepC = vacuumTurnY + 0x800;
        newTask->valueD = 0;
        newTask->valueC = 0;
    }
    if (oneTask->frame > 0 && oneTask->frame < 24) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunVacuumStreak)];
        vacuumStartAngle = rand() % 0x1000;
        newTask->stepX = PsxCos(vacuumStartAngle) * 0xbb8 >> 12;
        newTask->stepY = PsxSin(vacuumStartAngle) * 0xbb8 >> 12;
        newTask->stepZ = 0x1388;
        newTask->x = oneTask->x;
        newTask->y = oneTask->y;
        newTask->z = oneTask->z;
        newTask->stepC = vacuumTurnY;
        newTask->valueD = 0;
        newTask->valueC = 0;
        for (count = 0; count < 2; count++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawVacuumBall)];
            vacuumStartAngle = rand() % 0x1000;
            newTask->stepX = PsxCos(vacuumStartAngle) * 0xbb8 >> 12;
            newTask->stepY = PsxSin(vacuumStartAngle) * 0xbb8 >> 12;
            newTask->stepZ = 0x1388;
            newTask->x = oneTask->x;
            newTask->y = oneTask->y;
            newTask->z = oneTask->z;
            newTask->stepC = vacuumTurnY;
            newTask->valueD = 0;
            newTask->valueC = 0;
        }
    }
    if (oneTask->frame == 20) {
        StartHitMarkScaled(oneTask->target, 49, 0x4000);
        ShowTargetHit(oneTask->target);
    }
    oneTask->frame++;
    if (oneTask->frame >= 30 && !streakCount) {
        FadeStageBrightness(0, 10);
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws all streaks of the vacuum.
 * HOW: Goes through the 200 places and draws those in use.
 * Entry: nothing.
 * Exit: the number of streaks drawn. */
/* @implements 0x0055EFE1 ff7 DrawVacuumStreaks */
int DrawVacuumStreaks(void)
{
    int drawnCount;
    int index;

    drawnCount = 0;
    for (index = 0; index < 200; index++) {
        if (vacuumStreaks[index].active) {
            DrawVacuumStreak(&vacuumStreaks[index]);
            drawnCount++;
        }
    }
    return drawnCount;
}

/* WHAT IT DOES: Draws one piece of a streak of light and lets it get older.
 * HOW: An upright face from the place before to the place after a step, dark at the top and
 *      bright at the bottom. It gets 30 higher and lower each frame and darker with its age.
 *      After 8 frames its place in the list is free.
 * Entry: the streak.
 * Exit: nothing. */
/* @implements 0x0055F040 ff7 DrawVacuumStreak */
void DrawVacuumStreak(VacuumStreak *streak)
{
    DrawingList *faceDepth;
    int spare;
    s16 cornerD[2];
    s16 endBottomZ;
    s16 startBottomSpace[2];
    s16 startBottomZ;
    s16 oneEndTop[2];
    s16 endTopZ;
    s16 ownStartTop[2];
    s16 startTopZ;
    PsxShadedQuad *quad;
    int flags;
    int theStreakColour;
    s16 startWidthHeld;
    s16 endHeightUsed;
    int interpolation;

    theStreakColour = 0x3a000000;
    startWidthHeld = (streak->age + 1) * 30 + 30;
    endHeightUsed = streak->age * 30 + 30;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    ownStartTop[0] = streak->startX;
    ownStartTop[1] = streak->startY - startWidthHeld;
    startTopZ = streak->startZ;
    oneEndTop[0] = streak->endX;
    oneEndTop[1] = streak->endY - endHeightUsed;
    endTopZ = streak->endZ;
    startBottomSpace[0] = streak->startX;
    startBottomSpace[1] = streak->startY + startWidthHeld;
    startBottomZ = streak->startZ;
    cornerD[0] = streak->endX;
    cornerD[1] = streak->endY + endHeightUsed;
    endBottomZ = streak->endZ;
    quad = vacuumPacketPointer;
    faceDepth = PsxRotAverage4((QuadCorners *)ownStartTop, (SmokeEffectTask *)startBottomSpace, (TrailEdge *)oneEndTop, (SmokeEffectTask *)cornerD, (int)&interpolation, &flags);
    if ((int)faceDepth > 0) {
        theStreakColour += (8 - streak->age) * 0x101010;
        quad->tag = 0x8000000;
        quad->colour2 = theStreakColour - 0x101010;
        quad->colour0 = quad->colour2;
        quad->colour3 = theStreakColour;
        quad->colour1 = theStreakColour;
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    if (battlePaused) {
    } else {
        streak->age++;
        if (streak->age == 8) {
            streak->active = 0;
        }
    }
}

/* WHAT IT DOES: Draws a ball of light that is sucked in by the attacker.
 * HOW: Its place is counted from the attacker, turned towards the target. The distance to the
 *      middle line drops by a quarter each frame, and it comes nearer by 300. Ends after 10
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055F1F4 ff7 DrawVacuumBall */
void DrawVacuumBall(void)
{
    int projectionFlagsKept;
    s16 point[2];
    s16 pointZUsed;
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    vacuumBallAnimation = GetSecondOfSet(1, vacuumDrawings);
    vacuumBallTexture = GetSpriteOfSet(1, vacuumDrawings);
    point[0] = oneTask->stepX;
    point[1] = oneTask->stepY;
    pointZUsed = oneTask->stepZ;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 20), (PsxMatrix *)matrix);
    *(int *)((char *)matrixPlace + 2) = oneTask->x;
    *(int *)((char *)matrixPlace + 6) = oneTask->y;
    *(int *)((char *)shiftZ + 2) = oneTask->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxRotTransSV((EffectScratchVector *)point, (EffectScratchVector *)point, &projectionFlagsKept);
    PlaceScaledBillboard((EffectScratchVector *)point, 0x2000, 0);
    vacuumBallFrame = oneTask->frame % 2;
    vacuumPacketPointer = (PsxShadedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&vacuumBallAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)vacuumPacketPointer);
    if (battlePaused) {
    } else {
        oneTask->stepX += (0 - oneTask->stepX) / 4;
        oneTask->stepY += (0 - oneTask->stepY) / 4;
        oneTask->stepZ -= 300;
        oneTask->frame++;
        if (oneTask->frame == 10) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the head of a streak that is sucked in and leaves a piece of light behind
 *      it.
 * HOW: Moves like a ball of the vacuum, but is not seen itself: the places before and after the
 *      step are put in a free place of the list of streaks. Ends after 10 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055F39E ff7 RunVacuumStreak */
void RunVacuumStreak(void)
{
    s16 startPoint[2];
    s16 startPointZ;
    int projectionFlags;
    int matrixRoom[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int unused[2];
    MovingEffectTask *head;
    VacuumStreak *streakUsed;
    s16 newPointRoom[2];
    s16 endPointZ;

    head = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        startPoint[0] = head->stepX;
        startPoint[1] = head->stepY;
        startPointZ = head->stepZ;
        head->stepX += (0 - head->stepX) / 4;
        newPointRoom[0] = head->stepX;
        head->stepY += (0 - head->stepY) / 4;
        newPointRoom[1] = head->stepY;
        head->stepZ -= 300;
        endPointZ = head->stepZ;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)head + 20), (PsxMatrix *)matrixRoom);
        *(int *)((char *)matrixPlace + 2) = head->x;
        *(int *)((char *)matrixPlace + 6) = head->y;
        *(int *)((char *)curShiftZ + 2) = head->z;
        PsxSetRotMatrix((PsxTurnMatrix *)matrixRoom);
        PsxSetTransMatrix((PsxMatrixNode *)matrixRoom);
        PsxRotTransSV((EffectScratchVector *)startPoint, (EffectScratchVector *)startPoint, &projectionFlags);
        PsxRotTransSV((EffectScratchVector *)newPointRoom, (EffectScratchVector *)newPointRoom, &projectionFlags);
        streakUsed = NewVacuumStreak();
        if (streakUsed) {
            streakUsed->startX = startPoint[0];
            streakUsed->startY = startPoint[1];
            streakUsed->startZ = startPointZ;
            streakUsed->endX = newPointRoom[0];
            streakUsed->endY = newPointRoom[1];
            streakUsed->endZ = endPointZ;
            streakUsed->age = 0;
        }
        head->frame++;
        if (head->frame == 10) {
            head->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free place in the list of streaks.
 * HOW: Looks through the 200 places and marks the first free one as used.
 * Entry: nothing.
 * Exit: the streak, or 0 when all places are taken. */
/* @implements 0x0055F55D ff7 NewVacuumStreak */
VacuumStreak *NewVacuumStreak(void)
{
    int index;

    for (index = 0; index < 200; index++) {
        if (!vacuumStreaks[index].active) {
            vacuumStreaks[index].active = 1;
            return &vacuumStreaks[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws the funnel of the vacuum and shakes the camera.
 * HOW: The model is seven times its size and goes through five palettes. It fades in for 6
 *      frames, fades out from frame 31 on and ends at 36. The point the camera looks at jumps
 *      up and down by 32 every other frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055F5B1 ff7 DrawVacuumFunnel */
void DrawVacuumFunnel(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int curUnused[4];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    vacuumFunnelModel = GetDrawingOfSet(0, vacuumDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 20), (PsxMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)vacuumFunnelScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    vacuumFunnelPalette = task->frame % 5 * 3 * 64;
    vacuumFunnelFade = vacuumFunnelBrightness * 112 / 6;
    vacuumPacketPointer = (PsxShadedQuad *)DrawEffectModel((ModelDrawRequest *)&vacuumFunnelModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)vacuumPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 6) {
            vacuumFunnelBrightness++;
        }
        if (task->frame > 30) {
            vacuumFunnelBrightness--;
        }
        cameraTargetY += task->frame % 2 * 64 - 32;
        task->frame++;
        if (task->frame == 36) {
            task->state = 0xffff;
        }
    }
}
