#include "game.h"

/* A colour with its code byte. The effects copy it as one record. */
#pragma pack(push, 1)
struct ColorCode {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
};
#pragma pack(pop)

/* WHAT IT DOES: Loads the models of the spell Ice3.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two models of the folder magic/brizag with keep kind 0: a shard and the block of
 *      ice.
 * Entry: nothing.
 * Exit: the set of Ice3 is loaded. */
/* @implements 0x0057B5A0 ff7 LoadIce3Effect */
void LoadIce3Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ice3Set) {
        myDrawingCount = 2;
        drawings = ice3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/brizag", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ice3Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Ice3.
 * HOW: Loads the models if needed, then starts the tasks.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x0057B630 ff7 StartIce3Effect */
void StartIce3Effect(int targets, int caster)
{
    LoadIce3Effect();
    StartIce3Tasks(targets, caster);
}

/* WHAT IT DOES: Starts the tasks of Ice3 and notes the targets.
 * HOW: One task changes the packet buffer of the effects each frame, another sets the effect
 *      up. The caster is not used.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x0057B64A ff7 StartIce3Tasks */
void StartIce3Tasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpIce3);
    ice3Targets = targets;
}

/* WHAT IT DOES: Task that sets up Ice3 in one frame, in one way for a single target and in
 *      another for several.
 * HOW: Counts the targets. One target gets the shards at once, with a size of its radius and
 *      256 more, 1644 at most, and the pieces of the block are made ready to melt upwards.
 *      Several targets get the ribbons first, over their middle, and the pieces are made ready
 *      to burst. Each way has its own sound. The three words handed on are the mesh of the
 *      block, 10 frames as the delay of a face at the middle height, and 12 as the smallest
 *      rise.
 * Entry: the task slot that is running.
 * Exit: nothing; the task ends itself. */
/* @implements 0x0057B682 ff7 SetUpIce3 */
void SetUpIce3(void)
{
    ShownEffectTask *nextTask;
    int onlyTarget;
    int targetCount;
    EffectScratchWork *pieceSetup;
    int ownSlot;

    ownSlot = 0;
    for (targetCount = 0; ownSlot < 10; ownSlot++) {
        if (ice3Targets & 1 << ownSlot) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = ownSlot;
            }
        }
    }
    nextTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    nextTask->state = 0xffff;
    pieceSetup = (EffectScratchWork *)GetScratchpad(0);
    pieceSetup->x = (int)ice3BlockMesh;
    pieceSetup->secondY = 10;
    pieceSetup->secondZ = 12;
    if (targetCount == 1) {
        nextTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Shards)];
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].centerPart, (PointWork *)((int)nextTask + 4));
        nextTask->stepZ = battleActorStates[onlyTarget].bodyRadius + 256;
        if (nextTask->stepZ > 0x66c) {
            nextTask->stepZ = 0x66c;
        }
        nextTask->stepD = 0;
        nextTask->valueD = 0;
        SetUpIce3Melt(pieceSetup);
        PlayEffectSound(32, GetTargetsSoundPan(ice3Targets), 121);
    } else {
        nextTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Ribbons)];
        GetTargetsCentre(ice3Targets, (PointWork *)((int)nextTask + 4));
        nextTask->y = 0xfb00;
        nextTask->stepZ = 0x700;
        *(Block8 *)&ice3CentreX = *(Block8 *)((char *)nextTask + 4);
        SetUpIce3Burst(pieceSetup);
        PlayEffectSound(41, GetTargetsSoundPan(ice3Targets), 163);
    }
}

/* WHAT IT DOES: Makes the pieces of the ice block ready to rise one after the other.
 * HOW: Finds the list of faces behind the points of the mesh, sets the number of the next piece
 *      to 0 and goes through the faces.
 * Entry: the work area with the mesh.
 * Exit: nothing; the records of the pieces are filled. */
/* @implements 0x0057B85C ff7 SetUpIce3Melt */
void SetUpIce3Melt(EffectScratchWork *work)
{
    int points;
    Ice3MeltFace *faces;

    points = work->x + 4;
    faces = (Ice3MeltFace *)(points + *(int *)work->x);
    work->thirdY = 0;
    faces++;
    faces = SetUpIce3MeltPieces(work, points, (int *)faces);
}

/* WHAT IT DOES: Fills one record for each face of the ice block: its middle, when it comes
 *      loose and how it turns and rises.
 * HOW: The delay is the square of the distance below a point 2200 units over the middle, so
 *      that the pieces come loose from the top down; a face at the middle height waits 10
 *      frames. The turns about x and z have up to 84 steps a frame either way. The step upwards
 *      grows with the delay and has four sizes by chance.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces. */
