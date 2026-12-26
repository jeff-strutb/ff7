#include "game.h"

/* WHAT IT DOES: Loads the pictures of Sled Fang and Blood Fang, two limit breaks of Red XIII.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 2 entries from the folder `limit3/sld_fang` of the battle data, with keep kind
 *      0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004EA8E0 ff7 LoadFangDrawings */
void LoadFangDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !fangDrawings) {
        fileCount = 2;
        theFileList = fangFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("limit3/sld_fang", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&fangDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Sled Fang; it stands in the table of limit break effects.
 * HOW: Starts the shared routine with the number 0.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004EA970 ff7 StartSledFangAction */
int StartSledFangAction(int targets, int attacker)
{
    StartFangLimit(targets, attacker, 0);
    return 0;
}

/* WHAT IT DOES: Starts Blood Fang; it stands in the table of limit break effects.
 * HOW: Starts the shared routine with the number 1.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004EA989 ff7 StartBloodFangAction */
int StartBloodFangAction(int targets, int attacker)
{
    StartFangLimit(targets, attacker, 1);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Sled Fang or Blood Fang.
 * HOW: Starts the task that swaps the packet buffers, loads the drawings, finds the first
 *      target and notes the attacker. Then it starts the task that sets up the one or the
 *      other.
 * Entry: the targets, one bit each; the attacker; 0 for Sled Fang, 1 for Blood Fang.
 * Exit: nothing; the tasks run. */
/* @implements 0x004EA9A2 ff7 StartFangLimit */
void StartFangLimit(int targets, int attacker, int bloodFang)
{
    int count;
    int theActor;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadFangDrawings();
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    fangTargets = targets;
    theActor = 0;
    for (count = 0; theActor < 10; theActor++) {
        if (targets & 1 << theActor) {
            count++;
            if (count == 1) {
                fangTarget = theActor;
            }
        }
    }
    fangAttacker = attacker;
    if (bloodFang) {
        StartEffectTask((int)SetUpBloodFangTask);
    } else {
        StartEffectTask((int)SetUpSledFangTask);
    }
    fangNextShard = 0;
}

/* WHAT IT DOES: Sets up Sled Fang: its blue colours and how its trail winds.
 * HOW: Runs once. The values of a second trail are set too, though Sled Fang has only one.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task runs and this one ends. */
/* @implements 0x004EAA61 ff7 SetUpSledFangTask */
void SetUpSledFangTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectSledFangTask)];
    GetActorBonePosition(fangTarget, battleActorStates[fangTarget].centerPart, (PointWork *)((int)task + 4));
    task->valueC = 0;
    fangTrailRed = 32;
    fangTrailGreen = 32;
    fangTrailBlue = 136;
    *(u8 *)&fangTrailEndColour = 0;
    fangTrailEndGreen = 0;
    fangTrailEndBlue = 8;
    fangTrailSpin = -48;
    fangTrailWinding = 64;
    bloodFangTrailRed = 40;
    bloodFangTrailGreen = 40;
    bloodFangTrailBlue = 160;
    *(u8 *)&bloodFangTrailEndColour = 0;
    bloodFangTrailEndGreen = 0;
    bloodFangTrailEndBlue = 8;
    bloodFangTrailSpin = -144;
    bloodFangTrailWinding = 82;
    ClearFangTrails();
}

/* WHAT IT DOES: Empties the six trails of the fang attacks.
 * HOW: Sets the places, the counts and all addresses of points to 0.
 * Entry: nothing.
 * Exit: nothing; the trails are empty. */
/* @implements 0x004EAB52 ff7 ClearFangTrails */
void ClearFangTrails(void)
{
    int spare;
    int column;
    int trail;

    for (trail = 0; trail < 6; trail++) {
        fangTrails[trail].pointCount = 0;
        fangTrails[trail].firstIndex = 0;
        fangTrails[trail].writeIndex = 0;
        for (column = 0; column < 24; column++) {
            *(int *)((char *)fangTrails + trail * 108 + column * 4 + 12) = 0;
        }
    }
}

