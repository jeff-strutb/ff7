#include "game.h"

/* WHAT IT DOES: Loads the models, the pictures and the sounds for the spell Quake3.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four lights, the dust and seven pictures from the folder magic/queig with keep kind
 *      0. The rock itself is not in the set: it is part of the program.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00581CC0 ff7 LoadQuake3Effect */
void LoadQuake3Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !quake3Drawings) {
        myDrawingCount = 12;
        drawings = quake3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/queig", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&quake3Drawings, (void *)resourcePart);
        LoadSoundSets(quake3Sounds);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Quake3.
 * HOW: Only calls the function that does it.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00581D61 ff7 StartQuake3Effect */
void StartQuake3Effect(int targets, int user)
{
    StartQuake3Tasks(targets, user);
}

/* WHAT IT DOES: Loads what Quake3 needs, starts the task that sets it up and keeps the targets.
 * HOW: Clears the steps between the two shapes of the rock. One more task changes the packet
 *      buffer of the effects each frame.
 * Entry: the mask of the targets and the actor that casts the spell, which is not used.
 * Exit: quake3Targets is set. */
/* @implements 0x00581D76 ff7 StartQuake3Tasks */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartQuake3Tasks(int targets, int user)
{
    memset(quake3ShapeSteps, 0, 776);
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadQuake3Effect();
    StartEffectTask((int)SetUpQuake3);
    quake3Targets = targets;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Task that chooses between the small Quake3 for one target and the large one for
 *      several, and ends itself.
 * HOW: Counts the targets and keeps the first one. For one target the rock comes out of the
 *      ground below it, as wide as its body plus 512, 1900 at most. For several it stands in
 *      the middle of them with a width of 2048 and with a set of sounds of its own, and its
 *      pieces will fall faster. Then the pieces are prepared and the rock gets its first shape.
 * Entry: none; reads quake3Targets and the running effect task.
 * Exit: nothing. */
/* @implements 0x00581DCD ff7 SetUpQuake3 */
void SetUpQuake3(void)
{
    MovingEffectTask *task;
    int firstTarget;
    int thisTargetCount;
    EffectScratchWork *work;
    int slot;

    slot = 0;
    for (thisTargetCount = 0; slot < 10; slot++) {
        if (quake3Targets & 1 << slot) {
            thisTargetCount++;
            if (thisTargetCount == 1) {
                firstTarget = slot;
            }
        }
    }
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)quake3RockModel;
    work->y = (int)quake3LastShape;
    if (thisTargetCount == 1) {
        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunQuake3OnOne)];
        task->stepX = 0;
        GetActorBonePosition(firstTarget, battleActorStates[firstTarget].centerPart, (PointWork *)((int)task + 4));
        task->y = 0;
        task->valueB = battleActorStates[firstTarget].bodyRadius + 512;
        if (task->valueB > 0x76c) {
            task->valueB = 0x76c;
        }
        work->secondY = 11;
        work->secondZ = 8;
        PlayEffectSound(32, GetTargetsSoundPan(quake3Targets), 88);
    } else {
        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunQuake3OnMany)];
        task->target = 0;
        task->stepX = 0;
        GetTargetsCentre(quake3Targets, (PointWork *)((int)task + 4));
        task->valueB = 0x800;
        work->secondY = 11;
        work->secondZ = 16;
        PlayEffectSound(33, GetTargetsSoundPan(quake3Targets), 0);
    }
    PrepareQuake3Pieces(work);
    SetQuake3RockPoints((int)quake3FirstShape);
}

/* WHAT IT DOES: Prepares the fall of every face of the rock: its two kinds of faces, one after
 *      the other.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. Each kind is worked through by its own function, which returns where the next
 *      one starts. The pieces are numbered through both kinds.
 * Entry: a work area: x is the model, y the points of the rock's last shape, secondY the frames
 *        over which the pieces come off, secondZ their least speed.
 * Exit: quake3Pieces is filled; thirdY of the work area is the number of pieces. */
/* @implements 0x00581FB2 ff7 PrepareQuake3Pieces */
void PrepareQuake3Pieces(EffectScratchWork *work)
{
    DrawingList *corners;
    Quake3FaceCorners *faces;

    corners = (DrawingList *)work->y;
    faces = (Quake3FaceCorners *)(4 + work->x + *(int *)work->x);
    work->thirdY = 0;
    faces = PrepareQuake3Triangles(work, corners, (int *)faces);
    faces = PrepareQuake3Quads(work, corners, (int *)faces);
}

/* WHAT IT DOES: Prepares the fall of the triangles of the rock.
 * HOW: Notes the middle of the three corners. The square of its height, against a height of
 *      7000, gives the frame the piece comes off, so the rock breaks from the foot upwards. The
 *      turn about x and z is a random number of up to 112 a frame either way; the one about z
 *      is above 0 most of the time, because its sign hangs on three bits together. The speed is
 *      the frame it comes off plus the least speed, three or four times. A record of a triangle
 *      has 16 bytes.
 * Entry: the work area, the corners and the list of triangles with its count in front.
 * Exit: the end of the list; the number of the next piece is kept in the work area. */