/* @implements 0x0057B8A8 ff7 SetUpIce3MeltPieces */
Ice3MeltFace *SetUpIce3MeltPieces(EffectScratchWork *work, int points, int *faces)
{
    int myFaceCount;
    DrawingList *curSmallestRise;
    int delayDivisor;
    int randomBits;
    int thisPiece;
    int i;
    PsxShortVector *curCornerPoint;
    int sumZ;
    int sumY;
    int sumX;
    Ice3MeltFace *corners;

    myFaceCount = *faces;
    thisPiece = work->thirdY;
    curSmallestRise = (DrawingList *)work->secondZ;
    corners = (Ice3MeltFace *)((int)faces + 4);
    delayDivisor = 0x49da40 / work->secondY;
    for (i = 0; i < myFaceCount; i++) {
        curCornerPoint = (PsxShortVector *)(points + corners->cornerA);
        sumX = curCornerPoint->x;
        sumY = curCornerPoint->y;
        sumZ = curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + corners->cornerB);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + corners->cornerC);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        ice3Pieces[thisPiece].x = sumX;
        ice3Pieces[thisPiece].y = sumY;
        ice3Pieces[thisPiece].z = sumZ;
        sumY += 0x898;
        sumY = sumY * sumY / delayDivisor;
        ice3Pieces[thisPiece].startFrame = sumY;
        ice3Pieces[thisPiece].looseFrames = 0;
        ice3Pieces[thisPiece].motionZ = 0;
        ice3Pieces[thisPiece].motionY = 0;
        ice3Pieces[thisPiece].motionX = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            ice3Pieces[thisPiece].motionStepX = (randomBits & 7) * 12;
        } else {
            ice3Pieces[thisPiece].motionStepX = -((randomBits & 7) * 12);
        }
        ice3Pieces[thisPiece].motionStepY = 0;
        if (randomBits & 0x204080) {
            ice3Pieces[thisPiece].motionStepZ = (randomBits >> 3 & 7) * 12;
        } else {
            ice3Pieces[thisPiece].motionStepZ = -((randomBits >> 3 & 7) * 12);
        }
        ice3Pieces[thisPiece].riseStep = -((sumY + (int)curSmallestRise) * ((randomBits & 3) + 2));
        thisPiece++;
        *(int *)&corners += 20;
    }
    work->thirdY = thisPiece;
    return corners;
}

/* WHAT IT DOES: Makes the pieces of the ice block ready to fly apart all at once.
 * HOW: Finds the list of faces behind the points of the mesh, sets the number of the next piece
 *      to 0 and goes through the faces.
 * Entry: the work area with the mesh.
 * Exit: nothing; the records of the pieces are filled. */
/* @implements 0x0057BB46 ff7 SetUpIce3Burst */
void SetUpIce3Burst(EffectScratchWork *work)
{
    int points;
    Ice3BurstFace *faces;

    points = work->x + 4;
    faces = (Ice3BurstFace *)(points + *(int *)work->x);
    work->thirdY = 0;
    faces++;
    faces = SetUpIce3BurstPieces(work, points, (int *)faces);
}

/* WHAT IT DOES: Fills one record for each face of the ice block: how fast it flies off and how
 *      much it slows down.
 * HOW: The direction is the one the face looks in, worked out from two of its edges. It is
 *      turned round for the first 128 faces. The speed is 280 to 399 a frame, the slowing 9 to
 *      20 a frame, both along that direction. The edges stand 4 bytes earlier in the work area
 *      than their names say.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces. */
/* @implements 0x0057BB92 ff7 SetUpIce3BurstPieces */
Ice3BurstFace *SetUpIce3BurstPieces(EffectScratchWork *work, int points, int *faces)
{
    int theFaceCount;
    int length;
    PsxShortVector *cornerC;
    int piece;
    PsxShortVector *ownCornerB;
    int faceWord;
    PsxShortVector *cornerA;
    Ice3BurstFace *faceWordsNow;

    theFaceCount = *faces;
    piece = work->thirdY;
    faceWordsNow = (Ice3BurstFace *)((int)faces + 4);
    for (faceWord = 0; faceWord < theFaceCount; faceWord++) {
        cornerA = (PsxShortVector *)(points + faceWordsNow->cornerA);
        ownCornerB = (PsxShortVector *)(points + faceWordsNow->cornerB);
        cornerC = (PsxShortVector *)(points + faceWordsNow->cornerC);
        work->scaleZ = ownCornerB->x - cornerC->x;
        work->edgeAX = ownCornerB->y - cornerC->y;
        work->edgeAY = ownCornerB->z - cornerC->z;
        work->edgeAPad = cornerA->x - ownCornerB->x;
        work->edgeBX = cornerA->y - ownCornerB->y;
        work->edgeBY = cornerA->z - ownCornerB->z;
        PsxOuterProduct12((ScaleWork *)((int)work + 120), (ScaleWork *)((int)work + 136), (EffectScratchWork *)((int)work + 152));
        PsxVectorNormal((EffectScratchWork *)((int)work + 152), (EffectScratchWork *)((int)work + 152));
        ice3Pieces[piece].z = 0;
        ice3Pieces[piece].y = 0;
        ice3Pieces[piece].x = 0;
        if (faceWord < 128) {
            work->edgeBPad = -work->edgeBPad;
            work->normalX = -work->normalX;
            work->normalY = -work->normalY;
        }
        length = rand() % 120 + 280;
        ice3Pieces[piece].motionX = work->edgeBPad * length >> 12;
        ice3Pieces[piece].motionY = work->normalX * length >> 12;
        ice3Pieces[piece].motionZ = work->normalY * length >> 12;
        length = rand() % 12 + 9;
        ice3Pieces[piece].motionStepX = work->edgeBPad * length >> 12;
        ice3Pieces[piece].motionStepY = work->normalX * length >> 12;
        ice3Pieces[piece].motionStepZ = work->normalY * length >> 12;
        piece++;
        *(int *)&faceWordsNow += 20;
    }
    work->thirdY = piece;
    return faceWordsNow;
}

/* WHAT IT DOES: Task that lets six groups of six shards fly in on the target, then flashes the
 *      screen and starts the block of ice.
 * HOW: The groups start on frames 1, 2, 3, 7, 9 and 10; tables give their angles and the length
 *      of the flight. Each shard starts 4000 to 5999 units out. The first three groups fade after
 *      they arrive, the others stay until frame 24. On frame 24 the screen turns white in one
 *      frame, from frame 26 the white goes again, and the block starts: one that bursts for
 *      several targets, one that melts for a single one. For a single target the stage gets half
 *      dark in the first 10 frames. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057BE3D ff7 RunIce3Shards */
