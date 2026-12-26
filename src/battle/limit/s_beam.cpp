#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 9 models and sprites from the folder
 *      LIMIT/S_BEAM.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0046FE70 ff7 LoadSatelliteBeamDrawings */
void LoadSatelliteBeamDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !satelliteBeamDrawings) {
        fileCount = 9;
        files = satelliteBeamFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/S_BEAM", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&satelliteBeamDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Barret's limit break Satellite Beam.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0046FF00 ff7 PlaySatelliteBeam */
int PlaySatelliteBeam(int targetMask, int actor)
{
    LoadSatelliteBeamDrawings();
    StartSatelliteBeam(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the main task of Satellite Beam.
 * HOW: Works out the middle of all targets, and which way the beams lean, by the way the actor
 *      faces.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0046FF1C ff7 StartSatelliteBeam */
void StartSatelliteBeam(int targetMask, int actor)
{
    int targets;
    int unused;

    satelliteBeamTargetMask = targetMask;
    targets = CountTargets(satelliteBeamTargetMask);
    satelliteBeamAimingFrames = (targets - 1) * 5 + 23;
    GetTargetsCentre(targetMask, (PointWork *)&satelliteBeamCentreX);
    StartEffectTask((int)RunSatelliteBeam);
    *(int *)&satelliteBeamSlant = battleActorStates[actor].turnY + 0x400 < 0x800 ? -256 : 256;
}

/* WHAT IT DOES: Runs Satellite Beam: first the aiming, then the beams.
 * HOW: Frame 18 starts the aiming and plays its sound. Frame 90 starts an impact at each of the
 *      six places of the enemies, 5 frames apart, and the thin beams round them; the task then
 *      ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046FFA1 ff7 RunSatelliteBeam */
void RunSatelliteBeam(void)
{
    s16 *newTask;
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 18) {
            newTask = (s16 *)(StartEffectTask((int)RunSatelliteBeamAiming) * 32 + (int)&effectTasks[0].state);
            *newTask = 0;
            PlayEffectSound(32, 64, 582);
        }
        if (task->frame == 90) {
            ForEachTarget(0x3f0, 0, 5, (int)StartSatelliteBeamImpact);
            newTask = (s16 *)(StartEffectTask((int)StartSatelliteBeamStrays) * 32 + (int)&effectTasks[0].state);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Lays a tint over the battle picture and gives every target a sight.
 * HOW: The tint is one packet of the size of the battle picture, drawn in every frame. Every 5
 *      frames the next target of the mask gets its sight. The task ends after frame 65.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the actor to
 *        look at next.
 * Exit: nothing. */
/* @implements 0x00470067 ff7 RunSatelliteBeamAiming */
void RunSatelliteBeamAiming(void)
{
    s16 *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    satelliteBeamTintX = battleViewX;
    satelliteBeamTintY = battleViewY;
    satelliteBeamTintWidth = battleViewWidth;
    satelliteBeamTintHeight = battleViewHeight;
    SetPrimitiveDepth(0.0f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)satelliteBeamTintPacket);
    if (battlePaused) {
    } else {
        if (satelliteBeamTargetMask >= 1 << task->state && !(task->frame % 5)) {
            while (!(satelliteBeamTargetMask & 1 << task->state)) {
                task->state++;
            }
            newTask = (s16 *)(StartEffectTask((int)StartSatelliteBeamSight) * 32 + (int)&effectTasks[0].state);
            *newTask = task->frame;
            GetActorBonePosition(task->state, battleActorStates[task->state].centerPart, (PointWork *)((int)newTask + 4));
            task->state++;
        }
        if (task->frame >= 65) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the parts of the sight of one target.
 * HOW: The crosshair starts at once from a fixed point before the camera, which is carried back
 *      into the battle. The corners and the marks follow in frame 5. Each part gets the frame
 *      of the aiming in which it starts, so that all sights end together.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the frame of the
 *        aiming.
 * Exit: nothing. */
/* @implements 0x004701CA ff7 StartSatelliteBeamSight */
void StartSatelliteBeamSight(void)
{
    EffectTask *newTask;
    EffectScratchWork *matrix;
    EffectScratchVector *offset;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        matrix = (EffectScratchWork *)GetScratchpad(0);
        offset = (EffectScratchVector *)((int)matrix + 30);
        if (!theTask->frame) {
            newTask = &effectTasks[StartEffectTask((int)DrawSatelliteBeamCrosshair)];
            newTask->state = theTask->state + theTask->frame;
            PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)matrix);
            offset->x = satelliteBeamCrosshairStartX - battleCameraTransX;
            offset->y = satelliteBeamCrosshairStartY - battleCameraTransY;
            offset->z = satelliteBeamCrosshairStartZ - battleCameraTransZ;
            PsxApplyMatrixSV((PsxMatrix *)matrix, offset, (PointWork *)((int)newTask + 4));
            *(Block8 *)((char *)newTask + 12) = *(Block8 *)((char *)theTask + 4);
        }
        if (theTask->frame == 5) {
            newTask = &effectTasks[StartEffectTask((int)DrawSatelliteBeamCorners)];
            newTask->state = theTask->state + theTask->frame;
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)theTask + 4);
        }
        if (theTask->frame == 5) {
            newTask = &effectTasks[StartEffectTask((int)DrawSatelliteBeamMarks)];
            newTask->state = theTask->state + theTask->frame;
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)theTask + 4);
            newTask->stepX = rand() % 40 + 80;
            newTask->stepY = rand() % 30 + 60;
            theTask->state = 0xffff;
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws the two crossed white lines that run to a target.
 * HOW: The crossing reaches the target in 5 frames, with lines over the whole picture. Then the
 *      lines shrink to 16 units on each side in 5 frames, and stay until frame 65 of the
 *      aiming. They are cut off at the edges of the battle picture.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the frame of the
 *        aiming in which it started.
 * Exit: nothing. */
/* @implements 0x004703A8 ff7 DrawSatelliteBeamCrosshair */
void DrawSatelliteBeamCrosshair(void)
{
    int reach;
    EffectScratchVector *place;
    int *projectionFlags;
    MovingEffectTask *crosshair;
    int frames;
    int progress;
    PsxQuadShorts *line;
    ScratchCorners *centre;
    EffectScratchWork *myDepthWork;

    crosshair = (MovingEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    myDepthWork = (EffectScratchWork *)((int)place + 8);
    projectionFlags = (int *)((int)myDepthWork + 4);
    centre = (ScratchCorners *)((int)projectionFlags + 4);
    frames = crosshair->frame;
    if (frames < 5) {
        progress = (frames << 12) / 5;
        place->x = crosshair->stepX * progress + crosshair->x * (0x1000 - progress) >> 12;
        crosshair->x = place->x;
        place->y = crosshair->stepY * progress + crosshair->y * (0x1000 - progress) >> 12;
        crosshair->y = place->y;
        place->z = crosshair->stepZ * progress + crosshair->z * (0x1000 - progress) >> 12;
        crosshair->z = place->z;
        reach = battleViewWidth;
    } else {
        frames -= 5;
        if (frames < 5) {
            place->x = crosshair->stepX;
            place->y = crosshair->stepY;
            place->z = crosshair->stepZ;
            reach = battleViewWidth + (16 - battleViewWidth) * frames / 5;
        } else if (crosshair->state + crosshair->frame < 65) {
            place->x = crosshair->stepX;
            place->y = crosshair->stepY;
            place->z = crosshair->stepZ;
            reach = 16;
        } else {
            crosshair->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPersKeepDepth(place, centre, myDepthWork, projectionFlags);
    if (!(*projectionFlags & 0x60000)) {
        line = (PsxQuadShorts *)GetPrimitiveBuffer();
        line->tag = 0x3000000;
        line->colour = 0x40ffffff;
        line->uv0 = centre->corner0X;
        line->x0 = line->uv0;
        line->y0 = centre->corner0Y - reach < *(int *)&battleViewY ? *(int *)&battleViewY : centre->corner0Y - reach;
        line->palette = centre->corner0Y + reach > battleViewBottom ? battleViewBottom : centre->corner0Y + reach;
        SetPrimitiveDepth(0.0f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)line);
        line->tag = 0x3000000;
        line->colour = 0x40ffffff;
        line->palette = centre->corner0Y;
        line->y0 = line->palette;
        line->x0 = centre->corner0X - reach < *(int *)&battleViewX ? *(int *)&battleViewX : centre->corner0X - reach;
        line->uv0 = centre->corner0X + reach > battleViewRight ? battleViewRight : centre->corner0X + reach;
        SetPrimitiveDepth(0.0f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (!battlePaused) {
        crosshair->frame++;
    }
}

/* WHAT IT DOES: Draws the four corners that close in on a target.
 * HOW: One model is drawn four times, mirrored by its flags. The corners start 80 by 60 units
 *      away on the screen and meet in 5 frames; then they stay for 2, blink for 6 and stay
 *      until frame 65 of the aiming. Their place is worked out on the screen first and then
 *      turned back into one before the camera.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the frame of the
 *        aiming in which they started.
 * Exit: nothing. */
/* @implements 0x0047073C ff7 DrawSatelliteBeamCorners */
void DrawSatelliteBeamCorners(void)
{
    int *thisMiddleY;
    int *middleX;
    int offsetY;
    int offsetX;
    int *projectionFlags;
    EffectTask *taskUsed;
    int frames;
    ScratchCorners *theScreenPoint;
    EffectScratchWork *depth;

    taskUsed = &effectTasks[currentEffectTask];
    satelliteBeamCornerModel = GetDrawingOfSet(0, satelliteBeamDrawings);
    depth = (EffectScratchWork *)GetScratchpad(0);
    projectionFlags = (int *)((int)depth + 4);
    theScreenPoint = (ScratchCorners *)((int)projectionFlags + 4);
    middleX = (int *)((int)theScreenPoint + 4);
    thisMiddleY = (int *)((int)middleX + 4);
    frames = taskUsed->frame;
    if (frames < 5) {
        offsetX = frames * -80 / 5 + 80;
        offsetY = frames * -60 / 5 + 60;
    } else {
        frames -= 5;
        if (frames < 2) {
            offsetX = 0;
            offsetY = 0;
        } else {
            frames -= 2;
            if (frames < 6) {
                if ((frames & 1) == 1) {
                    if (!battlePaused) {
                        taskUsed->frame++;
                    }
                    return;
                }
                offsetX = 0;
                offsetY = 0;
            } else if (taskUsed->state + taskUsed->frame < 65) {
                offsetX = 0;
                offsetY = 0;
            } else {
                taskUsed->state = 0xffff;
                return;
            }
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPersKeepDepth((EffectScratchVector *)((int)taskUsed + 4), theScreenPoint, depth, projectionFlags);
    if (!(*projectionFlags & 0x60000)) {
        PsxReadGeomOffset(middleX, thisMiddleY);
        if (!battleResolutionMode) {
            *middleX = 160;
            *thisMiddleY = 120;
        } else {
            *middleX = 320;
            *thisMiddleY = 240;
        }
        theScreenPoint->corner0X -= *middleX;
        theScreenPoint->corner0Y -= *thisMiddleY;
        theScreenPoint->corner0X = theScreenPoint->corner0X / battlePixelScale;
        theScreenPoint->corner0Y = theScreenPoint->corner0Y / battlePixelScale;
        satelliteBeamCornerX = (theScreenPoint->corner0X + offsetX) * 8;
        satelliteBeamCornerY = (theScreenPoint->corner0Y - offsetY) * 8;
        satelliteBeamCornerZ = PsxReadGeomScreen() * 8;
        satelliteBeamCornerFlags = 160;
        PsxSetRotMatrix((PsxTurnMatrix *)satelliteBeamCornerMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)satelliteBeamCornerMatrix);
        satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamCornerModel, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
        satelliteBeamCornerX = (theScreenPoint->corner0X - offsetX) * 8;
        satelliteBeamCornerFlags |= 1;
        PsxSetTransMatrix((PsxMatrixNode *)satelliteBeamCornerMatrix);
        satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamCornerModel, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
        satelliteBeamCornerY = (theScreenPoint->corner0Y + offsetY) * 8;
        satelliteBeamCornerFlags |= 2;
        PsxSetRotMatrix((PsxTurnMatrix *)satelliteBeamCornerMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)satelliteBeamCornerMatrix);
        satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamCornerModel, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
        satelliteBeamCornerX = (theScreenPoint->corner0X + offsetX) * 8;
        satelliteBeamCornerFlags &= ~0x1;
        PsxSetRotMatrix((PsxTurnMatrix *)satelliteBeamCornerMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)satelliteBeamCornerMatrix);
        satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamCornerModel, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
    }
    if (!battlePaused) {
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Draws the two marks that come together on a target.
 * HOW: They come from opposite sides along a bow and shrink to half their size in 5 frames,
 *      then stay until frame 65 of the aiming. Their place is worked out on the screen, as that
 *      of the corners.
 * Entry: the task slot of the running effect (currentEffectTask); stepX and stepY are the way
 *        they start from.
 * Exit: nothing. */
/* @implements 0x00470AFE ff7 DrawSatelliteBeamMarks */
void DrawSatelliteBeamMarks(void)
{
    int *thisMiddleY;
    int *middleX;
    int offsetY;
    int offsetX;
    int *projectionFlags;
    EffectTask *taskUsed;
    int frames;
    ScratchCorners *theScreenPoint;
    EffectScratchWork *depth;

    taskUsed = &effectTasks[currentEffectTask];
    satelliteBeamMarkAnimation = GetSecondOfSet(4, satelliteBeamDrawings);
    satelliteBeamMarkTexture = GetSpriteOfSet(4, satelliteBeamDrawings);
    theScreenPoint = GetScratchpad(0);
    depth = (EffectScratchWork *)((int)theScreenPoint + 4);
    projectionFlags = (int *)((int)depth + 4);
    middleX = (int *)((int)projectionFlags + 4);
    thisMiddleY = (int *)((int)middleX + 4);
    frames = taskUsed->frame;
    if (frames < 5) {
        offsetX = taskUsed->stepX + (0 - taskUsed->stepX) * frames / 5;
        offsetY = taskUsed->stepY + (0 - taskUsed->stepY) * frames / 5;
        offsetX -= PsxSin(frames * 0x800 / 5) * 50 >> 12;
        satelliteBeamMarkScaleZ = frames * -0x800 / 5 + 0x1000;
        satelliteBeamMarkScaleY = satelliteBeamMarkScaleZ;
        satelliteBeamMarkScaleX = satelliteBeamMarkScaleY;
    } else if (taskUsed->state + taskUsed->frame < 65) {
        offsetX = 0;
        offsetY = 0;
        satelliteBeamMarkScaleZ = 0x800;
        satelliteBeamMarkScaleY = satelliteBeamMarkScaleZ;
        satelliteBeamMarkScaleX = satelliteBeamMarkScaleY;
    } else {
        taskUsed->state = 0xffff;
        return;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPersKeepDepth((EffectScratchVector *)((int)taskUsed + 4), theScreenPoint, depth, projectionFlags);
    if (!(*projectionFlags & 0x60000)) {
        PsxReadGeomOffset(middleX, thisMiddleY);
        switch (battleResolutionMode) {
        case 0:
            *middleX = 160;
            *thisMiddleY = 120;
            break;
        default:
            *middleX = 320;
            *thisMiddleY = 240;
        }
        theScreenPoint->corner0X -= *middleX;
        theScreenPoint->corner0Y -= *thisMiddleY;
        theScreenPoint->corner0X = theScreenPoint->corner0X / battlePixelScale;
        theScreenPoint->corner0Y = theScreenPoint->corner0Y / battlePixelScale;
        satelliteBeamMarkX = (theScreenPoint->corner0X + offsetX) * 8;
        satelliteBeamMarkY = (theScreenPoint->corner0Y + offsetY) * 8;
        satelliteBeamMarkZ = PsxReadGeomScreen() * 8;
        PsxSetRotMatrix((PsxTurnMatrix *)&satelliteBeamMarkScaleX);
        PsxSetTransMatrix((PsxMatrixNode *)&satelliteBeamMarkScaleX);
        satelliteBeamMarkFrame = 0;
        satelliteBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&satelliteBeamMarkAnimation, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
        satelliteBeamMarkX = (theScreenPoint->corner0X - offsetX) * 8;
        satelliteBeamMarkY = (theScreenPoint->corner0Y - offsetY) * 8;
        PsxSetTransMatrix((PsxMatrixNode *)&satelliteBeamMarkScaleX);
        satelliteBeamMarkFrame = 1;
        satelliteBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&satelliteBeamMarkAnimation, battleOrderingTable + 0x4084, 0, satelliteBeamPacketPointer);
    }
    if (!battlePaused) {
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Starts the thin beams that strike round the targets.
 * HOW: Every third of 33 frames one comes down at a random place within 3000 units of the
 *      middle of the targets, with a glow on the ground.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00470E5F ff7 StartSatelliteBeamStrays */
void StartSatelliteBeamStrays(void)
{
    MovingEffectTask *newTask;
    EffectTask *task;
    ShownEffectTask *theGlow;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(task->frame % 3)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamStray)];
            newTask->x = satelliteBeamCentreX + rand() % 0x1770 + (-0xbb8);
            newTask->y = 0;
            newTask->z = satelliteBeamCentreZ + rand() % 0x1770 + (-0xbb8);
            newTask->stepX = satelliteBeamSlant;
            newTask->stepY = 0;
            newTask->stepZ = 0;
            newTask->valueD = 0xfed4;
            theGlow = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamGroundGlow)];
            *(Block8 *)((char *)theGlow + 4) = *(Block8 *)((char *)newTask + 4);
            theGlow->stepC = 0x800;
        }
        task->frame++;
        if (task->frame >= 33) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow on the ground where a beam strikes.
 * HOW: In 10 frames it grows from an eighth to its full size while its fade value falls from
 *      128 to 0.
 * Entry: the task slot of the running effect (currentEffectTask); stepC is the full size.
 * Exit: nothing. */
/* @implements 0x00470F93 ff7 DrawSatelliteBeamGroundGlow */
void DrawSatelliteBeamGroundGlow(void)
{
    int theProgress;
    ShownEffectTask *task;
    int unused;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(satelliteBeamGroundGlowWorkReady & 1)) {
        satelliteBeamGroundGlowWorkReady |= 1;
        satelliteBeamGroundGlowWork = (EffectScratchWork *)GetScratchpad(0);
    }
    satelliteBeamGroundGlowModel = GetDrawingOfSet(8, satelliteBeamDrawings);
    theProgress = (task->frame << 12) / 10;
    satelliteBeamGroundGlowFade = (theProgress * -128 >> 12) + 128;
    theProgress = (theProgress * 0xe00 >> 12) + 512;
    satelliteBeamGroundGlowScaleZ = task->stepC * theProgress >> 12;
    satelliteBeamGroundGlowScaleY = satelliteBeamGroundGlowScaleZ;
    satelliteBeamGroundGlowScaleX = satelliteBeamGroundGlowScaleY;
    satelliteBeamGroundGlowX = task->x;
    satelliteBeamGroundGlowY = 0;
    satelliteBeamGroundGlowZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&satelliteBeamGroundGlowScaleX, (PsxMatrixNode *)satelliteBeamGroundGlowWork);
    PsxSetRotMatrix((PsxTurnMatrix *)satelliteBeamGroundGlowWork);
    PsxSetTransMatrix((PsxMatrixNode *)satelliteBeamGroundGlowWork);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamGroundGlowModel, battleOrderingTable + 0x406c, 0, satelliteBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one thin beam.
 * HOW: It leans to one side, stays for 5 frames and gets narrower for 5 more. It is moved along
 *      the line of sight by valueD.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00471111 ff7 DrawSatelliteBeamStray */
void DrawSatelliteBeamStray(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *task;
    EffectScratchWork *thisScale;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    satelliteBeamStrayModel = GetDrawingOfSet(1, satelliteBeamDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    thisScale = (EffectScratchWork *)((int)matrix + 30);
    frames = task->frame;
    if (frames < 5) {
        thisScale->z = 512;
        thisScale->x = 512;
        thisScale->y = 0x800;
    } else {
        frames -= 5;
        if (frames < 5) {
            thisScale->z = frames * -512 / 5 + 512;
            thisScale->x = thisScale->z;
            thisScale->y = 0x800;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)thisScale);
    PsxVectorNormal((EffectScratchWork *)((int)matrix + 18), thisScale);
    matrix->transX -= thisScale->x * task->valueD >> 12;
    matrix->transY -= thisScale->y * task->valueD >> 12;
    matrix->transZ -= thisScale->z * task->valueD >> 12;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamStrayModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts one impact at the place of an enemy.
 * HOW: A target is struck where it stands. For an actor that is no target the beam strikes a
 *      random place within 3000 units of the middle of the targets, and hits nobody.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00471311 ff7 StartSatelliteBeamImpact */
void StartSatelliteBeamImpact(int actor)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSatelliteBeamImpact)];
    if (satelliteBeamTargetMask & 1 << actor) {
        GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)task + 4));
        task->y = 0;
        task->valueD = battleActorStates[actor].bodyRadius;
        task->valueC = actor;
    } else {
        task->x = satelliteBeamCentreX + rand() % 0x1770 + (-0xbb8);
        task->y = 0;
        task->z = satelliteBeamCentreZ + rand() % 0x1770 + (-0xbb8);
        task->valueD = 1000;
        task->valueC = 0xffff;
    }
}