/* @implements 0x00582010 ff7 PrepareQuake3Triangles */
Quake3FaceCorners *PrepareQuake3Triangles(EffectScratchWork *work, DrawingList *corners, int *faceList)
{
    int myFaceCount;
    DrawingList *myLeastSpeed;
    int thisHeightDivisor;
    int randomBits;
    int thisPiece;
    int i;
    PsxShortVector *vertex;
    int sumZ;
    int sumY;
    int sumX;
    Quake3FaceCorners *face;

    myFaceCount = *faceList & 0xffff;
    thisPiece = work->thirdY;
    myLeastSpeed = (DrawingList *)work->secondZ;
    face = (Quake3FaceCorners *)((int)faceList + 4);
    thisHeightDivisor = 0x2ebae40 / work->secondY;
    for (i = 0; i < myFaceCount; i++) {
        vertex = (PsxShortVector *)((int)corners + face->corner0);
        sumX = vertex->x;
        sumY = vertex->y;
        sumZ = vertex->z;
        vertex = (PsxShortVector *)((int)corners + face->corner1);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)((int)corners + face->corner2);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        quake3Pieces[thisPiece].middleX = sumX;
        quake3Pieces[thisPiece].middleY = sumY;
        quake3Pieces[thisPiece].middleZ = sumZ;
        sumY = sumY * sumY / thisHeightDivisor;
        quake3Pieces[thisPiece].startFrame = sumY;
        quake3Pieces[thisPiece].framesFalling = 0;
        quake3Pieces[thisPiece].turnZ = 0;
        quake3Pieces[thisPiece].turnY = 0;
        quake3Pieces[thisPiece].turnX = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            quake3Pieces[thisPiece].turnStepX = (randomBits & 7) * 16;
        } else {
            quake3Pieces[thisPiece].turnStepX = -((randomBits & 7) * 16);
        }
        quake3Pieces[thisPiece].fallen = 0;
        if (randomBits & 0x204080) {
            quake3Pieces[thisPiece].turnStepZ = (randomBits >> 3 & 7) * 16;
        } else {
            quake3Pieces[thisPiece].turnStepZ = -((randomBits >> 3 & 7) * 16);
        }
        quake3Pieces[thisPiece].fallSpeed = (sumY + (int)myLeastSpeed) * ((randomBits & 1) + 3);
        thisPiece++;
        face += 2;
    }
    work->thirdY = thisPiece;
    return face;
}

/* WHAT IT DOES: Prepares the fall of the faces with four corners of the rock.
 * HOW: As for the triangles, but with the middle of four corners, records of 20 bytes, and a
 *      height of 3250, which is that of the rock.
 * Entry: the work area, the corners and the list of faces with its count in front.
 * Exit: the end of the list; the number of the next piece is kept in the work area. */
/* @implements 0x005822A8 ff7 PrepareQuake3Quads */
Quake3FaceCorners *PrepareQuake3Quads(EffectScratchWork *work, DrawingList *corners, int *faceList)
{
    int myFaceCount;
    DrawingList *myLeastSpeed;
    int thisHeightDivisor;
    int randomBits;
    int thisPiece;
    int i;
    PsxShortVector *vertex;
    int sumZ;
    int sumY;
    int sumX;
    Quake3FaceCorners *face;

    myFaceCount = *faceList & 0xffff;
    thisPiece = work->thirdY;
    myLeastSpeed = (DrawingList *)work->secondZ;
    face = (Quake3FaceCorners *)((int)faceList + 4);
    thisHeightDivisor = 10562500 / work->secondY;
    for (i = 0; i < myFaceCount; i++) {
        vertex = (PsxShortVector *)((int)corners + face->corner0);
        sumX = vertex->x;
        sumY = vertex->y;
        sumZ = vertex->z;
        vertex = (PsxShortVector *)((int)corners + face->corner1);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)((int)corners + face->corner2);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)((int)corners + face->corner3);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        quake3Pieces[thisPiece].middleX = sumX;
        quake3Pieces[thisPiece].middleY = sumY;
        quake3Pieces[thisPiece].middleZ = sumZ;
        sumY = sumY * sumY / thisHeightDivisor;
        quake3Pieces[thisPiece].startFrame = sumY;
        quake3Pieces[thisPiece].framesFalling = 0;
        quake3Pieces[thisPiece].turnZ = 0;
        quake3Pieces[thisPiece].turnY = 0;
        quake3Pieces[thisPiece].turnX = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            quake3Pieces[thisPiece].turnStepX = (randomBits & 7) * 16;
        } else {
            quake3Pieces[thisPiece].turnStepX = -((randomBits & 7) * 16);
        }
        quake3Pieces[thisPiece].fallen = 0;
        if (randomBits & 0x204080) {
            quake3Pieces[thisPiece].turnStepZ = (randomBits >> 3 & 7) * 16;
        } else {
            quake3Pieces[thisPiece].turnStepZ = -((randomBits >> 3 & 7) * 16);
        }
        quake3Pieces[thisPiece].fallSpeed = (sumY + (int)myLeastSpeed) * ((randomBits & 1) + 3);
        thisPiece++;
        *(int *)&face += 20;
    }
    work->thirdY = thisPiece;
    return face;
}

/* WHAT IT DOES: Gives the rock of Quake3 a shape.
 * HOW: Copies 97 points into the model.
 * Entry: the points of the shape.
 * Exit: nothing. */
/* @implements 0x00582580 ff7 SetQuake3RockPoints */
void SetQuake3RockPoints(int shape)
{
    int modelPoints;
    int i;

    modelPoints = (int)quake3RockPoints;
    for (i = 0; i < 97; i++) {
        ((Block8 *)modelPoints)[i] = ((Block8 *)shape)[i];
    }
}

/* WHAT IT DOES: Leads Quake3 on several targets: lights that turn, flashes on the ground, then
 *      the rock.
 * HOW: Twelve lights start between frames 1 and 19, with turns and sizes from tables. Seven
 *      flashes start between frames 5 and 15 at places from a table. On frame 12 the rock
 *      starts, together with the dust, and the way from its first to its last shape is worked
 *      out. The task ends after the last light. It halts while the battle is paused.
 * Entry: none; reads the running effect task: stepX is the next light, target the next flash,
 *        valueB the width.
 * Exit: nothing. */
