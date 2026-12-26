#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill L4 Suicide, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/lv4jibak and asks for 2 drawings; level4SuicideDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; level4SuicideDrawings holds the set. */
/* @implements 0x00569610 ff7 LoadLevel4SuicideDrawings */
void LoadLevel4SuicideDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !level4SuicideDrawings) {
        fileCount = 2;
        theFileList = level4SuicideFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/lv4jibak", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&level4SuicideDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill L4 Suicide.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005696A0 ff7 StartLevel4SuicideEffect */
void StartLevel4SuicideEffect(int targets, int attacker)
{
    LoadLevel4SuicideDrawings();
    BeginLevel4Suicide(targets, attacker);
}

/* WHAT IT DOES: Starts a fuse for each target of L4 Suicide and plays the sound.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other by
 *      one frame.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005696BA ff7 BeginLevel4Suicide */
void BeginLevel4Suicide(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, attacker, 1, (int)LayLevel4SuicideFuse);
    level4SuicideStartKnown = 0;
    level4SuicideFuseCount = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 278);
}

/* WHAT IT DOES: Lays a winding fuse along the ground from the attacker to one target and starts
 *      the task that burns it.
 * HOW: Takes the next place for a fuse, 1404 bytes each. The straight way is cut into steps of
 *      a random length, at most 32 in all, and each point is moved sideways by a sine with a
 *      random height and speed. The side is chosen at random too. For each point the direction
 *      from the one before is kept as an axis and an angle; the first point takes those of the
 *      second.
 * Entry: the target and the attacker.
 * Exit: nothing; the fuse is stored and its task is started. */
/* @implements 0x00569722 ff7 LayLevel4SuicideFuse */
void LayLevel4SuicideFuse(int target, int attacker)
{
    MovingEffectTask *fuseTask;
    int thisSway;
    int randomValue;
    ScratchCorners *work;
    int pointCount;
    int swayBase;
    Level4SuicideFuse *fuseKept;
    int ownRadius;

    fuseTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLevel4SuicideFuse)];
    work = GetScratchpad(0);
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)fuseTask + 4));
    ownRadius = battleActorStates[target].bodyRadius + 224;
    if (ownRadius > 0x4f2) {
        ownRadius = 0x4f2;
    }
    fuseTask->stepX = ownRadius;
    fuseTask->stepY = (ownRadius << 12) / 300;
    fuseTask->stepZ = level4SuicideFuseCount;
    fuseTask->valueB = 0;
    fuseTask->valueC = 0;
    fuseTask->stepC = target;
    fuseKept = (Level4SuicideFuse *)(level4SuicideFuseCount * 0x57c + (int)level4SuicideFuses);
    level4SuicideFuseCount++;
    if (!level4SuicideStartKnown) {
        GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)&level4SuicideStartX);
        level4SuicideStartY = 0;
        level4SuicideStartKnown = 1;
    }
    randomValue = rand();
    fuseKept->wayX = fuseTask->x - level4SuicideStartX;
    fuseKept->wayY = 0;
    fuseKept->wayZ = fuseTask->z - level4SuicideStartZ;
    if (randomValue & 1) {
        fuseKept->sideX = -fuseKept->wayZ;
        fuseKept->sideZ = fuseKept->wayX;
    } else {
        fuseKept->sideX = fuseKept->wayZ;
        fuseKept->sideZ = -fuseKept->wayX;
    }
    fuseKept->sideY = 0;
    thisSway = PsxVectorNormal((EffectScratchWork *)((int)fuseKept + 20), (EffectScratchWork *)((int)fuseKept + 20));
    PsxVectorNormal((EffectScratchWork *)((int)fuseKept + 36), (EffectScratchWork *)((int)fuseKept + 36));
    thisSway = PsxSquareRoot0(thisSway);
    work->fuseStepLength = randomValue % 140 + 200;
    swayBase = ownRadius / 3;
    work->fuseSwayWidth = swayBase + randomValue % swayBase;
    work->fuseSwayStep = 0x1000 / (randomValue % 12 + 16);
    work->fuseSwayAngle = work->fuseSwayStep;
    *(Block8 *)((char *)work + 16) = *(Block8 *)&level4SuicideStartX;
    *(Block8 *)((char *)work + 24) = *(Block8 *)((char *)fuseTask + 4);
    work->fuseStepX = fuseKept->wayX * work->fuseStepLength >> 12;
    work->fuseStepY = 0;
    work->fuseStepZ = fuseKept->wayZ * work->fuseStepLength >> 12;
    *(Block16 *)((char *)work + 220) = *(Block16 *)((char *)fuseKept + 36);
    pointCount = thisSway / work->fuseStepLength + 1;
    if (pointCount > 32) {
        pointCount = 32;
    }
    fuseKept->lastPoint = pointCount;
    pointCount++;
    *(Block8 *)((char *)fuseKept + 60) = *(Block8 *)((char *)work + 16);
    for (swayBase = 1; swayBase < pointCount; swayBase++) {
        work->corner2X += work->fuseStepX;
        work->corner2Z += work->fuseStepZ;
        thisSway = PsxSin(work->fuseSwayAngle) * work->fuseSwayWidth >> 12;
        work->centerX = work->corner2X + (work->fuseSideX * thisSway >> 12);
        work->centerY = 0;
        work->centerZ = work->corner2Z + (work->fuseSideZ * thisSway >> 12);
        *(Block8 *)((char *)fuseKept + swayBase * 28 + 60) = *(Block8 *)((char *)work + 32);
        work->fusePieceX = work->centerX - *(s16 *)((char *)fuseKept + (swayBase - 1) * 28 + 60);
        work->fusePieceY = 0;
        work->fusePieceZ = work->centerZ - *(s16 *)((char *)fuseKept + (swayBase - 1) * 28 + 64);
        PsxVectorNormal((EffectScratchWork *)((int)work + 188), (EffectScratchWork *)((int)work + 188));
        *(int *)((char *)fuseKept + swayBase * 28 + 84) = AngleBetweenVectors((ScaleWork *)level4SuicideForward, (ScaleWork *)((int)work + 188), (EffectScratchWork *)((int)work + 236));
        *(Block16 *)((char *)fuseKept + swayBase * 28 + 68) = *(Block16 *)((char *)work + 236);
        work->fuseSwayAngle += work->fuseSwayStep;
    }
    *(Block16 *)((char *)fuseKept + 68) = *(Block16 *)((char *)fuseKept + 96);
    fuseKept->firstAngle = fuseKept->secondAngle;
}