/* WHAT IT DOES: Runs one impact: the thick beam, the blast and the hit.
 * HOW: Frame 0 starts the beam. Frame 1 starts the blast, its rings, 15 splinters that fly up
 *      to all sides, and the glow on the ground; the battle is told of the hit and the task
 *      ends.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the target, -1 for
 *        none.
 * Exit: nothing. */
/* @implements 0x004713FB ff7 RunSatelliteBeamImpact */
void RunSatelliteBeamImpact(void)
{
    MovingEffectTask *newTask;
    PsxMatrix *turnMatrix;
    int curScratchEnd;
    EffectScratchVector *vector;
    int index;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        vector = (EffectScratchVector *)GetScratchpad(0);
        turnMatrix = (PsxMatrix *)((int)vector + 8);
        curScratchEnd = (int)turnMatrix + 30;
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamColumn)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            newTask->y = 0;
            newTask->stepX = satelliteBeamSlant;
            newTask->stepY = 0;
            newTask->stepZ = 0;
            newTask->valueD = 0xfc18;
        }
        if (task->frame == 1) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamBlast)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            newTask->stepX = 0;
            newTask->stepY = 0;
            newTask->stepZ = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartSatelliteBeamRings)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            for (index = 0; index < 15; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamSplinter)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
                vector->x = 0;
                vector->y = rand() & 0xfff;
                vector->z = -((rand() & 0x1ff) + 512);
                PsxRotMatrixYXZ(vector, turnMatrix);
                vector->x = rand() % 300 + 500;
                vector->y = 0;
                vector->z = 0;
                PsxApplyMatrixSV(turnMatrix, vector, (PointWork *)((int)newTask + 12));
                newTask->stepC = rand() & 0x3f;
                newTask->valueD = rand() & 0x3f;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamGroundGlow)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            newTask->stepC = 0x2000;
            if (task->valueC != -1) {
                ShowTargetHit(task->valueC);
            }
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the thick beam of an impact.
 * HOW: It is the model of the thin beam, four times as wide. It leans to one side, stays for 10
 *      frames and gets narrower for 5 more. It is moved along the line of sight by valueD.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00471692 ff7 DrawSatelliteBeamColumn */