void RunIce3Shards(void)
{
    int theShardScale;
    ShownEffectTask *task;
    MovingEffectTask *part;
    int group;
    int theI;
    int size;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        group = task->stepD;
        if (task->frame == ice3GroupStartFrames[group] && group < 6) {
            size = task->stepZ;
            if (size > 1000) {
                size = 1000;
            }
            theShardScale = (size << 12) / 0x4e2;
            for (theI = 0; theI < 6; theI++) {
                if (group < 3) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Shard)];
                    part->valueC = rand() % 0x7d0 + 0xfa0;
                    part->valueD = ice3GroupFlightFrames[group] + (part->valueC & 3);
                    part->stepC = part->valueC / part->valueD;
                } else {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3StuckShard)];
                    part->valueC = rand() % 0x7d0 + 0xfa0;
                    part->stepC = part->valueC / (ice3GroupFlightFrames[group] + (part->valueC & 3));
                    part->valueD = 24 - ice3GroupStartFrames[group];
                }
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->stepX = ice3ShardTurnsX[theI] + ice3GroupTurnsX[group];
                part->stepY = ice3ShardTurnsY[theI] + ice3GroupTurnsY[group];
                part->stepZ = theShardScale;
            }
            group++;
            task->stepD = group;
        }
        if (task->frame == 24) {
            FadeScreenToWhite(1);
        } else if (task->frame == 26) {
            FadeScreenFromWhite(4);
            if (task->valueD) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Burst)];
            } else {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Melt)];
            }
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepZ = (task->stepZ << 12) / 1000;
            task->state = 0xffff;
        }
        if (!task->valueD) {
            if (task->frame < 10) {
                stageColourBlue = 0;
                stageColourGreen = stageColourBlue;
                stageColourRed = stageColourGreen;
                stageFadeLevel = task->frame * 204;
            } else {
                stageFadeLevel = 0x800;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that shows the block of ice around a single target and lets it break up
 *      from the top down.
 * HOW: For 11 frames the whole model is drawn, which gets solid in the first 8. After that the
 *      pieces are drawn one by one from the shared work area. The target is hit on frame 15.
 *      From frame 23 the stage gets light again; the task ends on frame 33.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057C14D ff7 RunIce3Melt */
void RunIce3Melt(void)
{
    s16 ownTurn[2];
    s16 angleZHeld;
    ShownEffectTask *block;
    PieceDrawWork *pieces;
    int actor;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    s16 thisFadeLevel;

    block = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetFarColour(0, 0, 0);
    if (block->frame < 11) {
        ownTurn[0] = 0;
        ownTurn[1] = 0;
        angleZHeld = 0;
        PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)matrix);
        *(int *)((char *)placeXY + 2) = block->x;
        *(int *)((char *)placeXY + 6) = block->y;
        *(int *)((char *)placeZ + 2) = block->z;
        scaleZ = block->stepZ;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        if (block->frame < 8) {
            thisFadeLevel = 0x1000 - block->frame * 512;
            if (thisFadeLevel < 0) {
                thisFadeLevel = 0;
            }
        } else {
            thisFadeLevel = 0;
        }
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(1, ice3Set);
        request->flags = 136;
        request->textureScroll = 0;
        request->fade = thisFadeLevel;
        request->texturePage = 32;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        pieces = (PieceDrawWork *)GetScratchpad(0);
        pieces->model = (DrawingList *)ice3BlockMesh;
        pieces->orderingTable = battleOrderingTable + 112;
        pieces->depthShift = 12;
        pieces->packet = (PsxFacePacket *)GetPrimitiveBuffer();
        pieces->fadeStart = 3;
        *(Block30 *)((char *)pieces + 44) = *(Block30 *)battleCameraMatrix;
        pieces->scaleB = block->stepZ;
        pieces->scaleA = pieces->scaleB;
        pieces->offsetD = pieces->scaleA;
        *(Block8 *)((char *)pieces + 168) = *(Block8 *)((char *)block + 4);
        effectPacketPointer = DrawIce3MeltBlock(pieces, block->frame - 5);
    }
    if (block->frame >= 23) {
        thisFadeLevel = 0x800 - (block->frame - 23) * 204;
        if (thisFadeLevel < 0) {
            thisFadeLevel = 0;
        }
    } else {
        thisFadeLevel = 0x800;
    }
    if (block->frame >= 33) {
        thisFadeLevel = 0;
        block->state = 0xffff;
    }
    stageFadeLevel = thisFadeLevel;
    if (battlePaused) {
    } else {
        if (block->frame == 15) {
            for (actor = 0; actor < 10; actor++) {
                if (ice3Targets & 1 << actor) {
                    ShowTargetHit(actor);
                }
            }
        }
        block->frame++;
    }
}

/* WHAT IT DOES: Draws the ice block that breaks up from the top down.
 * HOW: Finds the list of faces behind the points of the mesh, takes the texture page from the
 *      word before it, and draws the pieces.
 * Entry: the work area and the frame.
 * Exit: the next free packet. */