/* WHAT IT DOES: Directs Sled Fang: the trail behind the attacker and the shards of light at the
 *      target.
 * HOW: At frame 12 three strands of the trail start, a third of a turn apart, with a sound. At
 *      frame 27 the shards start at the target, at the height of the attacker's middle, and the
 *      task ends.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EABD4 ff7 DirectSledFangTask */
void DirectSledFangTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int unused;
    int trail;
    int row;
    s16 attackerPlace[4];

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 12) {
            trail = task->valueC;
            for (row = 0; row < 3; row++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFangTrailTask)];
                part->stepX = row * 0x550;
                part->stepZ = 120;
                part->valueB = 0xfda8;
                part->valueC = trail;
                GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].attachPart10, (PointWork *)(trail * 192 + (int)fangTrailPoints));
                fangTrailFirstHeights[trail].height = 0xfe84;
                AddFangTrailPoint((int *)(trail * 108 + (int)&fangTrails[0].writeIndex), (PsxShortVector *)(trail * 192 + (int)fangTrailPoints));
                trail++;
            }
            task->valueC = trail;
            PlayEffectSound(32, 64, 390);
        }
        if (task->frame == 27) {
            GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].centerPart, (PointWork *)attackerPlace);
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartSledFangShardsTask)];
            part->x = task->x;
            part->y = attackerPlace[1];
            part->z = task->z;
            task->state = 0xffff;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 4)), 419);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Adds a point to a trail of the fang attacks that is kept in a ring.
 * HOW: The record holds the next place to write, the first point, the number of points and then
 *      the addresses of the points, 24 at most. When the ring is full the oldest point falls
 *      out.
 * Entry: the trail record; the point.
 * Exit: nothing; the record is changed. */
/* @implements 0x004EADC4 ff7 AddFangTrailPoint */
void AddFangTrailPoint(int *trail, PsxShortVector *point)
{
    int total;
    int oldest;
    int slot;

    slot = *trail;
    oldest = trail[1];
    total = trail[2];
    trail[slot + 3] = (int)point;
    slot++;
    total++;
    if (total >= 24) {
        total = 24;
    }
    if (slot >= 24) {
        slot = 0;
    }
    if (slot == oldest) {
        oldest++;
        total--;
        if (total < 0) {
            total = 0;
        }
        if (oldest >= 24) {
            oldest = 0;
        }
    }
    *trail = slot;
    trail[1] = oldest;
    trail[2] = total;
}

/* WHAT IT DOES: Draws one strand of the trail that winds round the way of the attacker, used by
 *      both fang attacks.
 * HOW: In each frame the attacker's place is added at a height of 380, for the first ten frames
 *      with one point between, then with three. The strand is a band round that line, set 600
 *      further in the direction the attacker looks: for each point two corners are worked out
 *      on a circle whose radius and width come from a table, turned a little further with each
 *      point. The colours go to dark at the far end. After frame 15 the trail loses two points
 *      a frame and the task ends at frame 24.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EAE6F ff7 DrawFangTrailTask */
