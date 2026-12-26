#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Matra Magic, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/matra and asks for 2 drawings; matraMagicDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; matraMagicDrawings holds the set. */
/* @implements 0x0056A770 ff7 LoadMatraMagicDrawings */
void LoadMatraMagicDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !matraMagicDrawings) {
        fileCount = 2;
        theFileList = matraMagicFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/matra", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&matraMagicDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Matra Magic.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056A800 ff7 StartMatraMagicEffect */
void StartMatraMagicEffect(int targets, int attacker)
{
    LoadMatraMagicDrawings();
    BeginMatraMagic(targets, attacker);
}

/* WHAT IT DOES: Notes the targets of Matra Magic, frees all missiles, starts the first task and
 *      plays the sound.
 * HOW: The effect has packet buffers of its own, and its first task changes them each frame.
 *      The front vector is turned by the direction of the attacker in its table itself, so it
 *      is turned again each time; it is not used after that.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056A81A ff7 BeginMatraMagic */
void BeginMatraMagic(int targets, int attacker)
{
    int turnMatrix[8];
    int found;
    int index;
    s16 rotation[2];
    s16 angleZ;

    matraMagicPacketTask = (int *)(StartEffectTask((int)SwapMatraMagicPacketBuffer) * 32 + (int)&effectTasks[0].state);
    for (index = 0; index < 28; index++) {
        matraMagicMissiles[index].state = -1;
    }
    index = 0;
    for (found = 0; index < 10; index++) {
        if (targets & 1 << index) {
            matraMagicTargets[found].actor = index;
            found++;
        }
    }
    matraMagicTargetCount = found;
    matraMagicAttacker = attacker;
    matraMagicEndTimer = 0;
    matraMagicMissileScale = 0x400;
    matraMagicSpareA = 0;
    matraMagicSpareB = 0;
    matraMagicLaunchStep = 1;
    rotation[0] = 0;
    rotation[1] = battleActorStates[attacker].turnY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)rotation, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)matraMagicForward, (EffectScratchWork *)matraMagicForward);
    StartEffectTask((int)SetUpMatraMagic);
    PlayEffectSound(40, GetTargetsSoundPan(targets), 130);
}

/* WHAT IT DOES: Changes to the other packet buffer of Matra Magic each frame.
 * HOW: Takes the buffer of the frame that is being filled. When it is the only effect task
 *      left, it ends itself.
 * Entry: matraMagicPacketTask.
 * Exit: nothing; matraMagicPacket is set. */
/* @implements 0x0056A96A ff7 SwapMatraMagicPacketBuffer */
void SwapMatraMagicPacketBuffer(void)
{
    matraMagicPacket = (PsxTexturedPacket *)(!drawBufferIndex ? matraMagicPacketBufferA : matraMagicPacketBufferB);
    if (effectTaskCount <= 1) {
        *matraMagicPacketTask = -1;
    }
}

/* WHAT IT DOES: Works out the places and sizes of the targets of Matra Magic and the place of
 *      the attacker, and starts the task that launches the missiles.
 * HOW: Ends itself at once. The size of a target is its radius and 140, at most 1266. The size
 *      of the launch is the radius of the attacker and 500, at most 1900.
 * Entry: matraMagicTargets and matraMagicAttacker.
 * Exit: nothing; the launching task is started. */
/* @implements 0x0056A9AB ff7 SetUpMatraMagic */
void SetUpMatraMagic(void)
{
    ShownEffectTask *thisTask;
    int actor;
    int i;
    int size;

    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTask->state = 0xffff;
    for (i = 0; i < matraMagicTargetCount; i++) {
        actor = matraMagicTargets[i].actor;
        GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)(i * 20 + (int)matraMagicTargetPlaces));
        size = battleActorStates[actor].bodyRadius + 140;
        if (size > 0x4f2) {
            size = 0x4f2;
        }
        matraMagicTargets[i].size = size;
        matraMagicTargets[i].missileCount = 0;
    }
    thisTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)LaunchMatraMagicMissiles)];
    thisTask->valueC = 0;
    GetActorBonePosition(matraMagicAttacker, battleActorStates[matraMagicAttacker].centerPart, (PointWork *)&matraMagicStartX);
    matraMagicAttackerRadius = battleActorStates[matraMagicAttacker].bodyRadius;
    matraMagicLaunchSize = matraMagicAttackerRadius + 500;
    if (matraMagicLaunchSize > 0x76c) {
        matraMagicLaunchSize = 0x76c;
    }
}