/* @implements 0x0057C44E ff7 DrawIce3MeltBlock */
PsxTexturedPacket *DrawIce3MeltBlock(PieceDrawWork *work, int frame)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    faces += 2;
    faces = DrawIce3MeltPieces(work, points, faces, frame);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the pieces of the ice block that rise and turn.
 * HOW: Takes the corners of each face from its middle and builds a matrix for each piece from
 *      its turn, the scale and its place. A piece whose delay is over turns about x and z and
 *      rises faster and faster. It begins to fade 3 frames after it came loose and is gone
 *      after 10. The packet is built again and again in the same place. Nothing moves while the
 *      battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and the frame.
 * Exit: the place behind the faces; the number of the next piece and the packet are kept in the
 *        work area. */
/* @implements 0x0057C4B4 ff7 DrawIce3MeltPieces */
int *DrawIce3MeltPieces(PieceDrawWork *work, int points, int *faces, int frame)
{
    int myFaceCount;
    int oneFade;
    int unusedHeld;
    int pieceNumber;
    int index;
    int theScale;
    PsxPacket *triangle;
    int solidFrames;
    PsxShortVector *faceWords;
    int shift;
    int unused;

    myFaceCount = *faces;
    pieceNumber = work->pieceIndex;
    shift = 14 - work->depthShift;
    theScale = work->offsetD;
    solidFrames = work->fadeStart;
    faceWords = (PsxShortVector *)((int)faces + 4);
    triangle = (PsxPacket *)work->packet;
    for (index = 0; index < myFaceCount; index++, pieceNumber++, *(int *)&faceWords += 20) {
        if (ice3Pieces[pieceNumber].looseFrames >= solidFrames + 7) {
            continue;
        }
        *(Block8 *)((char *)work + 208) = *(Block8 *)((char *)ice3Pieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 176) = *(Block8 *)((char *)points + *(u16 *)&faceWords->x);
        work->corner0Y -= work->centerY;
        work->corner0Z -= work->centerZ;
        work->corner0Pad -= work->centrePad;
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + *(u16 *)&faceWords->y);
        work->corner1Y -= work->centerY;
        work->corner1Z -= work->centerZ;
        work->corner1Pad -= work->centrePad;
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + *(u16 *)&faceWords->z);
        work->corner2Y -= work->centerY;
        work->corner2Z -= work->centerZ;
        work->corner2Pad -= work->centrePad;
        work->offsetA = (work->centerY * theScale >> 12) + work->originY;
        work->offsetB = (work->centerZ * theScale >> 12) + work->originZ;
        work->offsetC = (work->centrePad * theScale >> 12) + work->originPad;
        if (ice3Pieces[pieceNumber].startFrame < frame) {
            work->offsetB += ice3Pieces[pieceNumber].motionStepY;
            if (!battlePaused) {
                ice3Pieces[pieceNumber].motionX += ice3Pieces[pieceNumber].motionStepX;
                ice3Pieces[pieceNumber].motionZ += ice3Pieces[pieceNumber].motionStepZ;
                ice3Pieces[pieceNumber].motionStepY += ice3Pieces[pieceNumber].riseStep;
                ice3Pieces[pieceNumber].looseFrames++;
            }
        }
        MakeIce3PieceMatrix((PsxShortVector *)(pieceNumber * 24 + (int)&ice3Pieces[0].motionX), (Ice3PieceMatrix *)((int)work + 74), (Ice3PieceScale *)((int)work + 104));
        PsxCompMatrix((PsxMatrix *)((int)work + 44), (char *)((int)work + 74), (PsxMatrixNode *)((int)work + 74));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 74));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 74));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 176), (TracedPoint *)((int)work + 184), (TracedPoint *)((int)work + 192));
        GteTransformTriangle();
        triangle->tag = triangle->tag & 0xffffff | 0x6000000;
        triangle->code = 48;
        if (ice3Pieces[pieceNumber].looseFrames <= solidFrames) {
            oneFade = 0;
        } else {
            oneFade = (ice3Pieces[pieceNumber].looseFrames - solidFrames) * 585;
        }
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), oneFade, (ColourBytes *)((int)triangle + 4), (ColourBytes *)((int)triangle + 12), (ColourBytes *)((int)triangle + 20));
            triangle->code = 50;
            DrawPsxPrimitive(triangle);
        }
    }
    work->pieceIndex = pieceNumber;
    work->packet = (PsxFacePacket *)triangle;
    return (int *)faceWords;
}

/* WHAT IT DOES: Makes the matrix of a piece of ice from three angles and a scale for each axis.
 * HOW: Uses the sine table of this effect. Works in numbers of 1/4096 and shifts after each
 *      product.
 * Entry: the three angles, the matrix to fill and the three scales.
 * Exit: the nine words of the matrix are set. */
/* @implements 0x0057C982 ff7 MakeIce3PieceMatrix */
void MakeIce3PieceMatrix(PsxShortVector *angles, Ice3PieceMatrix *matrix, Ice3PieceScale *scale)
{
    int sizeZHeld;
    int ownSizeY;
    int sizeX;
    int sineZ;
    int curCosineZ;
    int sineY;
    int curCosineY;
    int sineX;
    int cosineX;

    cosineX = Ice3Cosine(angles->x);
    curCosineY = Ice3Cosine(angles->y);
    curCosineZ = Ice3Cosine(angles->z);
    sineX = Ice3Sine(angles->x);
    sineY = -Ice3Sine(angles->y);
    sineZ = Ice3Sine(angles->z);
    sizeX = scale->scaleX;
    ownSizeY = scale->scaleY;
    sizeZHeld = scale->scaleZ;
    matrix->m00 = (curCosineZ * curCosineY >> 12) * sizeX >> 12;
    matrix->m10 = ((sineZ * cosineX >> 12) - ((curCosineZ * sineY >> 12) * sineX >> 12)) * sizeX >> 12;
    matrix->m20 = ((sineZ * sineX >> 12) + ((curCosineZ * sineY >> 12) * cosineX >> 12)) * sizeX >> 12;
    matrix->m01 = (-sineZ * curCosineY >> 12) * ownSizeY >> 12;
    matrix->m11 = ((curCosineZ * cosineX >> 12) + ((sineZ * sineY >> 12) * sineX >> 12)) * ownSizeY >> 12;
    matrix->m21 = ((curCosineZ * sineX >> 12) - ((sineZ * sineY >> 12) * cosineX >> 12)) * ownSizeY >> 12;
    matrix->m02 = -sineY * sizeZHeld >> 12;
    matrix->m12 = (-curCosineY * sineX >> 12) * sizeZHeld >> 12;
    matrix->m22 = (curCosineY * cosineX >> 12) * sizeZHeld >> 12;
}