/* @implements 0x005825C7 ff7 RunQuake3OnMany */
void RunQuake3OnMany(void)
{
    ShownEffectTask *dust;
    MovingEffectTask *director;
    MovingEffectTask *part;

    if (battlePaused) {
    } else {
        director = (MovingEffectTask *)&effectTasks[currentEffectTask];
        switch (director->stepX) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (director->frame < quake3ManyLightFrames[director->stepX]) {
                break;
            }
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3Light)];
            part->stepX = 0;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = quake3ManyLightTurns[director->stepX];
            part->valueB = (director->valueB * quake3ManyLightSizes[director->stepX] >> 12 << 12) / 0x9c4;
            part->valueC = director->stepX & 3;
            part->valueD = part->valueB / 7;
            director->stepX++;
            break;
        default:
            director->state = 0xffff;
        }
        switch (director->target) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (director->frame < quake3FlashFrames[director->target]) {
            } else {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3GroundFlash)];
                part->x = director->x + quake3FlashOffsetsX[director->target];
                part->y = 0;
                part->z = director->z + quake3FlashOffsetsZ[director->target];
                director->target++;
            }
        }
        if (director->frame == 12) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3LargeRock)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->valueB = 0;
            part->valueC = director->valueB / 12;
            part->stepC = 0;
            part->valueD = 0x400;
            MakeQuake3ShapeSteps((Quake3FirstPoint *)quake3FirstShape, (Quake3LastPoint *)quake3LastShape, (Quake3ShapeStep *)quake3ShapeSteps);
            dust = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3Dust)];
            *(Block8 *)((char *)dust + 4) = *(Block8 *)((char *)director + 4);
            dust->valueB = part->valueC;
            dust->valueC = part->valueC + (part->valueC >> 1);
        }
        director->frame++;
    }
}

/* WHAT IT DOES: Draws the dust that rolls out from the rock of Quake3.
 * HOW: It spreads by the same step each frame and sinks from its full height to nothing in 12
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00582894 ff7 DrawQuake3Dust */
void DrawQuake3Dust(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *dust;
    int notUsed[2];
    int dustHeight;
    int widthKept;
    int oneModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    dust = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)oneModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = dust->x;
    *(int *)((char *)oneMatrixShift + 6) = dust->y;
    *(int *)((char *)matrixDepth + 2) = dust->z;
    widthKept = dust->valueB * 0x800 / 0x5aa;
    dustHeight = 0x1000 - dust->frame * 341;
    scaleX = widthKept;
    curScaleY = dustHeight;
    scaleZ = widthKept;
    PsxScaleMatrix((PsxMatrix *)oneModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)oneModelMatrix, (PsxMatrixNode *)oneModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)oneModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)oneModelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, quake3Drawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (dust->frame >= 12) {
        dust->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        dust->valueB += dust->valueC;
        dust->frame++;
    }
}

/* WHAT IT DOES: Works out the way of every point from the first shape of the rock to the last.
 * HOW: Takes the difference of the 97 points.
 * Entry: the first shape, the last shape and the room for the differences.
 * Exit: the differences are filled in. */
/* @implements 0x00582A29 ff7 MakeQuake3ShapeSteps */
void MakeQuake3ShapeSteps(Quake3FirstPoint *fromShape, Quake3LastPoint *toShape, Quake3ShapeStep *steps)
{
    int i;

    for (i = 0; i < 97; i++) {
        steps[i].stepX = toShape[i].x - fromShape[i].x;
        steps[i].stepY = toShape[i].y - fromShape[i].y;
        steps[i].stepZ = toShape[i].z - fromShape[i].z;
    }
}

/* WHAT IT DOES: Draws the rock of the large Quake3: it spreads flat, shoots up, and breaks into
 *      pieces.
 * HOW: For 12 frames it grows in width and lies nearly flat, and throws up four stones a frame
 *      at random places. Up to frame 16 it rises to its full height. From frame 15 to frame 19
 *      its points move to the last shape. From frame 26 it is drawn face by face as it falls,
 *      and the hit shows on every target on that frame. The task ends on frame 45. While the
 *      battle is paused it only draws.
 * Entry: none; reads the running effect task and quake3Targets.
 * Exit: nothing. */
/* @implements 0x00582AB1 ff7 DrawQuake3LargeRock */
void DrawQuake3LargeRock(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *rock;
    ShownEffectTask *theStone;
    int firstPicture;
    int i;
    PieceDrawWork *theWork;
    int spread;
    int modelMatrix[4];
    int theMatrixShift[2];
    int curShiftZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    rock = (ShownEffectTask *)&effectTasks[currentEffectTask];
    spread = (rock->valueB << 12) / 0x5aa;
    if (rock->frame < 12) {
        i = 16;
    } else if (rock->frame < 16) {
        i = spread - spread / 4 * (16 - rock->frame);
    } else {
        i = spread;
    }
    if (rock->frame < 26) {
        angleZ = 0;
        theTurn[1] = angleZ;
        theTurn[0] = theTurn[1];
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)theMatrixShift + 2) = rock->x;
        *(int *)((char *)theMatrixShift + 6) = rock->y;
        *(int *)((char *)curShiftZ + 2) = rock->z;
        scaleX = spread;
        curScaleY = i;
        scaleZ = spread;
        PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        UpdateGteMatrices();
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = (DrawingList *)quake3RockModel;
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(8, quake3Drawings));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(9, quake3Drawings));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(10, quake3Drawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(11, quake3Drawings));
        effectPacketPointer = (PsxTexturedPacket *)DrawQuake3Rock(request, battleOrderingTable + 112, 12, (int)effectPacketPointer);
    } else {
        theWork = (PieceDrawWork *)GetScratchpad(0);
        theWork->model = (DrawingList *)quake3RockModel;
        theWork->orderingTable = battleOrderingTable + 112;
        theWork->depthShift = 12;
        theWork->packet = (PsxFacePacket *)effectPacketPointer;
        theWork->fadeStart = 3;
        *(Block30 *)((char *)theWork + 44) = *(Block30 *)battleCameraMatrix;
        theWork->pieceScaleZ = spread;
        theWork->pieceScaleY = spread;
        theWork->pieceScaleX = spread;
        *(Block8 *)((char *)theWork + 166) = *(Block8 *)((char *)rock + 4);
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(8, quake3Drawings));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(9, quake3Drawings));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(10, quake3Drawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(11, quake3Drawings));
        effectPacketPointer = DrawQuake3Pieces(theWork, rock->frame - 26);
    }
    if (rock->frame >= 45) {
        rock->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (rock->frame == 26) {
            for (spread = 0; spread < 10; spread++) {
                if (quake3Targets & 1 << spread) {
                    ShowTargetHit(spread);
                }
            }
        }
        if (rock->frame < 12) {
            rock->valueB += rock->valueC;
            firstPicture = rand() % 4;
            spread = rock->valueB >> 1;
            for (i = 0; i < 4; i++) {
                theStone = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3Stone)];
                theStone->x = rock->x + rand() % (spread * 2) - spread;
                theStone->y = rock->y - rand() % (spread >> 3);
                theStone->z = rock->z + rand() % (spread * 2) - spread;
                theStone->valueB = (firstPicture + i & 3) * 32;
                theStone->valueC = rand() % 4 * 0x555 + 0x800;
                theStone->stepC = theStone->valueB + rock->frame * 2 + (-384);
                theStone->valueD = rand() % 12 + rock->frame + 12;
                theStone->valueB += 128;
            }
        } else if (rock->frame >= 15 && rock->frame < 20) {
            SetQuake3RockPoints((int)quake3FirstShape);
            BlendQuake3RockPoints((Quake3RockPoint *)quake3RockPoints, (Quake3ShapeStep *)quake3ShapeSteps, 97, rock->stepC);
            rock->stepC += rock->valueD;
            if (rock->stepC > 0x1000) {
                rock->stepC = 0x1000;
            }
        }
        rock->frame++;
    }
}

