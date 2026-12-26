#include "game.h"

/* Work memory of the rings: the centre, then two rows of 16 points that are used in turn. */
#pragma pack(push, 1)
struct RingPoint {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};
struct RingWork {
    RingPoint center;
    char _08[8];
    RingPoint row[2][16];
    DrawingList *depth;
    int screenPlace;
    int projectionFlags;
};
struct RingQuad {
    char _00[40];
};
#pragma pack(pop)

/* WHAT IT DOES: Loads the models and pictures of Finishing Touch into the battle's drawings,
 *      unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004BE810 ff7 LoadFinishingTouchDrawings */
void LoadFinishingTouchDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !finishingTouchDrawings) {
        setSize = 10;
        fileTable = finishingTouchFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/garyoten", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&finishingTouchDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Finishing Touch, the limit break in which a whirlwind
 *      carries the enemies off.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004BE8A0 ff7 StartFinishingTouch */
int StartFinishingTouch(int targetMask, int actor)
{
    LoadFinishingTouchDrawings();
    StartFinishingTouchTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the second part of Finishing Touch, after the first part has shown its
 *      hit and waits.
 * HOW: Hands the call on.
 * Entry: the mask of the targets that are left and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004BE8BC ff7 ContinueFinishingTouch */
int ContinueFinishingTouch(int targetMask, int actor)
{
    ResumeFinishingTouch(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Finishing Touch, clears its flags and notes who attacks
 *      whom.
 * HOW: One draw task chooses the packet memory of each frame. One effect task lives until flag
 *      0x40 is set, so that the battle waits for the first part. The third sets the attack up.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004BE8D3 ff7 StartFinishingTouchTasks */
void StartFinishingTouchTasks(int targetMask, int actor)
{
    EffectTask *waiter;

    finishingTouchPacketTask = (int *)(StartDrawTask((int)ChooseFinishingTouchPackets) * 32 + (int)&drawTasks[0].state);
    waiter = &effectTasks[StartEffectTask((int)WaitForFinishingTouch)];
    waiter->target = 64;
    StartEffectTask((int)SetUpFinishingTouch);
    finishingTouchTargets = targetMask;
    finishingTouchActor = actor;
    finishingTouchFlags = 0;
}

/* WHAT IT DOES: Task that sets Finishing Touch up in one frame: it saves the ten actors and
 *      starts the task that runs the attack.
 * HOW: Ends itself, puts the next task in the middle of the targets, and saves the place, the
 *      turn and the display flags of each actor. No actor is in a group yet.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004BE945 ff7 SetUpFinishingTouch */
void SetUpFinishingTouch(void)
{
    s16 *task;
    int unused[2];
    int slot;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *task = 0xffff;
    GetActorBonePosition(finishingTouchActor, battleActorStates[finishingTouchActor].centerPart, (PointWork *)&finishingTouchStartXY);
    finishingTouchActorRadius = battleActorStates[finishingTouchActor].bodyRadius;
    task = (s16 *)(StartDrawTask((int)RunFinishingTouch) * 32 + (int)&drawTasks[0].state);
    GetTargetsCentre(finishingTouchTargets, (PointWork *)((int)task + 4));
    for (slot = 0; slot < 10; slot++) {
        *(Block8 *)((char *)finishingTouchActorPlaces + slot * 8) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 358);
        *(Block8 *)((char *)finishingTouchActorTurns + slot * 8) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 350);
        finishingTouchActorFlags[slot] = battleActorStates[slot].displayFlags;
        finishingTouchGroups[slot].liftDelay = 0xffff;
        finishingTouchGroups[slot].partCount = 0;
    }
}

/* WHAT IT DOES: Task that runs Finishing Touch from the glint on the sword to the end.
 * HOW: Frame 24: a glint on the sword. Frame 30: a flash on it. Frame 37: the whirlwind starts
 *      at the sword, with its dust. Frame 60: each target gets a task that lifts it. Actors at
 *      the very same place are one enemy in several parts, so one task lifts them all and the
 *      others only follow the first one. Frame 95: the targets show the hit and everything
 *      stands still until the second part is asked for. Frame 110: the hit is shown for the
 *      second part. The task ends at frame 120, or at once when the stop flag is set.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004BEA7B ff7 RunFinishingTouch */
void RunFinishingTouch(void)
{
    int thePartCount;
    OverlayTask *task;
    MovingEffectTask *started;
    int part;
    int other;
    int slot;
    s16 thePoint[2];
    s16 pointZ;
    SmokeEffectTask *whirlwindHeld;
    int partsHeld[10];

    if (finishingTouchFlags & 0x40000000) {
    } else if (battlePaused) {
    } else {
        task = &drawTasks[currentDrawTask];
        if (!task->frame) {
            LoadSoundEffect(386, 0);
        }
        if (task->frame == 24) {
            slot = 0x1333;
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateFinishingTouchGlint)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)&finishingTouchStartXY;
            started->stepX = 0;
            started->stepY = 300;
            started->stepC = slot / 5;
            started->valueC = started->stepC;
            started->stepD = slot / 6;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 304);
        }
        if (task->frame == 30) {
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateFinishingTouchFlash)];
            thePoint[0] = 0;
            thePoint[1] = 0;
            pointZ = 0xfdd5;
            GetPointOnBone(finishingTouchActor, -1, (EffectScratchVector *)thePoint, (PointWork *)((int)started + 4));
            started->valueC = 0x1ccc;
        }
        if (task->frame == 37) {
            whirlwindHeld = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)UpdateFinishingTouchWind)];
            thePoint[0] = 0;
            thePoint[1] = 0;
            pointZ = 0;
            GetPointOnBone(finishingTouchActor, -1, (EffectScratchVector *)thePoint, (PointWork *)&finishingTouchStartXY);
            *(Block8 *)((char *)whirlwindHeld + 4) = *(Block8 *)&finishingTouchStartXY;
            whirlwindHeld->stepX = (task->framesLeft - *(s16 *)&finishingTouchStartXY) / 10 * 2;
            whirlwindHeld->stepZ = (task->valueA - *(s16 *)&finishingTouchStartZ) / 10 * 2;
        }
        if (task->frame == 53) {
            PlayEffectSound(32, 64, 386);
        } else if (task->frame == 105 || finishingTouchFlags & 0x20000000) {
            PlayEffectSound(32, 64, 0);
        }
        if (task->frame == 37) {
            started = (MovingEffectTask *)&drawTasks[StartDrawTask((int)UpdateFinishingTouchDust)];
            finishingTouchFootXY = finishingTouchStartXY;
            finishingTouchFootZ = finishingTouchStartZ;
            finishingTouchFootRadius = 600;
        }
        if (task->frame == 60) {
            for (slot = 0; slot < 10; slot++) {
                if (finishingTouchTargets & 1 << slot) {
                    thePartCount = 0;
                    for (other = 0; other < 10; other++) {
                        if (slot == other) {
                            continue;
                        }
                        if (battleActorStates[slot].x != battleActorStates[other].x) {
                            continue;
                        }
                        if (battleActorStates[slot].z != battleActorStates[other].z) {
                            continue;
                        }
                        partsHeld[thePartCount] = other;
                        thePartCount++;
                    }
                    started = (MovingEffectTask *)&drawTasks[StartDrawTask((int)LiftFinishingTouchTarget)];
                    started->valueC = slot;
                    started->stepD = deathTargets & 1 << slot;
                    for (other = 0; other < thePartCount; other++) {
                        part = partsHeld[other];
                        if (finishingTouchGroups[part].liftDelay < 0) {
                            continue;
                        }
                        started->stepC = finishingTouchGroups[part].liftDelay;
                        break;
                    }
                    if (other >= thePartCount) {
                        started->y = -(rand() % 30 + 40);
                        started->stepX = 0;
                        started->stepY = rand() % 34 + 28;
                        if (started->y & 1) {
                            started->stepY = -started->stepY;
                        }
                        started->stepC = rand() % 7 + 1;
                        started->target = 0;
                        GetActorBonePosition(slot, battleActorStates[slot].attachPart10, (PointWork *)thePoint);
                        started->valueD = thePoint[1];
                        finishingTouchGroups[slot].liftDelay = started->stepC;
                        finishingTouchGroups[slot].partCount = thePartCount;
                        for (part = 0; part < thePartCount; part++) {
                            *(int *)((char *)finishingTouchGroups + slot * 44 + part * 4 + 4) = partsHeld[part];
                        }
                    }
                }
            }
        }
        if (task->frame == 95) {
            for (slot = 0; slot < 10; slot++) {
                if (finishingTouchTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
            finishingTouchFlags = 0x40000040;
        }
        if (task->frame == 110 && !(finishingTouchFlags & 0x20000000)) {
            for (slot = 0; slot < 10; slot++) {
                if (finishingTouchTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (task->frame >= 120 || finishingTouchFlags & 0x20000000) {
            finishingTouchFlags |= ~0x7fffff3f;
            task->state = 0xffff;
            UnloadSoundEffect(386, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the whirlwind of Finishing Touch: where it stands, how large it is, and
 *      the rocks it throws up.
 * HOW: Four steps: 17 frames of growing at the sword, 10 frames on the way to the targets, 22
 *      frames of growing to its full size, and 17 of getting smaller again. In each step the
 *      height, the width, the sway and the waist go evenly from one value to the next. The
 *      first 10 and the last 12 frames fade. On frames 32 to 54 three rocks a frame start at
 *      its edge as long as there are no more than 50 draw tasks; a second chance distance is
 *      worked out for them but not used.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004BF081 ff7 UpdateFinishingTouchWind */
void UpdateFinishingTouchWind(void)
{
    PictureEffectTask *thisRock;
    int height;
    int thisAngle;
    int swayWord;
    int thisViewMatrix[10];
    int index;
    int progressUsed;
    int waist;
    int curBrightness;
    SmokeEffectTask *task;
    int stepFrame;
    int thisRadius;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    if (!(finishingTouchWorkSet & 1)) {
        finishingTouchWorkSet |= 1;
        finishingTouchWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (!task->frame && !battlePaused) {
        PrepareFinishingTouchWind();
    }
    if (task->frame < 10) {
        curBrightness = task->frame * 128 / 10;
    } else if (task->frame >= 54) {
        curBrightness = 128 - (task->frame - 54) * 128 / 12;
    } else {
        curBrightness = 128;
    }
    if (!battlePaused) {
        stepFrame = task->frame;
        if (stepFrame < 17) {
            progressUsed = (stepFrame << 12) / 17;
            height = (progressUsed * 790 >> 12) + 10;
            thisRadius = (progressUsed * 500 >> 12) + 600;
            swayWord = (progressUsed * 200 >> 12) + 50;
            waist = 0xe00;
        } else {
            stepFrame -= 17;
            if (stepFrame < 10) {
                task->x += task->stepX;
                task->z += task->stepZ;
                task->stepX -= task->stepX >> 3;
                task->stepZ -= task->stepZ >> 3;
                progressUsed = (stepFrame << 12) / 10;
                height = (progressUsed * 0x708 >> 12) + 800;
                thisRadius = (progressUsed * 1000 >> 12) + 0x44c;
                swayWord = (progressUsed * 250 >> 12) + 250;
                waist = (progressUsed * -0x500 >> 12) + 0xe00;
            } else {
                stepFrame -= 10;
                if (stepFrame < 22) {
                    progressUsed = (stepFrame << 12) / 22;
                    height = (progressUsed * 0x1900 >> 12) + 0xa28;
                    thisRadius = (progressUsed * 0x7d0 >> 12) + 0x834;
                    swayWord = (progressUsed * 0x4b0 >> 12) + 500;
                    waist = (progressUsed * -992 >> 12) + 0x900;
                } else {
                    stepFrame -= 22;
                    if (stepFrame < 17) {
                        progressUsed = (stepFrame << 12) / 17;
                        height = (progressUsed * -0xfa0 >> 12) + 0x2328;
                        thisRadius = (progressUsed * -0x8fc >> 12) + 0x1004;
                        swayWord = (progressUsed * -800 >> 12) + 0x6a4;
                        waist = (progressUsed * 0x400 >> 12) + 0x520;
                    } else {
                        task->state = 0xffff;
                        return;
                    }
                }
            }
        }
        ShapeFinishingTouchWind(height, thisRadius, swayWord, waist);
    }
    finishingTouchWindX = task->x;
    finishingTouchWindZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, finishingTouchWindMatrix, (PsxMatrixNode *)thisViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisViewMatrix);
    UpdateGteMatrices();
    DrawFinishingTouchWind(task->frame * 128, curBrightness);
    *(Block8 *)&finishingTouchFootXY = *(Block8 *)((char *)task + 4);
    finishingTouchFootRadius = thisRadius;
    if (!battlePaused) {
        if (task->frame >= 32 && task->frame <= 54) {
            for (index = 0; index < 3; index++) {
                if (drawTaskCount > 50) {
                    break;
                }
                thisRock = (PictureEffectTask *)&drawTasks[StartDrawTask((int)UpdateFinishingTouchRock)];
                thisAngle = rand() % 0x1000;
                progressUsed = (thisRadius >> 1) + rand() % (thisRadius >> 1);
                thisRock->x = task->x + (PsxCos(thisAngle) * thisRadius >> 12);
                thisRock->y = task->y;
                thisRock->z = task->z - (PsxSin(thisAngle) * thisRadius >> 12);
                thisRock->stepY = -(rand() % 108 + 38);
                thisRock->valueC = 0;
                thisRock->valueB = 0;
                thisRock->pictureIndex = rand() % 230 + 64;
                thisRock->valueE = rand() % 180 + 48;
                thisRock->valueF = rand() % 0x580 + 608;
                thisRock->valueG = thisRock->valueF % 3;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of a rock that the whirlwind of Finishing Touch throws up.
 * HOW: The rock rises faster and faster and spins about two axes. From frame 14 it is drawn
 *      with the blended form of its model and fades; the task ends at 20.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004BF5B7 ff7 UpdateFinishingTouchRock */
void UpdateFinishingTouchRock(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    s16 turnRoom[2];
    s16 theTurnZ;
    PictureEffectTask *task;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    turnRoom[0] = task->valueB;
    turnRoom[1] = 0;
    theTurnZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turnRoom, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->valueF;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(finishingTouchRocks[task->valueG], finishingTouchDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 14) {
        request->flags |= 8;
        request->fade = 128 - (task->frame - 14) * 21;
        request->model = GetDrawingOfSet(finishingTouchFadingRocks[task->valueG], finishingTouchDrawings);
    }
    finishingTouchPacket = DrawEffectModel(request, battleOrderingTable + 112, 12, finishingTouchPacket);
    if (task->frame >= 20) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y += task->stepY;
        task->stepY += task->stepY >> 3;
        task->valueB += task->pictureIndex;
        task->valueC += task->valueE;
        task->frame++;
    }
}

/* WHAT IT DOES: Prepares the packets of the whirlwind of Finishing Touch and its first shape.
 * HOW: 15 rings of 16 faces, each twice for the two buffers. The picture is 64 columns wide and
 *      is laid round in 4 faces one way and 4 faces back, so that no edge shows. Over the
 *      height it goes from row 254 down to 0.
 * Entry: none.
 * Exit: nothing; the packets and the 16 rings are set. */
/* @implements 0x004BF7D7 ff7 PrepareFinishingTouchWind */
void PrepareFinishingTouchWind(void)
{
    FinishingTouchPacket *packet;
    int curNumber;
    u8 rightColumnNow;
    u8 uLeft;
    s16 paletteBits;
    int buffer;
    int side;
    int ringIndex;
    int spare;
    int share;
    u8 thisUpperRow;
    u8 lowerRow;

    paletteBits = 0x3ff0;
    for (ringIndex = 0; ringIndex < 15; ringIndex++) {
        curNumber = ringIndex;
        share = (curNumber << 12) / 16;
        lowerRow = 254 - (share * 254 >> 12);
        share = (curNumber + 1 << 12) / 16;
        thisUpperRow = 254 - (share * 254 >> 12);
        for (side = 0; side < 16; side++) {
            curNumber = side % 8;
            if (curNumber < 4) {
                uLeft = curNumber * 16;
                rightColumnNow = uLeft + 15;
            } else {
                curNumber = 8 - curNumber;
                uLeft = curNumber * 16 - 1;
                rightColumnNow = uLeft - 15;
            }
            for (buffer = 0; buffer < 2; buffer++) {
                packet = (FinishingTouchPacket *)((int)finishingTouchWindPackets + ringIndex * 0x500 + side * 80 + buffer * 40);
                packet->tag = 0x9000000;
                packet->colour = 0x2e808080;
                packet->u2 = uLeft;
                packet->u0 = uLeft;
                packet->u3 = rightColumnNow;
                packet->u1 = rightColumnNow;
                packet->v1 = thisUpperRow;
                packet->v0 = thisUpperRow;
                packet->v3 = lowerRow;
                packet->v2 = lowerRow;
                packet->palette = paletteBits;
                packet->texturePage = 172;
            }
        }
    }
    for (ringIndex = 0; ringIndex < 16; ringIndex++) {
        finishingTouchRings[ringIndex].x = 0;
        finishingTouchRings[ringIndex].y = ringIndex * 10 / 15;
        finishingTouchRings[ringIndex].z = 0;
        finishingTouchRings[ringIndex].radius = 600;
    }
}

/* WHAT IT DOES: Draws the whirlwind of Finishing Touch, a tube of 15 rings of 16 quads.
 * HOW: Two rows of 16 points are kept in the work memory and used in turn: each ring is made
 *      from a centre and a radius and turned 64 units back from the one before it. Quads come
 *      from one of two buffers that change each frame. One that cannot be projected is not
 *      drawn.
 * Entry: the turn of the first ring, the brightness.
 * Exit: nothing. */
/* @implements 0x004BF9EE ff7 DrawFinishingTouchWind */
void DrawFinishingTouchWind(int turn, int brightness)
{
    int rowHeld;
    PsxShadedQuad *packet;
    int colour;
    int side;
    int ring;
    int thisRadius;

    if (!(finishingTouchRingWorkSet & 1)) {
        finishingTouchRingWorkSet |= 1;
        finishingTouchRingWork = GetScratchpad(0);
    }
    colour = brightness | brightness << 8 | brightness << 16 | 0x2e000000;
    *(Block8 *)finishingTouchRingWork = *(Block8 *)finishingTouchRings;
    thisRadius = finishingTouchRings[0].radius;
    rowHeld = 0;
    for (ring = 0; ring < 16; ring++) {
        ((RingWork *)finishingTouchRingWork)->row[rowHeld][ring].x = finishingTouchRingWork->corner0X + (thisRadius * PsxSin((ring << 12) / 16 + turn) >> 12);
        ((RingWork *)finishingTouchRingWork)->row[rowHeld][ring].y = finishingTouchRingWork->corner0Y;
        ((RingWork *)finishingTouchRingWork)->row[rowHeld][ring].z = finishingTouchRingWork->corner0Z + (thisRadius * PsxCos((ring << 12) / 16 + turn) >> 12);
    }
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, finishingTouchDrawings));
    for (ring = 1; ring < 16; ring++) {
        *(Block8 *)finishingTouchRingWork = *(Block8 *)((char *)finishingTouchRings + ring * 20);
        thisRadius = finishingTouchRings[ring].radius;
        rowHeld ^= 1;
        turn -= 64;
        for (side = 0; side < 16; side++) {
            ((RingWork *)finishingTouchRingWork)->row[rowHeld][side].x = finishingTouchRingWork->corner0X + (thisRadius * PsxSin((side << 12) / 16 + turn) >> 12);
            ((RingWork *)finishingTouchRingWork)->row[rowHeld][side].y = finishingTouchRingWork->corner0Y;
            ((RingWork *)finishingTouchRingWork)->row[rowHeld][side].z = finishingTouchRingWork->corner0Z + (thisRadius * PsxCos((side << 12) / 16 + turn) >> 12);
        }
        for (side = 0; side < 16; side++) {
            packet = (PsxShadedQuad *)&((RingQuad (*)[16][2])finishingTouchWindPackets)[ring - 1][side][finishingTouchWindBuffer];
            finishingTouchRingWork->ringDepth = (int)PsxRotAverage4((QuadCorners *)&((RingWork *)finishingTouchRingWork)->row[rowHeld][side], (SmokeEffectTask *)&((RingWork *)finishingTouchRingWork)->row[rowHeld][(side + 1) % 16], (TrailEdge *)&((RingWork *)finishingTouchRingWork)->row[rowHeld ^ 1][side], (SmokeEffectTask *)&((RingWork *)finishingTouchRingWork)->row[rowHeld ^ 1][(side + 1) % 16], (int)finishingTouchRingWork + 276, (int *)((int)finishingTouchRingWork + 280));
            if (!(finishingTouchRingWork->ringFlags & 0x60000)) {
                packet->colour0 = colour;
                DrawPsxPrimitive((PsxPacket *)packet);
            }
        }
    }
    finishingTouchWindBuffer ^= 1;
}

/* WHAT IT DOES: Works out the middle and the radius of the 16 rings of the whirlwind of
 *      Finishing Touch for this frame.
 * HOW: The lowest ring sways by three angles that change by chance; each ring takes the angles
 *      the one below it had a frame ago, with a little chance added, so that the sway runs
 *      upwards. The sway gets wider with the height. The radius is full at the foot and the top
 *      and smallest half way up.
 * Entry: the height, the radius, the width of the sway, and the share of the radius that is
 *        left at the waist, 0x1000 being all.
 * Exit: nothing; the rings are set. */
/* @implements 0x004BFDAC ff7 ShapeFinishingTouchWind */
void ShapeFinishingTouchWind(int height, int radius, int sway, int waist)
{
    int share;
    int repeat;
    int ring;
    int squeeze;

    if (!(finishingTouchSwayWorkSet & 1)) {
        finishingTouchSwayWorkSet |= 1;
        finishingTouchSwayWork = (PointWork *)GetScratchpad(0);
    }
    for (ring = 15; ring >= 0; ring--) {
        share = (ring << 12) / 15;
        if (ring > 0) {
            finishingTouchRings[ring].swayAngleX = finishingTouchRings[ring - 1].swayAngleX + rand() % 32 + (-16);
            finishingTouchRings[ring].swayAngleY = finishingTouchRings[ring - 1].swayAngleY + rand() % 32 + (-16);
            finishingTouchRings[ring].swayAngleZ = finishingTouchRings[ring - 1].swayAngleZ + rand() % 32 + (-16);
        } else {
            finishingTouchRings[ring].swayAngleX = finishingTouchSwayX;
            finishingTouchRings[ring].swayAngleY = finishingTouchSwayY;
            finishingTouchRings[ring].swayAngleZ = finishingTouchSwayZ;
            finishingTouchSwayPhaseX += rand() % 256 - 128;
            finishingTouchSwayPhaseY += rand() % 256 - 128;
            finishingTouchSwayPhaseZ += rand() % 256 - 128;
            finishingTouchSwayX += PsxSin(finishingTouchSwayPhaseX) * 512 >> 12;
            finishingTouchSwayY += PsxSin(finishingTouchSwayPhaseY) * 512 >> 12;
            finishingTouchSwayZ += PsxSin(finishingTouchSwayPhaseZ) * 512 >> 12;
        }
        finishingTouchSwayWork->x = PsxSin(finishingTouchRings[ring].swayAngleX) * 512 >> 12;
        finishingTouchSwayWork->y = PsxSin(finishingTouchRings[ring].swayAngleY) * 512 >> 12;
        finishingTouchSwayWork->z = PsxSin(finishingTouchRings[ring].swayAngleZ) * 512 >> 12;
        PsxRotMatrixYXZ((EffectScratchVector *)finishingTouchSwayWork, (PsxMatrix *)((int)finishingTouchSwayWork + 24));
        finishingTouchSwayWork->x = sway * ((share * 0xe00 >> 12) + 512) >> 12;
        finishingTouchSwayWork->y = 0;
        finishingTouchSwayWork->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)finishingTouchSwayWork + 24), (EffectScratchVector *)finishingTouchSwayWork, finishingTouchSwayWork);
        finishingTouchRings[ring].x = finishingTouchSwayWork->x;
        finishingTouchRings[ring].y = -(height * share >> 12) + (finishingTouchSwayWork->y >> 4);
        finishingTouchRings[ring].z = finishingTouchSwayWork->z;
        squeeze = PsxSin(share * 0x800 >> 12);
        for (repeat = 0; repeat < 1; repeat++) {
            squeeze = PsxSin(squeeze / 4);
        }
        finishingTouchRings[ring].radius = radius * (0x1000 - ((0x1000 - waist) * squeeze >> 12)) >> 12;
    }
}

/* WHAT IT DOES: Gives the place in the battle of a point that is fixed to a bone or to the
 *      weapon of an actor.
 * HOW: The matrix of the bone has the camera in it, so the camera's move and turn are taken out
 *      first; then the point is turned and moved with the bone.
 * Entry: the actor, the bone, -1 being the weapon, and the point seen from the bone.
 * Exit: nothing; the place is written to the last argument. */
/* @implements 0x004C018F ff7 GetPointOnBone */
void GetPointOnBone(int actor, int bone, EffectScratchVector *offset, PointWork *result)
{
    int boneTurn[8];
    s16 thisBonePlace[2];
    s16 ownBonePlaceZ;
    int cameraInverse[8];
    int thisBoneMatrix[4];
    int boneShift[2];
    int boneDepth[2];

    GetActorBoneMatrix(actor, bone, (PsxTurnMatrix *)thisBoneMatrix);
    thisBonePlace[0] = *(int *)((char *)boneShift + 2) - battleCameraTransX;
    thisBonePlace[1] = *(int *)((char *)boneShift + 6) - battleCameraTransY;
    ownBonePlaceZ = *(int *)((char *)boneDepth + 2) - battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)cameraInverse);
    PsxApplyMatrixSV((PsxMatrix *)cameraInverse, (EffectScratchVector *)thisBonePlace, (PointWork *)thisBonePlace);
    PsxMulMatrix0((PsxMatrix *)cameraInverse, (PsxMatrix *)thisBoneMatrix, (PsxTurnMatrix *)boneTurn);
    PsxApplyMatrixSV((PsxMatrix *)boneTurn, offset, result);
    result->x += thisBonePlace[0];
    result->y += thisBonePlace[1];
    result->z += ownBonePlaceZ;
}

/* WHAT IT DOES: Task of the dust round the foot of the whirlwind of Finishing Touch.
 * HOW: There are 140 places for puffs. For 65 frames nine new puffs a frame start on a circle
 *      as wide as the whirlwind and drift outwards ever more slowly; each lives 8 frames and
 *      shows every second picture. The task ends at frame 75.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C0255 ff7 UpdateFinishingTouchDust */
void UpdateFinishingTouchDust(void)
{
    OverlayTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int slot;
    int unused;
    int indexKept;

    task = &drawTasks[currentDrawTask];
    finishingTouchDustSprite = GetSecondOfSet(1, finishingTouchDrawings);
    finishingTouchDustTexture = GetSpriteOfSet(1, finishingTouchDrawings);
    for (indexKept = 0; indexKept < 140; indexKept++) {
        if (finishingTouchDustPuffs[indexKept].used) {
            finishingTouchDustFrame = finishingTouchDustPuffs[indexKept].age * 2;
            PlaceScaledBillboard((EffectScratchVector *)(indexKept * 24 + (int)&finishingTouchDustPuffs[0].x), finishingTouchDustPuffs[indexKept].size, -(finishingTouchDustPuffs[indexKept].size >> 3));
            finishingTouchPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&finishingTouchDustSprite, battleOrderingTable + 112, 12, finishingTouchPacket);
            if (!battlePaused) {
                finishingTouchDustPuffs[indexKept].x += finishingTouchDustPuffs[indexKept].speedX;
                finishingTouchDustPuffs[indexKept].z += finishingTouchDustPuffs[indexKept].speedZ;
                finishingTouchDustPuffs[indexKept].speedX -= finishingTouchDustPuffs[indexKept].speedX >> 3;
                finishingTouchDustPuffs[indexKept].speedZ -= finishingTouchDustPuffs[indexKept].speedZ >> 3;
                if (finishingTouchDustPuffs[indexKept].age >= 7) {
                    finishingTouchDustPuffs[indexKept].used = 0;
                }
                finishingTouchDustPuffs[indexKept].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 75) {
            task->state = 0xffff;
        }
        if (task->frame < 65) {
            baseSize = (finishingTouchFootRadius / 3 << 12) / 256;
            for (indexKept = 0; indexKept < 9; indexKept++) {
                for (slot = 0; slot < 140 && finishingTouchDustPuffs[slot].used; slot++) {
                }
                if (slot >= 140) {
                    break;
                }
                finishingTouchDustPuffs[slot].used = 1;
                finishingTouchDustPuffs[slot].age = 0;
                curAngle = rand() % 0x1000;
                oneDistance = finishingTouchFootRadius + rand() % (finishingTouchFootRadius >> 2);
                finishingTouchDustPuffs[slot].x = *(s16 *)&finishingTouchFootXY + (PsxCos(curAngle) * oneDistance >> 12);
                finishingTouchDustPuffs[slot].y = 0;
                finishingTouchDustPuffs[slot].z = *(s16 *)&finishingTouchFootZ - (PsxSin(curAngle) * oneDistance >> 12);
                oneDistance = rand() % 50 + task->frame * 8 + 60;
                finishingTouchDustPuffs[slot].speedX = PsxCos(curAngle) * oneDistance >> 12;
                finishingTouchDustPuffs[slot].speedZ = -(PsxSin(curAngle) * oneDistance >> 12);
                curAngle = rand() % 0xa00 + task->frame * 8 + 0x800;
                finishingTouchDustPuffs[slot].size = baseSize * curAngle >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that throws one target of Finishing Touch up into the air, and lets it
 *      fall again unless it is killed.
 * HOW: After its delay the target loses its shadow and its cursor. Until frame 35 it goes up
 *      faster and faster and spins, no higher than 10000. From then on, if it is not killed, it
 *      is turned upside down and falls to the ground in 10 frames. The other parts of the enemy
 *      are put at the same place with the same turn. On frame 45 place, turn and display flags
 *      are put back, and dust starts where it lands. While the attack waits for its second part
 *      nothing moves; the stop flag ends the task.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C0648 ff7 LiftFinishingTouchTarget */
void LiftFinishingTouchTarget(void)
{
    PictureEffectTask *task;
    MovingEffectTask *started;
    int part;
    int theIndex;
    int slot;

    if (battlePaused) {
        return;
    }
    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    slot = task->valueB;
    if (task->valueF < task->pictureIndex) {
        task->valueF++;
        if (task->valueF == task->pictureIndex && finishingTouchGroups[slot].liftDelay > 0) {
            battleActorStates[slot].displayFlags |= 0x11;
            for (theIndex = 0; theIndex < finishingTouchGroups[slot].partCount; theIndex++) {
                part = *(int *)((char *)finishingTouchGroups + slot * 44 + theIndex * 4 + 4);
                battleActorStates[part].displayFlags |= 0x11;
            }
        }
    } else if (finishingTouchFlags & 0x20000000) {
        task->state = 0xffff;
    } else {
        if (finishingTouchFlags & 0x40000000) {
            return;
        }
        if (finishingTouchGroups[slot].liftDelay > 0) {
            if (task->frame < 35 && battleActorStates[slot].y > -0x2710) {
                battleActorStates[slot].y += task->y;
                task->y += task->y / 6;
                battleActorStates[slot].turnY += task->stepX;
                task->stepX += task->stepY;
                task->stepY += task->stepY >> 4;
            } else if (task->frame >= 35 && !task->valueE) {
                if (task->frame == 35) {
                    task->y = battleActorStates[slot].y;
                    task->valueA = task->y / 10;
                }
                task->y -= task->valueA;
                battleActorStates[slot].y = task->y + task->valueC;
                battleActorStates[slot].turnZ = 0x800;
                battleActorStates[slot].turnY += task->stepX;
                task->stepX += task->stepY;
                task->stepY -= task->stepY >> 3;
            }
            for (theIndex = 0; theIndex < finishingTouchGroups[slot].partCount; theIndex++) {
                part = *(int *)((char *)finishingTouchGroups + slot * 44 + theIndex * 4 + 4);
                *(Block8 *)((char *)battleActorStates + part * 6892 + 358) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 358);
                *(Block8 *)((char *)battleActorStates + part * 6892 + 350) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 350);
            }
        }
        if (task->frame >= 45) {
            if (!task->valueE && finishingTouchGroups[slot].liftDelay > 0) {
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateFinishingTouchLanding)];
                *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)finishingTouchActorPlaces + slot * 8);
                started->y = 0;
                started->stepX = 90;
                started->stepY = 70;
                started->valueC = battleActorStates[slot].bodyRadius / 3 * 2;
                started->stepC = started->valueC >> 3;
                started->valueD = 2;
                started->stepD = 10;
                started->stepZ = started->valueC + 224;
                if (started->stepZ > 0x4f2) {
                    started->stepZ = 0x4f2;
                }
                started->target = slot;
                for (theIndex = 0; theIndex < 48; theIndex++) {
                    *(s16 *)((char *)finishingTouchLandingPuffs + slot * 1152 + theIndex * 24) = 0;
                }
                battleActorStates[slot].y = finishingTouchActorYs[slot].y;
                *(Block8 *)((char *)battleActorStates + slot * 6892 + 350) = *(Block8 *)((char *)finishingTouchActorTurns + slot * 8);
                if (!(finishingTouchActorFlags[slot] & 0x10)) {
                    battleActorStates[slot].displayFlags &= 0xef;
                }
                if (!(finishingTouchActorFlags[slot] & 1)) {
                    battleActorStates[slot].displayFlags &= 0xfe;
                }
                for (theIndex = 0; theIndex < finishingTouchGroups[slot].partCount; theIndex++) {
                    part = *(int *)((char *)finishingTouchGroups + slot * 44 + theIndex * 4 + 4);
                    battleActorStates[part].y = finishingTouchActorYs[part].y;
                    *(Block8 *)((char *)battleActorStates + part * 6892 + 350) = *(Block8 *)((char *)finishingTouchActorTurns + part * 8);
                    if (!(finishingTouchActorFlags[part] & 0x10)) {
                        battleActorStates[part].displayFlags &= 0xef;
                    }
                    if (!(finishingTouchActorFlags[part] & 1)) {
                        battleActorStates[part].displayFlags &= 0xfe;
                    }
                }
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)started + 4)), 166);
            }
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the dust where a target of Finishing Touch comes down.
 * HOW: There are 48 places for puffs for each actor. On the first 2 frames ten puffs start
 *      round the target and drift outwards ever more slowly; each shows 16 pictures. The task
 *      ends at frame 20.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C0CD3 ff7 UpdateFinishingTouchLanding */