/* WHAT IT DOES: Launches the missiles of Matra Magic, eight for each target, and shows the
 *      hits.
 * HOW: One missile starts each frame if the next record is free. The targets take turns in an
 *      order that is mixed again for each round. A missile goes to a random place within the
 *      size of the target and gets a random direction to swing, across its way. The first and
 *      the fourth missile of a target are marked to be heard. When every target has its eight,
 *      the hits of all are shown 15 frames later and the task ends after 20.
 * Entry: the running task, which holds the next record.
 * Exit: nothing. */
/* @implements 0x0056AB08 ff7 LaunchMatraMagicMissiles */
void LaunchMatraMagicMissiles(void)
{
    int matrix[8];
    ShownEffectTask *task;
    int targetIndex;
    int theAngle;
    int swapped;
    int spreadWidth;
    int spread;
    EffectTask *missileTask;
    int iNow;
    int sideX;
    int ownSideY;
    int ownSideZ;
    int sideW;
    int wayXKept;
    int startYHere;
    int startZ;
    int wayWValue;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (matraMagicLaunchStep == 1) {
            switch (matraMagicTargetCount) {
            case 0:
                break;
            case 1:
                matraMagicOrder[0] = 0;
                break;
            case 2:
                iNow = rand() % 2;
                matraMagicOrder[0] = iNow;
                matraMagicOrderSecond = iNow + 1 & 1;
                break;
            default:
                for (iNow = 0; iNow < matraMagicTargetCount; iNow++) {
                    matraMagicOrder[iNow] = iNow;
                }
                for (iNow = 0; iNow < matraMagicTargetCount; iNow++) {
                    spread = matraMagicTargetCount - iNow;
                    if (spread <= 1) {
                        break;
                    }
                    spreadWidth = rand() % spread + iNow;
                    swapped = matraMagicOrder[iNow];
                    matraMagicOrder[iNow] = matraMagicOrder[spreadWidth];
                    matraMagicOrder[spreadWidth] = swapped;
                }
            }
            matraMagicLaunchStep = 0;
            matraMagicOrderPlace = matraMagicLaunchStep;
        }
        if (!matraMagicLaunchStep && matraMagicMissiles[task->valueC].state == -1) {
            swapped = task->valueC;
            task->valueC++;
            if (task->valueC >= 28) {
                task->valueC = 0;
            }
            missileTask = &effectTasks[StartEffectTask((int)FlyMatraMagicMissile)];
            missileTask->x = swapped;
            targetIndex = matraMagicOrder[matraMagicOrderPlace];
            matraMagicTargets[targetIndex].missileCount++;
            spread = matraMagicTargets[targetIndex].size;
            spreadWidth = spread * 2;
            theAngle = spread >> 1;
            theAngle *= theAngle;
            if (matraMagicTargets[targetIndex].missileCount == 1 || matraMagicTargets[targetIndex].missileCount == 4) {
                missileTask->y = 1;
            } else {
                missileTask->y = 0;
            }
            matraMagicMissiles[swapped].state = 0;
            *(Block8 *)((char *)matraMagicMissilePlaces + swapped * 216) = *(Block8 *)&matraMagicStartX;
            *(Block8 *)((char *)matraMagicMissileEnds + swapped * 216) = *(Block8 *)((char *)matraMagicTargetPlaces + targetIndex * 20);
            *(Block8 *)((char *)matraMagicMissiles + swapped * 216 + 44) = *(Block8 *)((char *)matraMagicMissileEnds + swapped * 216);
            matraMagicMissiles[swapped].goalX += rand() % spreadWidth - spread;
            matraMagicMissiles[swapped].goalY += rand() % spreadWidth - spread;
            matraMagicMissiles[swapped].goalZ += rand() % spreadWidth - spread;
            matraMagicMissiles[swapped].goalSize = spread;
            matraMagicMissiles[swapped].hitDistance = theAngle;
            matraMagicMissiles[swapped].trailNext = 0;
            matraMagicMissiles[swapped].trailOldest = 0;
            theAngle = rand() % 0x1000;
            wayXKept = matraMagicMissiles[swapped].goalX - matraMagicStartX;
            startYHere = matraMagicMissiles[swapped].goalY - matraMagicStartY;
            startZ = matraMagicMissiles[swapped].goalZ - matraMagicStartZ;
            sideX = -startYHere - startZ;
            ownSideY = wayXKept - startZ;
            ownSideZ = wayXKept + startYHere;
            PsxVectorNormal((EffectScratchWork *)&wayXKept, (EffectScratchWork *)&wayXKept);
            PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
            BuildAxisAngleMatrix(theAngle, (PsxMatrix *)matrix, (EffectScratchWork *)&wayXKept);
            PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
            *(Block16 *)((char *)matraMagicMissileStartWays + swapped * 216) = *(Block16 *)&wayXKept;
            *(Block16 *)((char *)matraMagicMissileSides + swapped * 216) = *(Block16 *)&sideX;
            for (theAngle = 0; theAngle < 6; theAngle++) {
                *(s16 *)((char *)matraMagicMissiles + swapped * 216 + theAngle * 8 + 126) = 0;
            }
            matraMagicOrderPlace++;
            if (matraMagicOrderPlace >= matraMagicTargetCount) {
                iNow = 0;
                for (spread = 0; iNow < matraMagicTargetCount; iNow++) {
                    if (matraMagicTargets[iNow].missileCount >= 8) {
                        spread++;
                    }
                }
                if (spread >= matraMagicTargetCount) {
                    matraMagicLaunchStep = 2;
                } else {
                    matraMagicLaunchStep = 1;
                }
            }
        }
        if (matraMagicLaunchStep == 2) {
            if (matraMagicEndTimer == 15) {
                for (iNow = 0; iNow < matraMagicTargetCount; iNow++) {
                    ShowTargetHit(matraMagicTargets[iNow].actor);
                }
            }
            matraMagicEndTimer++;
        }
        if (matraMagicEndTimer >= 20) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Flies one missile of the matra effect and draws its trail.
 * HOW: A state machine in the missile record: start, climb along a side vector, home in on the
 *      target with a sine swing, start the explosion, let the trail run out, end. The last six
 *      places are kept in a ring at +0x78 with a used mark in the fourth word, and the trail is
 *      drawn from one place to the next. The missile itself is drawn at the newest place while
 *      it flies. After 55 frames it ends in any case.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0056B0EC ff7 FlyMatraMagicMissile */
void FlyMatraMagicMissile(void)
{
    int matrix[8];
    int pieceCount;
    EffectTask *blastTask;
    int theSection;
    int ownHasMoved;
    int ownCorner;
    int oldestHere;
    s16 age;
    int swing;
    RibbonWork *area;
    EffectTask *effect;
    s16 thisState;
    int onePoint;
    int unusedHere[2];
    s16 move[2];
    s16 moveZ;
    s16 shownPlace[2];
    s16 thisShownZ;
    int thisUnused[2];
    MatraMagicMissile *curMissile;
    int unused[4];
    int toGoalX;
    int toGoalYHere;
    int toGoalZ;
    int unusedKept;

    effect = &effectTasks[currentEffectTask];
    curMissile = &matraMagicMissiles[effect->x];
    area = (RibbonWork *)GetScratchpad(0);
    age = effect->frame;
    if (battlePaused) {
        thisState = 99;
    } else {
        thisState = curMissile->state;
    }
    ownHasMoved = 0;
    switch ((u32)thisState) {
    case 0:
        curMissile->state = 1;
        curMissile->speed = matraMagicLaunchSize / 10;
        curMissile->swing = matraMagicLaunchSize + (matraMagicLaunchSize >> 1);
    case 1:
        move[0] = curMissile->speed * curMissile->sideX >> 12;
        move[1] = curMissile->speed * curMissile->sideY >> 12;
        moveZ = curMissile->speed * curMissile->sideZ >> 12;
        curMissile->x += move[0];
        curMissile->y += move[1];
        curMissile->z += moveZ;
        onePoint = (age + 1) * 170;
        swing = PsxSin(onePoint) * curMissile->swing >> 12;
        shownPlace[0] = curMissile->x + (swing * -curMissile->startWayX >> 12);
        shownPlace[1] = curMissile->y + (swing * -curMissile->startWayY >> 12);
        thisShownZ = curMissile->z + (swing * -curMissile->startWayZ >> 12);
        ownHasMoved = 1;
        if (age == 11) {
            curMissile->state = 2;
        }
        break;
    case 2:
        curMissile->state = 3;
        curMissile->speed = 603;
        curMissile->speedChange = rand() % 14 + 16;
        curMissile->swingChange = rand() % 12 + 12;
        curMissile->passFrames = 0;
        curMissile->wayX = curMissile->goalX - curMissile->x;
        curMissile->wayY = curMissile->goalY - curMissile->y;
        curMissile->wayZ = curMissile->goalZ - curMissile->z;
        curMissile->lastDistance = PsxVectorNormal((EffectScratchWork *)((int)curMissile + 92), (EffectScratchWork *)((int)curMissile + 92));
        onePoint = AngleBetweenVectors((ScaleWork *)((int)curMissile + 60), (ScaleWork *)((int)curMissile + 92), (EffectScratchWork *)&toGoalX);
        BuildAxisAngleMatrix(onePoint, (PsxMatrix *)matrix, (EffectScratchWork *)&toGoalX);
        PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)((int)curMissile + 76), (EffectScratchWork *)((int)curMissile + 76));
        curMissile->swing = (onePoint >> 1) + onePoint * 2;
        curMissile->swingStep = 0x1000 / (rand() % 8 + 10);
        curMissile->swingAngle = curMissile->swingStep;
        curMissile->swingStepChange = rand() % 8 + 6;
    case 3:
        move[0] = curMissile->speed * curMissile->wayX >> 12;
        move[1] = curMissile->speed * curMissile->wayY >> 12;
        moveZ = curMissile->speed * curMissile->wayZ >> 12;
        curMissile->x += move[0];
        curMissile->y += move[1];
        curMissile->z += moveZ;
        swing = PsxSin(curMissile->swingAngle) * curMissile->swing >> 12;
        shownPlace[0] = curMissile->x + (swing * curMissile->sideX >> 12);
        shownPlace[1] = curMissile->y + (swing * curMissile->sideY >> 12);
        thisShownZ = curMissile->z + (swing * curMissile->sideZ >> 12);
        curMissile->speed += curMissile->speedChange;
        curMissile->swing += curMissile->swingChange;
        curMissile->swingAngle += curMissile->swingStep;
        curMissile->swingStep -= curMissile->swingStepChange;
        ownHasMoved = 1;
        toGoalX = curMissile->goalX - curMissile->x;
        toGoalYHere = curMissile->goalY - curMissile->y;
        toGoalZ = curMissile->goalZ - curMissile->z;
        onePoint = PsxVectorNormal((EffectScratchWork *)&toGoalX, (EffectScratchWork *)&toGoalX);
        if (curMissile->hitDistance > onePoint || curMissile->lastDistance < onePoint) {
            curMissile->state = 4;
            *(Block8 *)((char *)curMissile + 52) = *(Block8 *)shownPlace;
        }
        curMissile->lastDistance = onePoint;
        break;
    case 4:
        curMissile->state = 5;
        curMissile->speed = age;
        blastTask = &effectTasks[StartEffectTask((int)DrawMatraMagicBlast)];
        if (effect->y) {
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)blastTask + 4)), 250);
        }
        *(Block8 *)((char *)blastTask + 4) = *(Block8 *)((char *)curMissile + 52);
        blastTask->stepX = (curMissile->goalSize << 12) / 300;
    case 5:
        swing = curMissile->trailOldest;
        *(s16 *)((char *)curMissile + swing * 8 + 126) = 0;
        swing++;
        if (swing >= 6) {
            swing = 0;
        }
        if (swing == curMissile->trailNext) {
            curMissile->state = 6;
        }
        curMissile->trailOldest = swing;
        break;
    case 6:
        effect->state = 0xffff;
        curMissile->state = -1;
    }
    if (ownHasMoved) {
        onePoint = curMissile->trailNext;
        swing = curMissile->trailOldest;
        ((Block8 *)curMissile)[onePoint + 15] = *(Block8 *)shownPlace;
        *(s16 *)((char *)curMissile + onePoint * 8 + 126) = 1;
        onePoint++;
        if (onePoint >= 6) {
            onePoint = 0;
        }
        if (onePoint == swing) {
            *(s16 *)((char *)curMissile + swing * 8 + 126) = 0;
            swing++;
            if (swing >= 6) {
                swing = 0;
            }
        }
        curMissile->trailNext = onePoint;
        curMissile->trailOldest = swing;
    }
    oldestHere = curMissile->trailOldest;
    *(Block8 *)((char *)area + 56) = ((Block8 *)curMissile)[oldestHere + 15];
    *(Block8 *)((char *)area + 48) = *(Block8 *)((char *)area + 56);
    area->startX -= 100;
    area->startY -= 100;
    area->startZ -= 100;
    area->sectionColour = 0xc0c0c;
    area->oldestColour = 0xc0c0c;
    PlaceMatraMagicTrailSection(area, 12, 0);
    theSection = 0;
    onePoint = oldestHere;
    for (pieceCount = 0;; onePoint++, theSection++) {
        if (onePoint >= 6) {
            onePoint = 0;
        }
        swing = onePoint + 1;
        if (swing >= 6) {
            swing = 0;
        }
        if (!*(s16 *)((char *)curMissile + swing * 8 + 126)) {
            break;
        }
        pieceCount++;
    }
    onePoint = oldestHere;
    for (theSection = 1;; onePoint++, theSection++) {
        if (onePoint >= 6) {
            onePoint = 0;
        }
        swing = onePoint + 1;
        if (swing >= 6) {
            swing = 0;
        }
        if (!*(s16 *)((char *)curMissile + swing * 8 + 126)) {
            break;
        }
        *(Block8 *)((char *)area + 48) = ((Block8 *)curMissile)[onePoint + 15];
        *(Block8 *)((char *)area + 56) = ((Block8 *)curMissile)[swing + 15];
        for (ownCorner = 0; ownCorner < 4; ownCorner++) {
            *(int *)((char *)area + ownCorner * 4 + 80) = *(int *)((char *)area + ownCorner * 4 + 64);
            *(int *)((char *)area + ownCorner * 4 + 284) = *(int *)((char *)area + ownCorner * 4 + 252);
            *(int *)((char *)area + ownCorner * 4 + 300) = *(int *)((char *)area + ownCorner * 4 + 268);
        }
        area->previousDepth = area->depth;
        area->previousColour = area->sectionColour;
        PlaceMatraMagicTrailSection(area, 48, 0);
        DrawMatraMagicTrailPiece(area, theSection, pieceCount, 0);
        if (theSection == pieceCount && curMissile->state < 4) {
            DrawMatraMagicMissile(area);
        }
    }
    if (age >= 55) {
        effect->state = 0xffff;
        curMissile->state = -1;
    }
    if (battlePaused) {
        return;
    }
    effect->frame++;
}

