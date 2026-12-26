#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Beta, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/beata and asks for 2 drawings; betaDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; betaDrawings holds the set. */
/* @implements 0x0057A650 ff7 LoadBetaDrawings */
void LoadBetaDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !betaDrawings) {
        fileCount = 2;
        theFileList = betaFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/beata", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&betaDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Beta.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0057A6E0 ff7 StartBetaEffect */
void StartBetaEffect(int targets, int attacker)
{
    LoadBetaDrawings();
    BeginBeta(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Beta, notes its targets and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The actor that uses the skill is
 *      not used.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0057A6FA ff7 BeginBeta */
void BeginBeta(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpBeta);
    betaTargets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 140);
}

/* WHAT IT DOES: Sets up the task that runs Beta, in the middle of the targets, and lays out the
 *      embers.
 * HOW: Ends itself at once. The new task gets the middle of the targets and a size of 0xf00;
 *      the middle is noted for the embers as well.
 * Entry: betaTargets.
 * Exit: nothing; the running task is started. */
/* @implements 0x0057A74E ff7 SetUpBeta */
void SetUpBeta(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBeta)];
    GetTargetsCentre(betaTargets, (PointWork *)((int)task + 4));
    task->stepZ = 0xf00;
    *(Block8 *)&betaCentreX = *(Block8 *)((char *)task + 4);
    PlaceBetaEmbers();
}

/* WHAT IT DOES: Puts the 120 embers of Beta at random places around the targets and moves the
 *      wind points there.
 * HOW: The embers lie in a square of 8000 and up to 3000 high. A place within 800 of the zero
 *      of the battle, not of the targets, is pushed out. Each ember gets a resistance made of
 *      its place. The middle of the targets is added to the wind points in their table itself,
 *      so it is added again each time the effect is shown.
 * Entry: betaCentreX, betaCentreY and betaCentreZ.
 * Exit: nothing; betaEmbers and betaWindPoints are set. */
/* @implements 0x0057A7C5 ff7 PlaceBetaEmbers */
void PlaceBetaEmbers(void)
{
    int ember_z_here;
    int emberY;
    int emberX;
    int word;
    int i;
    int depth;
    int heightNow;
    int width;

    width = 0x1f40;
    heightNow = 0xbb8;
    depth = 0x1f40;
    for (i = 0; i < 120; i++) {
        betaEmbers[i].framesLeft = 0;
        emberX = betaCentreX + rand() % width - (width >> 1);
        ember_z_here = betaCentreZ + rand() % depth - (depth >> 1);
        emberY = -(rand() % heightNow);
        if (emberX > 0) {
            if (emberX < 800) {
                emberX += 800;
            }
        } else if (emberX > -800) {
            emberX -= 800;
        }
        if (ember_z_here > 0) {
            if (ember_z_here < 800) {
                ember_z_here += 800;
            }
        } else if (ember_z_here > -800) {
            ember_z_here -= 800;
        }
        betaEmbers[i].x = emberX;
        betaEmbers[i].y = emberY;
        betaEmbers[i].z = ember_z_here;
        for (word = 0; word < 4; word++) {
            *(int *)((char *)betaEmbers + i * 32 + word * 4 + 12) = 0;
        }
        betaEmbers[i].resistance = (emberX & 0xf) + 86 + (ember_z_here & 0xf) + (emberY & 3) * 16;
    }
    for (i = 0; i < 16; i++) {
        betaWindPoints[i].x += betaCentreX;
        betaWindPoints[i].y += betaCentreY;
        betaWindPoints[i].z += betaCentreZ;
    }
}

/* WHAT IT DOES: Runs Beta: turns the screen white, starts its two models and the embers, and
 *      shows the hits.
 * HOW: The screen turns white over 10 frames. Frame 14 lets the white go again and starts the two
 *      models and the embers. The stage fades to black from there and back from frame 64. The
 *      hits are shown at frame 60 and the effect ends at 72.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x0057A9C5 ff7 RunBeta */