void DrawSatelliteBeamColumn(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *task;
    EffectScratchWork *thisScale;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    satelliteBeamColumnModel = GetDrawingOfSet(1, satelliteBeamDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    thisScale = (EffectScratchWork *)((int)matrix + 30);
    frames = task->frame;
    if (frames < 10) {
        thisScale->z = 0x800;
        thisScale->x = 0x800;
        thisScale->y = 0x800;
    } else {
        frames -= 10;
        if (frames < 5) {
            thisScale->z = frames * -0x800 / 5 + 0x800;
            thisScale->x = thisScale->z;
            thisScale->y = 0x800;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)thisScale);
    PsxVectorNormal((EffectScratchWork *)((int)matrix + 18), thisScale);
    matrix->transX -= thisScale->x * task->valueD >> 12;
    matrix->transY -= thisScale->y * task->valueD >> 12;
    matrix->transZ -= thisScale->z * task->valueD >> 12;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamColumnModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the blast of an impact.
 * HOW: Three models lie at one place, the last one twice as large as the others. They grow
 *      evenly for 20 frames and fade to black in the last 15.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00471892 ff7 DrawSatelliteBeamBlast */
void DrawSatelliteBeamBlast(void)
{
    PsxTurnMatrix *cameraMatrix;
    PsxMatrix *matrix;
    EffectTask *task;
    ScaleWork *blastScale;
    int frames;

    task = &effectTasks[currentEffectTask];
    matrix = (PsxMatrix *)GetScratchpad(0);
    blastScale = (ScaleWork *)((int)matrix + 30);
    cameraMatrix = (PsxTurnMatrix *)((int)blastScale + 16);
    frames = task->frame;
    if (frames < 5) {
        satelliteBeamBlastFade = 0;
    } else {
        frames -= 5;
        if (frames < 15) {
            satelliteBeamBlastFade = (frames << 12) / 15;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    blastScale->scaleZ = (task->frame << 12) / 20;
    blastScale->scaleY = blastScale->scaleZ;
    blastScale->scaleX = blastScale->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    PsxScaleMatrix(matrix, blastScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    PsxSetFarColour(0, 0, 0);
    satelliteBeamBlastModel = GetDrawingOfSet(7, satelliteBeamDrawings);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamBlastModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    satelliteBeamBlastModel = GetDrawingOfSet(6, satelliteBeamDrawings);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamBlastModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)satelliteBeamBlastTurn, matrix);
    blastScale->scaleZ = blastScale->scaleX * 2;
    blastScale->scaleY = blastScale->scaleZ;
    blastScale->scaleX = blastScale->scaleY;
    PsxScaleMatrix(matrix, blastScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    satelliteBeamBlastModel = GetDrawingOfSet(2, satelliteBeamDrawings);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamBlastModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the 13 rings of an impact, one per frame.
 * HOW: Each is 100 units higher and larger than the one before. The last two start partly
 *      faded.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00471B00 ff7 StartSatelliteBeamRings */
void StartSatelliteBeamRings(void)
{
    ShownEffectTask *newTask;
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSatelliteBeamRing)];
        *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        newTask->stepC = task->frame * 0xc00 / 13 + 0x400;
        if (task->frame > 10) {
            newTask->frame = task->frame - 10;
        }
        task->y -= 100;
        task->frame++;
        if (task->frame >= 13) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring and lets it fade to black in 3 frames.
 * HOW: The ring lies level and has the size its task was given.
 * Entry: the task slot of the running effect (currentEffectTask); stepC is the size.
 * Exit: nothing. */
/* @implements 0x00471BD1 ff7 DrawSatelliteBeamRing */
void DrawSatelliteBeamRing(void)
{
    EffectScratchWork *viewMatrix;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    satelliteBeamRingModel = GetDrawingOfSet(3, satelliteBeamDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    satelliteBeamRingFade = (task->frame << 12) / 3;
    satelliteBeamRingScaleZ = task->stepC;
    satelliteBeamRingScaleY = satelliteBeamRingScaleZ;
    satelliteBeamRingScaleX = satelliteBeamRingScaleY;
    satelliteBeamRingX = task->x;
    satelliteBeamRingY = task->y;
    satelliteBeamRingZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&satelliteBeamRingScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    satelliteBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&satelliteBeamRingModel, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 3) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splinter of the blast and moves it on.
 * HOW: It tumbles about two axes, loses a sixteenth of its speed each frame and gets 60 more
 *      downwards. It keeps its light for 10 frames and gets dark in 5 more.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00471D09 ff7 DrawSatelliteBeamSplinter */
void DrawSatelliteBeamSplinter(void)
{
    PsxTurnMatrix *matrix;
    EffectScratchVector *oneTurn;
    MovingEffectTask *splinter;
    int frames;

    splinter = (MovingEffectTask *)&effectTasks[currentEffectTask];
    satelliteBeamSplinterAnimation = GetSecondOfSet(5, satelliteBeamDrawings);
    satelliteBeamSplinterTexture = GetSpriteOfSet(5, satelliteBeamDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    oneTurn = (EffectScratchVector *)((int)matrix + 30);
    frames = splinter->frame;
    if (frames < 10) {
        satelliteBeamSplinterColour = 0x2c808080;
    } else {
        frames -= 10;
        if (frames < 5) {
            satelliteBeamSplinterBlue = frames * -128 / 5 + 128;
            satelliteBeamSplinterGreen = satelliteBeamSplinterBlue;
            *(u8 *)&satelliteBeamSplinterColour = satelliteBeamSplinterGreen;
            satelliteBeamSplinterCode = 46;
        } else {
            splinter->state = 0xffff;
            return;
        }
    }
    oneTurn->x = splinter->frame * splinter->stepC;
    oneTurn->y = splinter->frame * splinter->valueD;
    oneTurn->z = 0;
    PsxRotMatrixYXZ(oneTurn, (PsxMatrix *)matrix);
    matrix->transX = splinter->x;
    matrix->transY = splinter->y;
    matrix->transZ = splinter->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    satelliteBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&satelliteBeamSplinterAnimation, battleOrderingTable + 112, 12, satelliteBeamPacketPointer);
    if (!battlePaused) {
        splinter->frame++;
        splinter->x += splinter->stepX;
        splinter->y += splinter->stepY;
        splinter->z += splinter->stepZ;
        splinter->stepX = splinter->stepX * 0xf00 >> 12;
        splinter->stepY = (splinter->stepY * 0xf00 >> 12) + 60;
        splinter->stepZ = splinter->stepZ * 0xf00 >> 12;
    }
}
