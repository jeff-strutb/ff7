#include "game.h"

/* WHAT IT DOES: Loads the eleven models and pictures of the spell Quake2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder magic/queir with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Quake2 is loaded. */
/* @implements 0x005852A0 ff7 LoadQuake2Effect */
void LoadQuake2Effect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !quake2Drawings) {
        fileCount = 11;
        files = quake2Files;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("magic/queir", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&quake2Drawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Quake2.
 * HOW: Loads the drawings if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00585330 ff7 StartQuake2Effect */
void StartQuake2Effect(int targets, int caster)
{
    LoadQuake2Effect();
    StartQuake2Tasks(targets, caster);
}

/* WHAT IT DOES: Starts the task that sets Quake2 up and notes the targets.
 * HOW: One task changes the packet buffer of the effects each frame.
 * Entry: the mask of the targets and the actor that casts the spell; the actor is not used.
 * Exit: quake2Targets is set. */
/* @implements 0x0058534A ff7 StartQuake2Tasks */
void StartQuake2Tasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpQuake2);
    quake2Targets = targets;
}

/* WHAT IT DOES: Task that chooses between the small Quake2 for one target and the large one for
 *      several, and ends itself.
 * HOW: Counts the targets and keeps the first one. For one target the effect stands on the
 *      ground below it, as large as its radius plus 224, 1900 at most, with sound 64. For
 *      several it stands in the middle of them with a reach of 1120 and sound 212, and the
 *      pieces the ground breaks into are prepared.
 * Entry: none; reads quake2Targets and the running effect task.
 * Exit: nothing. */
/* @implements 0x00585382 ff7 SetUpQuake2 */
void SetUpQuake2(void)
{
    MovingEffectTask *task;
    int firstTarget;
    int thisTargetCount;
    EffectScratchWork *work;
    int slot;

    slot = 0;
    for (thisTargetCount = 0; slot < 10; slot++) {
        if (quake2Targets & 1 << slot) {
            thisTargetCount++;
            if (thisTargetCount == 1) {
                firstTarget = slot;
            }
        }
    }
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    if (thisTargetCount == 1) {
        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunQuake2OnOne)];
        task->stepX = 0;
        GetActorBonePosition(firstTarget, battleActorStates[firstTarget].centerPart, (PointWork *)((int)task + 4));
        task->y = 0;
        task->valueB = battleActorStates[firstTarget].bodyRadius + 224;
        if (task->valueB > 0x76c) {
            task->valueB = 0x76c;
        }
        PlayEffectSound(32, GetTargetsSoundPan(quake2Targets), 64);
    } else {
        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunQuake2OnMany)];
        task->stepX = 0;
        GetTargetsCentre(quake2Targets, (PointWork *)((int)task + 4));
        task->valueB = 0x460;
        work = (EffectScratchWork *)GetScratchpad(0);
        work->x = (int)quake2GroundModel;
        PrepareQuake2Pieces(work);
        PlayEffectSound(32, GetTargetsSoundPan(quake2Targets), 212);
    }
}

/* WHAT IT DOES: Prepares the flight of every face of the ground model.
 * HOW: The model is a list of corners with its length in front, then the triangles, then the
 *      quads. The pieces are numbered through both lists.
 * Entry: a work area whose x is the model.
 * Exit: quake2Pieces is filled. */
/* @implements 0x00585527 ff7 PrepareQuake2Pieces */
void PrepareQuake2Pieces(EffectScratchWork *work)
{
    int corners;
    Quake2FaceCorners *faces;

    corners = work->x + 4;
    faces = (Quake2FaceCorners *)(corners + *(int *)work->x);
    work->thirdY = 0;
    faces = PrepareQuake2Triangles(work, corners, (int *)faces);
    faces = PrepareQuake2Quads(work, corners, (int *)faces);
}

/* WHAT IT DOES: Prepares the flight of the triangles of the ground model.
 * HOW: Notes the middle of the three corners. The square of the distance from the centre,
 *      divided by 150,416, gives the frame the piece breaks off, so the ground breaks from the
 *      middle outwards. The spin about x and z is a chance number up to 112 either way, the
 *      rise per frame is 28 less the starting frame, times three or four. The spin about z is
 *      above 0 three times out of four, as its sign hangs on two bits of the chance number
 *      together.
 * Entry: the work area, the corners and the list of triangles with its count in front.
 * Exit: the end of the list; the number of the next piece is kept in the work area. */