/* WHAT IT DOES: Runs the fuse to one target of L4 Suicide: shows it, burns it down, blows the
 *      target up and shows the hit.
 * HOW: Works in steps: the fuse appears over 7 frames; it rests until frame 11; it burns down
 *      by one point a frame with sparks at its burning end; at the end the sound of the blast
 *      is played and two blasts a frame start for a few frames; after a short wait the hit is
 *      shown; after 8 more frames the task ends.
 * Entry: the running task, with the number of the fuse and the target.
 * Exit: nothing. */
/* @implements 0x00569C1B ff7 RunLevel4SuicideFuse */
void RunLevel4SuicideFuse(void)
{
    MovingEffectTask *task;
    EffectTask *blastTask;
    int sizeFactorNow;
    int spreadWidth;
    EffectScratchWork *area;
    int spread;
    int iNow;
    Level4SuicideBurningFuse *curFuse;
    int unused;
    int fuseColour;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curFuse = (Level4SuicideBurningFuse *)(task->stepZ * 0x57c + (int)level4SuicideFuses);
    area = (EffectScratchWork *)GetScratchpad(0);
    switch (task->valueC) {
    case 0:
        curFuse->burntPoint = 0;
        fuseColour = task->frame * 0x60606;
        if (task->frame >= 7) {
            task->valueC = 1;
        }
        break;
    case 1:
        curFuse->burntPoint = 0;
        fuseColour = 0x303030;
        if (task->frame >= 11) {
            task->valueC = 2;
        }
        break;
    case 2:
        curFuse->burntPoint = task->frame - 11;
        fuseColour = 0x303030;
        if (curFuse->lastPoint == curFuse->burntPoint) {
            task->valueC = 3;
            task->valueB = task->frame + 4;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 250);
        }
        break;
    case 3:
        if (!battlePaused) {
            spread = task->stepX;
            spreadWidth = spread * 2;
            for (iNow = 0; iNow < 2; iNow++) {
                blastTask = &effectTasks[StartEffectTask((int)DrawLevel4SuicideBlast)];
                *(Block8 *)((char *)blastTask + 4) = *(Block8 *)((char *)task + 4);
                blastTask->x += rand() % spreadWidth - spread;
                blastTask->y += rand() % spreadWidth - spread;
                blastTask->z += rand() % spreadWidth - spread;
                sizeFactorNow = rand() % 0x1000 + 0x800;
                blastTask->stepX = task->stepY * sizeFactorNow >> 12;
            }
        }
        if (task->frame >= task->valueB) {
            task->valueC = 4;
            task->valueB += 5;
        }
        break;
    case 4:
        if (task->frame >= task->valueB) {
            task->valueC = 5;
        }
        break;
    case 5:
        if (!battlePaused) {
            ShowTargetHit(task->stepC);
            task->valueC = 6;
            task->valueB += 8;
        }
        break;
    case 6:
        if (task->frame >= task->valueB) {
            task->state = 0xffff;
        }
    }
    if (curFuse->lastPoint != curFuse->burntPoint) {
        DrawLevel4SuicideFuse((Level4SuicideFuseWork *)area, curFuse, fuseColour);
        if (task->valueC == 2) {
            DrawLevel4SuicideSparks((Level4SuicideSparkWork *)area, curFuse);
        }
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one blast at a target of L4 Suicide.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task, with the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00569F4A ff7 DrawLevel4SuicideBlast */
void DrawLevel4SuicideBlast(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    level4SuicideBlastFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    level4SuicideBlastAnimation = GetSecondOfSet(1, level4SuicideDrawings);
    level4SuicideBlastTexture = GetSpriteOfSet(1, level4SuicideDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&level4SuicideBlastAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the sparks at the burning end of a fuse of L4 Suicide.
 * HOW: Forty shaded triangles go from the burning point in random directions upwards, 400 to
 *      579 long and an eighth as wide. They are new each frame and half transparent.
 * Entry: the work area and the fuse.
 * Exit: nothing; the triangles are drawn. */
/* @implements 0x0056A019 ff7 DrawLevel4SuicideSparks */
void DrawLevel4SuicideSparks(Level4SuicideSparkWork *work, Level4SuicideBurningFuse *fuse)
{
    int burntPoint;
    int theLength;
    int index;
    PsxShadedQuad *triangle;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    triangle = GetPrimitiveBuffer();
    burntPoint = fuse->burntPoint;
    for (index = 0; index < 40; index++) {
        work->directionX = rand() % 0x1000 - 0x800;
        work->directionY = -(rand() % 0x800);
        work->directionZ = rand() % 0x1000 - 0x800;
        work->acrossX = -work->directionY - work->directionZ;
        work->acrossY = work->directionX - work->directionZ;
        work->acrossZ = work->directionX + work->directionY;
        PsxVectorNormal((EffectScratchWork *)((int)work + 188), (EffectScratchWork *)((int)work + 188));
        PsxVectorNormal((EffectScratchWork *)((int)work + 204), (EffectScratchWork *)((int)work + 204));
        theLength = rand() % 180 + 400;
        *(Block8 *)((char *)work + 16) = *(Block8 *)((char *)fuse + burntPoint * 28 + 60);
        work->tipX += work->directionX * theLength >> 12;
        work->tipY += work->directionY * theLength >> 12;
        work->tipZ += work->directionZ * theLength >> 12;
        theLength >>= 3;
        *(Block8 *)((char *)work + 24) = *(Block8 *)((char *)fuse + burntPoint * 28 + 60);
        work->sideX += work->acrossX * theLength >> 12;
        work->sideY += work->acrossY * theLength >> 12;
        work->sideZ += work->acrossZ * theLength >> 12;
        work->depth = (int)PsxRotAverage3Again((ScratchCorners *)((int)work + 16), (TracedPoint *)((int)work + 24), (TracedPoint *)((int)fuse + burntPoint * 28 + 60), (int)work + 4, (int *)((int)work + 12));
        triangle->colour0 = 0x2030a;
        triangle->colour1 = work->directionX & 0x1f1f3f;
        triangle->colour2 = 0xe0e24;
        triangle->tag = triangle->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)triangle + 7) = 50;
        DrawPsxPrimitive((PsxPacket *)triangle);
    }
    effectPacketPointer = (PsxTexturedPacket *)triangle;
}

/* WHAT IT DOES: Draws the part of a fuse of L4 Suicide that is not burnt yet.
 * HOW: Works out the cross section at the first point left. For each point after it, it moves
 *      the old section aside, works out the new one and draws the piece between them.
 * Entry: the work area, the fuse and its colour.
 * Exit: nothing; the pieces are drawn. */
/* @implements 0x0056A308 ff7 DrawLevel4SuicideFuse */
void DrawLevel4SuicideFuse(Level4SuicideFuseWork *work, Level4SuicideBurningFuse *fuse, int colour)
{
    int curCorner;
    int nextPoint;
    int thePoint;

    PlaceLevel4SuicideFuseSection(work, (Level4SuicideFusePoint *)((int)fuse + fuse->burntPoint * 28 + 60), 26);
    for (thePoint = fuse->burntPoint; thePoint < fuse->lastPoint; thePoint++) {
        nextPoint = thePoint + 1;
        for (curCorner = 0; curCorner < 4; curCorner++) {
            *(int *)((char *)work + curCorner * 4 + 80) = *(int *)((char *)work + curCorner * 4 + 64);
            *(int *)((char *)work + curCorner * 4 + 284) = *(int *)((char *)work + curCorner * 4 + 252);
            *(int *)((char *)work + curCorner * 4 + 300) = *(int *)((char *)work + curCorner * 4 + 268);
        }
        work->previousDepth = work->depth;
        PlaceLevel4SuicideFuseSection(work, (Level4SuicideFusePoint *)((int)fuse + nextPoint * 28 + 60), 26);
        DrawLevel4SuicideFusePiece(work, (int)fuse + nextPoint * 28 + 60, colour);
    }
}

/* WHAT IT DOES: Draws one piece of a fuse of L4 Suicide between two cross sections.
 * HOW: Four flat half transparent quads join the corners of the two sections. Nothing is drawn
 *      when the average depth is below zero. The point is not used.
 * Entry: the work area with the two sections, the point and the colour.
 * Exit: nothing; the quads are drawn. */
/* @implements 0x0056A40C ff7 DrawLevel4SuicideFusePiece */
void DrawLevel4SuicideFusePiece(Level4SuicideFuseWork *work, int point, int colour)
{
    int pieceDepth;
    int nextCorner;
    int corner;
    PsxShadedQuad *quad;

    pieceDepth = work->previousDepth + work->depth >> 1 >> 2;
    if (pieceDepth < 0) {
    } else {
        quad = GetPrimitiveBuffer();
        for (corner = 0; corner < 4; corner++) {
            nextCorner = corner + 1 & 3;
            quad->point0 = *(int *)((char *)work + corner * 4 + 64);
            quad->colour1 = *(int *)((char *)work + nextCorner * 4 + 64);
            quad->point1 = *(int *)((char *)work + corner * 4 + 80);
            quad->colour2 = *(int *)((char *)work + nextCorner * 4 + 80);
            quad->colour0 = colour;
            quad->tag = quad->tag & 0xffffff | 0x5000000;
            *(u8 *)((char *)quad + 7) = 42;
            SetPrimitiveCornerDepths(*(int *)((char *)work + corner * 4 + 252), *(int *)((char *)work + corner * 4 + 268), *(int *)((char *)work + nextCorner * 4 + 252), *(int *)((char *)work + nextCorner * 4 + 268), *(int *)((char *)work + corner * 4 + 284), *(int *)((char *)work + corner * 4 + 300), *(int *)((char *)work + nextCorner * 4 + 284), *(int *)((char *)work + nextCorner * 4 + 300));
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
}

/* WHAT IT DOES: Works out the four corners of a fuse of L4 Suicide at one point.
 * HOW: Turns a small square the way the fuse goes there, moves it to the point and projects it.
 *      Keeps the places on the screen, the depths and the inverse of the fourth numbers.
 * Entry: the work area, the point, and half the width of the fuse.
 * Exit: nothing; the section in the work area is set. */
/* @implements 0x0056A554 ff7 PlaceLevel4SuicideFuseSection */
void PlaceLevel4SuicideFuseSection(Level4SuicideFuseWork *work, Level4SuicideFusePoint *point, int halfWidth)
{
    int projectionFlags;
    int ownInterpolation;
    ScreenPoint *screenCorner;
    int unused;

    BuildAxisAngleMatrix(point->angle, (PsxMatrix *)((int)work + 128), (EffectScratchWork *)((int)point + 8));
    work->placeX = point->x;
    work->placeY = point->y;
    work->placeZ = point->z;
    work->corner0X = 0;
    work->corner0Y = -halfWidth;
    work->corner0Z = 0;
    work->corner1X = halfWidth;
    work->corner1Y = 0;
    work->corner1Z = 0;
    work->corner2X = 0;
    work->corner2Y = halfWidth;
    work->corner2Z = 0;
    work->corner3X = -halfWidth;
    work->corner3Y = 0;
    work->corner3Z = 0;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 128), (PsxMatrixNode *)((int)work + 158));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 158));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 158));
    UpdateGteMatrices();
    work->depth = PsxRotAverage4ToScreenAgain((QuadCorners *)((int)work + 16), (SmokeEffectTask *)((int)work + 24), (TrailEdge *)((int)work + 32), (SmokeEffectTask *)((int)work + 40), (int *)((int)work + 64), (int *)((int)work + 68), (int *)((int)work + 72), (int *)((int)work + 76), (int)&ownInterpolation, &projectionFlags);
    screenCorner = GetScreenCorner(0);
    work->screenZ0 = screenCorner->screenZ;
    work->inverseW0 = screenCorner->inverseW;
    screenCorner = GetScreenCorner(1);
    work->screenZ1 = screenCorner->screenZ;
    work->inverseW1 = screenCorner->inverseW;
    screenCorner = GetScreenCorner(2);
    work->screenZ2 = screenCorner->screenZ;
    work->inverseW2 = screenCorner->inverseW;
    screenCorner = GetScreenCorner(3);
    work->screenZ3 = screenCorner->screenZ;
    work->inverseW3 = screenCorner->inverseW;
}