/* WHAT IT DOES: Gives the sine of an angle as a number of 1/4096.
 * HOW: Reads a table of a quarter turn forwards or backwards, with the sign of the quarter.
 * Entry: the angle, 0x1000 for a whole turn.
 * Exit: the sine. */
/* @implements 0x0057CB3A ff7 Ice3Sine */
int Ice3Sine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? (s16)(angle < 0x400 ? ice3SineTable[angle] : ice3SineTable[0x800 - angle]) : angle < 0xc00 ? -ice3SineThirdQuarter[angle] : -ice3SineTable[0x1000 - angle];
}

/* WHAT IT DOES: Gives the cosine of an angle as a number of 1/4096.
 * HOW: Reads a table of a quarter turn forwards or backwards, with the sign of the quarter.
 * Entry: the angle, 0x1000 for a whole turn.
 * Exit: the cosine. */
/* @implements 0x0057CBC8 ff7 Ice3Cosine */
int Ice3Cosine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? angle < 0x400 ? ice3SineTable[0x400 - angle] : -ice3SineSecondQuarter[angle] : angle < 0xc00 ? -ice3SineTable[0xc00 - angle] : ice3SineFourthQuarter[angle];
}

/* WHAT IT DOES: Task that shows the block of ice in the middle of several targets and lets it
 *      burst.
 * HOW: For 2 frames the whole model is drawn, then all pieces fly off at once. The targets are
 *      hit on frame 8. From frame 23 the stage gets light again; the task ends on frame 34.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057CC53 ff7 RunIce3Burst */
void RunIce3Burst(void)
{
    s16 ownTurn[2];
    s16 angleZHeld;
    ShownEffectTask *block;
    PieceDrawWork *pieces;
    int actor;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    s16 thisFadeLevel;

    block = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetFarColour(0, 0, 0);
    if (block->frame < 2) {
        ownTurn[0] = 0;
        ownTurn[1] = 0;
        angleZHeld = 0;
        PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)matrix);
        *(int *)((char *)placeXY + 2) = block->x;
        *(int *)((char *)placeXY + 6) = block->y;
        *(int *)((char *)placeZ + 2) = block->z;
        scaleZ = block->stepZ;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        if (block->frame < 2) {
            thisFadeLevel = 0x1000 - block->frame * 0x800;
            if (thisFadeLevel < 0) {
                thisFadeLevel = 0;
            }
        } else {
            thisFadeLevel = 0;
        }
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(1, ice3Set);
        request->flags = 136;
        request->textureScroll = 0;
        request->fade = thisFadeLevel;
        request->texturePage = 32;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        UpdateGteMatrices();
        pieces = (PieceDrawWork *)GetScratchpad(0);
        pieces->model = (DrawingList *)ice3BlockMesh;
        pieces->orderingTable = battleOrderingTable + 112;
        pieces->depthShift = 12;
        pieces->packet = (PsxFacePacket *)GetPrimitiveBuffer();
        *(Block30 *)((char *)pieces + 44) = *(Block30 *)battleCameraMatrix;
        pieces->scaleB = block->stepZ;
        pieces->scaleA = pieces->scaleB;
        pieces->offsetD = pieces->scaleA;
        *(Block8 *)((char *)pieces + 168) = *(Block8 *)((char *)block + 4);
        effectPacketPointer = DrawIce3BurstBlock(pieces, block->frame - 2);
    }
    if (block->frame >= 23) {
        thisFadeLevel = 0x800 - (block->frame - 23) * 204;
        if (thisFadeLevel < 0) {
            thisFadeLevel = 0;
        }
    } else {
        thisFadeLevel = 0x800;
    }
    if (block->frame >= 34) {
        thisFadeLevel = 0;
        block->state = 0xffff;
    }
    stageFadeLevel = thisFadeLevel;
    if (battlePaused) {
    } else {
        if (block->frame == 8) {
            for (actor = 0; actor < 10; actor++) {
                if (ice3Targets & 1 << actor) {
                    ShowTargetHit(actor);
                }
            }
        }
        block->frame++;
    }
}

/* WHAT IT DOES: Draws the ice block that bursts.
 * HOW: Finds the list of faces behind the points of the mesh and takes the texture page from
 *      the word before it. All pieces share one matrix without a turn, only with the scale and
 *      the place of the block.
 * Entry: the work area and the frame.
 * Exit: the next free packet. */