void DrawFangTrailTask(void)
{
    MovingEffectTask *task;
    int stepCount;
    int *curTrail;
    int offsetAlong;
    int radiusWord;
    int part;
    FangTrailPoint *onePlaces;
    int nextIndex;
    int turnStep;
    FangTrailWork *trailWork;
    int theIndex;
    PsxShortVector *curLinePoint;
    int angle;
    int attackerTurn;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    trailWork = (FangTrailWork *)GetScratchpad(0);
    curTrail = (int *)(task->valueC * 108 + (int)&fangTrails[0].writeIndex);
    onePlaces = (FangTrailPoint *)(task->valueC * 192 + (int)fangTrailPoints);
    if (!battlePaused) {
        GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].attachPart10, (PointWork *)((int)trailWork + 16));
        trailWork->attackerY = 0xfe84;
        theIndex = *curTrail - 1;
        if (theIndex < 0) {
            theIndex = 23;
        }
        *(Block8 *)((char *)trailWork + 24) = ((Block8 *)onePlaces)[theIndex];
        if (task->frame < 10) {
            onePlaces[*curTrail].x = trailWork->attackerX + trailWork->lastX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->attackerZ + trailWork->lastZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
        } else {
            trailWork->middleX = trailWork->attackerX + trailWork->lastX >> 1;
            trailWork->middleY = 0xfe84;
            trailWork->middleZ = trailWork->attackerZ + trailWork->lastZ >> 1;
            onePlaces[*curTrail].x = trailWork->middleX + trailWork->lastX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->middleZ + trailWork->lastZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
            ((Block8 *)onePlaces)[*curTrail] = *(Block8 *)((char *)trailWork + 32);
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
            onePlaces[*curTrail].x = trailWork->middleX + trailWork->attackerX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->middleZ + trailWork->attackerZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
        }
        ((Block8 *)onePlaces)[*curTrail] = *(Block8 *)((char *)trailWork + 16);
        AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
    }
    angle = task->stepX + task->frame * fangTrailSpin;
    attackerTurn = battleActorStates[fangAttacker].turnY;
    turnStep = fangTrailWinding;
    trailWork->angleX = 0;
    trailWork->angleY = attackerTurn;
    trailWork->angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
    PsxApplyMatrixLV((PsxMatrix *)((int)trailWork + 264), (EffectScratchWork *)fangBackAxis, (EffectScratchWork *)((int)trailWork + 294));
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    PsxSetFarColour(fangTrailRed, fangTrailGreen, fangTrailBlue);
    trailWork->colour = fangTrailEndColour;
    trailWork->endColour = fangTrailEndColour;
    radiusWord = task->stepZ;
    offsetAlong = task->valueB;
    stepCount = curTrail[2] - 1;
    theIndex = *curTrail - 1;
    if (theIndex < 0) {
        theIndex = 23;
    }
    *(Block8 *)((char *)trailWork + 48) = *(Block8 *)curTrail[theIndex + 3];
    trailWork->cornerX += offsetAlong * trailWork->backX >> 12;
    trailWork->cornerY += offsetAlong * trailWork->backY >> 12;
    trailWork->cornerZ += offsetAlong * trailWork->backZ >> 12;
    TransformFangTrailPoints(trailWork, (ScratchCorners *)((int)trailWork + 48), (EffectScratchVector *)((int)trailWork + 48));
    for (part = 1; part <= stepCount; theIndex--, part++) {
        if (theIndex < 0) {
            theIndex = 23;
        }
        nextIndex = theIndex - 1;
        if (nextIndex < 0) {
            nextIndex = 23;
        }
        angle += turnStep;
        trailWork->cornerX = 0;
        trailWork->cornerY = -(fangTrailShape[part].extraRadius + radiusWord);
        trailWork->cornerZ = offsetAlong;
        trailWork->angleZ = angle - fangTrailShape[part].halfWidth;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
        PsxApplyMatrixSV((PsxMatrix *)((int)trailWork + 264), (EffectScratchVector *)((int)trailWork + 48), (PointWork *)((int)trailWork + 56));
        trailWork->angleZ = angle + fangTrailShape[part].halfWidth;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
        PsxApplyMatrixSV((PsxMatrix *)((int)trailWork + 264), (EffectScratchVector *)((int)trailWork + 48), (PointWork *)((int)trailWork + 48));
        curLinePoint = (PsxShortVector *)curTrail[nextIndex + 3];
        trailWork->cornerX += curLinePoint->x;
        trailWork->cornerY += curLinePoint->y;
        trailWork->cornerZ += curLinePoint->z;
        trailWork->otherCornerX += curLinePoint->x;
        trailWork->otherCornerY += curLinePoint->y;
        trailWork->otherCornerZ += curLinePoint->z;
        trailWork->lastSpareX = trailWork->spareX;
        trailWork->lastSpareY = trailWork->spareY;
        *(Block16 *)((char *)trailWork + 520) = *(Block16 *)((char *)trailWork + 360);
        *(Block16 *)((char *)trailWork + 536) = *(Block16 *)((char *)trailWork + 376);
        trailWork->lastDepth = trailWork->depth;
        trailWork->lastColour = trailWork->colour;
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        TransformFangTrailPoints(trailWork, (ScratchCorners *)((int)trailWork + 48), (EffectScratchVector *)((int)trailWork + 56));
        DrawFangTrailStep(trailWork, stepCount - part, stepCount);
    }
    if (task->frame >= 24) {
        task->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    if (task->frame > 15) {
        curTrail[2] -= 2;
    }
    task->frame++;
}