/* @implements 0x00585581 ff7 PrepareQuake2Triangles */
Quake2FaceCorners *PrepareQuake2Triangles(EffectScratchWork *work, int corners, int *faceList)
{
    int myFaceCount;
    int distanceDivisorNow;
    int randomBits;
    int thisPiece;
    int i;
    PsxShortVector *vertex;
    int sumZ;
    int sumY;
    int sumX;
    Quake2FaceCorners *face;

    myFaceCount = *faceList & 0xffff;
    thisPiece = work->thirdY;
    face = (Quake2FaceCorners *)((int)faceList + 4);
    distanceDivisorNow = 0x24b90;
    for (i = 0; i < myFaceCount; i++) {
        vertex = (PsxShortVector *)(corners + face->corner0);
        sumX = vertex->x;
        sumY = vertex->y;
        sumZ = vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner1);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner2);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        quake2Pieces[thisPiece].middleX = sumX;
        quake2Pieces[thisPiece].middleY = sumY;
        quake2Pieces[thisPiece].middleZ = sumZ;
        sumY = (sumX * sumX + sumZ * sumZ) / distanceDivisorNow;
        quake2Pieces[thisPiece].startFrame = sumY;
        quake2Pieces[thisPiece].framesInAir = 0;
        quake2Pieces[thisPiece].turnZ = 0;
        quake2Pieces[thisPiece].turnY = 0;
        quake2Pieces[thisPiece].turnX = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            quake2Pieces[thisPiece].turnStepX = (randomBits & 7) * 16;
        } else {
            quake2Pieces[thisPiece].turnStepX = -((randomBits & 7) * 16);
        }
        quake2Pieces[thisPiece].height = 0;
        if (randomBits & 0x204080) {
            quake2Pieces[thisPiece].turnStepZ = (randomBits >> 3 & 7) * 16;
        } else {
            quake2Pieces[thisPiece].turnStepZ = -((randomBits >> 3 & 7) * 16);
        }
        quake2Pieces[thisPiece].riseSpeed = (28 - sumY) * ((randomBits & 1) + 3);
        thisPiece++;
        face += 2;
    }
    work->thirdY = thisPiece;
    return face;
}

/* WHAT IT DOES: Prepares the flight of the quads of the ground model.
 * HOW: As for the triangles, but with the middle of four corners and records of 20 bytes.
 * Entry: the work area, the corners and the list of quads with its count in front.
 * Exit: the end of the list; the number of the next piece is kept in the work area. */
/* @implements 0x00585811 ff7 PrepareQuake2Quads */
Quake2FaceCorners *PrepareQuake2Quads(EffectScratchWork *work, int corners, int *faceList)
{
    int myFaceCount;
    int distanceDivisorNow;
    int randomBits;
    int thisPiece;
    int i;
    PsxShortVector *vertex;
    int sumZ;
    int sumY;
    int sumX;
    Quake2FaceCorners *face;

    myFaceCount = *faceList & 0xffff;
    thisPiece = work->thirdY;
    face = (Quake2FaceCorners *)((int)faceList + 4);
    distanceDivisorNow = 0x24b90;
    for (i = 0; i < myFaceCount; i++) {
        vertex = (PsxShortVector *)(corners + face->corner0);
        sumX = vertex->x;
        sumY = vertex->y;
        sumZ = vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner1);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner2);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner3);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        quake2Pieces[thisPiece].middleX = sumX;
        quake2Pieces[thisPiece].middleY = sumY;
        quake2Pieces[thisPiece].middleZ = sumZ;
        sumY = (sumX * sumX + sumZ * sumZ) / distanceDivisorNow;
        quake2Pieces[thisPiece].startFrame = sumY;
        quake2Pieces[thisPiece].framesInAir = 0;
        quake2Pieces[thisPiece].turnZ = 0;
        quake2Pieces[thisPiece].turnY = 0;
        quake2Pieces[thisPiece].turnX = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            quake2Pieces[thisPiece].turnStepX = (randomBits & 7) * 16;
        } else {
            quake2Pieces[thisPiece].turnStepX = -((randomBits & 7) * 16);
        }
        quake2Pieces[thisPiece].height = 0;
        if (randomBits & 0x204080) {
            quake2Pieces[thisPiece].turnStepZ = (randomBits >> 3 & 7) * 16;
        } else {
            quake2Pieces[thisPiece].turnStepZ = -((randomBits >> 3 & 7) * 16);
        }
        quake2Pieces[thisPiece].riseSpeed = (28 - sumY) * ((randomBits & 1) + 3);
        thisPiece++;
        *(int *)&face += 20;
    }
    work->thirdY = thisPiece;
    return face;
}