void UpdateFinishingTouchLanding(void)
{
    MovingEffectTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int ownFreePlace;
    int spare;
    FinishingTouchLandingPuff *puffs;
    int thisIndex;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    puffs = (FinishingTouchLandingPuff *)(task->target * 0x480 + (int)&finishingTouchLandingPuffs[0].used);
    finishingTouchLandingSprite = GetSecondOfSet(1, finishingTouchDrawings);
    finishingTouchLandingTexture = GetSpriteOfSet(1, finishingTouchDrawings);
    for (thisIndex = 0; thisIndex < 48; thisIndex++) {
        if (puffs[thisIndex].used) {
            finishingTouchLandingFrame = puffs[thisIndex].age;
            PlaceScaledBillboard((EffectScratchVector *)((int)puffs + thisIndex * 24 + 4), puffs[thisIndex].size, -(puffs[thisIndex].size >> 3));
            finishingTouchPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&finishingTouchLandingSprite, battleOrderingTable + 112, 12, finishingTouchPacket);
            if (!battlePaused) {
                puffs[thisIndex].x += puffs[thisIndex].speedX;
                puffs[thisIndex].z += puffs[thisIndex].speedZ;
                puffs[thisIndex].speedX -= puffs[thisIndex].speedX >> 3;
                puffs[thisIndex].speedZ -= puffs[thisIndex].speedZ >> 3;
                if (puffs[thisIndex].age >= 15) {
                    puffs[thisIndex].used = 0;
                }
                puffs[thisIndex].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
        if (task->frame < task->valueD) {
            baseSize = (task->stepZ << 12) / 256;
            for (thisIndex = 0; thisIndex < task->stepD; thisIndex++) {
                for (ownFreePlace = 0; ownFreePlace < 48 && puffs[ownFreePlace].used; ownFreePlace++) {
                }
                if (ownFreePlace >= 48) {
                    break;
                }
                puffs[ownFreePlace].used = 1;
                puffs[ownFreePlace].age = 0;
                curAngle = rand() % 0x1000;
                oneDistance = task->valueC + rand() % task->stepC;
                puffs[ownFreePlace].x = task->x + (PsxCos(curAngle) * oneDistance >> 12);
                puffs[ownFreePlace].y = task->y;
                puffs[ownFreePlace].z = task->z - (PsxSin(curAngle) * oneDistance >> 12);
                oneDistance = task->stepX + rand() % task->stepY + (task->valueC >> 4);
                puffs[ownFreePlace].speedX = PsxCos(curAngle) * oneDistance >> 12;
                puffs[ownFreePlace].speedZ = -(PsxSin(curAngle) * oneDistance >> 12);
                curAngle = rand() % 0xb00 + 0x600;
                puffs[ownFreePlace].size = baseSize * curAngle >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the short flash on the sword of Finishing Touch.
 * HOW: Four frames, each with its own size from a table. The model faces the camera and stands
 *      a little nearer to it.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C10F5 ff7 UpdateFinishingTouchFlash */
void UpdateFinishingTouchFlash(void)
{
    int matrix[8];
    ShownEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)matrix);
    scaleZ = task->valueC * finishingTouchFlashSizes[task->frame] >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PlaceBillboard((EffectScratchVector *)((int)task + 4), -(task->valueC >> 3), (PsxMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, finishingTouchDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    finishingTouchPacket = DrawEffectModel(request, battleOrderingTable + 112, 12, finishingTouchPacket);
    if (task->frame >= 3) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the glint that turns on the sword of Finishing Touch.
 * HOW: The model faces the camera, stays on a point of the weapon and turns by 300 a frame. It
 *      grows for 5 frames and shrinks from frame 6; the task ends at 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C124C ff7 UpdateFinishingTouchGlint */
void UpdateFinishingTouchGlint(void)
{
    int matrix[8];
    MovingEffectTask *glint;
    s16 turnRoom[2];
    s16 spin;
    s16 offset[2];
    s16 weaponPointZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    glint = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turnRoom[0] = 0;
    turnRoom[1] = 0;
    spin = glint->stepX;
    PsxRotMatrix((EffectScratchVector *)turnRoom, (PsxTurnMatrix *)matrix);
    scaleZ = glint->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    offset[0] = 0;
    offset[1] = 0;
    weaponPointZ = 0xfdd5;
    GetPointOnBone(finishingTouchActor, -1, (EffectScratchVector *)offset, (PointWork *)((int)glint + 4));
    PlaceBillboard((EffectScratchVector *)((int)glint + 4), -(glint->valueC >> 3), (PsxMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, finishingTouchDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    finishingTouchPacket = DrawEffectModel(request, battleOrderingTable + 112, 12, finishingTouchPacket);
    if (glint->frame >= 12) {
        glint->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        glint->stepX += glint->stepY;
        if (glint->frame < 5) {
            glint->valueC += glint->stepC;
        }
        if (glint->frame >= 6) {
            glint->valueC -= glint->stepD;
        }
        glint->frame++;
    }
}

/* WHAT IT DOES: Task that keeps the battle waiting until a part of Finishing Touch is over.
 * HOW: Does nothing until the flag it was given is set, and ends 6 frames later.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C141B ff7 WaitForFinishingTouch */
void WaitForFinishingTouch(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (finishingTouchFlags & task->target) {
        task->frame++;
        if (task->frame > 5) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draw task that gives Finishing Touch its packet memory for the frame.
 * HOW: The second frame buffer uses the memory 0xE000 further on. When the attack is over,
 *      which is the sign bit of the flags, it ends its own task.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x004C146D ff7 ChooseFinishingTouchPackets */
void ChooseFinishingTouchPackets(void)
{
    finishingTouchPacket = !drawBufferIndex ? finishingTouchPacketMemory : (PsxTexturedPacket *)((int)finishingTouchPacketMemory + 0xe000);
    if (finishingTouchFlags < 0) {
        *finishingTouchPacketTask = -1;
    }
}

/* WHAT IT DOES: Lets Finishing Touch go on with its second part.
 * HOW: Starts a task that waits for flag 0x80 and clears the flag that holds everything still.
 *      If the only target left is the attacker, the stop flag is set and the attack ends at
 *      once.
 * Entry: the mask of the targets that are left and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004C14B4 ff7 ResumeFinishingTouch */
void ResumeFinishingTouch(int targetMask, int actor)
{
    EffectTask *waiter;

    waiter = &effectTasks[StartEffectTask((int)WaitForFinishingTouch)];
    waiter->target = 128;
    finishingTouchFlags &= ~0x40000000;
    if (targetMask == (1 << actor)) {
        finishingTouchFlags |= 0x20000000;
    }
    finishingTouchTargets = targetMask;
    finishingTouchActor = actor;
}