/* WHAT IT DOES: Draws the whole rock of Quake3, face by face.
 * HOW: The faces stand after the points in four lists, each with its count: textured with three
 *      corners, textured with four, shaded with three and shaded with four. The corners of the
 *      next face are read before the present one is drawn. Faces behind the eye are left out,
 *      and so are faces turned away unless flag 0x20 is set. With flag 0x80 a textured face
 *      takes the grey of its own record; without it a face with four corners takes the fade as
 *      its grey, and one with three corners uses a colour word that no one has set. Flag 8 adds
 *      the face to the picture. The rock has only textured faces.
 * Entry: the drawing request, the depth table, the depth shift and the next packet; the last
 *        three are not used.
 * Exit: the next free packet. */
/* @implements 0x00583037 ff7 DrawQuake3Rock */
PsxShadedQuad *DrawQuake3Rock(ModelDrawRequest *request, int orderingTable, int depthShift, int packet)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    Quake3RockFace *thisFace;
    PsxShadedQuad *myShadedQuad;
    int gteFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int theGrey[2];
    int count;
    TracedPoint *thisCorner2;
    int vertices;
    s16 myTexturePage;
    TracedPoint *corner1Used;
    int unused;
    ScratchCorners *corner0;

    vertices = (int)request->model + 4;
    thisFace = (Quake3RockFace *)(vertices + *(int *)request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 2;
    myTexturePage = thisFace->corner0 & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + *(s16 *)((char *)thisFace + 16));
        corner1Used = (TracedPoint *)(vertices + *(s16 *)((char *)thisFace + 18));
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerA);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                texturedTriangle->uv0 = thisFace->uvOrColour0;
                texturedTriangle->uv1 = thisFace->uvOrColour1;
                texturedTriangle->uv2 = *(s16 *)((char *)thisFace + 14);
                texturedTriangle->texturePage = myTexturePage;
                if (request->flags & 0x80) {
                    theGrey[0] = thisFace->corner3OrGrey & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = theGrey[0];
                    }
                } else {
                    texturedTriangle->colour = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&thisFace += 16;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    texturedQuad = texturedTriangle;
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->corner3OrGrey));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = thisFace->uvOrColour0;
                texturedQuad->uv1 = thisFace->uvOrColour1;
                texturedQuad->uv2 = *(s16 *)((char *)thisFace + 14);
                texturedQuad->uv3 = thisFace->uv3OrColour2;
                texturedQuad->texturePage = myTexturePage;
                if (request->flags & 0x80) {
                    theGrey[0] = *(s16 *)((char *)thisFace + 18) & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = theGrey[0];
                    }
                } else {
                    theGrey[0] = request->fade & 0xff;
                    texturedQuad->colour = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = thisFace->uvOrColour0;
                    shadedTriangle->colour1 = thisFace->uvOrColour1;
                    shadedTriangle->colour2 = thisFace->uv3OrColour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    myShadedQuad = shadedTriangle;
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerC);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerD);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerE);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->corner3OrGrey));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myShadedQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)thisFace + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                } else {
                    myShadedQuad->colour0 = thisFace->uvOrColour0;
                    myShadedQuad->colour1 = thisFace->uvOrColour1;
                    myShadedQuad->colour2 = thisFace->uv3OrColour2;
                    myShadedQuad->colour3 = *(int *)((char *)thisFace + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)myShadedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&thisFace += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Moves the points of the rock of Quake3 part of the way to its last shape.
 * HOW: Adds a share of the difference to each point.
 * Entry: the points, the differences, the number of points and the share, 0x1000 being all of
 *        it.
 * Exit: the points are changed. */
/* @implements 0x00583843 ff7 BlendQuake3RockPoints */
void BlendQuake3RockPoints(Quake3RockPoint *points, Quake3ShapeStep *steps, int pointCount, int share)
{
    int i;

    for (i = 0; i < pointCount; i++) {
        points[i].x += steps[i].stepX * share >> 12;
        points[i].y += steps[i].stepY * share >> 12;
        points[i].z += steps[i].stepZ * share >> 12;
    }
}

/* WHAT IT DOES: Draws all pieces of the broken rock.
 * HOW: Takes the texture page of the model, then draws the triangles and the faces with four
 *      corners.
 * Entry: the work area with the model, the camera matrix and the place of the effect; the time
 *        of the pieces in frames.
 * Exit: the next free packet. */
/* @implements 0x005838EC ff7 DrawQuake3Pieces */
PsxTexturedPacket *DrawQuake3Pieces(PieceDrawWork *work, int time)
{
    int corners;
    int *faces;

    corners = (int)work->model + 4;
    faces = (int *)(corners + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    faces = DrawQuake3Triangles(work, corners, faces, time);
    faces = DrawQuake3Quads(work, corners, faces, time);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the pieces of the broken rock with three corners.
 * HOW: The corners are taken from the middle of the piece, so that it turns about itself. A
 *      piece whose starting frame has passed turns and falls. After three frames it adds to the
 *      picture and gets darker by 10 each frame, until it is no longer drawn. Pieces stand
 *      still while the battle is paused.
 * Entry: the work area, the corners, the list of triangles with its count in front, and the
 *        time of the pieces in frames.
 * Exit: the end of the list; the work area keeps the next packet and the next piece. */
/* @implements 0x00583964 ff7 DrawQuake3Triangles */
int *DrawQuake3Triangles(PieceDrawWork *work, int corners, int *faceList, int time)
{
    int myFaceCount;
    int thisDarkening;
    int pieceNumber;
    int index;
    int oneRockScale;
    PsxFacePacket *nextPacket;
    int fadeFrame;
    Quake3Triangle *triangle;
    int tableShift;
    int fullColour;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->pieceIndex;
    thisDarkening = 0;
    tableShift = 14 - work->depthShift;
    fullColour = 0x24808080;
    oneRockScale = work->pieceScaleX;
    fadeFrame = work->fadeStart;
    triangle = (Quake3Triangle *)((int)faceList + 4);
    nextPacket = (PsxFacePacket *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, pieceNumber++, triangle++) {
        if (quake3Pieces[pieceNumber].framesFalling >= fadeFrame && (thisDarkening = (quake3Pieces[pieceNumber].framesFalling - fadeFrame) * 0xa0a0a) > 0x808080) {
            continue;
        }
        *(Block8 *)((char *)work + 206) = *(Block8 *)((char *)quake3Pieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 174) = *(Block8 *)((char *)corners + triangle->corner0);
        work->corner0X -= work->centerX;
        work->corner0Y -= work->centerY;
        work->corner0Z -= work->centerZ;
        *(Block8 *)((char *)work + 182) = *(Block8 *)((char *)corners + triangle->corner1);
        work->corner1X -= work->centerX;
        work->corner1Y -= work->centerY;
        work->corner1Z -= work->centerZ;
        *(Block8 *)((char *)work + 190) = *(Block8 *)((char *)corners + triangle->corner2);
        work->corner2X -= work->centerX;
        work->corner2Y -= work->centerY;
        work->corner2Z -= work->centerZ;
        work->offsetA = (work->centerX * oneRockScale >> 12) + work->originX;
        work->offsetB = (work->centerY * oneRockScale >> 12) + work->originY;
        work->offsetC = (work->centerZ * oneRockScale >> 12) + work->originZ;
        if (quake3Pieces[pieceNumber].startFrame < time) {
            work->offsetB += quake3Pieces[pieceNumber].fallen;
            if (!battlePaused) {
                quake3Pieces[pieceNumber].turnX += quake3Pieces[pieceNumber].turnStepX;
                quake3Pieces[pieceNumber].turnZ += quake3Pieces[pieceNumber].turnStepZ;
                quake3Pieces[pieceNumber].fallen += quake3Pieces[pieceNumber].fallSpeed;
                quake3Pieces[pieceNumber].framesFalling++;
            }
        }
        BuildQuake3PieceMatrix((PsxShortVector *)(pieceNumber * 24 + (int)&quake3Pieces[0].turnX), (Quake3PieceMatrix *)((int)work + 74), (Quake3PieceScale *)((int)work + 134));
        PsxCompMatrix((PsxMatrix *)((int)work + 44), (char *)((int)work + 74), (PsxMatrixNode *)((int)work + 74));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 74));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 74));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 174), (TracedPoint *)((int)work + 182), (TracedPoint *)((int)work + 190));
        GteTransformTriangle();
        nextPacket->tag = nextPacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)nextPacket + 7) = 36;
        if (quake3Pieces[pieceNumber].framesFalling < fadeFrame) {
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

/* WHAT IT DOES: Makes the matrix of a piece from its three angles and its size.
 * HOW: Turns about z first, then y, then x, in numbers of 1/4096, and scales each column. Uses
 *      the effect's own sine table.
 * Entry: the three angles, the matrix to fill and the three scales.
 * Exit: the matrix is filled in. */
/* @implements 0x00583E53 ff7 BuildQuake3PieceMatrix */
void BuildQuake3PieceMatrix(PsxShortVector *angles, Quake3PieceMatrix *matrix, Quake3PieceScale *scales)
{
    int sizeZHeld;
    int ownSizeY;
    int sizeX;
    int sinZUsed;
    int cosZ;
    int negativeSinY;
    int cosineY;
    int sinX;
    int theCosX;

    theCosX = GetQuake3Cosine(angles->x);
    cosineY = GetQuake3Cosine(angles->y);
    cosZ = GetQuake3Cosine(angles->z);
    sinX = GetQuake3Sine(angles->x);
    negativeSinY = -GetQuake3Sine(angles->y);
    sinZUsed = GetQuake3Sine(angles->z);
    sizeX = scales->scaleX;
    ownSizeY = scales->scaleY;
    sizeZHeld = scales->scaleZ;
    matrix->m00 = (cosZ * cosineY >> 12) * sizeX >> 12;
    matrix->m10 = ((sinZUsed * theCosX >> 12) - ((cosZ * negativeSinY >> 12) * sinX >> 12)) * sizeX >> 12;
    matrix->m20 = ((sinZUsed * sinX >> 12) + ((cosZ * negativeSinY >> 12) * theCosX >> 12)) * sizeX >> 12;
    matrix->m01 = (-sinZUsed * cosineY >> 12) * ownSizeY >> 12;
    matrix->m11 = ((cosZ * theCosX >> 12) + ((sinZUsed * negativeSinY >> 12) * sinX >> 12)) * ownSizeY >> 12;
    matrix->m21 = ((cosZ * sinX >> 12) - ((sinZUsed * negativeSinY >> 12) * theCosX >> 12)) * ownSizeY >> 12;
    matrix->m02 = -negativeSinY * sizeZHeld >> 12;
    matrix->m12 = (-cosineY * sinX >> 12) * sizeZHeld >> 12;
    matrix->m22 = (cosineY * theCosX >> 12) * sizeZHeld >> 12;
}

/* WHAT IT DOES: Gives the sine of an angle from the effect's own table.
 * HOW: The table holds a quarter of a circle; the other quarters are read backwards or with the
 *      sign turned.
 * Entry: the angle, 4096 being a full circle.
 * Exit: the sine in numbers of 1/4096. */
/* @implements 0x0058400B ff7 GetQuake3Sine */
int GetQuake3Sine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? (s16)(angle < 0x400 ? quake3SineTable[angle] : quake3SineTable[0x800 - angle]) : angle < 0xc00 ? -quake3SineTableFrom180[angle] : -quake3SineTable[0x1000 - angle];
}

