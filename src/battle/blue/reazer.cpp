#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Laser, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/reazer and asks for one drawing; laserSkillDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; laserSkillDrawings holds the set. */
/* @implements 0x0056C110 ff7 LoadLaserSkillDrawings */
void LoadLaserSkillDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !laserSkillDrawings) {
        fileCount = 1;
        theFileList = laserSkillFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/reazer", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&laserSkillDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Laser.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056C1A0 ff7 StartLaserSkillEffect */
void StartLaserSkillEffect(int targets, int attacker)
{
    LoadLaserSkillDrawings();
    BeginLaserSkill(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the skill Laser, notes the target and the attacker and
 *      plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target. All counters begin at 0.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056C1BA ff7 BeginLaserSkill */
void BeginLaserSkill(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapLaserSkillPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                laserSkillTarget = slot;
            }
        }
    }
    laserSkillAttacker = attacker;
    laserSkillEndTimer = 0;
    laserSkillArrivals = 0;
    laserSkillExtraPasses = 0;
    StartEffectTask((int)SetUpLaserSkill);
    PlayEffectSound(40, GetTargetsSoundPan(targets), 98);
}

/* WHAT IT DOES: Works out the places and sizes of the target and the attacker and starts the
 *      task that launches the beams.
 * HOW: Ends itself at once. The size of the target is its radius and 170, at most 1266. The
 *      size of the launch is the radius of the attacker and 300, at most 1900.
 * Entry: laserSkillTarget and laserSkillAttacker.
 * Exit: nothing; the launching task is started. */