/* WHAT IT DOES: Directs Quake2 on several targets: rings of light, flashes on the ground, then
 *      the ground that rises and breaks.
 * HOW: Works through steps by the frame number. Frames 1, 5, 10 and 14 start a ring of light,
 *      the first two twice as wide as the others. Frames 20, 26 and 30 start a flash at a fixed
 *      place beside the middle. The next frame starts the ground and ends the task. Halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00585AE3 ff7 RunQuake2OnMany */
void RunQuake2OnMany(void)
{
    MovingEffectTask *director;
    MovingEffectTask *part;

    if (battlePaused) {
    } else {
        director = (MovingEffectTask *)&effectTasks[currentEffectTask];
        switch (director->stepX) {
        case 0:
            if (director->frame < 1) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 23;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 256;
            part->valueB = director->valueB * 2;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 186;
            part->stepD = 1;
            break;
        case 1:
            if (director->frame < 5) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 25;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 0x900;
            part->valueB = director->valueB * 2;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 195;
            part->stepD = 1;
            break;
        case 2:
            if (director->frame < 10) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 26;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 256;
            part->valueB = director->valueB;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 273;
            part->stepD = 1;
            break;
        case 3:
            if (director->frame < 14) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 27;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 0x900;
            part->valueB = director->valueB;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 315;
            part->stepD = 1;
            break;
        case 4:
            if (director->frame < 20) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2GroundFlash)];
            part->x = director->x + director->valueB;
            part->y = 0;
            part->z = director->z + director->valueB - (director->valueB >> 2);
            break;
        case 5:
            if (director->frame < 26) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2GroundFlash)];
            part->x = director->x - director->valueB - (director->valueB >> 2);
            part->y = 0;
            part->z = director->z + director->valueB - (director->valueB >> 3);
            break;
        case 6:
            if (director->frame < 30) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2GroundFlash)];
            part->x = director->x + (director->valueB >> 1);
            part->y = 0;
            part->z = director->z - director->valueB - (director->valueB >> 3);
            break;
        case 7:
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2BreakingGround)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->valueB = 0;
            part->valueC = (director->valueB + 896) / 24;
        default:
            director->state = 0xffff;
        }
        director->frame++;
    }
}

/* WHAT IT DOES: Draws the ground of the large Quake2: it rises, and then breaks into pieces
 *      that fly up.
 * HOW: Grows for 24 frames and stands until frame 32; a size of 1900 draws the model as it is.
 *      Each frame of the growth throws up four stones at random places. From frame 32 the
 *      ground is drawn face by face, starting at frame 4 of the pieces' own time. The hits are
 *      shown on frame 32 and the task ends on frame 74.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00585FFA ff7 DrawQuake2BreakingGround */
void DrawQuake2BreakingGround(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *ground;
    ShownEffectTask *theStone;
    int firstPicture;
    int i;
    Quake2PieceWork *theWork;
    int spread;
    int modelMatrix[4];
    int theMatrixShift[2];
    int curShiftZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ground = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (ground->frame < 32) {
        angleZ = 0;
        theTurn[1] = angleZ;
        theTurn[0] = theTurn[1];
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)theMatrixShift + 2) = ground->x;
        *(int *)((char *)theMatrixShift + 6) = ground->y;
        *(int *)((char *)curShiftZ + 2) = ground->z;
        spread = (ground->valueB << 12) / 0x76c;
        spread = spread < 0 ? 0 : spread > 0x1000 ? 0x1000 : spread;
        if (ground->frame < 24 && !battlePaused) {
            ground->valueB += ground->valueC;
        }
        scaleZ = spread;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(8, quake2Drawings);
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(4, quake2Drawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(5, quake2Drawings));
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(9, quake2Drawings));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(10, quake2Drawings));
        theWork = (Quake2PieceWork *)GetScratchpad(0);
        theWork->model = (DrawingList *)quake2GroundModel;
        theWork->orderingTable = battleOrderingTable + 112;
        theWork->depthShift = 12;
        theWork->packet = (PsxFacePacket *)GetPrimitiveBuffer();
        *(Block30 *)((char *)theWork + 40) = *(Block30 *)battleCameraMatrix;
        *(Block8 *)((char *)theWork + 132) = *(Block8 *)((char *)ground + 4);
        effectPacketPointer = DrawQuake2Pieces(theWork, ground->frame - 28);
    }
    if (ground->frame >= 74) {
        ground->state = 0xffff;
    }
    if (!battlePaused) {
        if (ground->frame == 32) {
            for (spread = 0; spread < 10; spread++) {
                if (quake2Targets & 1 << spread) {
                    ShowTargetHit(spread);
                }
            }
        }
        ground->frame++;
        if (ground->frame < 24) {
            firstPicture = rand() % 4;
            for (i = 0; i < 4; i++) {
                theStone = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2Stone)];
                spread = ground->valueB;
                theStone->x = ground->x + rand() % (spread * 2) - spread;
                theStone->y = ground->y - rand() % (ground->valueB >> 3);
                theStone->z = ground->z + rand() % (spread * 2) - spread;
                theStone->valueB = (firstPicture + i & 3) * 32;
                theStone->valueC = rand() % 4 * 0x555 + 0x800;
                theStone->stepC = theStone->valueB + ground->frame * 2 + (-384);
                theStone->valueD = rand() % 12 + ground->frame + 12;
                theStone->valueB += 128;
            }
        }
    }
}