/* WHAT IT DOES: Gives the cosine of an angle from the effect's own sine table.
 * HOW: Reads the quarter of a circle in the table backwards or with the sign turned, as the
 *      angle asks for.
 * Entry: the angle, 4096 being a full circle.
 * Exit: the cosine in numbers of 1/4096. */
/* @implements 0x00584099 ff7 GetQuake3Cosine */
int GetQuake3Cosine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? angle < 0x400 ? quake3SineTable[0x400 - angle] : -quake3SineTableFrom90[angle] : angle < 0xc00 ? -quake3SineTable[0xc00 - angle] : quake3SineTableFrom270[angle];
}

/* WHAT IT DOES: Moves and draws the pieces of the broken rock with four corners.
 * HOW: As for the triangles, with a fourth corner: turns about its own middle and falls once
 *      its starting frame has passed, and after three frames adds to the picture and gets
 *      darker by 10 each frame.
 * Entry: the work area, the corners, the list of faces with its count in front, and the time of
 *        the pieces in frames.
 * Exit: the end of the list; the work area keeps the next packet and the next piece. */
/* @implements 0x00584124 ff7 DrawQuake3Quads */
int *DrawQuake3Quads(PieceDrawWork *work, int corners, int *faceList, int time)
{
    int myFaceCount;
    int thisDarkening;
    int pieceNumber;
    int index;
    int oneRockScale;
    PsxFacePacket *nextPacket;
    int fadeFrame;
    Quake3Quad *curFace;
    int tableShift;
    int fullColour;

    myFaceCount = *faceList & 0xffff;
    pieceNumber = work->pieceIndex;
    thisDarkening = 0;
    tableShift = 14 - work->depthShift;
    fullColour = 0x2c808080;
    oneRockScale = work->pieceScaleX;
    fadeFrame = work->fadeStart;
    curFace = (Quake3Quad *)((int)faceList + 4);
    nextPacket = (PsxFacePacket *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, pieceNumber++, curFace++) {
        if (quake3Pieces[pieceNumber].framesFalling >= fadeFrame && (thisDarkening = (quake3Pieces[pieceNumber].framesFalling - fadeFrame) * 0xa0a0a) > 0x808080) {
            continue;
        }
        *(Block8 *)((char *)work + 206) = *(Block8 *)((char *)quake3Pieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 174) = *(Block8 *)((char *)corners + curFace->corner0);
        work->corner0X -= work->centerX;
        work->corner0Y -= work->centerY;
        work->corner0Z -= work->centerZ;
        *(Block8 *)((char *)work + 182) = *(Block8 *)((char *)corners + curFace->corner1);
        work->corner1X -= work->centerX;
        work->corner1Y -= work->centerY;
        work->corner1Z -= work->centerZ;
        *(Block8 *)((char *)work + 190) = *(Block8 *)((char *)corners + curFace->corner2);
        work->corner2X -= work->centerX;
        work->corner2Y -= work->centerY;
        work->corner2Z -= work->centerZ;
        *(Block8 *)((char *)work + 198) = *(Block8 *)((char *)corners + curFace->corner3);
        work->corner3X -= work->centerX;
        work->corner3Y -= work->centerY;
        work->corner3Z -= work->centerZ;
        work->offsetA = (work->centerX * oneRockScale >> 12) + work->originX;
        work->offsetB = (work->centerY * oneRockScale >> 12) + work->originY;
        work->offsetC = (work->centerZ * oneRockScale >> 12) + work->originZ;
        if (quake3Pieces[pieceNumber].startFrame < time) {
            work->offsetB += quake3Pieces[pieceNumber].fallen;
            if (!battlePaused) {
                quake3Pieces[pieceNumber].turnX += quake3Pieces[pieceNumber].turnStepX;
                quake3Pieces[pieceNumber].turnZ += quake3Pieces[pieceNumber].turnStepZ;
                quake3Pieces[pieceNumber].fallen += quake3Pieces[pieceNumber].fallSpeed;
                quake3Pieces[pieceNumber].framesFalling++;
            }
        }
        BuildQuake3PieceMatrix((PsxShortVector *)(pieceNumber * 24 + (int)&quake3Pieces[0].turnX), (Quake3PieceMatrix *)((int)work + 74), (Quake3PieceScale *)((int)work + 134));
        PsxCompMatrix((PsxMatrix *)((int)work + 44), (char *)((int)work + 74), (PsxMatrixNode *)((int)work + 74));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 74));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 74));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 174), (TracedPoint *)((int)work + 182), (TracedPoint *)((int)work + 190));
        GteTransformTriangle();
        nextPacket->tag = nextPacket->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)nextPacket + 7) = 44;
        if (quake3Pieces[pieceNumber].framesFalling < fadeFrame) {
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
            GteLoadVertex3((ScratchCorners *)((int)work + 198));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)nextPacket);
        }
    }
    work->pieceIndex = pieceNumber;
    work->packet = nextPacket;
    return (int *)curFace;
}