/* @implements 0x0056C277 ff7 SetUpLaserSkill */
void SetUpLaserSkill(void)
{
    MovingEffectTask *task;
    int size;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)LaunchLaserSkillBeams)];
    GetActorBonePosition(laserSkillTarget, battleActorStates[laserSkillTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[laserSkillTarget].bodyRadius + 170;
    if (size > 0x4f2) {
        size = 0x4f2;
    }
    task->stepX = size;
    task->valueC = 0;
    GetActorBonePosition(laserSkillAttacker, battleActorStates[laserSkillAttacker].centerPart, (PointWork *)&laserSkillStartX);
    laserSkillLaunchSize = battleActorStates[laserSkillAttacker].bodyRadius + 300;
    if (laserSkillLaunchSize > 0x76c) {
        laserSkillLaunchSize = 0x76c;
    }
}

/* WHAT IT DOES: Launches the twelve beams of the skill Laser and shows the hit.
 * HOW: A list gives the frame at which each beam starts, from 1 to 11. A beam goes to a random
 *      place within the size of the target and gets a random direction to swing, across its
 *      way. Once eight beams have arrived, the hit is shown 15 frames later and the task ends
 *      after 20.
 * Entry: the running task, which counts the beams.
 * Exit: nothing. */
/* @implements 0x0056C37E ff7 LaunchLaserSkillBeams */
void LaunchLaserSkillBeams(void)
{
    int matrix[8];
    MovingEffectTask *task;
    s16 startFrames[2];
    s16 framesTwo[2];
    s16 startFramesThree[2];
    s16 myStartFramesFour[2];
    s16 startFramesFive[2];
    s16 startFramesSixBuffer[2];
    int angle;
    int myBeam;
    int spreadWidthLocal;
    int spread;
    int iNow;
    EffectTask *flight;
    int spare[8];
    int sideX;
    int ownSideY;
    int ownSideZ;
    int sideW;
    int wayXKept;
    int startYHere;
    int startZ;
    int wayWValue;

    startFrames[0] = 1;
    startFrames[1] = 1;
    framesTwo[0] = 1;
    framesTwo[1] = 2;
    startFramesThree[0] = 3;
    startFramesThree[1] = 3;
    myStartFramesFour[0] = 5;
    myStartFramesFour[1] = 6;
    startFramesFive[0] = 8;
    startFramesFive[1] = 9;
    startFramesSixBuffer[0] = 10;
    startFramesSixBuffer[1] = 11;
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->valueC < 12) {
            spread = task->stepX;
            spreadWidthLocal = spread * 2;
            for (iNow = 0; iNow < 12; iNow++) {
                if (task->frame != startFrames[iNow]) {
                    continue;
                }
                myBeam = task->valueC;
                angle = spread >> 1;
                angle *= angle;
                task->valueC++;
                flight = &effectTasks[StartEffectTask((int)FlyLaserSkillBeam)];
                flight->x = myBeam;
                laserSkillBeams[myBeam].state = 0;
                *(Block8 *)((char *)laserSkillBeamPlaces + myBeam * 376) = *(Block8 *)&laserSkillStartX;
                *(Block8 *)((char *)laserSkillBeamEnds + myBeam * 376) = *(Block8 *)((char *)task + 4);
                *(Block8 *)((char *)laserSkillBeams + myBeam * 376 + 44) = *(Block8 *)((char *)laserSkillBeamEnds + myBeam * 376);
                laserSkillBeams[myBeam].goalX += rand() % spreadWidthLocal - spread;
                laserSkillBeams[myBeam].goalY += rand() % spreadWidthLocal - spread;
                laserSkillBeams[myBeam].goalZ += rand() % spreadWidthLocal - spread;
                laserSkillBeams[myBeam].goalSize = spread;
                laserSkillBeams[myBeam].hitDistance = angle;
                laserSkillBeams[myBeam].trailNext = 0;
                laserSkillBeams[myBeam].trailOldest = 0;
                angle = rand() % 0x1000;
                wayXKept = laserSkillBeams[myBeam].goalX - laserSkillStartX;
                startYHere = laserSkillBeams[myBeam].goalY - laserSkillStartY;
                startZ = laserSkillBeams[myBeam].goalZ - laserSkillStartZ;
                sideX = -startYHere - startZ;
                ownSideY = wayXKept - startZ;
                ownSideZ = wayXKept + startYHere;
                PsxVectorNormal((EffectScratchWork *)&wayXKept, (EffectScratchWork *)&wayXKept);
                PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                BuildAxisAngleMatrix(angle, (PsxMatrix *)matrix, (EffectScratchWork *)&wayXKept);
                PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                *(Block16 *)((char *)laserSkillBeamStartWays + myBeam * 376) = *(Block16 *)&wayXKept;
                *(Block16 *)((char *)laserSkillBeamSides + myBeam * 376) = *(Block16 *)&sideX;
                for (angle = 0; angle < 24; angle++) {
                    *(s16 *)((char *)laserSkillBeams + myBeam * 376 + angle * 8 + 126) = 0;
                }
            }
        }
        if (laserSkillArrivals >= 8) {
            if (laserSkillEndTimer == 15) {
                ShowTargetHit(laserSkillTarget);
            }
            laserSkillEndTimer++;
        }
        if (laserSkillEndTimer >= 20) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Flies one laser of the reazer effect and draws its trail.
 * HOW: The same state machine as the missile of matra, with a ring of 24 places. When a beam
 *      arrives it may pass the target once more, by a random number, up to four times. Every
 *      third beam that ends plays the sound. The chance to pass is one in sixteen, or one in
 *      four with no limit when the attacker is its own target.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0056C798 ff7 FlyLaserSkillBeam */
void FlyLaserSkillBeam(void)
{
    int matrix[8];
    int pieceCount;
    EffectTask *flashTaskRef;
    int curPiece;
    int oneHasMoved;
    int cornerNow;
    int firstPoint;
    s16 age;
    int swing;
    RibbonWork *area;
    s16 thisState;
    int onePoint;
    int unusedHere[2];
    EffectTask *effect;
    s16 move[2];
    s16 moveZ;
    s16 shownPlace[2];
    s16 thisShownZ;
    int spare[2];
    LaserSkillBeam *myBeam;
    int unused[4];
    int toGoalX;
    int toGoalYHere;
    int toGoalZ;
    int unusedKept;

    effect = &effectTasks[currentEffectTask];
    myBeam = &laserSkillBeams[effect->x];
    area = (RibbonWork *)GetScratchpad(0);
    age = effect->frame;
    if (battlePaused) {
        thisState = 99;
    } else {
        thisState = myBeam->state;
    }
    oneHasMoved = 0;
    switch ((u32)thisState) {
    case 0:
        myBeam->state = 1;
        myBeam->speed = laserSkillLaunchSize / 8;
        myBeam->swing = laserSkillLaunchSize + (laserSkillLaunchSize >> 1);
    case 1:
        move[0] = myBeam->speed * myBeam->sideX >> 12;
        move[1] = myBeam->speed * myBeam->sideY >> 12;
        moveZ = myBeam->speed * myBeam->sideZ >> 12;
        myBeam->x += move[0];
        myBeam->y += move[1];
        myBeam->z += moveZ;
        onePoint = (age + 1) * 256;
        swing = PsxSin(onePoint) * myBeam->swing >> 12;
        shownPlace[0] = myBeam->x + (swing * -myBeam->startWayX >> 12);
        shownPlace[1] = myBeam->y + (swing * -myBeam->startWayY >> 12);
        thisShownZ = myBeam->z + (swing * -myBeam->startWayZ >> 12);
        oneHasMoved = 1;
        if (age == 7) {
            myBeam->state = 2;
        }
        break;
    case 2:
        myBeam->state = 3;
        myBeam->speed = 507;
        myBeam->speedChange = rand() % 14 + 12;
        myBeam->swingChange = rand() % 8 + 8;
        myBeam->passFrames = 0;
        myBeam->wayX = myBeam->goalX - myBeam->x;
        myBeam->wayY = myBeam->goalY - myBeam->y;
        myBeam->wayZ = myBeam->goalZ - myBeam->z;
        myBeam->lastDistance = PsxVectorNormal((EffectScratchWork *)((int)myBeam + 92), (EffectScratchWork *)((int)myBeam + 92));
        onePoint = AngleBetweenVectors((ScaleWork *)((int)myBeam + 60), (ScaleWork *)((int)myBeam + 92), (EffectScratchWork *)&toGoalX);
        BuildAxisAngleMatrix(onePoint, (PsxMatrix *)matrix, (EffectScratchWork *)&toGoalX);
        PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)((int)myBeam + 76), (EffectScratchWork *)((int)myBeam + 76));
        myBeam->swing = (onePoint >> 1) + onePoint * 2 + rand() % 64;
        myBeam->swingStep = 0x1000 / (rand() % 8 + 10);
        myBeam->swingAngle = myBeam->swingStep;
        myBeam->swingStepChange = rand() % 8 + 4;
    case 3:
        move[0] = myBeam->speed * myBeam->wayX >> 12;
        move[1] = myBeam->speed * myBeam->wayY >> 12;
        moveZ = myBeam->speed * myBeam->wayZ >> 12;
        myBeam->x += move[0];
        myBeam->y += move[1];
        myBeam->z += moveZ;
        swing = PsxSin(myBeam->swingAngle) * myBeam->swing >> 12;
        shownPlace[0] = myBeam->x + (swing * myBeam->sideX >> 12);
        shownPlace[1] = myBeam->y + (swing * myBeam->sideY >> 12);
        thisShownZ = myBeam->z + (swing * myBeam->sideZ >> 12);
        myBeam->speed += myBeam->speedChange;
        myBeam->swing += myBeam->swingChange;
        myBeam->swingAngle += myBeam->swingStep;
        myBeam->swingStep -= myBeam->swingStepChange;
        oneHasMoved = 1;
        if (myBeam->passFrames) {
            myBeam->passFrames++;
            if (myBeam->passFrames >= 12) {
                myBeam->state = 4;
            }
            break;
        }
        toGoalX = myBeam->goalX - myBeam->x;
        toGoalYHere = myBeam->goalY - myBeam->y;
        toGoalZ = myBeam->goalZ - myBeam->z;
        onePoint = PsxVectorNormal((EffectScratchWork *)&toGoalX, (EffectScratchWork *)&toGoalX);
        if (myBeam->hitDistance > onePoint || myBeam->lastDistance < onePoint) {
            laserSkillArrivals++;
            if (laserSkillExtraPasses < 4) {
                if (laserSkillTarget == laserSkillAttacker) {
                    swing = rand() % 4;
                    laserSkillExtraPasses = 0;
                } else {
                    swing = rand() % 16;
                }
                if (swing == 2) {
                    laserSkillExtraPasses++;
                    myBeam->speedChange *= 2;
                    myBeam->passFrames = 1;
                    break;
                }
            }
            myBeam->state = 4;
            *(Block8 *)((char *)myBeam + 52) = *(Block8 *)shownPlace;
        }
        myBeam->lastDistance = onePoint;
        break;
    case 4:
        myBeam->state = 5;
        myBeam->speed = age;
        if (!myBeam->passFrames) {
            flashTaskRef = &effectTasks[StartEffectTask((int)DrawLaserSkillFlash)];
            *(Block8 *)((char *)flashTaskRef + 4) = *(Block8 *)((char *)myBeam + 52);
            flashTaskRef->stepX = (myBeam->goalSize << 12) / 300;
            if (laserSkillArrivals % 3 == 1) {
                PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)flashTaskRef + 4)), 250);
            }
        }
    case 5:
        swing = myBeam->trailOldest;
        *(s16 *)((char *)myBeam + swing * 8 + 126) = 0;
        swing++;
        if (swing >= 24) {
            swing = 0;
        }
        if (swing == myBeam->trailNext) {
            myBeam->state = 6;
        }
        myBeam->trailOldest = swing;
        break;
    case 6:
        effect->state = 0xffff;
    }
    if (oneHasMoved) {
        onePoint = myBeam->trailNext;
        swing = myBeam->trailOldest;
        ((Block8 *)myBeam)[onePoint + 15] = *(Block8 *)shownPlace;
        *(s16 *)((char *)myBeam + onePoint * 8 + 126) = 1;
        onePoint++;
        if (onePoint >= 24) {
            onePoint = 0;
        }
        if (onePoint == swing) {
            *(s16 *)((char *)myBeam + swing * 8 + 126) = 0;
            swing++;
            if (swing >= 24) {
                swing = 0;
            }
        }
        myBeam->trailNext = onePoint;
        myBeam->trailOldest = swing;
    }
    firstPoint = myBeam->trailOldest;
    *(Block8 *)((char *)area + 56) = ((Block8 *)myBeam)[firstPoint + 15];
    *(Block8 *)((char *)area + 48) = *(Block8 *)((char *)area + 56);
    area->startX -= 100;
    area->startY -= 100;
    area->startZ -= 100;
    area->sectionColour = 16;
    area->oldestColour = 16;
    PlaceLaserSkillTrailSection(area, 12, 0);
    onePoint = firstPoint;
    for (pieceCount = 0;; onePoint++, curPiece++) {
        if (onePoint >= 24) {
            onePoint = 0;
        }
        swing = onePoint + 1;
        if (swing >= 24) {
            swing = 0;
        }
        if (!*(s16 *)((char *)myBeam + swing * 8 + 126)) {
            break;
        }
        pieceCount++;
    }
    onePoint = firstPoint;
    for (curPiece = 1;; onePoint++, curPiece++) {
        if (onePoint >= 24) {
            onePoint = 0;
        }
        swing = onePoint + 1;
        if (swing >= 24) {
            swing = 0;
        }
        if (!*(s16 *)((char *)myBeam + swing * 8 + 126)) {
            break;
        }
        *(Block8 *)((char *)area + 48) = ((Block8 *)myBeam)[onePoint + 15];
        *(Block8 *)((char *)area + 56) = ((Block8 *)myBeam)[swing + 15];
        for (cornerNow = 0; cornerNow < 4; cornerNow++) {
            *(int *)((char *)area + cornerNow * 4 + 80) = *(int *)((char *)area + cornerNow * 4 + 64);
            *(int *)((char *)area + cornerNow * 4 + 268) = *(int *)((char *)area + cornerNow * 4 + 236);
            *(int *)((char *)area + cornerNow * 4 + 284) = *(int *)((char *)area + cornerNow * 4 + 252);
        }
        area->previousDepth = area->depth;
        area->previousColour = area->sectionColour;
        PlaceLaserSkillTrailSection(area, 48, 0);
        DrawLaserSkillTrailPiece(area, curPiece, pieceCount, 0);
        if (curPiece == pieceCount) {
            for (cornerNow = 0; cornerNow < 4; cornerNow++) {
                *(int *)((char *)area + cornerNow * 4 + 80) = *(int *)((char *)area + cornerNow * 4 + 64);
                *(int *)((char *)area + cornerNow * 4 + 268) = *(int *)((char *)area + cornerNow * 4 + 236);
                *(int *)((char *)area + cornerNow * 4 + 284) = *(int *)((char *)area + cornerNow * 4 + 252);
            }
            area->previousDepth = area->depth;
            PlaceLaserSkillTrailSection(area, 26, 1);
            DrawLaserSkillTrailPiece(area, curPiece, pieceCount, 1);
        }
    }
    if (battlePaused) {
        return;
    }
    effect->frame++;
}