/* WHAT IT DOES: Draws all pieces of the broken ground.
 * HOW: Takes the texture page of the model, then draws the triangles and the quads.
 * Entry: the work area with the model, the camera matrix and the place of the effect; the time
 *        of the pieces in frames.
 * Exit: the next free packet. */
/* @implements 0x0058648F ff7 DrawQuake2Pieces */
PsxTexturedPacket *DrawQuake2Pieces(Quake2PieceWork *work, int time)
{
    int corners;
    int *faces;

    corners = (int)work->model + 4;
    faces = (int *)(corners + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    faces = DrawQuake2Triangles(work, corners, faces, time);
    faces = DrawQuake2Quads(work, corners, faces, time);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the triangular pieces of the broken ground.
 * HOW: The corners are taken from the middle of the piece, so that it turns about itself. A
 *      piece whose starting frame has passed turns and rises. After seven frames in the air it
 *      is see-through and gets darker by 6 each frame, until it is no longer drawn. Pieces
 *      stand still while the battle is paused.
 * Entry: the work area, the corners, the list of triangles with its count in front, and the
 *        time of the pieces in frames.
 * Exit: the end of the list; the work area keeps the next packet and the next piece. */
/* @implements 0x00586507 ff7 DrawQuake2Triangles */
int *DrawQuake2Triangles(Quake2PieceWork *work, int corners, int *faceList, int time)
{
    int myFaceCount;
    int thisDarkening;
    int pieceNumber;
    int index;
    PsxFacePacket *nextPacket;
    Quake2Triangle *triangle;
    int tableShift;
    int fullColour;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->pieceIndex;
    thisDarkening = 0;
    tableShift = 14 - work->depthShift;
    fullColour = 0x24808080;
    triangle = (Quake2Triangle *)((int)faceList + 4);
    nextPacket = work->packet;
    for (index = 0; index < myFaceCount; index++, pieceNumber++, triangle++) {
        if (quake2Pieces[pieceNumber].framesInAir >= 7 && (thisDarkening = (quake2Pieces[pieceNumber].framesInAir - 7) * 0x60606) > 0x808080) {
            continue;
        }
        *(Block8 *)((char *)work + 172) = *(Block8 *)((char *)quake2Pieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 140) = *(Block8 *)((char *)corners + triangle->corner0);
        work->corner0X -= work->middleX;
        work->corner0Y -= work->middleY;
        work->corner0Z -= work->middleZ;
        *(Block8 *)((char *)work + 148) = *(Block8 *)((char *)corners + triangle->corner1);
        work->corner1X -= work->middleX;
        work->corner1Y -= work->middleY;
        work->corner1Z -= work->middleZ;
        *(Block8 *)((char *)work + 156) = *(Block8 *)((char *)corners + triangle->corner2);
        work->corner2X -= work->middleX;
        work->corner2Y -= work->middleY;
        work->corner2Z -= work->middleZ;
        work->pieceX = work->middleX;
        work->pieceZ = work->middleZ;
        if (quake2Pieces[pieceNumber].startFrame < time) {
            work->pieceY = work->middleY + quake2Pieces[pieceNumber].height;
            if (!battlePaused) {
                quake2Pieces[pieceNumber].turnX += quake2Pieces[pieceNumber].turnStepX;
                quake2Pieces[pieceNumber].turnZ += quake2Pieces[pieceNumber].turnStepZ;
                quake2Pieces[pieceNumber].height -= quake2Pieces[pieceNumber].riseSpeed;
                quake2Pieces[pieceNumber].framesInAir++;
            }
        } else {
            work->pieceY = work->middleY;
        }
        BuildQuake2PieceTurn((PsxShortVector *)(pieceNumber * 24 + (int)&quake2Pieces[0].turnX), (Quake2TurnMatrix *)((int)work + 70));
        PsxCompMatrix((PsxMatrix *)((int)work + 40), (char *)((int)work + 70), (PsxMatrixNode *)((int)work + 70));
        PsxApplyMatrix((PsxMatrix *)((int)work + 40), (EffectScratchVector *)((int)work + 132), (PsxVectorResult *)((int)work + 116));
        work->pieceX += work->effectX;
        work->pieceY += work->effectY;
        work->pieceZ += work->effectZ;
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 70));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 70));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 140), (TracedPoint *)((int)work + 148), (TracedPoint *)((int)work + 156));
        GteTransformTriangle();
        nextPacket->tag = nextPacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)nextPacket + 7) = 36;
        if (quake2Pieces[pieceNumber].framesInAir < 7) {
            nextPacket->colour = fullColour;
        } else {
            nextPacket->colour = fullColour - thisDarkening | 0x26000000;
        }
        nextPacket->uv1 = triangle->uv1 | work->textureBits;
        nextPacket->uv0 = triangle->uv0;
        nextPacket->uv2 = triangle->uv2;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)nextPacket);
        }
    }
    work->pieceIndex = pieceNumber;
    work->packet = nextPacket;
    return (int *)triangle;
}