/* WHAT IT DOES: Draws one step of a strand of the trail as a face with four corners.
 * HOW: Works out the colour of this step between two colours; the two corners of the step
 *      before keep theirs.
 * Entry: the work area; the number of the step, counted from the far end; how many steps there
 *        are.
 * Exit: nothing; the packet is drawn. */
/* @implements 0x004EB5AC ff7 DrawFangTrailStep */
void DrawFangTrailStep(FangTrailWork *trailWork, int step, int stepCount)
{
    int farAway;
    int unused;
    int amount;
    PsxShadedQuad *quad;
    int lastShade;
    int newColour;

    amount = 0x1000 / stepCount * step;
    PsxDpqColour((ColourBytes *)((int)trailWork + 228), amount, (ColourBytes *)((int)trailWork + 232));
    newColour = trailWork->colour;
    lastShade = trailWork->lastColour;
    quad = GetPrimitiveBuffer();
    farAway = trailWork->lastDepth + trailWork->depth >> 1 >> 2;
    quad->colour0 = newColour;
    quad->colour1 = newColour;
    quad->colour2 = lastShade;
    quad->colour3 = lastShade;
    quad->tag = quad->tag & 0xffffff | 0x8000000;
    *(u8 *)((char *)quad + 7) = 58;
    StoreClipCorner(0, (int)trailWork + 360);
    StoreClipCorner(1, (int)trailWork + 376);
    StoreClipCorner(2, (int)trailWork + 520);
    StoreClipCorner(3, (int)trailWork + 536);
    DrawPsxPrimitive((PsxPacket *)quad);
}

/* WHAT IT DOES: Puts the two corners of one step of the trail on the screen.
 * HOW: Transforms them one after the other, copies them to the work area and notes the depth of
 *      the first.
 * Entry: the work area; the two points.
 * Exit: nothing; corners and depth are set. */
/* @implements 0x004EB6B8 ff7 TransformFangTrailPoints */
void TransformFangTrailPoints(FangTrailWork *trailWork, ScratchCorners *firstPoint, EffectScratchVector *secondPoint)
{
    trailWork->depth = PsxTransformCorner0(firstPoint, (int)trailWork + 4, (int *)((int)trailWork + 12));
    ReadClipCorner(0, (int)trailWork + 360);
    PsxTransformCorner1(secondPoint, (int)trailWork + 4, (int *)((int)trailWork + 12));
    ReadClipCorner(1, (int)trailWork + 376);
}

/* WHAT IT DOES: Starts the shards of light that fly from the target of Sled Fang.
 * HOW: Three frames start eight each. They fly the way the attacker looks, in random directions
 *      of that half, with a random speed and size. The store has 222 places that are used in a
 *      circle.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EB71E ff7 StartSledFangShardsTask */
void StartSledFangShardsTask(void)
{
    int matrix[8];
    EffectTask *task;
    MovingEffectTask *newTaskRef;
    int oneValue;
    int notUsed;
    int directionX;
    int directionY;
    int wayZ;
    int thisUnused;
    int slot;
    int oneFullSize;
    int shard;
    s16 myTurns[2];
    s16 turnAboutZ;
    int unused[4];

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame >= 0 && task->frame <= 2) {
            oneFullSize = 0xddd;
            slot = fangNextShard;
            newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFangShardsTask)];
            newTaskRef->stepX = 8;
            newTaskRef->valueC = slot;
            myTurns[0] = 0;
            myTurns[1] = battleActorStates[fangAttacker].turnY;
            turnAboutZ = 0;
            PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
            for (shard = 0; shard < 8; shard++) {
                directionX = rand() % 0x1000 - 0x800;
                directionY = rand() % 0x1000 - 0x800;
                wayZ = -(rand() % 0x800 + 0x800);
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                fangShards[slot].state = 0;
                oneValue = rand() % 260;
                fangShards[slot].x = task->x + (oneValue * directionX >> 12);
                fangShards[slot].y = task->y + (oneValue * directionY >> 12);
                fangShards[slot].z = task->z + (oneValue * wayZ >> 12);
                oneValue = rand() % 120 + 290;
                fangShards[slot].stepX = oneValue * directionX >> 12;
                fangShards[slot].stepY = oneValue * directionY >> 12;
                fangShards[slot].stepZ = oneValue * wayZ >> 12;
                oneValue = rand() % 0xc00 + 0xc00;
                fangShards[slot].size = oneFullSize * oneValue >> 12;
                slot++;
                if (slot >= 222) {
                    slot = 0;
                }
            }
            fangNextShard = slot;
        }
        if (task->frame >= 6) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the shards that were started together and moves them.
 * HOW: Each picture faces the camera and changes every fourth frame. The shards slow down by a
 *      sixteenth each frame, and the task ends after twelve frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EB9C3 ff7 DrawFangShardsTask */