/* WHAT IT DOES: Draws a stone thrown up by Quake3.
 * HOW: Faces the camera and shows one of the pictures of the stone texture. It flies up and is
 *      pulled down. From frame 4 it adds to the picture and gets darker by 32 each frame; it
 *      ends after 8 frames. In its first four frames it does not set the colour, so it keeps
 *      the one that was set last.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005846B4 ff7 DrawQuake3Stone */
void DrawQuake3Stone(void)
{
    RisingSpriteTask *task;
    int colourWord;

    task = (RisingSpriteTask *)&effectTasks[currentEffectTask];
    quake3StoneTextureLeft = task->pictureFrame;
    quake3StoneMatrix = task->size;
    quake3StoneHeight = task->size;
    PlaceBillboard((EffectScratchVector *)((int)task + 4), -(task->size >> 4), (PsxMatrix *)&quake3StoneMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&quake3StoneMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&quake3StoneMatrix);
    if (task->frame > 3) {
        colourWord = 0x2e808080;
        colourWord -= (task->frame - 4) * 0x202020;
        quake3StoneColour = colourWord;
    }
    quake3StoneTexture = GetSpriteOfSet(5, quake3Drawings);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)quake3StoneRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->y += task->speedY;
        task->speedY += task->accelerationY;
        task->frame++;
        if (task->frame > 7) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a flash of light that lies flat on the ground, for one frame.
 * HOW: A square of 5120 a side round its place. It adds to the picture.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005847FB ff7 DrawQuake3GroundFlash */