/* WHAT IT DOES: Makes the turn matrix of a piece from its three angles.
 * HOW: Turns about z first, then y, then x, in numbers of 1/4096. Uses the effect's own sine
 *      table.
 * Entry: the three angles and the matrix to fill.
 * Exit: the matrix. */
/* @implements 0x005869FB ff7 BuildQuake2PieceTurn */
Quake2TurnMatrix *BuildQuake2PieceTurn(PsxShortVector *angles, Quake2TurnMatrix *matrix)
{
    int sinZUsed;
    int cosZ;
    int negativeSinY;
    int cosineY;
    int sinX;
    int theCosX;

    theCosX = GetQuake2Cosine(angles->x);
    cosineY = GetQuake2Cosine(angles->y);
    cosZ = GetQuake2Cosine(angles->z);
    sinX = GetQuake2Sine(angles->x);
    negativeSinY = -GetQuake2Sine(angles->y);
    sinZUsed = GetQuake2Sine(angles->z);
    matrix->m00 = cosZ * cosineY >> 12;
    matrix->m10 = (sinZUsed * theCosX >> 12) - ((cosZ * negativeSinY >> 12) * sinX >> 12);
    matrix->m20 = (sinZUsed * sinX >> 12) + ((cosZ * negativeSinY >> 12) * theCosX >> 12);
    matrix->m01 = -sinZUsed * cosineY >> 12;
    matrix->m11 = (cosZ * theCosX >> 12) + ((sinZUsed * negativeSinY >> 12) * sinX >> 12);
    matrix->m21 = (cosZ * sinX >> 12) - ((sinZUsed * negativeSinY >> 12) * theCosX >> 12);
    matrix->m02 = -negativeSinY;
    matrix->m12 = -cosineY * sinX >> 12;
    matrix->m22 = cosineY * theCosX >> 12;
    return matrix;
}

/* WHAT IT DOES: Gives the sine of an angle from the effect's own table.
 * HOW: The table holds a quarter of a circle; the other quarters are read backwards or with the
 *      sign turned.
 * Entry: the angle, 4096 being a full circle.
 * Exit: the sine in numbers of 1/4096. */
/* @implements 0x00586B5D ff7 GetQuake2Sine */
int GetQuake2Sine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? (s16)(angle < 0x400 ? quake2SineTable[angle] : quake2SineTable[0x800 - angle]) : angle < 0xc00 ? -quake2SineTableFrom180[angle] : -quake2SineTable[0x1000 - angle];
}

/* WHAT IT DOES: Gives the cosine of an angle from the effect's own sine table.
 * HOW: Reads the quarter of a circle in the table backwards or with the sign turned, as the
 *      angle asks for.
 * Entry: the angle, 4096 being a full circle.
 * Exit: the cosine in numbers of 1/4096. */