void DrawFangShardsTask(void)
{
    int spare[8];
    MovingEffectTask *current;
    int slot;
    int thisUnused;
    int shard;
    int unused[6];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    fangShardAnimation = GetSecondOfSet(1, fangDrawings);
    fangShardTexture = GetSpriteOfSet(1, fangDrawings);
    fangShardFrame = current->frame / 4;
    slot = current->valueC;
    for (shard = 0; shard < current->stepX; shard++) {
        PlaceScaledBillboard((EffectScratchVector *)(slot * 24 + (int)&fangShards[0].x), fangShards[slot].size, -(fangShards[slot].size >> 3));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fangShardAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        if (battlePaused) {
            continue;
        }
        fangShards[slot].x += fangShards[slot].stepX;
        fangShards[slot].y += fangShards[slot].stepY;
        fangShards[slot].z += fangShards[slot].stepZ;
        fangShards[slot].stepX -= fangShards[slot].stepX >> 4;
        fangShards[slot].stepY -= fangShards[slot].stepY >> 4;
        fangShards[slot].stepZ -= fangShards[slot].stepZ >> 4;
        slot++;
        if (slot >= 222) {
            slot = 0;
        }
    }
    if (current->frame >= 11) {
        current->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        current->frame++;
    }
}

/* WHAT IT DOES: Sets up Blood Fang: its red colours and how its two trails wind.
 * HOW: Runs once.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task runs and this one ends. */
/* @implements 0x004EBC05 ff7 SetUpBloodFangTask */
void SetUpBloodFangTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectBloodFangTask)];
    GetActorBonePosition(fangTarget, battleActorStates[fangTarget].centerPart, (PointWork *)((int)task + 4));
    task->valueC = 0;
    fangTrailRed = 136;
    fangTrailGreen = 32;
    fangTrailBlue = 32;
    *(u8 *)&fangTrailEndColour = 8;
    fangTrailEndGreen = 0;
    fangTrailEndBlue = 0;
    fangTrailSpin = -48;
    fangTrailWinding = 64;
    bloodFangTrailRed = 160;
    bloodFangTrailGreen = 40;
    bloodFangTrailBlue = 40;
    *(u8 *)&bloodFangTrailEndColour = 8;
    bloodFangTrailEndGreen = 0;
    bloodFangTrailEndBlue = 0;
    bloodFangTrailSpin = -144;
    bloodFangTrailWinding = 82;
    ClearFangTrails();
}

/* WHAT IT DOES: Directs Blood Fang: the two trails behind the attacker, and the shards of light
 *      and the smoke at the target.
 * HOW: At frame 12 three strands of the first trail start with a sound, at frame 21 three of
 *      the second, wider one. At frame 27 the shards and the smoke start at the target, at the
 *      height of the attacker's middle, and the task ends.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EBCF6 ff7 DirectBloodFangTask */
void DirectBloodFangTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int unused;
    int trail;
    int value;
    s16 attackerPlace[4];

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 12) {
            trail = task->valueC;
            for (value = 0; value < 3; value++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFangTrailTask)];
                part->stepX = value * 0x550;
                part->stepZ = 120;
                part->valueB = 0xfda8;
                part->valueC = trail;
                GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].attachPart10, (PointWork *)(trail * 192 + (int)fangTrailPoints));
                fangTrailFirstHeights[trail].height = 0xfe84;
                AddFangTrailPoint((int *)(trail * 108 + (int)&fangTrails[0].writeIndex), (PsxShortVector *)(trail * 192 + (int)fangTrailPoints));
                trail++;
            }
            task->valueC = trail;
            PlayEffectSound(32, 64, 390);
        }
        if (task->frame == 21) {
            trail = task->valueC;
            for (value = 0; value < 3; value++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBloodFangTrailTask)];
                part->stepX = value * 0x550 + 1000;
                part->stepZ = 300;
                part->valueB = 0xfce0;
                part->valueC = trail;
                GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].attachPart10, (PointWork *)(trail * 192 + (int)fangTrailPoints));
                fangTrailFirstHeights[trail].height = 0xfe84;
                AddFangTrailPoint((int *)(trail * 108 + (int)&fangTrails[0].writeIndex), (PsxShortVector *)(trail * 192 + (int)fangTrailPoints));
                trail++;
            }
            task->valueC = trail;
        }
        if (task->frame == 27) {
            GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].centerPart, (PointWork *)attackerPlace);
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBloodFangBurstTask)];
            part->x = task->x;
            part->y = attackerPlace[1];
            part->z = task->z;
            value = battleActorStates[fangAttacker].bodyRadius + 256;
            if (value > 0x76c) {
                value = 0x76c;
            }
            part->stepX = value;
            task->state = 0xffff;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 4)), 419);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one strand of the second, wider trail of Blood Fang.
 * HOW: It works as the first trail does, with its own colours, winding and table, and is set
 *      800 further in the direction the attacker looks. One point between is added for the
 *      first two frames only, then three. At most fifteen steps are drawn. After frame 6 it
 *      loses two points a frame and the task ends at frame 16.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EC022 ff7 DrawBloodFangTrailTask */