/* @implements 0x0057CF48 ff7 DrawIce3BurstBlock */
PsxTexturedPacket *DrawIce3BurstBlock(PieceDrawWork *work, int frame)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    work->turn22 = work->offsetD << 12 >> 12;
    work->turn11 = work->turn22;
    work->turn00 = work->turn11;
    work->turn21 = 0;
    work->turn20 = 0;
    work->turn12 = 0;
    work->turn10 = 0;
    work->turn02 = 0;
    work->turn01 = 0;
    work->offsetA = work->originY;
    work->offsetB = work->originZ;
    work->offsetC = work->originPad;
    PsxCompMatrix((PsxMatrix *)((int)work + 44), (char *)((int)work + 74), (PsxMatrixNode *)((int)work + 74));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 74));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 74));
    UpdateGteMatrices();
    faces += 2;
    faces = DrawIce3BurstPieces(work, points, faces, frame);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the pieces of the ice block that fly apart.
 * HOW: Adds the shift of each piece to its three corners. The shift grows by the speed, and the
 *      speed loses the slowing each frame. All pieces fade together from frame 7 on by 512 a
 *      frame. The packet is built again and again in the same place. Nothing moves while the
 *      battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and the frame.
 * Exit: the place behind the faces; the number of the next piece and the packet are kept in the
 *        work area. */
/* @implements 0x0057D083 ff7 DrawIce3BurstPieces */
int *DrawIce3BurstPieces(PieceDrawWork *work, int points, int *faces, int frame)
{
    int myFaceCount;
    int thisFade;
    int pieceNumber;
    int index;
    s16 movedZ;
    s16 movedY;
    PsxPacket *myPacket;
    s16 movedX;
    PsxShortVector *face;
    int ownDepthShift;

    myFaceCount = *faces;
    pieceNumber = work->pieceIndex;
    ownDepthShift = 14 - work->depthShift;
    if (frame <= 6) {
        thisFade = 0;
    } else {
        thisFade = (frame - 6) * 512;
    }
    face = (PsxShortVector *)((int)faces + 4);
    myPacket = (PsxPacket *)work->packet;
    for (index = 0; index < myFaceCount; index++, pieceNumber++, *(int *)&face += 20) {
        *(Block8 *)((char *)work + 176) = *(Block8 *)((char *)points + *(u16 *)&face->x);
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + *(u16 *)&face->y);
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + *(u16 *)&face->z);
        *(int *)&movedX = ice3Pieces[pieceNumber].x;
        *(int *)&movedY = ice3Pieces[pieceNumber].y;
        *(int *)&movedZ = ice3Pieces[pieceNumber].z;
        if (!battlePaused) {
            ice3Pieces[pieceNumber].x += ice3Pieces[pieceNumber].motionX;
            ice3Pieces[pieceNumber].y += ice3Pieces[pieceNumber].motionY;
            ice3Pieces[pieceNumber].z += ice3Pieces[pieceNumber].motionZ;
            ice3Pieces[pieceNumber].motionX -= ice3Pieces[pieceNumber].motionStepX;
            ice3Pieces[pieceNumber].motionY -= ice3Pieces[pieceNumber].motionStepY;
            ice3Pieces[pieceNumber].motionZ -= ice3Pieces[pieceNumber].motionStepZ;
        }
        work->corner0Y += movedX;
        work->corner0Z += movedY;
        work->corner0Pad += movedZ;
        work->corner1Y += movedX;
        work->corner1Z += movedY;
        work->corner1Pad += movedZ;
        work->corner2Y += movedX;
        work->corner2Z += movedY;
        work->corner2Pad += movedZ;
        GteLoadVertices((ScratchCorners *)((int)work + 176), (TracedPoint *)((int)work + 184), (TracedPoint *)((int)work + 192));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            PsxDpqColour3((ColourBytes *)((int)face + 8), (ColourBytes *)((int)face + 12), (ColourBytes *)((int)face + 16), thisFade, (ColourBytes *)((int)myPacket + 4), (ColourBytes *)((int)myPacket + 12), (ColourBytes *)((int)myPacket + 20));
            myPacket->tag = myPacket->tag & 0xffffff | 0x6000000;
            myPacket->code = 50;
            DrawPsxPrimitive(myPacket);
        }
    }
    work->pieceIndex = pieceNumber;
    work->packet = (PsxFacePacket *)myPacket;
    return (int *)face;
}

/* WHAT IT DOES: Task of a shard of ice that flies to the middle of the effect and stays there
 *      until all shards vanish together.
 * HOW: The shard is turned by two angles and stands at a distance along its own length. The
 *      distance shrinks by a fixed step down to 0. The task ends at a frame given by the
 *      starter.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057D43A ff7 RunIce3StuckShard */