/* @implements 0x00586BEB ff7 GetQuake2Cosine */
int GetQuake2Cosine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? angle < 0x400 ? quake2SineTable[0x400 - angle] : -quake2SineTableFrom90[angle] : angle < 0xc00 ? -quake2SineTable[0xc00 - angle] : quake2SineTableFrom270[angle];
}

/* WHAT IT DOES: Moves and draws the four-cornered pieces of the broken ground.
 * HOW: As for the triangles, with a fourth corner: turns about its own middle, rises once its
 *      starting frame has passed, and is see-through and darker by 6 each frame after seven
 *      frames in the air.
 * Entry: the work area, the corners, the list of quads with its count in front, and the time of
 *        the pieces in frames.
 * Exit: the end of the list; the work area keeps the next packet and the next piece. */
/* @implements 0x00586C76 ff7 DrawQuake2Quads */
int *DrawQuake2Quads(Quake2PieceWork *work, int corners, int *faceList, int time)
{
    int myFaceCount;
    int thisDarkening;
    int pieceNumber;
    int index;
    PsxFacePacket *nextPacket;
    Quake2Quad *curFace;
    int tableShift;
    int fullColour;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->pieceIndex;
    thisDarkening = 0;
    tableShift = 14 - work->depthShift;
    fullColour = 0x2c808080;
    curFace = (Quake2Quad *)((int)faceList + 4);
    nextPacket = work->packet;
    for (index = 0; index < myFaceCount; index++, pieceNumber++, curFace++) {
        if (quake2Pieces[pieceNumber].framesInAir >= 7 && (thisDarkening = (quake2Pieces[pieceNumber].framesInAir - 7) * 0x60606) > 0x808080) {
            continue;
        }
        *(Block8 *)((char *)work + 172) = *(Block8 *)((char *)quake2Pieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 140) = *(Block8 *)((char *)corners + curFace->corner0);
        work->corner0X -= work->middleX;
        work->corner0Y -= work->middleY;
        work->corner0Z -= work->middleZ;
        *(Block8 *)((char *)work + 148) = *(Block8 *)((char *)corners + curFace->corner1);
        work->corner1X -= work->middleX;
        work->corner1Y -= work->middleY;
        work->corner1Z -= work->middleZ;
        *(Block8 *)((char *)work + 156) = *(Block8 *)((char *)corners + curFace->corner2);
        work->corner2X -= work->middleX;
        work->corner2Y -= work->middleY;
        work->corner2Z -= work->middleZ;
        *(Block8 *)((char *)work + 164) = *(Block8 *)((char *)corners + curFace->corner3);
        work->corner3X -= work->middleX;
        work->corner3Y -= work->middleY;
        work->corner3Z -= work->middleZ;
        work->pieceX = work->middleX;
        work->pieceZ = work->middleZ;
        if (quake2Pieces[pieceNumber].startFrame < time) {
            work->pieceY = work->middleY + quake2Pieces[pieceNumber].height;
            if (!battlePaused) {
                quake2Pieces[pieceNumber].turnX += quake2Pieces[pieceNumber].turnStepX;
                quake2Pieces[pieceNumber].turnZ += quake2Pieces[pieceNumber].turnStepZ;
                quake2Pieces[pieceNumber].height -= quake2Pieces[pieceNumber].riseSpeed;
                quake2Pieces[pieceNumber].framesInAir++;
            }
        } else {
            work->pieceY = work->middleY;
        }
        BuildQuake2PieceTurn((PsxShortVector *)(pieceNumber * 24 + (int)&quake2Pieces[0].turnX), (Quake2TurnMatrix *)((int)work + 70));
        PsxCompMatrix((PsxMatrix *)((int)work + 40), (char *)((int)work + 70), (PsxMatrixNode *)((int)work + 70));
        PsxApplyMatrix((PsxMatrix *)((int)work + 40), (EffectScratchVector *)((int)work + 132), (PsxVectorResult *)((int)work + 116));
        work->pieceX += work->effectX;
        work->pieceY += work->effectY;
        work->pieceZ += work->effectZ;
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 70));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 70));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 140), (TracedPoint *)((int)work + 148), (TracedPoint *)((int)work + 156));
        GteTransformTriangle();
        nextPacket->tag = nextPacket->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)nextPacket + 7) = 44;
        if (quake2Pieces[pieceNumber].framesInAir < 7) {
            nextPacket->colour = fullColour;
        } else {
            nextPacket->colour = fullColour - thisDarkening | 0x2e000000;
        }
        nextPacket->uv1 = curFace->uv1 | work->textureBits;
        nextPacket->uv0 = curFace->uv0;
        nextPacket->uv2 = curFace->uv2;
        nextPacket->uv3 = curFace->uv3;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 164));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)nextPacket);
        }
    }
    work->pieceIndex = pieceNumber;
    work->packet = nextPacket;
    return (int *)curFace;
}