void DrawBloodFangTrailTask(void)
{
    MovingEffectTask *task;
    int stepCount;
    int *curTrail;
    int offsetAlong;
    int radiusWord;
    int part;
    BloodFangTrailPoint *onePlaces;
    int nextIndex;
    int turnStep;
    FangTrailWork *trailWork;
    int theIndex;
    PsxShortVector *curLinePoint;
    int angle;
    int attackerTurn;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    trailWork = (FangTrailWork *)GetScratchpad(0);
    curTrail = (int *)(task->valueC * 108 + (int)&fangTrails[0].writeIndex);
    onePlaces = (BloodFangTrailPoint *)(task->valueC * 192 + (int)fangTrailPoints);
    if (!battlePaused) {
        GetActorBonePosition(fangAttacker, battleActorStates[fangAttacker].attachPart10, (PointWork *)((int)trailWork + 16));
        trailWork->attackerY = 0xfe84;
        theIndex = *curTrail - 1;
        if (theIndex < 0) {
            theIndex = 23;
        }
        *(Block8 *)((char *)trailWork + 24) = ((Block8 *)onePlaces)[theIndex];
        if (task->frame < 2) {
            onePlaces[*curTrail].x = trailWork->attackerX + trailWork->lastX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->attackerZ + trailWork->lastZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
        } else {
            trailWork->middleX = trailWork->attackerX + trailWork->lastX >> 1;
            trailWork->middleY = 0xfe84;
            trailWork->middleZ = trailWork->attackerZ + trailWork->lastZ >> 1;
            onePlaces[*curTrail].x = trailWork->middleX + trailWork->lastX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->middleZ + trailWork->lastZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
            ((Block8 *)onePlaces)[*curTrail] = *(Block8 *)((char *)trailWork + 32);
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
            onePlaces[*curTrail].x = trailWork->middleX + trailWork->attackerX >> 1;
            onePlaces[*curTrail].y = 0xfe84;
            onePlaces[*curTrail].z = trailWork->middleZ + trailWork->attackerZ >> 1;
            AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
        }
        ((Block8 *)onePlaces)[*curTrail] = *(Block8 *)((char *)trailWork + 16);
        AddFangTrailPoint(curTrail, (PsxShortVector *)(*curTrail * 8 + (int)onePlaces));
    }
    angle = task->stepX + task->frame * bloodFangTrailSpin;
    attackerTurn = battleActorStates[fangAttacker].turnY;
    turnStep = bloodFangTrailWinding;
    trailWork->angleX = 0;
    trailWork->angleY = attackerTurn;
    trailWork->angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
    PsxApplyMatrixLV((PsxMatrix *)((int)trailWork + 264), (EffectScratchWork *)fangBackAxis, (EffectScratchWork *)((int)trailWork + 294));
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    PsxSetFarColour(bloodFangTrailRed, bloodFangTrailGreen, bloodFangTrailBlue);
    trailWork->colour = bloodFangTrailEndColour;
    trailWork->endColour = bloodFangTrailEndColour;
    radiusWord = task->stepZ;
    offsetAlong = task->valueB;
    stepCount = curTrail[2] - 1;
    if (stepCount > 15) {
        stepCount = 15;
    }
    theIndex = *curTrail - 1;
    if (theIndex < 0) {
        theIndex = 23;
    }
    *(Block8 *)((char *)trailWork + 48) = *(Block8 *)curTrail[theIndex + 3];
    trailWork->cornerX += offsetAlong * trailWork->backX >> 12;
    trailWork->cornerY += offsetAlong * trailWork->backY >> 12;
    trailWork->cornerZ += offsetAlong * trailWork->backZ >> 12;
    TransformFangTrailPoints(trailWork, (ScratchCorners *)((int)trailWork + 48), (EffectScratchVector *)((int)trailWork + 48));
    for (part = 1; part <= stepCount; theIndex--, part++) {
        if (theIndex < 0) {
            theIndex = 23;
        }
        nextIndex = theIndex - 1;
        if (nextIndex < 0) {
            nextIndex = 23;
        }
        angle += turnStep;
        trailWork->cornerX = 0;
        trailWork->cornerY = -(bloodFangTrailShape[part].extraRadius + radiusWord);
        trailWork->cornerZ = offsetAlong;
        trailWork->angleZ = angle - bloodFangTrailShape[part].halfWidth;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
        PsxApplyMatrixSV((PsxMatrix *)((int)trailWork + 264), (EffectScratchVector *)((int)trailWork + 48), (PointWork *)((int)trailWork + 56));
        trailWork->angleZ = angle + bloodFangTrailShape[part].halfWidth;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)trailWork + 256), (PsxMatrix *)((int)trailWork + 264));
        PsxApplyMatrixSV((PsxMatrix *)((int)trailWork + 264), (EffectScratchVector *)((int)trailWork + 48), (PointWork *)((int)trailWork + 48));
        curLinePoint = (PsxShortVector *)curTrail[nextIndex + 3];
        trailWork->cornerX += curLinePoint->x;
        trailWork->cornerY += curLinePoint->y;
        trailWork->cornerZ += curLinePoint->z;
        trailWork->otherCornerX += curLinePoint->x;
        trailWork->otherCornerY += curLinePoint->y;
        trailWork->otherCornerZ += curLinePoint->z;
        trailWork->lastSpareX = trailWork->spareX;
        trailWork->lastSpareY = trailWork->spareY;
        *(Block16 *)((char *)trailWork + 520) = *(Block16 *)((char *)trailWork + 360);
        *(Block16 *)((char *)trailWork + 536) = *(Block16 *)((char *)trailWork + 376);
        trailWork->lastDepth = trailWork->depth;
        trailWork->lastColour = trailWork->colour;
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        TransformFangTrailPoints(trailWork, (ScratchCorners *)((int)trailWork + 48), (EffectScratchVector *)((int)trailWork + 56));
        DrawFangTrailStep(trailWork, stepCount - part, stepCount);
    }
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    if (task->frame > 6) {
        curTrail[2] -= 2;
    }
    task->frame++;
}

/* WHAT IT DOES: Starts the smoke and the shards of light at the target of Blood Fang.
 * HOW: The frames 1 to 4 start four puffs of smoke each, which drift the way the attacker
 *      looks, near the ground. The frames 0 to 2 start eleven shards each. The task ends at
 *      frame 14.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EC76C ff7 StartBloodFangBurstTask */