void DrawQuake3GroundFlash(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int cornerFlag;
    EffectTask *flash;
    s16 cornerD[2];
    s16 cornerDz;
    int unusedNow;
    s16 cornerC[2];
    s16 cornerCzWord;
    s16 theSecondCorner[2];
    s16 curCornerBz;
    PsxQuadShorts *packetRef;
    s16 theCornerA[2];
    s16 cornerAzNow;
    int modelMatrixSpace[4];
    int matrixShift[2];
    int shiftZ[2];
    int averageDepthHeld;
    int myDepthWork[6];

    flash = &effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrixSpace);
    *(int *)((char *)matrixShift + 2) = flash->x;
    *(int *)((char *)matrixShift + 6) = flash->y;
    *(int *)((char *)shiftZ + 2) = flash->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrixSpace, (PsxMatrixNode *)modelMatrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrixSpace);
    UpdateGteMatrices();
    packetRef = (PsxQuadShorts *)effectPacketPointer;
    theCornerA[0] = 0xf600;
    theCornerA[1] = 0;
    cornerAzNow = 0xa00;
    theSecondCorner[0] = 0xa00;
    theSecondCorner[1] = 0;
    curCornerBz = 0xa00;
    cornerC[0] = 0xf600;
    cornerC[1] = 0;
    cornerCzWord = 0xf600;
    cornerD[0] = 0xa00;
    cornerD[1] = 0;
    cornerDz = 0xf600;
    averageDepthHeld = PsxRotAverage4ToScreen((QuadCorners *)theCornerA, (SmokeEffectTask *)theSecondCorner, (TrailEdge *)cornerC, (SmokeEffectTask *)cornerD, (int *)((int)packetRef + 8), (int *)((int)packetRef + 16), (int *)((int)packetRef + 24), (int *)((int)packetRef + 32), (int)myDepthWork, &cornerFlag);
    packetRef->tag = packetRef->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)packetRef + 7) = 44;
    packetRef->colour = 0x2e808080;
    packetRef->texturePage = 45;
    packetRef->palette = 0x7a88;
    packetRef->uv0 = 0x8000;
    packetRef->uv1 = 0x8080;
    packetRef->uv2 = 0xff00;
    packetRef->uv3 = 0xff80;
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(6, quake3Drawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(7, quake3Drawings));
    DrawPsxPrimitive((PsxPacket *)packetRef);
    effectPacketPointer = (PsxTexturedPacket *)packetRef;
    flash->state = 0xffff;
}

/* WHAT IT DOES: Draws one light of Quake3 that turns round the targets.
 * HOW: One of four models. It opens to its width in 7 frames, stays for 2 and closes in 7; its
 *      height and depth stay the same. It turns by 64 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005849CE ff7 DrawQuake3Light */
void DrawQuake3Light(void)
{
    s16 theTurn[2];
    s16 turnZ;
    ShownEffectTask *light;
    int unused[2];
    int width;
    int modelMatrixSpace[4];
    int matrixShift[2];
    int shiftZ[2];
    ModelDrawRequest *curDrawRequest;
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    light = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = light->stepY + light->stepZ;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrixSpace);
    *(int *)((char *)matrixShift + 2) = light->x;
    *(int *)((char *)matrixShift + 6) = light->y;
    *(int *)((char *)shiftZ + 2) = light->z;
    if (light->frame < 7) {
        width = light->valueB - light->valueD * (7 - light->frame);
    } else if (light->frame < 9) {
        width = light->valueB;
    } else {
        width = light->valueB - light->valueD * (light->frame - 9);
    }
    theScaleX = width;
    sizeYWord = 0x1000;
    scaleZ = light->valueB;
    PsxScaleMatrix((PsxMatrix *)modelMatrixSpace, (ScaleWork *)&theScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrixSpace, (PsxMatrixNode *)modelMatrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrixSpace);
    curDrawRequest = (ModelDrawRequest *)GetScratchpad(0);
    curDrawRequest->model = GetDrawingOfSet(quake3LightModels[light->valueC], quake3Drawings);
    curDrawRequest->flags = 8;
    curDrawRequest->textureScroll = 0;
    curDrawRequest->fade = 128;
    curDrawRequest->texturePage = 32;
    curDrawRequest->palette = 0;
    effectPacketPointer = DrawEffectModel(curDrawRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (light->frame >= 16) {
        light->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        light->stepY -= 64;
        light->frame++;
    }
}