/* WHAT IT DOES: Draws a stone thrown up by Quake2.
 * HOW: Faces the camera and shows one of the pictures of the stone texture. Flies up and is
 *      pulled down. From frame 4 it is drawn see-through from the second stone texture and gets
 *      darker by 32 each frame; it ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058720B ff7 DrawQuake2Stone */
void DrawQuake2Stone(void)
{
    RisingSpriteTask *task;
    int colourWord;

    task = (RisingSpriteTask *)&effectTasks[currentEffectTask];
    quake2StoneTextureLeft = task->pictureFrame;
    quake2StoneMatrix = task->size;
    quake2StoneHeight = task->size;
    PlaceBillboard((EffectScratchVector *)((int)task + 4), -(task->size >> 4), (PsxMatrix *)&quake2StoneMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&quake2StoneMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&quake2StoneMatrix);
    if (task->frame > 3) {
        colourWord = 0x2e808080;
        colourWord -= (task->frame - 4) * 0x202020;
        quake2StoneColour = colourWord;
        quake2StoneTexture = GetSpriteOfSet(3, quake2Drawings);
    } else {
        quake2StoneTexture = GetSpriteOfSet(2, quake2Drawings);
    }
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)quake2StoneRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->y += task->speedY;
        task->speedY += task->accelerationY;
        task->frame++;
        if (task->frame > 7) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a flash of light that lies flat on the ground.
 * HOW: A square of 5120 units a side. It has its full size for two frames, half the size for
 *      one and none at all on the last.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058736A ff7 DrawQuake2GroundFlash */