/* WHAT IT DOES: Draws the explosion of one missile of Matra Magic.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task, with the size.
 * Exit: nothing; the packets are added behind matraMagicPacket. */
/* @implements 0x0056B9D2 ff7 DrawMatraMagicBlast */
void DrawMatraMagicBlast(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    matraMagicBlastFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    matraMagicBlastAnimation = GetSecondOfSet(0, matraMagicDrawings);
    matraMagicBlastTexture = GetSpriteOfSet(0, matraMagicDrawings);
    matraMagicPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&matraMagicBlastAnimation, battleOrderingTable + 112, 12, matraMagicPacket);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one piece of the trail of a missile between two cross sections.
 * HOW: Four shaded half transparent quads join the corners of the two sections. The colour goes
 *      from dark to grey towards the missile, unless the colours in the work area are to be
 *      taken as they are.
 * Entry: the work area, the number of the piece, the number of all pieces, and not 0 to keep
 *        the colours.
 * Exit: nothing; the quads are drawn. */
/* @implements 0x0056BAA1 ff7 DrawMatraMagicTrailPiece */
void DrawMatraMagicTrailPiece(RibbonWork *work, int section, int sectionCount, int keepColours)
{
    int pieceDepth;
    int nextCorner;
    int corner;
    PsxShadedQuad *quad;
    int newColour;
    int startColour;

    if (keepColours) {
        startColour = work->previousColour;
        newColour = work->sectionColour;
    } else {
        PsxSetFarColour(96, 96, 96);
        corner = 0x1000 / sectionCount * section;
        PsxDpqColour((ColourBytes *)((int)work + 100), corner, (ColourBytes *)((int)work + 104));
        startColour = work->sectionColour;
        newColour = work->previousColour;
    }
    quad = GetPrimitiveBuffer();
    pieceDepth = work->previousDepth + work->depth >> 1 >> 2;
    for (corner = 0; corner < 4; corner++) {
        nextCorner = corner + 1 & 3;
        quad->point0 = *(int *)((char *)work + corner * 4 + 64);
        quad->point1 = *(int *)((char *)work + nextCorner * 4 + 64);
        quad->point2 = *(int *)((char *)work + corner * 4 + 80);
        quad->point3 = *(int *)((char *)work + nextCorner * 4 + 80);
        quad->colour0 = startColour;
        quad->colour1 = startColour;
        quad->colour2 = newColour;
        quad->colour3 = newColour;
        quad->tag = quad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)quad + 7) = 58;
        SetPrimitiveCornerDepths(*(int *)((char *)work + corner * 4 + 252), *(int *)((char *)work + corner * 4 + 268), *(int *)((char *)work + nextCorner * 4 + 252), *(int *)((char *)work + nextCorner * 4 + 268), *(int *)((char *)work + corner * 4 + 284), *(int *)((char *)work + corner * 4 + 300), *(int *)((char *)work + nextCorner * 4 + 284), *(int *)((char *)work + nextCorner * 4 + 300));
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    matraMagicPacket = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Works out the four corners of the trail of a missile at one point.
 * HOW: Turns a small square the way the trail goes, moves it to the point and projects it. For
 *      a tip the matrix of the last section is used, moved on by a quarter of its length. Keeps
 *      the places on the screen, the depths and the inverse of the fourth numbers.
 * Entry: the work area, half the width of the trail, and not 0 for a tip.
 * Exit: nothing; the section in the work area is set. */