/* WHAT IT DOES: Leads Quake3 on one target: lights that turn, then the rock.
 * HOW: Eight lights start between frames 1 and 18, with turns and sizes from tables. On frame 8
 *      the rock starts, and the way from its first to its last shape is worked out. There are
 *      no flashes and no dust. The task ends after the last light. It halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task: stepX is the next light, valueB the width.
 * Exit: nothing. */
/* @implements 0x00584BBF ff7 RunQuake3OnOne */
void RunQuake3OnOne(void)
{
    MovingEffectTask *director;
    MovingEffectTask *part;

    if (battlePaused) {
    } else {
        director = (MovingEffectTask *)&effectTasks[currentEffectTask];
        switch (director->stepX) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (director->frame < quake3OneLightFrames[director->stepX]) {
                break;
            }
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3Light)];
            part->stepX = 0;
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->stepY = 0;
            part->stepZ = quake3OneLightTurns[director->stepX];
            part->valueB = (director->valueB * quake3OneLightSizes[director->stepX] >> 12 << 12) / 0x9c4;
            part->valueC = director->stepX & 3;
            part->valueD = part->valueB / 7;
            director->stepX++;
            break;
        default:
            director->state = 0xffff;
        }
        if (director->frame == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3SmallRock)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)director + 4);
            part->valueB = 0;
            part->valueC = director->valueB / 12;
            part->stepC = 0;
            part->valueD = 0x400;
            MakeQuake3ShapeSteps((Quake3FirstPoint *)quake3FirstShape, (Quake3LastPoint *)quake3LastShape, (Quake3ShapeStep *)quake3ShapeSteps);
        }
        director->frame++;
    }
}

/* WHAT IT DOES: Draws the rock of the small Quake3: it spreads flat, shoots up under the
 *      target, and breaks into pieces.
 * HOW: As the large one, but it breaks and shows the hit on frame 24 and ends on frame 43, and
 *      throws up three smaller stones a frame. The pictures of the pieces are not set again:
 *      those of the whole rock are still set.
 * Entry: none; reads the running effect task and quake3Targets.
 * Exit: nothing. */
/* @implements 0x00584D84 ff7 DrawQuake3SmallRock */
void DrawQuake3SmallRock(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *rock;
    ShownEffectTask *theStone;
    int firstPicture;
    int i;
    PieceDrawWork *theWork;
    int spread;
    int modelMatrix[4];
    int theMatrixShift[2];
    int curShiftZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    rock = (ShownEffectTask *)&effectTasks[currentEffectTask];
    spread = (rock->valueB << 12) / 0x5aa;
    if (rock->frame < 12) {
        i = 16;
    } else if (rock->frame < 16) {
        i = spread - spread / 4 * (16 - rock->frame);
    } else {
        i = spread;
    }
    if (rock->frame < 24) {
        angleZ = 0;
        theTurn[1] = angleZ;
        theTurn[0] = theTurn[1];
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)theMatrixShift + 2) = rock->x;
        *(int *)((char *)theMatrixShift + 6) = rock->y;
        *(int *)((char *)curShiftZ + 2) = rock->z;
        scaleX = spread;
        curScaleY = i;
        scaleZ = spread;
        PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        UpdateGteMatrices();
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = (DrawingList *)quake3RockModel;
        request->flags = 0;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0;
        request->palette = 0;
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(8, quake3Drawings));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(9, quake3Drawings));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(10, quake3Drawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(11, quake3Drawings));
        effectPacketPointer = (PsxTexturedPacket *)DrawQuake3Rock(request, battleOrderingTable + 112, 12, (int)effectPacketPointer);
    } else {
        theWork = (PieceDrawWork *)GetScratchpad(0);
        theWork->model = (DrawingList *)quake3RockModel;
        theWork->orderingTable = battleOrderingTable + 112;
        theWork->depthShift = 12;
        theWork->packet = (PsxFacePacket *)effectPacketPointer;
        theWork->fadeStart = 3;
        *(Block30 *)((char *)theWork + 44) = *(Block30 *)battleCameraMatrix;
        theWork->pieceScaleZ = spread;
        theWork->pieceScaleY = spread;
        theWork->pieceScaleX = spread;
        *(Block8 *)((char *)theWork + 166) = *(Block8 *)((char *)rock + 4);
        effectPacketPointer = DrawQuake3Pieces(theWork, rock->frame - 24);
    }
    if (rock->frame >= 43) {
        rock->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (rock->frame == 24) {
            for (spread = 0; spread < 10; spread++) {
                if (quake3Targets & 1 << spread) {
                    ShowTargetHit(spread);
                }
            }
        }
        if (rock->frame < 12) {
            rock->valueB += rock->valueC;
            firstPicture = rand() % 4;
            for (i = 0; i < 3; i++) {
                theStone = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake3Stone)];
                spread = rock->valueB >> 1;
                theStone->x = rock->x + rand() % (spread * 2) - spread;
                theStone->y = rock->y - rand() % (spread >> 3);
                theStone->z = rock->z + rand() % (spread * 2) - spread;
                theStone->valueB = (firstPicture + i & 3) * 32;
                theStone->valueC = rand() % 4 * 0x555 + 0x400;
                theStone->stepC = theStone->valueB + rock->frame * 2 + (-384);
                theStone->valueD = rand() % 12 + rock->frame + 12;
                theStone->valueB += 128;
            }
        } else if (rock->frame >= 15 && rock->frame < 20) {
            SetQuake3RockPoints((int)quake3FirstShape);
            BlendQuake3RockPoints((Quake3RockPoint *)quake3RockPoints, (Quake3ShapeStep *)quake3ShapeSteps, 97, rock->stepC);
            rock->stepC += rock->valueD;
            if (rock->stepC > 0x1000) {
                rock->stepC = 0x1000;
            }
        }
        rock->frame++;
    }
}