void RunIce3StuckShard(void)
{
    s16 thisAngles[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 reachHere[2];
    s16 reachZ;
    int notUsed[8];
    int curMatrix[4];
    int matrixPlaceXRoom[1];
    int matrixPlaceYZ[2];
    int unused[3];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisAngles[0] = task->stepX;
    thisAngles[1] = task->stepY;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)thisAngles, (PsxMatrix *)curMatrix);
    reachHere[0] = 0;
    reachHere[1] = -task->valueC;
    reachZ = 0;
    PsxApplyMatrix((PsxMatrix *)curMatrix, (EffectScratchVector *)reachHere, (PsxVectorResult *)((char *)matrixPlaceXRoom + 2));
    *(int *)((char *)matrixPlaceXRoom + 2) += task->x;
    *(int *)((char *)matrixPlaceYZ + 2) += task->y;
    *(int *)((char *)matrixPlaceYZ + 6) += task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, ice3Set);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= task->valueD) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC -= task->stepC;
        if (task->valueC < 0) {
            task->valueC = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of a shard of ice that flies to the middle of the effect and fades there.
 * HOW: The shard is turned by two angles and stands at a distance along its own length. The
 *      distance shrinks by a fixed step down to 0. When the flight is over it fades by 21 of
 *      128 a frame, and the task ends 6 frames later.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057D606 ff7 RunIce3Shard */
void RunIce3Shard(void)
{
    s16 thisAngles[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 reachHere[2];
    s16 reachZ;
    int notUsed[8];
    int curMatrix[4];
    int matrixPlaceXRoom[1];
    int matrixPlaceYZ[2];
    int unused[3];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisAngles[0] = task->stepX;
    thisAngles[1] = task->stepY;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)thisAngles, (PsxMatrix *)curMatrix);
    reachHere[0] = 0;
    reachHere[1] = -task->valueC;
    reachZ = 0;
    PsxApplyMatrix((PsxMatrix *)curMatrix, (EffectScratchVector *)reachHere, (PsxVectorResult *)((char *)matrixPlaceXRoom + 2));
    *(int *)((char *)matrixPlaceXRoom + 2) += task->x;
    *(int *)((char *)matrixPlaceYZ + 2) += task->y;
    *(int *)((char *)matrixPlaceYZ + 6) += task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, ice3Set);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= task->valueD) {
        request->fade -= (task->frame - task->valueD) * 21;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= task->valueD + 6) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC -= task->stepC;
        if (task->valueC < 0) {
            task->valueC = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that opens Ice3 on several targets: ribbons that wind round their middle,
 *      then the shards.
 * HOW: On frames 0 to 3 it starts the ribbons whose table entry names the frame, 18 in all, and
 *      copies the entry into the task. On frame 20 it starts the shards that end in a burst and
 *      plays their sound. The stage gets half dark in the first 10 frames. The task ends on
 *      frame 50 and stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057D80B ff7 RunIce3Ribbons */
void RunIce3Ribbons(void)
{
    ShownEffectTask *task;
    ShownEffectTask *shardTask;
    Ice3RibbonTask *ribbon;
    int theI;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame < 4) {
            for (theI = 0; theI < 18; theI++) {
                if (task->frame == ice3Ribbons[theI].startFrame) {
                    ribbon = (Ice3RibbonTask *)&effectTasks[StartEffectTask((int)RunIce3Ribbon)];
                    ribbon->heightAndTurn = ice3Ribbons[theI].heightAndTurn;
                    ribbon->spinAndCount = ice3Ribbons[theI].spinAndCount;
                    ribbon->growthAndLimit = ice3Ribbons[theI].growthAndLimit;
                    ribbon->pieceTurnAndEnd = ice3Ribbons[theI].pieceTurnAndEnd;
                    ribbon->fadeStartAndTime = ice3Ribbons[theI].fadeStartAndTime;
                    ribbon->radiusAndHeight = ice3Ribbons[theI].radiusAndHeight;
                    ribbon->slopeAndColour = ice3Ribbons[theI].slopeAndColour;
                }
            }
        }
        if (task->frame == 20) {
            shardTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3Shards)];
            *(Block8 *)((char *)shardTask + 4) = *(Block8 *)((char *)task + 4);
            shardTask->stepZ = task->stepZ;
            shardTask->valueD = 1;
            shardTask->stepD = 0;
            PlayEffectSound(40, GetTargetsSoundPan(ice3Targets), 121);
        }
        if (task->frame < 10) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            stageFadeLevel = task->frame * 204;
        } else {
            stageFadeLevel = 0x800;
        }
        if (task->frame >= 50) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws a ribbon wound round an axis.
 * HOW: Three points are turned about the axis again and again. Each turn gives two quads that
 *      share an edge, with colours that go up and down along the ribbon. The colours fade in
 *      over 6 frames and out from a frame that is kept in valueC. The number of turns grows by
 *      stepX and stays between 2 and stepY; from then on the ribbon turns by z a frame. The
 *      corners of the quads on the screen are not read back here, as the routine of Ice3 on
 *      many targets does.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0057DA03 ff7 RunIce3Ribbon */