void RunBeta(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int number;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            FadeScreenToWhite(10);
        }
        if (task->frame == 14) {
            FadeScreenFromWhite(36);
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBetaFirstModel)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepX = 0;
            part->stepY = 0xfff0;
            part->stepZ = (task->stepZ << 12) / 0x898;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBetaSecondModel)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->y = 0xf63c;
            part->stepX = 0;
            part->stepY = 0xfff4;
            part->stepZ = (task->stepZ << 12) / 0x960;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBetaEmbers)];
            part->valueB = 0;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
        }
        if (task->frame >= 14 && task->frame < 34) {
            betaStageFade = (task->frame - 14) * 204;
            if (betaStageFade > 0x1000) {
                betaStageFade = 0x1000;
            }
        }
        if (task->frame >= 64) {
            betaStageFade = 0x1000 - (task->frame - 64) * 512;
            if (betaStageFade < 0) {
                betaStageFade = 0;
            }
        }
        if (task->frame == 60) {
            for (number = 0; number < 10; number++) {
                if (betaTargets & 1 << number) {
                    ShowTargetHit(number);
                }
            }
        }
        if (task->frame >= 72) {
            betaStageFade = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = betaStageFade;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the first of the two models of Beta, which turns around the targets.
 * HOW: The model is a third wider than it is high. It turns by -16 each frame, fades from frame
 *      42 and ends at 50.
 * Entry: the running task, with the place and the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0057AC1F ff7 DrawBetaFirstModel */
void DrawBetaFirstModel(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int theThird;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    theThird = task->stepZ / 3;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    scaleX += theThird;
    scaleZ += theThird;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, betaDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 42) {
        request->fade -= (task->frame - 42) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the second of the two models of Beta, which stands higher and turns more
 *      slowly.
 * HOW: The same as the first model but for the drawing. The model is a third wider than it is
 *      high, turns by -12 each frame, fades from frame 42 and ends at 50.
 * Entry: the running task, with the place and the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0057ADDE ff7 DrawBetaSecondModel */
void DrawBetaSecondModel(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int theThird;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    theThird = task->stepZ / 3;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    scaleX += theThird;
    scaleZ += theThird;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, betaDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 42) {
        request->fade -= (task->frame - 42) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->frame++;
    }
}

/* WHAT IT DOES: Lights the embers of Beta and has them moved and drawn.
 * HOW: Fills in a work area with the depth table and the camera matrix and draws all embers
 *      with it. For the first 12 frames ten more embers are lit, each for 34 to 41 frames. The
 *      task ends at 54.
 * Entry: the running task, which holds the next ember to light.
 * Exit: nothing. */
/* @implements 0x0057AF9D ff7 RunBetaEmbers */
void RunBetaEmbers(void)
{
    ShownEffectTask *task;
    EffectScratchWork *work;
    int last;
    int theI;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = battleOrderingTable + 112;
    work->y = 2;
    work->z = (int)GetPrimitiveBuffer();
    *(Block30 *)((char *)work + 28) = *(Block30 *)battleCameraMatrix;
    effectPacketPointer = MoveBetaEmbers((BetaEmberWork *)work);
    if (task->frame >= 54) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 12) {
            theI = task->valueB;
            for (last = theI + 10; theI < last; theI++) {
                betaEmbers[theI].framesLeft = rand() % 8 + 34;
            }
            task->valueB = last;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Blows every lit ember of Beta along and draws it.
 * HOW: Looks for the nearest and the second nearest of 16 wind points, by the sum of the
 *      distances along the axes. The second nearest is only noted when the nearest changes. The
 *      ember moves by the wind of the nearest and half the wind of the second, both divided by
 *      its resistance. It is drawn from the new place to the old one, and the new place is
 *      stored.
 * Entry: the work area.
 * Exit: the next free packet from the work area. */
/* @implements 0x0057B0A4 ff7 MoveBetaEmbers */
PsxTexturedPacket *MoveBetaEmbers(BetaEmberWork *work)
{
    int emberX;
    int distanceY;
    int distanceX;
    int curUnused;
    int windPoint;
    int i;
    int oldZ;
    int oldY;
    int theMoveZ;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (i = 0; i < 120; i++) {
        if (!betaEmbers[i].framesLeft) {
            continue;
        }
        emberX = betaEmbers[i].x;
        oldY = betaEmbers[i].y;
        oldZ = betaEmbers[i].z;
        work->secondDistance = 0x7fffffff;
        work->nearestDistance = 0x7fffffff;
        for (windPoint = 0; windPoint < 16; windPoint++) {
            distanceX = emberX - betaWindPoints[windPoint].x;
            distanceX = distanceX < 0 ? -distanceX : distanceX;
            distanceY = oldY - betaWindPoints[windPoint].y;
            distanceY = distanceY < 0 ? -distanceY : distanceY;
            theMoveZ = oldZ - betaWindPoints[windPoint].z;
            theMoveZ = theMoveZ < 0 ? -theMoveZ : theMoveZ;
            distanceX = distanceX + distanceY + theMoveZ;
            if (distanceX < work->nearestDistance) {
                if (work->nearestDistance < work->secondDistance) {
                    work->secondDistance = work->nearestDistance;
                    work->secondPoint = work->nearestPoint;
                }
                work->nearestDistance = distanceX;
                work->nearestPoint = windPoint;
            }
        }
        windPoint = betaEmbers[i].resistance;
        if (battlePaused) {
            theMoveZ = 0;
            distanceY = theMoveZ;
            distanceX = distanceY;
        } else {
            distanceX = betaWindPoints[work->nearestPoint].windX / windPoint + (betaWindPoints[work->secondPoint].windX >> 1) / windPoint;
            distanceY = betaWindPoints[work->nearestPoint].windY / windPoint + (betaWindPoints[work->secondPoint].windY >> 1) / windPoint;
            theMoveZ = betaWindPoints[work->nearestPoint].windZ / windPoint + (betaWindPoints[work->secondPoint].windZ >> 1) / windPoint;
            betaEmbers[i].framesLeft--;
        }
        work->newX = emberX + distanceX;
        work->newY = oldY + distanceY;
        work->newZ = oldZ + theMoveZ;
        DrawBetaEmber(work, (EffectScratchVector *)((int)work + 58), (EffectScratchVector *)(i * 32 + (int)&betaEmbers[0].x));
        betaEmbers[i].x = work->newX;
        betaEmbers[i].y = work->newY;
        betaEmbers[i].z = work->newZ;
    }
    return (PsxTexturedPacket *)work->nextPacket;
}

/* WHAT IT DOES: Draws one ember of Beta: a small bright square with a tail behind it.
 * HOW: Projects the new and the old place. The ember is a flat half transparent quad two pixels
 *      wide at the new place; the tail is a shaded triangle from there to the old place.
 *      Nothing is drawn when the new place cannot be shown. The packets are built on the stack,
 *      and a pointer to unused words there is left in the work area.
 * Entry: the work area, the new and the old place.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x0057B3B0 ff7 DrawBetaEmber */
void DrawBetaEmber(BetaEmberWork *work, EffectScratchVector *newPlace, EffectScratchVector *oldPlace)
{
    int nextWordsNow[7];
    PsxTexturedPacket *nextPacket;
    int tailWords[7];
    int emberWords[6];
    TexturedQuadPacket *tail;
    PsxFaceBytes *ember;
    int oldPoint;
    int newPointVar;

    work->depth = PsxRotTransPersKeepDepth(newPlace, (ScratchCorners *)((int)work + 92), (EffectScratchWork *)((int)work + 16), (int *)((int)work + 24));
    if (!(work->projectionFlags & 0x60000)) {
        GteStoreVertexDepth((int *)((int)work + 20));
        ember = (PsxFaceBytes *)emberWords;
        tail = (TexturedQuadPacket *)tailWords;
        nextPacket = (PsxTexturedPacket *)nextWordsNow;
        PsxRotTransPersKeepDepth(oldPlace, (ScratchCorners *)((int)work + 96), (EffectScratchWork *)((int)work + 16), (int *)((int)work + 24));
        ember->tag = ember->tag & 0xffffff | 0x5000000;
        ember->code = 40;
        tail->tag = tail->tag & 0xffffff | 0x6000000;
        tail->code = 48;
        ember->code |= 2;
        tail->code |= 2;
        ember->red = 66;
        ember->green = 50;
        ember->blue = 34;
        tail->red = 48;
        tail->green = 20;
        tail->blue = 16;
        tail->u0 = 50;
        tail->v0 = 22;
        tail->paletteLow = 18;
        tail->u1 = 4;
        tail->v1 = 4;
        tail->texturePageLow = 4;
        newPointVar = work->newPoint;
        oldPoint = work->oldPoint;
        ember->point0 = newPointVar;
        ember->uv0 = newPointVar + 0x10001;
        ember->point1 = newPointVar + 0xffff;
        ember->uv1 = newPointVar + 0x20000;
        tail->point0 = newPointVar;
        tail->point1 = newPointVar + 0x20000;
        tail->point2 = oldPoint;
        SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
        DrawPsxPrimitive((PsxPacket *)ember);
        SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
        DrawPsxPrimitive((PsxPacket *)tail);
        work->nextPacket = (int)nextPacket;
    }
}