void DrawQuake2GroundFlash(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int cornerFlag;
    EffectTask *task;
    s16 theFourthCorner[2];
    s16 curCornerDz;
    int flashScale;
    s16 oneCornerC[2];
    s16 oneThirdCornerZ;
    s16 myCornerB[2];
    s16 cornerBz;
    PsxQuadShorts *curPacket;
    s16 oneCornerA[2];
    s16 curCornerAz;
    int oneModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    DrawingList *theAverageDepth;
    int screenDepth[2];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)oneModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = task->x;
    *(int *)((char *)oneMatrixShift + 6) = task->y;
    *(int *)((char *)matrixDepth + 2) = task->z;
    flashScale = 0x1000;
    if (task->frame >= 1) {
        flashScale -= (task->frame - 1) * 0x800;
    }
    scaleX = flashScale;
    curScaleY = flashScale;
    scaleZ = flashScale;
    PsxScaleMatrix((PsxMatrix *)oneModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)oneModelMatrix, (PsxMatrixNode *)oneModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)oneModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)oneModelMatrix);
    UpdateGteMatrices();
    curPacket = (PsxQuadShorts *)GetPrimitiveBuffer();
    oneCornerA[0] = 0xf600;
    oneCornerA[1] = 0;
    curCornerAz = 0xa00;
    myCornerB[0] = 0xa00;
    myCornerB[1] = 0;
    cornerBz = 0xa00;
    oneCornerC[0] = 0xf600;
    oneCornerC[1] = 0;
    oneThirdCornerZ = 0xf600;
    theFourthCorner[0] = 0xa00;
    theFourthCorner[1] = 0;
    curCornerDz = 0xf600;
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, quake2Drawings));
    theAverageDepth = PsxRotAverage4((QuadCorners *)oneCornerA, (SmokeEffectTask *)myCornerB, (TrailEdge *)oneCornerC, (SmokeEffectTask *)theFourthCorner, (int)screenDepth, &cornerFlag);
    curPacket->tag = curPacket->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)curPacket + 7) = 44;
    curPacket->colour = 0x2e808080;
    curPacket->texturePage = 45;
    curPacket->palette = 0x7888;
    curPacket->uv0 = 0x8000;
    curPacket->uv1 = 0x8080;
    curPacket->uv2 = 0xff00;
    curPacket->uv3 = 0xff80;
    DrawPsxPrimitive((PsxPacket *)curPacket);
    if (task->frame >= 3) {
        task->state = 0xffff;
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a ring of light round the targets that turns and grows in height.
 * HOW: The width stays the same, a reach of 2500 drawing the model as it is. The height grows
 *      each frame up to full. It turns by 32 each frame. When its time is over it fades for 8
 *      frames and ends. A second model can be chosen, but no ring asks for it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058756D ff7 DrawQuake2LightRing */
void DrawQuake2LightRing(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    int curValue;
    int thisModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = task->stepY + task->stepZ;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)thisModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = task->x;
    *(int *)((char *)oneMatrixShift + 6) = task->y;
    *(int *)((char *)matrixDepth + 2) = task->z;
    curValue = (task->valueB << 12) / 0x9c4;
    scaleX = curValue;
    curScaleY = task->stepC;
    scaleZ = curValue;
    PsxScaleMatrix((PsxMatrix *)thisModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisModelMatrix, (PsxMatrixNode *)thisModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisModelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    request->model = task->valueC ? GetDrawingOfSet(7, quake2Drawings) : GetDrawingOfSet(6, quake2Drawings);
    if (task->frame > task->stepX) {
        curValue = (task->frame - task->stepX) * 16;
        if (curValue > 128) {
            curValue = 128;
        }
        request->fade -= curValue;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= task->stepX + 8) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepY -= 32;
        task->stepC += task->valueD;
        if (task->stepC > 0x1000) {
            task->stepC = 0x1000;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Directs Quake2 on one target: two rings of light, then the ground that rises.
 * HOW: Frames 1 and 5 start a ring of light, frame 18 the ground. The task ends on the frame
 *      after that. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058779F ff7 RunQuake2OnOne */
void RunQuake2OnOne(void)
{
    MovingEffectTask *director;
    MovingEffectTask *part;

    if (battlePaused) {
    } else {
        director = (MovingEffectTask *)&effectTasks[currentEffectTask];
        switch (director->stepX) {
        case 0:
            if (director->frame < 1) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 23;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 256;
            part->valueB = director->valueB;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 186;
            part->stepD = 0;
            break;
        case 1:
            if (director->frame < 5) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2LightRing)];
            part->stepX = 26;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = 0x900;
            part->valueB = director->valueB;
            part->valueC = 0;
            part->stepC = 0;
            part->valueD = 195;
            part->stepD = 0;
            break;
        case 2:
            if (director->frame < 18) {
                break;
            }
            director->stepX++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake2RisingGround)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->valueB = 0;
            part->valueC = director->valueB / 6;
            break;
        default:
            director->state = 0xffff;
        }
        director->frame++;
    }
}

/* WHAT IT DOES: Draws the ground of the small Quake2, which rises under the target and sinks
 *      back.
 * HOW: Grows for 6 frames, stands still, and shrinks from frame 18, when the hit is shown. The
 *      task ends on frame 24. A size of 1900 draws the model as it is.
 * Entry: none; reads the running effect task and quake2Targets.
 * Exit: nothing. */
/* @implements 0x005879C0 ff7 DrawQuake2RisingGround */
void DrawQuake2RisingGround(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *ground;
    int curValue;
    int thisModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ground = (ShownEffectTask *)&effectTasks[currentEffectTask];
    angleZ = 0;
    theTurn[1] = angleZ;
    theTurn[0] = theTurn[1];
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)thisModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = ground->x;
    *(int *)((char *)oneMatrixShift + 6) = ground->y;
    *(int *)((char *)matrixDepth + 2) = ground->z;
    curValue = (ground->valueB << 12) / 0x76c;
    curValue = curValue < 0 ? 0 : curValue > 0x1000 ? 0x1000 : curValue;
    scaleZ = curValue;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisModelMatrix, (ScaleWork *)&scaleX);
    if (!battlePaused) {
        if (ground->frame < 6) {
            ground->valueB += ground->valueC;
        } else if (ground->frame >= 18) {
            ground->valueB -= ground->valueC;
        }
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisModelMatrix, (PsxMatrixNode *)thisModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisModelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    request->model = GetDrawingOfSet(8, quake2Drawings);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (ground->frame >= 24) {
        ground->state = 0xffff;
    }
    if (!battlePaused) {
        if (ground->frame == 18) {
            for (curValue = 0; curValue < 10; curValue++) {
                if (quake2Targets & 1 << curValue) {
                    ShowTargetHit(curValue);
                }
            }
        }
        ground->frame++;
    }
}