void RunIce3Ribbon(void)
{
    MovingEffectTask *thisTask;
    int ownUnused[9];
    int oneHalfSegments;
    PsxShadedQuad *lowerQuad;
    int segments;
    int notUsed[9];
    int i;
    PsxShadedQuad *upperQuad;
    int unused;
    Ice3RibbonWork *work;
    int blendHeld;

    thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    work = (Ice3RibbonWork *)GetScratchpad(0);
    upperQuad = GetPrimitiveBuffer();
    work->ribbonTurnX = 0;
    work->ribbonTurnY = thisTask->y;
    work->ribbonTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)work, (PsxTurnMatrix *)((int)work + 16));
    work->ribbonX = ice3CentreX;
    work->ribbonY = thisTask->x;
    work->ribbonZ = ice3CentreZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 16), (PsxMatrixNode *)((int)work + 16));
    work->pieceTurnX = 0;
    work->pieceTurnY = thisTask->stepZ;
    work->pieceTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)((int)work + 8), (PsxTurnMatrix *)((int)work + 46));
    work->middleX = thisTask->valueD;
    work->middleY = 0;
    work->middleZ = 0;
    work->upperX = thisTask->valueD - thisTask->target - thisTask->target;
    work->upperY = -thisTask->stepD;
    work->upperZ = 0;
    work->lowerX = thisTask->valueD - thisTask->target;
    work->lowerY = thisTask->stepD;
    work->lowerZ = 0;
    work->edgeEndColour = ice3RibbonEdgeEndColours[thisTask->otherActor];
    work->edgePeakColour = ice3RibbonEdgePeakColours[thisTask->otherActor];
    work->middleEndColour = ice3RibbonMiddleEndColours[thisTask->otherActor];
    work->middlePeakColour = ice3RibbonMiddlePeakColours[thisTask->otherActor];
    if (thisTask->frame >= thisTask->valueC) {
        blendHeld = 0x1000 / thisTask->stepC * (thisTask->frame - thisTask->valueC);
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour3((ColourBytes *)((int)work + 124), (ColourBytes *)((int)work + 128), (ColourBytes *)((int)work + 132), blendHeld, (ColourBytes *)((int)work + 124), (ColourBytes *)((int)work + 128), (ColourBytes *)((int)work + 132));
        PsxDpqColour((ColourBytes *)((int)work + 136), blendHeld, (ColourBytes *)((int)work + 136));
    } else if (thisTask->frame < 6) {
        blendHeld = 0x1000 - thisTask->frame * 682;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour3((ColourBytes *)((int)work + 124), (ColourBytes *)((int)work + 128), (ColourBytes *)((int)work + 132), blendHeld, (ColourBytes *)((int)work + 124), (ColourBytes *)((int)work + 128), (ColourBytes *)((int)work + 132));
        PsxDpqColour((ColourBytes *)((int)work + 136), blendHeld, (ColourBytes *)((int)work + 136));
    }
    *(ColorCode *)&work->edgeColour = *(ColorCode *)&work->edgeEndColour;
    *(ColorCode *)&work->middleColour = *(ColorCode *)&work->middleEndColour;
    segments = thisTask->valueA;
    oneHalfSegments = segments / 2;
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 16));
    for (i = 0; i < segments; i++) {
        *(Block8 *)((char *)work + 76) = *(Block8 *)((char *)work + 84);
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 46));
        GteLoadVertex0((ScratchCorners *)((int)work + 76));
        GteRotateVertex();
        lowerQuad = (PsxShadedQuad *)((int)upperQuad + 36);
        *(Block8 *)((char *)work + 92) = *(Block8 *)((char *)work + 100);
        GteStoreVector((PsxVectorOutput *)((int)work + 164));
        GteLoadVertex0((ScratchCorners *)((int)work + 92));
        GteRotateVertex();
        work->middleX = work->turnedX;
        work->middleY = work->turnedY;
        work->middleZ = work->turnedZ;
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)work + 116);
        GteStoreVector((PsxVectorOutput *)((int)work + 164));
        GteLoadVertex0((ScratchCorners *)((int)work + 108));
        GteRotateVertex();
        work->upperX = work->turnedX;
        work->upperY = work->turnedY;
        work->upperZ = work->turnedZ;
        GteStoreVector((PsxVectorOutput *)((int)work + 164));
        work->lowerX = work->turnedX;
        work->lowerY = work->turnedY;
        work->lowerZ = work->turnedZ;
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 16));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 76), (TracedPoint *)((int)work + 84), (TracedPoint *)((int)work + 116));
        GteTransformTriangle();
        if (i < oneHalfSegments) {
            blendHeld = (i + 1 << 12) / oneHalfSegments;
        } else {
            blendHeld = (segments - i << 12) / oneHalfSegments;
        }
        GteLoadVertices((ScratchCorners *)((int)work + 92), (TracedPoint *)((int)work + 100), (TracedPoint *)((int)work + 108));
        GteTransformTriangle();
        upperQuad->point2 = lowerQuad->point0;
        upperQuad->point3 = lowerQuad->point1;
        upperQuad->tag = upperQuad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)upperQuad + 7) = 56;
        lowerQuad->tag = lowerQuad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)lowerQuad + 7) = 56;
        GteStoreAverageDepth((int *)((int)work + 156));
        PsxSetFarColour(*(u8 *)((char *)work + 128), *(u8 *)((char *)work + 129), *(u8 *)((char *)work + 130));
        GteLoadColour((PsxColourInput *)((int)work + 124));
        GteLoadDepthFactor(blendHeld);
        GteFadeColour();
        upperQuad->colour0 = work->edgeColour | 0x3a000000;
        upperQuad->colour2 = work->middleColour;
        lowerQuad->colour0 = work->middleColour | 0x3a000000;
        lowerQuad->colour2 = work->edgeColour;
        GteStoreColour((PsxColourOutput *)((int)work + 140));
        PsxSetFarColour(*(u8 *)((char *)work + 136), *(u8 *)((char *)work + 137), *(u8 *)((char *)work + 138));
        GteLoadColour((PsxColourInput *)((int)work + 132));
        GteFadeColour();
        upperQuad->colour1 = work->edgeColour;
        lowerQuad->colour3 = work->edgeColour;
        GteStoreColour((PsxColourOutput *)((int)work + 144));
        upperQuad->colour3 = work->middleColour;
        lowerQuad->colour1 = work->middleColour;
        DrawPsxPrimitive((PsxPacket *)upperQuad);
        DrawPsxPrimitive((PsxPacket *)lowerQuad);
    }
    effectPacketPointer = (PsxTexturedPacket *)upperQuad;
    if (thisTask->frame >= thisTask->valueB) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    if (thisTask->valueA >= thisTask->stepY) {
        thisTask->y += thisTask->z;
    }
    thisTask->valueA += thisTask->stepX;
    thisTask->valueA = thisTask->valueA < 2 ? 2 : (s16)(thisTask->valueA > thisTask->stepY ? thisTask->stepY : thisTask->valueA);
    thisTask->frame++;
}