/* @implements 0x0056BC64 ff7 PlaceMatraMagicTrailSection */
void PlaceMatraMagicTrailSection(RibbonWork *work, int halfWidth, int isTip)
{
    int ownFlags;
    int interpolationKept;
    ScreenPoint *screenPoint;
    int angle;

    if (isTip) {
        angle = PsxSquareRoot0(work->missileLength) >> 2;
        work->missilePlaceX += angle * work->alongB >> 12;
        work->missilePlaceY += angle * work->missileAlongY >> 12;
        work->missilePlaceZ += angle * work->missileAlongZ >> 12;
    } else {
        work->alongB = work->endX - work->startX;
        work->missileAlongY = work->endY - work->startY;
        work->missileAlongZ = work->endZ - work->startZ;
        work->missileLength = PsxVectorNormal((EffectScratchWork *)((int)work + 188), (EffectScratchWork *)((int)work + 188));
        angle = AngleBetweenVectors((ScaleWork *)matraMagicTrailForward, (ScaleWork *)((int)work + 188), (EffectScratchWork *)((int)work + 220));
        BuildAxisAngleMatrix(angle, (PsxMatrix *)((int)work + 128), (EffectScratchWork *)((int)work + 220));
        work->missilePlaceX = work->endX;
        work->missilePlaceY = work->endY;
        work->missilePlaceZ = work->endZ;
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
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 128), (PsxMatrixNode *)((int)work + 158));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 158));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 158));
    UpdateGteMatrices();
    work->depth = PsxRotAverage4ToScreenAgain((QuadCorners *)((int)work + 16), (SmokeEffectTask *)((int)work + 24), (TrailEdge *)((int)work + 32), (SmokeEffectTask *)((int)work + 40), (int *)((int)work + 64), (int *)((int)work + 68), (int *)((int)work + 72), (int *)((int)work + 76), (int)&interpolationKept, &ownFlags);
    screenPoint = GetScreenCorner(0);
    work->cornerValueA0 = screenPoint->screenZ;
    work->missileInverseW0 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(1);
    work->cornerValueA1 = screenPoint->screenZ;
    work->missileInverseW1 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(2);
    work->cornerValueA2 = screenPoint->screenZ;
    work->missileInverseW2 = screenPoint->inverseW;
    screenPoint = GetScreenCorner(3);
    work->cornerValueA3 = screenPoint->screenZ;
    work->missileInverseW3 = screenPoint->inverseW;
}

/* WHAT IT DOES: Draws the missile itself at the end of its trail.
 * HOW: Takes the matrix of the last section, moves it on by a quarter of its length and draws
 *      the model at a quarter of its size.
 * Entry: the work area.
 * Exit: nothing; the packets are added behind matraMagicPacket. */
/* @implements 0x0056BF9C ff7 DrawMatraMagicMissile */
void DrawMatraMagicMissile(RibbonWork *work)
{
    int quarterLength;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    quarterLength = PsxSquareRoot0(work->missileLength) >> 2;
    work->missilePlaceX += quarterLength * work->alongB >> 12;
    work->missilePlaceY += quarterLength * work->missileAlongY >> 12;
    work->missilePlaceZ += quarterLength * work->missileAlongZ >> 12;
    scaleZ = matraMagicMissileScale;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)((int)work + 128), (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 128), (PsxMatrixNode *)((int)work + 158));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 158));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 158));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, matraMagicDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    matraMagicPacket = DrawEffectModel(request, battleOrderingTable + 112, 12, matraMagicPacket);
}