/* WHAT IT DOES: Draws the flash where a beam of the skill Laser hits.
 * HOW: Plays one frame of the animation each frame and ends at frame 17.
 * Entry: the running task, with the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056D1C2 ff7 DrawLaserSkillFlash */
void DrawLaserSkillFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    laserSkillFlashFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    laserSkillFlashAnimation = GetSecondOfSet(0, laserSkillDrawings);
    laserSkillFlashTexture = GetSpriteOfSet(0, laserSkillDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&laserSkillFlashAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 17) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one piece of a beam between two cross sections.
 * HOW: Four shaded half transparent quads join the corners of the two sections. The colour goes
 *      from dark to a dull red towards the head of the beam, unless the colours in the work
 *      area are to be taken as they are. The packet is built on the stack.
 * Entry: the work area, the number of the piece, the number of all pieces, and not 0 to keep
 *        the colours.
 * Exit: nothing; the quads are drawn. */
/* @implements 0x0056D291 ff7 DrawLaserSkillTrailPiece */
void DrawLaserSkillTrailPiece(RibbonWork *work, int section, int sectionCount, int keepColours)
{
    int pieceDepth;
    int otherCorner;
    int quadWords[9];
    int corner;
    PsxShadedQuad *quad;
    int newColour;
    int startColour;

    if (keepColours) {
        startColour = work->previousColour;
        newColour = work->sectionColour;
    } else {
        PsxSetFarColour(104, 40, 40);
        corner = 0x1000 / sectionCount * section;
        PsxDpqColour((ColourBytes *)((int)work + 100), corner, (ColourBytes *)((int)work + 104));
        startColour = work->sectionColour;
        newColour = work->previousColour;
    }
    quad = (PsxShadedQuad *)quadWords;
    pieceDepth = work->previousDepth + work->depth >> 1 >> 2;
    for (corner = 0; corner < 4; corner++) {
        otherCorner = corner + 1 & 3;
        quad->point0 = *(int *)((char *)work + corner * 4 + 64);
        quad->point1 = *(int *)((char *)work + otherCorner * 4 + 64);
        quad->point2 = *(int *)((char *)work + corner * 4 + 80);
        quad->point3 = *(int *)((char *)work + otherCorner * 4 + 80);
        quad->colour0 = startColour;
        quad->colour1 = startColour;
        quad->colour2 = newColour;
        quad->colour3 = newColour;
        quad->tag = quad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)quad + 7) = 58;
        SetPrimitiveCornerDepths(*(int *)((char *)work + corner * 4 + 236), *(int *)((char *)work + corner * 4 + 252), *(int *)((char *)work + otherCorner * 4 + 236), *(int *)((char *)work + otherCorner * 4 + 252), *(int *)((char *)work + corner * 4 + 268), *(int *)((char *)work + corner * 4 + 284), *(int *)((char *)work + otherCorner * 4 + 268), *(int *)((char *)work + otherCorner * 4 + 284));
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    effectPacketPointer = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Works out the four corners of a beam at one point.
 * HOW: Turns a small square the way the beam goes, moves it to the point and projects it. For
 *      the tip the matrix of the last section is used, moved on by a quarter of its length.
 *      Keeps the places on the screen, the depths and the inverse of the fourth numbers.
 * Entry: the work area, half the width of the beam, and not 0 for the tip.
 * Exit: nothing; the section in the work area is set. */