void StartBloodFangBurstTask(void)
{
    int matrix[8];
    EffectTask *task;
    MovingEffectTask *childNow;
    MovingEffectTask *newTaskRef;
    int oneValue;
    int range;
    int directionX;
    int directionY;
    int wayZ;
    int unusedHere;
    int place;
    int baseSize;
    int thisI;
    s16 curAngles[2];
    s16 ownAngleZ;
    int sideX;
    int ownSideY;
    int ownSideZ;
    int unused;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame >= 1 && task->frame <= 4) {
            baseSize = 0x2333;
            curAngles[0] = 0;
            curAngles[1] = battleActorStates[fangAttacker].turnY;
            ownAngleZ = 0;
            PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)matrix);
            PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)fangLookAxis, (EffectScratchWork *)&directionX);
            range = 0x600;
            for (thisI = 0; thisI < 4; thisI++) {
                newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBloodFangSmokeTask)];
                sideX = rand() % 0x1000 - 0x800;
                ownSideY = 0;
                ownSideZ = rand() % 0x800;
                PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                oneValue = (range >> 1) + rand() % range;
                newTaskRef->x = task->x + (oneValue * sideX >> 12);
                newTaskRef->y = 0xffb0;
                newTaskRef->z = task->z + (oneValue * ownSideZ >> 12);
                oneValue = rand() % 160 + 100;
                newTaskRef->stepX = oneValue * directionX >> 12;
                newTaskRef->stepY = 0;
                newTaskRef->stepZ = oneValue * wayZ >> 12;
                oneValue = rand() % 0xc00 + 0xa00;
                newTaskRef->valueC = baseSize * oneValue >> 12;
            }
        }
        if (task->frame >= 0 && task->frame <= 2) {
            baseSize = 0xddd;
            place = fangNextShard;
            childNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFangShardsTask)];
            childNow->stepX = 11;
            childNow->valueC = place;
            curAngles[0] = 0;
            curAngles[1] = battleActorStates[fangAttacker].turnY;
            ownAngleZ = 0;
            PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)matrix);
            for (thisI = 0; thisI < 11; thisI++) {
                directionX = rand() % 0x1000 - 0x800;
                directionY = rand() % 0x1000 - 0x800;
                wayZ = -(rand() % 0x800 + 0x800);
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                fangShards[place].state = 0;
                oneValue = rand() % 260;
                fangShards[place].x = task->x + (oneValue * directionX >> 12);
                fangShards[place].y = task->y + (oneValue * directionY >> 12);
                fangShards[place].z = task->z + (oneValue * wayZ >> 12);
                oneValue = rand() % 120 + 290;
                fangShards[place].stepX = oneValue * directionX >> 12;
                fangShards[place].stepY = oneValue * directionY >> 12;
                fangShards[place].stepZ = oneValue * wayZ >> 12;
                oneValue = rand() % 0xc00 + 0xc00;
                fangShards[place].size = baseSize * oneValue >> 12;
                place++;
                if (place >= 222) {
                    place = 0;
                }
            }
            fangNextShard = place;
        }
        if (task->frame >= 14) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a puff of smoke of Blood Fang that lies flat over the ground.
 * HOW: The picture is laid down, turned with the attacker and twice as long as wide. It slows
 *      down by a sixteenth each frame and runs for eight frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004ECBD6 ff7 DrawBloodFangSmokeTask */
void DrawBloodFangSmokeTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    int unused[7];
    s16 myTurns[2];
    s16 turnAboutZ;
    int otherMatrixBuffer[12];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    bloodFangSmokeAnimation = GetSecondOfSet(0, fangDrawings);
    bloodFangSmokeTexture = GetSpriteOfSet(0, fangDrawings);
    bloodFangSmokeFrame = effect->frame;
    myTurns[0] = 0x400;
    myTurns[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    myTurns[0] = 0;
    myTurns[1] = battleActorStates[fangAttacker].turnY;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)otherMatrixBuffer);
    PsxMulMatrix2((PsxMatrix *)otherMatrixBuffer, (PsxMatrixNode *)turnMatrix);
    scaleZ = effect->valueC;
    scaleX = scaleZ;
    curScaleY = scaleX * 2;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bloodFangSmokeAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 7) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->x += effect->stepX;
        effect->z += effect->stepZ;
        effect->stepX -= effect->stepX >> 4;
        effect->stepZ -= effect->stepZ >> 4;
        effect->frame++;
    }
}