/* @implements 0x0056D454 ff7 PlaceLaserSkillTrailSection */
void PlaceLaserSkillTrailSection(RibbonWork *work, int halfWidth, int isTip)
{
    int ownFlags;
    int interpolationKept;
    ScreenPoint *screenPoint;
    int angle;

    if (isTip) {
        angle = PsxSquareRoot0(work->laserLength) >> 2;
        work->laserPlaceX += angle * work->laserAlongX >> 12;
        work->laserPlaceY += angle * work->laserAlongY >> 12;
        work->laserPlaceZ += angle * work->alongA >> 12;
    } else {
        work->laserAlongX = work->endX - work->startX;
        work->laserAlongY = work->endY - work->startY;
        work->alongA = work->endZ - work->startZ;
        work->laserLength = PsxVectorNormal((EffectScratchWork *)((int)work + 172), (EffectScratchWork *)((int)work + 172));
        angle = AngleBetweenVectors((ScaleWork *)laserSkillForward, (ScaleWork *)((int)work + 172), (EffectScratchWork *)((int)work + 204));
        BuildAxisAngleMatrix(angle, (PsxMatrix *)((int)work + 112), (EffectScratchWork *)((int)work + 204));
        work->laserPlaceX = work->endX;
        work->laserPlaceY = work->endY;
        work->laserPlaceZ = work->endZ;
    }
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
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 112), (PsxMatrixNode *)((int)work + 142));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 142));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 142));
    UpdateGteMatrices();
    work->depth = PsxRotAverage4ToScreenAgain((QuadCorners *)((int)work + 16), (SmokeEffectTask *)((int)work + 24), (TrailEdge *)((int)work + 32), (SmokeEffectTask *)((int)work + 40), (int *)((int)work + 64), (int *)((int)work + 68), (int *)((int)work + 72), (int *)((int)work + 76), (int)&interpolationKept, &ownFlags);
    screenPoint = GetScreenCorner(0);
    work->laserDepth0 = screenPoint->screenZ;
    work->cornerValueA0 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(1);
    work->laserDepth1 = screenPoint->screenZ;
    work->cornerValueA1 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(2);
    work->laserDepth2 = screenPoint->screenZ;
    work->cornerValueA2 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(3);
    work->laserDepth3 = screenPoint->screenZ;
    work->cornerValueA3 = screenPoint->inverseW;
}

/* WHAT IT DOES: Changes to the other packet buffer of the effects each frame while the skill
 *      Laser is shown.
 * HOW: Takes the buffer of the frame that is being filled. When it is the only effect task
 *      left, it ends itself. Then it counts to 100 and does nothing with it.
 * Entry: effectPacketTask.
 * Exit: nothing; effectPacketPointer is set. */
/* @implements 0x0056D787 ff7 SwapLaserSkillPacketBuffer */
void SwapLaserSkillPacketBuffer(void)
{
    int i;

    effectPacketPointer = (PsxTexturedPacket *)(!drawBufferIndex ? effectPacketBufferA : effectPacketBufferB);
    if (effectTaskCount <= 1) {
        *effectPacketTask = -1;
    }
    for (i = 0; i < 100; i++) {
    }
}
