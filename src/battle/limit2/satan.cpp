#include "game.h"

/* The model file: its length, then its data at +4 (satanSlamSecondPoints). */
extern int satanSlamSecondModel[];

/* WHAT IT DOES: Loads the models and pictures of Satan Slam into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0045BFA0 ff7 LoadSatanSlamDrawings */
void LoadSatanSlamDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !satanSlamDrawings) {
        setSize = 3;
        fileTable = satanSlamFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/satan", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&satanSlamDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Satan Slam, the attack in which the ground rises as a huge
 *      shape and ghosts fly out over the enemies.
 * HOW: Copies the untouched ground model over the one that is bent, clears the flags, sets the
 *      frames on which the ghosts start (0, 1, 5, 7 and 9; the last three do not come), loads
 *      the drawings and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x0045C030 ff7 StartSatanSlam */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartSatanSlam(int targetMask, int actor)
{
    memcpy(satanSlamGroundModel, (const void *)satanSlamFirstModel, 0x2b90);
    satanSlamFlags = 0;
    satanSlamGhostPaths[0].startFrame = 0;
    satanSlamStartFrame2 = 1;
    satanSlamStartFrame3 = 5;
    satanSlamStartFrame4 = 7;
    satanSlamStartFrame5 = 9;
    satanSlamStartFrame6 = -1;
    satanSlamStartFrame7 = -1;
    satanSlamStartFrame8 = -1;
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadSatanSlamDrawings();
    StartSatanSlamTasks(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the second part of Satan Slam, after the first part has shown its hit.
 * HOW: Copies the untouched ground model over the one that is bent, clears the flags, sets the
 *      frames on which the ghosts start (0, 1, 5, 7 and 9; the last three do not come), loads
 *      the drawings and lets the attack go on. It is the same as the start but for the last
 *      call.
 * Entry: the mask of the targets that are left and the actor that attacks.
 * Exit: 0. */
/* @implements 0x0045C0C5 ff7 ContinueSatanSlam */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ContinueSatanSlam(int targetMask, int actor)
{
    memcpy(satanSlamGroundModel, (const void *)satanSlamFirstModel, 0x2b90);
    satanSlamFlags = 0;
    satanSlamGhostPaths[0].startFrame = 0;
    satanSlamStartFrame2 = 1;
    satanSlamStartFrame3 = 5;
    satanSlamStartFrame4 = 7;
    satanSlamStartFrame5 = 9;
    satanSlamStartFrame6 = -1;
    satanSlamStartFrame7 = -1;
    satanSlamStartFrame8 = -1;
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadSatanSlamDrawings();
    ResumeSatanSlam(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the tasks of Satan Slam and notes who attacks whom.
 * HOW: One draw task ends itself when the attack is over. One effect task lives until flag 0x40
 *      is set, so that the battle waits for the first part. The third sets the attack up. The
 *      menu text is hidden while the effect has the camera.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045C15A ff7 StartSatanSlamTasks */
void StartSatanSlamTasks(int targetMask, int actor)
{
    ShownEffectTask *waiter;

    effectPacketTask = (int *)(StartDrawTask((int)EndSatanSlamPacketTask) * 32 + (int)&drawTasks[0].state);
    waiter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)WaitForSatanSlam)];
    waiter->valueC = 64;
    StartEffectTask((int)SetUpSatanSlam);
    satanSlamTargets = targetMask;
    satanSlamActor = actor;
    satanSlamFlags = 0;
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Sets up the ground model of Satan Slam and all that belongs to it.
 * HOW: Sets the screen rectangle for the screen mode, starts the task that follows, and places
 *      that task in the middle of the units in the target mask, turned to the side the actor
 *      looks from. It saves the places and states of the ten units, sorts the faces of the
 *      ground into a grid, works out the difference between the two point tables of the model,
 *      prepares the pieces the second shape breaks into, and starts the camera script.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0045C1D3 ff7 SetUpSatanSlam */
void SetUpSatanSlam(void)
{
    ShownEffectTask *task;
    EffectScratchWork *work;
    int slot;
    s16 turn[2];
    s16 oneTurnZ;

    if (battleResolutionMode != 2) {
        satanSlamCopyLeft = battleViewX;
        satanSlamCopyTop = battleViewY;
        satanSlamCopyWidth = 96;
        satanSlamCopyHeight = 128;
    } else {
        satanSlamCopyLeft = battleViewX;
        satanSlamCopyTop = battleViewY;
        satanSlamCopyWidth = 192;
        satanSlamCopyHeight = 256;
    }
    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&drawTasks[StartDrawTask((int)RunSatanSlam)];
    GetTargetsCentre(satanSlamTargets, (PointWork *)((int)task + 4));
    task->y = 0;
    task->valueC = 0;
    task->stepC = 362;
    slot = battleActorStates[satanSlamActor].turnY;
    if (slot >= 0x400 && slot < 0xc00) {
        satanSlamGroundReversed = 0;
    } else {
        satanSlamGroundReversed = 1;
    }
    turn[0] = 0;
    turn[1] = satanSlamGroundReversed * 0x800;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)satanSlamGroundMatrix);
    satanSlamGroundX = task->x;
    satanSlamGroundY = 0;
    satanSlamGroundZ = task->z;
    CopyStageForSatanSlam((PsxShortVector *)&satanSlamCopyLeft);
    for (slot = 0; slot < 10; slot++) {
        *(Block8 *)((char *)satanSlamActorPlaces + slot * 8) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 358);
        satanSlamActorFlags[slot] = battleActorStates[slot].displayFlags;
    }
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)satanSlamGroundModel;
    BuildSatanSlamGrid(work);
    FindSatanSlamPointMoves((SatanSlamGroundPoint *)satanSlamGroundPoints, (SatanSlamSecondPoint *)satanSlamSecondPoints, (SatanSlamPointMove *)satanSlamPointMoves);
    ClearSatanSlamGhosts();
    ClearSatanSlamTrails();
    work->y = (int)&satanSlamSecondModel[1];
    PrepareSatanSlamPieces(work);
    StartSatanSlamCamera((int)satanSlamCameraScript, (int)satanSlamGroundMatrix, satanSlamActor);
}

/* WHAT IT DOES: Prepares how the ground of Satan Slam breaks up: its two kinds of faces, one
 *      after the other.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. Each kind is done by its own function, which returns where the next one starts.
 * Entry: the drawing record: the point table first, then the second table.
 * Exit: nothing; the piece number of the record is cleared first and then counts the pieces. */
/* @implements 0x0045C407 ff7 PrepareSatanSlamPieces */
void PrepareSatanSlamPieces(EffectScratchWork *work)
{
    DrawingList *points;
    SatanSlamPieceFace *faces;

    points = (DrawingList *)work->y;
    faces = (SatanSlamPieceFace *)(4 + work->x + *(int *)work->x);
    work->pieceRecords = 0;
    faces = PrepareSatanSlamTrianglePieces(work, points, (int *)faces);
    faces = PrepareSatanSlamQuadPieces(work, points, (int *)faces);
}

/* WHAT IT DOES: Prepares how the triangles of the ground of Satan Slam fly off when it breaks
 *      up.
 * HOW: Notes the middle of each face. The delay is the square of its distance below a height of
 *      2254, over 317532, so the highest pieces start first. The spins about x and z are chance
 *      numbers up to 84 a frame either way. A lower piece rises faster, times a chance number
 *      from 2 to 9.
 * Entry: the drawing record with the number of the next piece, the points and the list of faces
 *        with their number first.
 * Exit: where the list ends; the number of the next piece goes on. */
/* @implements 0x0045C465 ff7 PrepareSatanSlamTrianglePieces */
SatanSlamPieceFace *PrepareSatanSlamTrianglePieces(EffectScratchWork *work, DrawingList *points, int *faces)
{
    int myFaceCount;
    int unusedHeld;
    int divisorHere;
    int randomNow;
    int pieceNumber;
    int indexCur;
    PsxShortVector *point;
    int middleZ;
    int middleY;
    int sumX;
    SatanSlamPieceFace *face;

    myFaceCount = *faces & 0xffff;
    pieceNumber = work->pieceRecords;
    face = (SatanSlamPieceFace *)((int)faces + 4);
    divisorHere = 0x4d85c;
    for (indexCur = 0; indexCur < myFaceCount; indexCur++) {
        point = (PsxShortVector *)((int)points + face->corner0);
        sumX = point->x;
        middleY = point->y;
        middleZ = point->z;
        point = (PsxShortVector *)((int)points + face->corner1);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)((int)points + face->corner2);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        sumX /= 3;
        middleY /= 3;
        middleZ /= 3;
        satanSlamPieces[pieceNumber].middleX = sumX;
        satanSlamPieces[pieceNumber].middleY = middleY;
        satanSlamPieces[pieceNumber].middleZ = middleZ;
        middleY += 0x8ce;
        middleY = middleY * middleY / divisorHere;
        satanSlamPieces[pieceNumber].delay = middleY;
        middleY >>= 1;
        satanSlamPieces[pieceNumber].age = 0;
        satanSlamPieces[pieceNumber].turnZ = 0;
        satanSlamPieces[pieceNumber].turnY = 0;
        satanSlamPieces[pieceNumber].turnX = 0;
        randomNow = rand();
        if (randomNow & 0x800) {
            satanSlamPieces[pieceNumber].spinX = (randomNow & 7) * 12;
        } else {
            satanSlamPieces[pieceNumber].spinX = -((randomNow & 7) * 12);
        }
        satanSlamPieces[pieceNumber].risenY = 0;
        if (randomNow & 0x204080) {
            satanSlamPieces[pieceNumber].spinZ = (randomNow >> 3 & 7) * 12;
        } else {
            satanSlamPieces[pieceNumber].spinZ = -((randomNow >> 3 & 7) * 12);
        }
        satanSlamPieces[pieceNumber].riseStep = -((middleY + 28) * ((randomNow & 7) + 2));
        pieceNumber++;
        face += 2;
    }
    work->pieceRecords = pieceNumber;
    return face;
}

/* WHAT IT DOES: Prepares how the faces with four corners of the ground of Satan Slam fly off
 *      when it breaks up.
 * HOW: Notes the middle of each face. The delay is the square of its distance below a height of
 *      2254, over 317532, so the highest pieces start first. The spins about x and z are chance
 *      numbers up to 84 a frame either way. A lower piece rises faster, times a chance number
 *      from 2 to 9.
 * Entry: the drawing record with the number of the next piece, the points and the list of faces
 *        with their number first.
 * Exit: where the list ends; the number of the next piece goes on. */
/* @implements 0x0045C702 ff7 PrepareSatanSlamQuadPieces */
SatanSlamPieceFace *PrepareSatanSlamQuadPieces(EffectScratchWork *work, DrawingList *points, int *faces)
{
    int myFaceCount;
    int unusedHeld;
    int divisorHere;
    int randomNow;
    int pieceNumber;
    int indexCur;
    PsxShortVector *point;
    int middleZ;
    int middleY;
    int sumX;
    SatanSlamPieceFace *face;

    myFaceCount = *faces;
    pieceNumber = work->pieceRecords;
    face = (SatanSlamPieceFace *)((int)faces + 4);
    divisorHere = 0x4d85c;
    for (indexCur = 0; indexCur < myFaceCount; indexCur++) {
        point = (PsxShortVector *)((int)points + face->corner0);
        sumX = point->x;
        middleY = point->y;
        middleZ = point->z;
        point = (PsxShortVector *)((int)points + face->corner1);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)((int)points + face->corner2);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)((int)points + face->corner3);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        sumX /= 4;
        middleY /= 4;
        middleZ /= 4;
        satanSlamPieces[pieceNumber].middleX = sumX;
        satanSlamPieces[pieceNumber].middleY = middleY;
        satanSlamPieces[pieceNumber].middleZ = middleZ;
        middleY += 0x8ce;
        middleY = middleY * middleY / divisorHere;
        satanSlamPieces[pieceNumber].delay = middleY;
        middleY >>= 1;
        satanSlamPieces[pieceNumber].age = 0;
        satanSlamPieces[pieceNumber].turnZ = 0;
        satanSlamPieces[pieceNumber].turnY = 0;
        satanSlamPieces[pieceNumber].turnX = 0;
        randomNow = rand();
        if (randomNow & 0x800) {
            satanSlamPieces[pieceNumber].spinX = (randomNow & 7) * 12;
        } else {
            satanSlamPieces[pieceNumber].spinX = -((randomNow & 7) * 12);
        }
        satanSlamPieces[pieceNumber].risenY = 0;
        if (randomNow & 0x204080) {
            satanSlamPieces[pieceNumber].spinZ = (randomNow >> 3 & 7) * 12;
        } else {
            satanSlamPieces[pieceNumber].spinZ = -((randomNow >> 3 & 7) * 12);
        }
        satanSlamPieces[pieceNumber].riseStep = -((middleY + 28) * ((randomNow & 7) + 2));
        pieceNumber++;
        *(int *)&face += 20;
    }
    work->pieceRecords = pieceNumber;
    return face;
}

/* WHAT IT DOES: Sorts all faces of the ground of Satan Slam into a grid, so that the face under
 *      an actor is found quickly.
 * HOW: Empties the grid of 14 rows with 9 squares and the 1042 nodes, 1 being the end of a
 *      list, and then sorts the triangles and the faces with four corners.
 * Entry: the drawing record with the model.
 * Exit: nothing; the grid is filled. */
/* @implements 0x0045C9D7 ff7 BuildSatanSlamGrid */
void BuildSatanSlamGrid(EffectScratchWork *work)
{
    int points;
    int spare;
    int column;
    int row;
    SatanSlamGridFace *faces;

    satanSlamNodeCount = 0;
    for (row = 0; row < 14; row++) {
        for (column = 0; column < 9; column++) {
            *(int *)((char *)satanSlamGrid + row * 36 + column * 4) = 1;
        }
    }
    for (row = 0; row < 0x412; row++) {
        satanSlamNodes[row].next = 1;
    }
    points = work->x + 4;
    faces = (SatanSlamGridFace *)(points + *(int *)work->x);
    faces = SortSatanSlamTriangles((SatanSlamTriangleWork *)work, points, (int *)faces);
    faces = SortSatanSlamQuads((SatanSlamQuadWork *)work, points, (int *)faces);
}

/* WHAT IT DOES: Sorts the triangles of the ground of Satan Slam into the squares of a grid.
 * HOW: A square is 512 wide; the grid begins at -2184 along x and at -3696 along z. Each face
 *      is put at the head of the list of the square its middle lies in.
 * Entry: the drawing record, the points and the list of faces with their number first.
 * Exit: where the list ends; the nodes and the grid are changed. */
/* @implements 0x0045CAA6 ff7 SortSatanSlamTriangles */
SatanSlamGridFace *SortSatanSlamTriangles(SatanSlamTriangleWork *work, int points, int *faces)
{
    int count;
    int spare[2];
    int thisIndex;
    int theMiddleZ;
    int column;
    SatanSlamGridFace *face;

    count = *faces & 0xffff;
    face = (SatanSlamGridFace *)((int)faces + 4);
    for (thisIndex = 0; thisIndex < count; thisIndex++, face += 2) {
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        column = work->corner0X + work->corner1X + work->corner2X;
        column /= 3;
        theMiddleZ = work->corner0Z + work->corner1Z + work->corner2Z;
        theMiddleZ /= 3;
        column += 0x888;
        theMiddleZ += 0xe70;
        column /= 512;
        theMiddleZ /= 512;
        if (*(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4) != 1) {
            satanSlamNodes[satanSlamNodeCount].next = *(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4);
        }
        *(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4) = satanSlamNodeCount * 12 + (int)&satanSlamNodes[0].next;
        satanSlamNodes[satanSlamNodeCount].corners = face;
        satanSlamNodes[satanSlamNodeCount].hasFourCorners = 0;
        satanSlamNodeCount++;
    }
    return face;
}

/* WHAT IT DOES: Sorts the faces with four corners of the ground of Satan Slam into the squares
 *      of a grid.
 * HOW: A square is 512 wide; the grid begins at -2184 along x and at -3696 along z. Each face
 *      is put at the head of the list of the square its middle lies in.
 * Entry: the drawing record, the points and the list of faces with their number first.
 * Exit: where the list ends; the nodes and the grid are changed. */
/* @implements 0x0045CC62 ff7 SortSatanSlamQuads */
SatanSlamGridFace *SortSatanSlamQuads(SatanSlamQuadWork *work, int points, int *faces)
{
    int count;
    int spare[2];
    int thisIndex;
    int theMiddleZ;
    int column;
    SatanSlamGridFace *face;

    count = *faces & 0xffff;
    face = (SatanSlamGridFace *)((int)faces + 4);
    for (thisIndex = 0; thisIndex < count; thisIndex++, *(int *)&face += 20) {
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        *(Block8 *)((char *)work + 132) = *(Block8 *)((char *)points + face->corner3);
        column = work->corner0X + work->corner1X + work->corner2X + work->corner3X;
        column /= 4;
        theMiddleZ = work->corner0Z + work->corner1Z + work->corner2Z + work->corner3Z;
        theMiddleZ /= 4;
        column += 0x888;
        theMiddleZ += 0xe70;
        column /= 512;
        theMiddleZ /= 512;
        if (*(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4) != 1) {
            satanSlamNodes[satanSlamNodeCount].next = *(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4);
        }
        *(int *)((char *)satanSlamGrid + theMiddleZ * 36 + column * 4) = satanSlamNodeCount * 12 + (int)&satanSlamNodes[0].next;
        satanSlamNodes[satanSlamNodeCount].corners = face;
        satanSlamNodes[satanSlamNodeCount].hasFourCorners = 1;
        satanSlamNodeCount++;
    }
    return face;
}

/* WHAT IT DOES: Starts the task that moves the camera for Satan Slam.
 * HOW: The task keeps the script, the matrix that turns its places into the battle, and the
 *      actor the script means by 0.
 * Entry: the script, the matrix and the actor.
 * Exit: nothing. */
/* @implements 0x0045CE5A ff7 StartSatanSlamCamera */
void StartSatanSlamCamera(int scriptStart, int matrix, int actor)
{
    ActorPairTask *task;

    task = (ActorPairTask *)&drawTasks[StartDrawTask((int)RunSatanSlamCamera)];
    task->script = (s16 *)scriptStart;
    task->placeMatrix = (PsxTurnMatrix *)matrix;
    task->scriptActor = actor;
}

/* WHAT IT DOES: Task that moves the camera of Satan Slam by its script: the eye and the point
 *      it looks at, each by itself.
 * HOW: Commands are read until both points have frames left; bit 0x40 of a command means the
 *      eye. A command waits, sets a place, moves evenly, moves while the distance to the other
 *      point changes evenly, moves with even speeding up, moves eased, follows a body part,
 *      stops following, sets the view distance, or leaves the camera's own point alone. Any
 *      other number ends the task, and so does flag 0x80 of the attack. After the moves both
 *      points go through the matrix, or come relative to the actor they follow, and into the
 *      camera.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0045CE9A ff7 RunSatanSlamCamera */
void RunSatanSlamCamera(void)
{
    s16 command;
    int thisUnused[66];
    PsxShortVector *theOtherPoint;
    int unused;
    EffectScratchVector *difference;
    int indexKept;
    int projection;
    ActorPairTask *oneTask;
    EffectScratchWork *result;
    int own_progress;

    oneTask = (ActorPairTask *)&drawTasks[currentDrawTask];
    if (satanSlamFlags & 0x80) {
        oneTask->state = 0xffff;
    } else {
        difference = (EffectScratchVector *)GetScratchpad(0);
        theOtherPoint = (PsxShortVector *)((int)difference + 8);
        result = (EffectScratchWork *)((int)theOtherPoint + 8);
        if (!battlePaused) {
            if (!oneTask->frame) {
                satanSlamEyeFrames = 0;
                satanSlamAimFrames = 0;
                satanSlamEyeActor = 0xffff;
                satanSlamAimActor = 0xffff;
                oneTask->frame = 1;
            }
            while (!satanSlamEyeFrames || !satanSlamAimFrames) {
                command = *oneTask->script;
                oneTask->script++;
                if (command & 0x40) {
                    satanSlamCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraEye;
                    satanSlamOtherCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraAim;
                } else {
                    satanSlamCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraAim;
                    satanSlamOtherCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraEye;
                }
                satanSlamCameraPoint->moveKind = command & ~0xc0;
                switch ((u32)satanSlamCameraPoint->moveKind) {
                case 0:
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    break;
                case 1:
                    satanSlamCameraPoint->x = *oneTask->script;
                    oneTask->script++;
                    satanSlamCameraPoint->y = *oneTask->script;
                    oneTask->script++;
                    satanSlamCameraPoint->z = *oneTask->script;
                    oneTask->script++;
                    break;
                case 2:
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    satanSlamCameraPoint->stepX = (*oneTask->script - satanSlamCameraPoint->x) / satanSlamCameraPoint->framesLeft;
                    oneTask->script++;
                    satanSlamCameraPoint->stepY = (*oneTask->script - satanSlamCameraPoint->y) / satanSlamCameraPoint->framesLeft;
                    oneTask->script++;
                    satanSlamCameraPoint->stepZ = (*oneTask->script - satanSlamCameraPoint->z) / satanSlamCameraPoint->framesLeft;
                    oneTask->script++;
                    break;
                case 3:
                    difference->x = satanSlamOtherCameraPoint->x - satanSlamCameraPoint->x;
                    difference->y = satanSlamOtherCameraPoint->y - satanSlamCameraPoint->y;
                    difference->z = satanSlamOtherCameraPoint->z - satanSlamCameraPoint->z;
                    satanSlamCameraPoint->distance = PsxSquareRoot0(difference->x * difference->x + difference->y * difference->y + difference->z * difference->z);
                    *(Block8 *)((char *)satanSlamCameraPoint + 24) = *(Block8 *)((char *)satanSlamCameraPoint + 16);
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    difference->x = *oneTask->script;
                    oneTask->script++;
                    difference->y = *oneTask->script;
                    oneTask->script++;
                    difference->z = *oneTask->script;
                    oneTask->script++;
                    satanSlamCameraPoint->stepX = (difference->x - satanSlamCameraPoint->x) / satanSlamCameraPoint->framesLeft;
                    satanSlamCameraPoint->stepY = (difference->y - satanSlamCameraPoint->y) / satanSlamCameraPoint->framesLeft;
                    satanSlamCameraPoint->stepZ = (difference->z - satanSlamCameraPoint->z) / satanSlamCameraPoint->framesLeft;
                    switch (satanSlamOtherCameraPoint->moveKind) {
                    case 2:
                        theOtherPoint->x = satanSlamOtherCameraPoint->x + satanSlamOtherCameraPoint->stepX * satanSlamCameraPoint->framesLeft;
                        theOtherPoint->y = satanSlamOtherCameraPoint->y + satanSlamOtherCameraPoint->stepY * satanSlamCameraPoint->framesLeft;
                        theOtherPoint->z = satanSlamOtherCameraPoint->z + satanSlamOtherCameraPoint->stepZ * satanSlamCameraPoint->framesLeft;
                        break;
                    default:
                        theOtherPoint->x = satanSlamOtherCameraPoint->x;
                        theOtherPoint->y = satanSlamOtherCameraPoint->y;
                        theOtherPoint->z = satanSlamOtherCameraPoint->z;
                    }
                    difference->x -= theOtherPoint->x;
                    difference->y -= theOtherPoint->y;
                    difference->z -= theOtherPoint->z;
                    satanSlamCameraPoint->distanceStep = (PsxSquareRoot0(difference->x * difference->x + difference->y * difference->y + difference->z * difference->z) - satanSlamCameraPoint->distance) / satanSlamCameraPoint->framesLeft;
                    break;
                case 4:
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    difference->x = *oneTask->script - satanSlamCameraPoint->x;
                    oneTask->script++;
                    difference->y = *oneTask->script - satanSlamCameraPoint->y;
                    oneTask->script++;
                    difference->z = *oneTask->script - satanSlamCameraPoint->z;
                    oneTask->script++;
                    satanSlamCameraPoint->startX = (difference->x - satanSlamCameraPoint->stepX * satanSlamCameraPoint->framesLeft) * 2 / (satanSlamCameraPoint->framesLeft * satanSlamCameraPoint->framesLeft);
                    satanSlamCameraPoint->startY = (difference->y - satanSlamCameraPoint->stepY * satanSlamCameraPoint->framesLeft) * 2 / (satanSlamCameraPoint->framesLeft * satanSlamCameraPoint->framesLeft);
                    satanSlamCameraPoint->startZ = (difference->z - satanSlamCameraPoint->stepZ * satanSlamCameraPoint->framesLeft) * 2 / (satanSlamCameraPoint->framesLeft * satanSlamCameraPoint->framesLeft);
                    break;
                case 5:
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    satanSlamCameraPoint->easing = *oneTask->script;
                    oneTask->script++;
                    satanSlamCameraPoint->distance = 0;
                    satanSlamCameraPoint->distanceStep = 0x1000 / satanSlamCameraPoint->framesLeft;
                    satanSlamCameraPoint->startX = satanSlamCameraPoint->x;
                    satanSlamCameraPoint->startY = satanSlamCameraPoint->y;
                    satanSlamCameraPoint->startZ = satanSlamCameraPoint->z;
                    satanSlamCameraPoint->stepX = *oneTask->script - satanSlamCameraPoint->x;
                    oneTask->script++;
                    satanSlamCameraPoint->stepY = *oneTask->script - satanSlamCameraPoint->y;
                    oneTask->script++;
                    satanSlamCameraPoint->stepZ = *oneTask->script - satanSlamCameraPoint->z;
                    oneTask->script++;
                    break;
                case 6:
                    if (!(satanSlamCameraPoint->followedActor = *oneTask->script++)) {
                        satanSlamCameraPoint->followedActor = oneTask->scriptActor;
                    }
                    satanSlamCameraPoint->followedPart = *oneTask->script;
                    oneTask->script++;
                    break;
                case 7:
                    satanSlamCameraPoint->followedActor = 0xffff;
                    break;
                case 9:
                    satanSlamCameraPoint->framesLeft = ReadSatanSlamCameraFrames((int *)((int)oneTask + 12));
                    break;
                case 8:
                    battleViewDistance = *oneTask->script;
                    oneTask->script++;
                    break;
                default:
                    oneTask->state = 0xffff;
                    return;
                }
            }
            satanSlamCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraEye;
            satanSlamOtherCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraAim;
            for (indexKept = 0; indexKept < 2; indexKept++) {
                switch ((u32)satanSlamCameraPoint->moveKind) {
                case 0:
                    break;
                case 4:
                    satanSlamCameraPoint->stepX += satanSlamCameraPoint->startX;
                    satanSlamCameraPoint->stepY += satanSlamCameraPoint->startY;
                    satanSlamCameraPoint->stepZ += satanSlamCameraPoint->startZ;
                case 2:
                    satanSlamCameraPoint->x += satanSlamCameraPoint->stepX;
                    satanSlamCameraPoint->y += satanSlamCameraPoint->stepY;
                    satanSlamCameraPoint->z += satanSlamCameraPoint->stepZ;
                    break;
                case 3:
                    satanSlamCameraPoint->startX += satanSlamCameraPoint->stepX;
                    satanSlamCameraPoint->startY += satanSlamCameraPoint->stepY;
                    satanSlamCameraPoint->startZ += satanSlamCameraPoint->stepZ;
                    satanSlamCameraPoint->distance += satanSlamCameraPoint->distanceStep;
                    result->x = satanSlamOtherCameraPoint->x - satanSlamCameraPoint->startX;
                    result->y = satanSlamOtherCameraPoint->y - satanSlamCameraPoint->startY;
                    result->z = satanSlamOtherCameraPoint->z - satanSlamCameraPoint->startZ;
                    PsxVectorNormalS(result, difference);
                    satanSlamCameraPoint->x = satanSlamOtherCameraPoint->x - (difference->x * satanSlamCameraPoint->distance >> 12);
                    satanSlamCameraPoint->y = satanSlamOtherCameraPoint->y - (difference->y * satanSlamCameraPoint->distance >> 12);
                    satanSlamCameraPoint->z = satanSlamOtherCameraPoint->z - (difference->z * satanSlamCameraPoint->distance >> 12);
                    break;
                case 5:
                    satanSlamCameraPoint->distance += satanSlamCameraPoint->distanceStep;
                    own_progress = satanSlamCameraPoint->distance;
                    own_progress = EaseSatanSlamCamera(own_progress, satanSlamCameraPoint->easing);
                    satanSlamCameraPoint->x = satanSlamCameraPoint->startX + (satanSlamCameraPoint->stepX * own_progress >> 12);
                    satanSlamCameraPoint->y = satanSlamCameraPoint->startY + (satanSlamCameraPoint->stepY * own_progress >> 12);
                    satanSlamCameraPoint->z = satanSlamCameraPoint->startZ + (satanSlamCameraPoint->stepZ * own_progress >> 12);
                }
                satanSlamCameraPoint->framesLeft--;
                satanSlamCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraAim;
                satanSlamOtherCameraPoint = (SatanSlamCameraPoint *)&satanSlamCameraEye;
            }
        }
        if (oneTask->placeMatrix) {
            if (satanSlamCameraEye != 9) {
                PsxSetRotMatrix(oneTask->placeMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)oneTask->placeMatrix);
                if (satanSlamEyeActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&satanSlamEyeXY, result, &projection);
                    cameraEyeX = result->x;
                    cameraEyeY = result->y;
                    cameraEyeZ = result->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&satanSlamEyeXY, result);
                    if (satanSlamEyePart != -1) {
                        GetActorBonePosition(satanSlamEyeActor, satanSlamEyePart, (PointWork *)difference);
                    } else {
                        difference->x = battleActorStates[satanSlamEyeActor].x;
                        difference->y = battleActorStates[satanSlamEyeActor].y;
                        difference->z = battleActorStates[satanSlamEyeActor].z;
                    }
                    cameraEyeX = result->x + difference->x;
                    cameraEyeY = result->y + difference->y;
                    cameraEyeZ = result->z + difference->z;
                    PsxSetRotMatrix(oneTask->placeMatrix);
                    PsxSetTransMatrix((PsxMatrixNode *)oneTask->placeMatrix);
                }
            }
            if (satanSlamCameraAim != 9) {
                if (satanSlamAimActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&satanSlamAimXY, result, &projection);
                    cameraTargetX = result->x;
                    cameraTargetY = result->y;
                    cameraTargetZ = result->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&satanSlamAimXY, result);
                    if (satanSlamAimPart != -1) {
                        GetActorBonePosition(satanSlamAimActor, satanSlamAimPart, (PointWork *)difference);
                    } else {
                        difference->x = battleActorStates[satanSlamAimActor].x;
                        difference->y = battleActorStates[satanSlamAimActor].y;
                        difference->z = battleActorStates[satanSlamAimActor].z;
                    }
                    cameraTargetX = result->x + difference->x;
                    cameraTargetY = result->y + difference->y;
                    cameraTargetZ = result->z + difference->z;
                }
            }
        } else {
            if (satanSlamCameraEye != 9) {
                *(int *)&cameraEyeX = satanSlamEyeXY;
                *(int *)&cameraEyeZ = satanSlamEyeZ;
            }
            if (satanSlamCameraAim != 9) {
                *(int *)&cameraTargetX = satanSlamAimXY;
                *(int *)&cameraTargetZ = satanSlamAimZ;
            }
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of Satan Slam and steps over
 *      it.
 * HOW: A number below 0 stands for an entry of a table of frame numbers.
 * Entry: the place of the script pointer.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x0045DDFE ff7 ReadSatanSlamCameraFrames */
s16 ReadSatanSlamCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = satanSlamCameraTimes[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even move of the camera of Satan Slam into one that slows down or
 *      starts slowly.
 * HOW: The upper byte of the curve is how often the first quarter of a sine is laid over the
 *      progress; the lower byte mixes the result with the even move. Below 0 the curve is
 *      turned round, so that the move starts slowly. 0 changes nothing.
 * Entry: how far the move is, 0x1000 being the end, and the curve.
 * Exit: how far the eased move is. */
/* @implements 0x0045DE38 ff7 EaseSatanSlamCamera */
int EaseSatanSlamCamera(int progress, int curve)
{
    int evenProgress;
    int thePasses;
    int pass;

    evenProgress = progress;
    if (curve > 0) {
        thePasses = curve >> 8;
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
    } else if (curve < 0) {
        curve = -curve;
        thePasses = curve >> 8;
        progress = 0x1000 - progress;
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    } else {
        return progress;
    }
    thePasses = (curve & 0xff) + 1;
    progress = progress * thePasses + evenProgress * (256 - thePasses) >> 8;
    return progress;
}

/* WHAT IT DOES: Empties the eight rings that keep the last places of the ghosts of Satan Slam.
 * HOW: Sets the numbers and the eight pointers of each ring to 0.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0045DF24 ff7 ClearSatanSlamTrails */
void ClearSatanSlamTrails(void)
{
    int unused;
    int slot;
    int trail;

    for (trail = 0; trail < 8; trail++) {
        satanSlamTrails[trail].placeCount = 0;
        satanSlamTrails[trail].oldestPlace = 0;
        satanSlamTrails[trail].nextPlace = 0;
        for (slot = 0; slot < 8; slot++) {
            *(int *)((char *)satanSlamTrails + trail * 44 + slot * 4 + 12) = 0;
        }
    }
}

/* WHAT IT DOES: Frees the eight ghosts of Satan Slam.
 * HOW: Sets the number of ghosts and the flags of each one to 0.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0045DFA6 ff7 ClearSatanSlamGhosts */
void ClearSatanSlamGhosts(void)
{
    int notUsed[2];
    int ghost;

    satanSlamGhostCount = 0;
    for (ghost = 0; ghost < 8; ghost++) {
        satanSlamGhosts[ghost].flags = 0;
    }
}

/* WHAT IT DOES: Asks for two textures with the ground of the stage as seen from above, to be
 *      put on the rising ground of Satan Slam.
 * HOW: Makes a matrix that looks down on the place of the ground model, turned to the side of
 *      the attacker, with 23 units for a pixel across and 28 along, and asks for part 1 of the
 *      stage to be drawn with it twice, with two kinds of texture. The first keep kind that is
 *      set is overwritten at once. When no texture place is free, that copy is left out.
 * Entry: the rectangle of the picture that is used.
 * Exit: nothing; the numbers of the two textures are set. */
/* @implements 0x0045DFE7 ff7 CopyStageForSatanSlam */
void CopyStageForSatanSlam(PsxShortVector *area)
{
    int stageHeld;
    PictureCopyRequest *thisCopyRequest;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int unitsAlong;
    int unitsAcrossNow;
    s16 curTurn[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    int ownEdgeOffset;

    unitsAcrossNow = 23;
    unitsAlong = 28;
    ownEdgeOffset = 5;
    if (satanSlamGroundReversed) {
        curTurn[0] = 0x400;
        curTurn[1] = 0x800;
        turnZ = 0;
        *(int *)((char *)shiftXY + 2) = satanSlamGroundX / unitsAcrossNow;
        *(int *)((char *)shiftXY + 6) = -(satanSlamGroundZ / unitsAlong) - ownEdgeOffset;
    } else {
        curTurn[0] = 0x400;
        curTurn[1] = 0;
        turnZ = 0;
        *(int *)((char *)shiftXY + 2) = -(satanSlamGroundX / unitsAcrossNow);
        *(int *)((char *)shiftXY + 6) = satanSlamGroundZ / unitsAlong - ownEdgeOffset;
    }
    *(int *)((char *)shiftDepth + 2) = 512;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)turnMatrix);
    scaleX = 0x1000 / unitsAcrossNow;
    scaleZ = 0x1000 / unitsAlong;
    curScaleY = 1;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    if (battleResources && *(int *)battleResources) {
        stageHeld = *(int *)battleResources;
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 1;
            thisCopyRequest->model = GetStagePart(1, stageHeld);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)turnMatrix, (Matrix4 *)((int)thisCopyRequest + 136));
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 12;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = area->x;
            thisCopyRequest->top = area->y;
            thisCopyRequest->width = area->z;
            thisCopyRequest->height = area->height;
            thisCopyRequest->stepX = 1;
            thisCopyRequest->stepY = 1;
            satanSlamQuadTexture = thisCopyRequest->slot;
        }
        thisCopyRequest = TakeEffectTexture();
        if (thisCopyRequest) {
            thisCopyRequest->source = 1;
            thisCopyRequest->model = GetStagePart(1, stageHeld);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)turnMatrix, (Matrix4 *)((int)thisCopyRequest + 136));
            thisCopyRequest->colourKeyOn = 0;
            thisCopyRequest->textureKind = 4;
            thisCopyRequest->blendKind = 1;
            thisCopyRequest->blendKind = 4;
            thisCopyRequest->left = area->x;
            thisCopyRequest->top = area->y;
            thisCopyRequest->width = area->z;
            thisCopyRequest->height = area->height;
            thisCopyRequest->stepX = 1;
            thisCopyRequest->stepY = 1;
            satanSlamTriangleTexture = thisCopyRequest->slot;
        }
    }
}

/* WHAT IT DOES: Works out how far each point of the ground of Satan Slam goes from the first
 *      shape to the second.
 * HOW: Takes the 309 points of the first shape from those of the second.
 * Entry: the points of the first shape, those of the second, and the place for the differences.
 * Exit: nothing; the differences are set. */
/* @implements 0x0045E2B3 ff7 FindSatanSlamPointMoves */
void FindSatanSlamPointMoves(SatanSlamGroundPoint *firstPoints, SatanSlamSecondPoint *secondPoints, SatanSlamPointMove *moves)
{
    int index;

    for (index = 0; index < 309; index++) {
        moves[index].moveX = secondPoints[index].x - firstPoints[index].x;
        moves[index].moveY = secondPoints[index].y - firstPoints[index].y;
        moves[index].moveZ = secondPoints[index].z - firstPoints[index].z;
    }
}

/* WHAT IT DOES: Task that runs Satan Slam: the light of the stage, the ground and the hits.
 * HOW: Frame 15 starts the task of the ground. The stage goes black from frame 16 to 32 and
 *      gets its light back when the ground is gone. The targets show the hit on frame 41 and,
 *      for the second part, on frame 97. 8 frames after the ground is gone the heights and the
 *      shadows of the actors are put back, unless the attack was stopped, the textures are
 *      freed, the menu text comes back and the flags say that all is over. The block under if
 *      (0) never runs; it would slide the copied texture over the screen as a rectangle.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0045E33E ff7 RunSatanSlam */
void RunSatanSlam(void)
{
    int testHeight;
    int rectDepth;
    int testY;
    int testX;
    int testVHere;
    int textureLeft;
    int myTestColour;
    int rectWidth;
    PictureEffectTask *effect;
    PictureEffectTask *started;
    int slot;
    s16 fadeLevel;

    if (battlePaused) {
    } else {
        if (0) {
            testX = satanSlamTestStep % 512;
            satanSlamTestStep++;
            testY = 0;
            rectWidth = 256;
            testHeight = 256;
            textureLeft = 0;
            testVHere = 0;
            rectDepth = 0;
            myTestColour = -1;
            if (GetEffectTexture(satanSlamQuadTexture)) {
                AddFlatTexturedRect(testX, testY, rectWidth, testHeight, textureLeft, testVHere, rectDepth, 0x3f800000, myTestColour, 0, GetEffectTexture(satanSlamQuadTexture));
            }
        }
        effect = (PictureEffectTask *)&drawTasks[currentDrawTask];
        switch (effect->valueB) {
        case 0:
            if (effect->frame < 15) {
                break;
            }
            effect->valueB = 1;
        case 1:
            started = (PictureEffectTask *)&drawTasks[StartDrawTask((int)UpdateSatanSlamGround)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)effect + 4);
            started->pictureIndex = 0;
            started->valueB = 0;
            effect->valueB = 2;
        }
        if (satanSlamFlags & 0x10000000) {
            satanSlamFlags &= ~0x10000000;
            effect->pictureIndex = effect->frame;
        }
        if (effect->frame < 16) {
            fadeLevel = 0;
        } else if (effect->frame >= 16 && effect->frame < 32) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            fadeLevel = (effect->frame - 16) * 128;
        } else if (effect->frame >= effect->pictureIndex) {
            fadeLevel = 0x800 - (effect->frame - effect->pictureIndex) * 256;
        } else {
            fadeLevel = 0x800;
        }
        if (effect->frame == 41) {
            for (slot = 0; slot < 10; slot++) {
                if (satanSlamTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (effect->frame == 97 && !(satanSlamFlags & 0x20000000)) {
            for (slot = 0; slot < 10; slot++) {
                if (satanSlamTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (effect->frame >= effect->pictureIndex + 8) {
            if (!(satanSlamFlags & 0x20000000)) {
                for (slot = 0; slot < 10; slot++) {
                    battleActorStates[slot].y = satanSlamActorYs[slot].y;
                    if (!(satanSlamActorFlags[slot] & 0x10)) {
                        battleActorStates[slot].displayFlags &= 0xef;
                    }
                }
            }
            fadeLevel = 0;
            effect->state = 0xffff;
            satanSlamFlags |= ~0x7fffff3f;
            cinematicEffectActive = 0;
            if (satanSlamQuadTexture >= 0) {
                ReleaseEffectTexture(satanSlamQuadTexture);
                satanSlamQuadTexture = -1;
            }
            if (satanSlamTriangleTexture >= 0) {
                ReleaseEffectTexture(satanSlamTriangleTexture);
                satanSlamTriangleTexture = -1;
            }
        }
        stageFadeLevel = fadeLevel;
        effect->frame++;
    }
}

/* WHAT IT DOES: Task of the ground of Satan Slam: it rises, changes its shape, lets the ghosts
 *      out and breaks up.
 * HOW: Step 0: for 16 frames the ground grows to its height and takes its own colours. Step 1:
 *      it stands for 32 frames; two flashes come on frame 4, and on frame 21 the first part is
 *      over. Step 2: for 16 frames its points go to the second shape, each time from the start.
 *      Step 3: it stands for 70 frames, and the ghosts start on frame 6. Step 4: it breaks up
 *      for 33 frames while the actors on it sink back. Steps 5 and 6: nothing is drawn any more
 *      and the end is noted. When the attack is stopped, step 1 goes straight to step 4. The
 *      actors on the ground are lifted with it all the time.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0045E70C ff7 UpdateSatanSlamGround */
void UpdateSatanSlamGround(void)
{
    int matrix[8];
    PictureEffectTask *task;
    EffectTask *started;
    int liftShare;
    int unusedValue;
    int theFadeShare;
    SatanSlamDrawWork *work;
    int thisUnused;
    int oneShapeShare;
    int unused[2];
    int thisHeight;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    work = (SatanSlamDrawWork *)GetScratchpad(0);
    switch (task->valueB) {
    case 0:
        thisHeight = task->pictureIndex * 219;
        liftShare = (task->pictureIndex + 1) * 219;
        theFadeShare = task->pictureIndex * 256;
        if (battlePaused) {
            break;
        }
        if (!task->pictureIndex) {
            PlayEffectSound(32, GetTargetsSoundPan(satanSlamTargets), 332);
        }
        if (task->pictureIndex < 16) {
            break;
        }
        task->valueB = 1;
        task->pictureIndex = 0;
    case 1:
        liftShare = 0xdb6;
        thisHeight = liftShare;
        theFadeShare = 0x1000;
        if (battlePaused) {
            break;
        }
        if (task->pictureIndex == 4) {
            started = &effectTasks[StartEffectTask((int)UpdateSatanSlamFlashes)];
            started->stepX = 0;
            started->stepY = 0xe49;
            PlayEffectSound(32, GetTargetsSoundPan(satanSlamTargets), 393);
        }
        if (task->pictureIndex == 21) {
            satanSlamFlags |= 0x40000040;
            task->pictureIndex++;
        }
        if (task->pictureIndex < 32) {
            break;
        }
        if (satanSlamFlags & 0x20000000) {
            task->valueB = 4;
        } else {
            task->valueB = 2;
        }
        task->pictureIndex = 0;
        break;
    case 2:
        liftShare = 0xdb6;
        thisHeight = liftShare;
        theFadeShare = 0x1000;
        if (battlePaused) {
            break;
        }
        if (task->pictureIndex == 1) {
            PlayEffectSound(32, GetTargetsSoundPan(satanSlamTargets), 331);
        }
        oneShapeShare = task->pictureIndex * 256;
        ResetSatanSlamPoints((int)satanSlamFirstPoints);
        MoveSatanSlamPoints((SatanSlamGroundPoint *)satanSlamGroundPoints, (SatanSlamPointMove *)satanSlamPointMoves, 309, oneShapeShare);
        if (task->pictureIndex < 16) {
            break;
        }
        task->valueB = 3;
        task->pictureIndex = 0;
    case 3:
        liftShare = 0xdb6;
        thisHeight = liftShare;
        theFadeShare = 0x1000;
        if (battlePaused) {
            break;
        }
        if (!task->pictureIndex) {
            PlayEffectSound(32, GetTargetsSoundPan(satanSlamTargets), 421);
        }
        if (task->pictureIndex == 6) {
            started = &effectTasks[StartEffectTask((int)StartSatanSlamGhosts)];
        }
        if (task->pictureIndex < 70) {
            break;
        }
        task->valueB = 4;
        task->pictureIndex = 0;
        break;
    case 4:
        thisHeight = 0xdb6;
        liftShare = 0xdb6 - (task->pictureIndex + 1) * 109;
        if (liftShare < 0) {
            liftShare = 0;
        }
        if (battlePaused) {
            break;
        }
        if (task->pictureIndex == 1) {
            PlayEffectSound(32, GetTargetsSoundPan(satanSlamTargets), 338);
        }
        if (task->pictureIndex <= 32) {
            break;
        }
        task->valueB = 5;
        task->pictureIndex = 0;
        break;
    case 5:
        theFadeShare = 0;
        liftShare = theFadeShare;
        thisHeight = liftShare;
        if (battlePaused) {
            break;
        }
        if (task->pictureIndex < 2) {
            break;
        }
        task->valueB = 6;
        task->pictureIndex = 0;
    case 6:
        theFadeShare = 0;
        liftShare = theFadeShare;
        thisHeight = liftShare;
        task->state = 0xffff;
        satanSlamFlags |= 0x10000000;
    }
    *(Block30 *)matrix = *(Block30 *)satanSlamGroundMatrix;
    scaleZ = 0x1000;
    scaleX = scaleZ;
    curScaleY = thisHeight;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    work->model = (DrawingList *)satanSlamGroundModel;
    work->orderingTable = battleOrderingTable + 112;
    work->depthShift = 12;
    work->packet = effectPacketPointer;
    if (task->valueB < 4) {
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        work->drawOptions = 2;
        work->baseColour = -0x7f7f7f80;
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(satanSlamTriangleTexture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(satanSlamTriangleTexture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(satanSlamQuadTexture));
        SetPrimitiveSprite(11, 1, (int)GetEffectTexture(satanSlamQuadTexture));
        effectPacketPointer = DrawSatanSlamGround(work, theFadeShare);
    } else {
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)((int)work + 48));
        PsxSetFarColour(0, 0, 0);
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(satanSlamTriangleTexture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(satanSlamTriangleTexture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(satanSlamQuadTexture));
        SetPrimitiveSprite(11, 1, (int)GetEffectTexture(satanSlamQuadTexture));
        effectPacketPointer = DrawSatanSlamPieces(work, task->pictureIndex + 4);
    }
    LiftActorsOnSatanSlamGround(work, liftShare);
    if (battlePaused) {
    } else {
        task->frame++;
        task->pictureIndex++;
    }
}

/* WHAT IT DOES: Moves the points of the ground of Satan Slam part of the way to the second
 *      shape.
 * HOW: Adds the share of each difference to each point, 0x1000 being the whole way.
 * Entry: the points, the differences, their number and the share.
 * Exit: nothing; the points are changed. */
/* @implements 0x0045ED5F ff7 MoveSatanSlamPoints */
void MoveSatanSlamPoints(SatanSlamGroundPoint *points, SatanSlamPointMove *moves, int count, int share)
{
    int index;

    for (index = 0; index < count; index++) {
        points[index].x += moves[index].moveX * share >> 12;
        points[index].y += moves[index].moveY * share >> 12;
        points[index].z += moves[index].moveZ * share >> 12;
    }
}

/* WHAT IT DOES: Draws the whole ground of Satan Slam.
 * HOW: The faces stand after the points; the length word at the start of the model tells where.
 *      The triangles come first, then the faces with four corners.
 * Entry: the drawing record and the fade.
 * Exit: the next free packet. */
/* @implements 0x0045EE08 ff7 DrawSatanSlamGround */
PsxTexturedPacket *DrawSatanSlamGround(SatanSlamDrawWork *work, int fadeShare)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    faces = DrawSatanSlamTriangles(work, points, faces, fadeShare);
    faces = DrawSatanSlamQuads(work, points, faces, fadeShare);
    return work->packet;
}

/* WHAT IT DOES: Draws the textured triangles of the ground of Satan Slam while it is whole.
 * HOW: Leaves out faces that cannot be projected or look away, unless option 1 shows both
 *      sides. The brightness is in the face: with option 2 the fade goes from the base colour
 *      to it, otherwise it is the colour that is faded. In low screen modes the texture places
 *      are halved. Every face is built in the same packet, as it is handed on at once.
 * Entry: the drawing record, the points, the list of faces with their number first, and the
 *        fade.
 * Exit: where the list ends. */
/* @implements 0x0045EE76 ff7 DrawSatanSlamTriangles */
int *DrawSatanSlamTriangles(SatanSlamDrawWork *work, int points, int *faces, int fadeShare)
{
    int myFaceCount;
    int unusedHeld;
    int optionsUsed;
    int index;
    PsxTexturedQuadBytes *facePacket;
    SatanSlamTriangle *face;
    int depthDifference;
    int theShade;

    myFaceCount = *faces & 0xffff;
    optionsUsed = work->drawOptions;
    depthDifference = 14 - work->depthShift;
    face = (SatanSlamTriangle *)((int)faces + 4);
    facePacket = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, face++) {
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 108), (TracedPoint *)((int)work + 116), (TracedPoint *)((int)work + 124));
        GteTransformTriangle();
        facePacket->tag = facePacket->tag & 0xffffff | 0x7000000;
        *(int *)((char *)facePacket + 20) = face->uv1 | work->textureBits;
        *(int *)((char *)facePacket + 12) = face->uv0;
        GteStoreFlag((int *)((int)work + 36));
        if (work->projectionFlags & 0x60000) {
            continue;
        }
        *(s16 *)((char *)facePacket + 28) = face->uv2;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facing > 0 || optionsUsed & 1) {
            GteStoreAverageDepth((int *)((int)work + 32));
            theShade = face->shade & 0xff;
            if (optionsUsed & 2) {
                PsxSetFarColour(theShade, theShade, theShade);
            } else {
                work->baseColour = theShade << 16 | theShade * 256 | theShade;
            }
            PsxDpqColour((ColourBytes *)((int)work + 40), fadeShare, (ColourBytes *)((int)facePacket + 4));
            facePacket->code = 36;
            if (battleResolutionMode != 2) {
                facePacket->u0 >>= 1;
                facePacket->v0 >>= 1;
                facePacket->u1 >>= 1;
                facePacket->v1 >>= 1;
                facePacket->u2 >>= 1;
                facePacket->v2 >>= 1;
            }
            DrawPsxPrimitive((PsxPacket *)facePacket);
        }
    }
    work->packet = (PsxTexturedPacket *)facePacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the textured faces with four corners of the ground of Satan Slam while it
 *      is whole.
 * HOW: Leaves out faces that cannot be projected or look away, unless option 1 shows both
 *      sides. A face whose depth is not above 0 is left out too. The brightness is in the face:
 *      with option 2 the fade goes from the base colour to it, otherwise it is the colour that
 *      is faded. In low screen modes the texture places are halved. Every face is built in the
 *      same packet, as it is handed on at once.
 * Entry: the drawing record, the points, the list of faces with their number first, and the
 *        fade.
 * Exit: where the list ends. */
/* @implements 0x0045F0D7 ff7 DrawSatanSlamQuads */
int *DrawSatanSlamQuads(SatanSlamDrawWork *work, int points, int *faces, int fadeShare)
{
    int myFaceCount;
    int unusedHeld;
    int optionsUsed;
    int index;
    PsxTexturedQuadBytes *facePacket;
    SatanSlamQuad *face;
    int depthDifference;
    int theShade;

    myFaceCount = *faces;
    optionsUsed = work->drawOptions;
    depthDifference = 14 - work->depthShift;
    face = (SatanSlamQuad *)((int)faces + 4);
    facePacket = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, face++) {
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        *(Block8 *)((char *)work + 132) = *(Block8 *)((char *)points + face->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 108), (TracedPoint *)((int)work + 116), (TracedPoint *)((int)work + 124));
        GteTransformTriangle();
        facePacket->tag = facePacket->tag & 0xffffff | 0x9000000;
        *(int *)((char *)facePacket + 20) = face->uv1 | work->textureBits;
        *(int *)((char *)facePacket + 12) = face->uv0;
        GteStoreFlag((int *)((int)work + 36));
        if (work->projectionFlags & 0x60000) {
            continue;
        }
        *(s16 *)((char *)facePacket + 28) = face->uv2;
        *(s16 *)((char *)facePacket + 36) = face->uv3;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facing > 0 || optionsUsed & 1) {
            GteLoadVertex3((ScratchCorners *)((int)work + 132));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            if (work->averageDepth > 0) {
                theShade = face->shade & 0xff;
                if (optionsUsed & 2) {
                    PsxSetFarColour(theShade, theShade, theShade);
                } else {
                    work->baseColour = theShade << 16 | theShade * 256 | theShade;
                }
                PsxDpqColour((ColourBytes *)((int)work + 40), fadeShare, (ColourBytes *)((int)facePacket + 4));
                facePacket->code = 44;
                if (battleResolutionMode != 2) {
                    facePacket->u0 >>= 1;
                    facePacket->v0 >>= 1;
                    facePacket->u1 >>= 1;
                    facePacket->v1 >>= 1;
                    facePacket->u2 >>= 1;
                    facePacket->v2 >>= 1;
                    facePacket->u3 >>= 1;
                    facePacket->v3 >>= 1;
                }
                DrawPsxPrimitive((PsxPacket *)facePacket);
            }
        }
    }
    work->packet = (PsxTexturedPacket *)facePacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the ground of Satan Slam while it breaks up.
 * HOW: The same as for the whole ground, but the pieces are counted from 0 through both kinds
 *      of faces.
 * Entry: the drawing record and the frames since the ground began to break up.
 * Exit: the next free packet. */
/* @implements 0x0045F3A1 ff7 DrawSatanSlamPieces */
PsxTexturedPacket *DrawSatanSlamPieces(SatanSlamDrawWork *work, int time)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceNumber = 0;
    faces = DrawSatanSlamTrianglePieces(work, points, faces, time);
    faces = DrawSatanSlamQuadPieces(work, points, faces, time);
    return work->packet;
}

/* WHAT IT DOES: Draws the triangles of the ground of Satan Slam while it breaks up, each one
 *      flying off by itself.
 * HOW: A piece whose delay is over turns about its own middle and rises for 12 frames, then it
 *      is gone. From its fifth frame it is drawn blended and fades. A piece that cannot be
 *      projected is gone at once. Both sides are seen. In low screen modes the texture places
 *      are halved.
 * Entry: the drawing record with the number of the next piece, the points, the list of faces
 *        with their number first, and the frames since the ground began to break up.
 * Exit: where the list ends; the number of the next piece goes on. */
/* @implements 0x0045F419 ff7 DrawSatanSlamTrianglePieces */
int *DrawSatanSlamTrianglePieces(SatanSlamDrawWork *work, int points, int *faces, int time)
{
    int myFaceCount;
    int fadeShare;
    int pieceNumber;
    int index;
    PsxTexturedQuadBytes *thePacket;
    int packetCode;
    SatanSlamTrianglePiece *face;
    int depthDifference;
    int theShade;

    myFaceCount = *faces & 0xffff;
    pieceNumber = work->pieceNumber;
    depthDifference = 14 - work->depthShift;
    face = (SatanSlamTrianglePiece *)((int)faces + 4);
    thePacket = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, pieceNumber++, face++) {
        if (satanSlamPieces[pieceNumber].age >= 12) {
            continue;
        }
        *(Block8 *)((char *)work + 140) = *(Block8 *)((char *)satanSlamPieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        work->corner0X -= work->middleX;
        work->corner0Y -= work->middleY;
        work->corner0Z -= work->middleZ;
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        work->corner1X -= work->middleX;
        work->corner1Y -= work->middleY;
        work->corner1Z -= work->middleZ;
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        work->corner2X -= work->middleX;
        work->corner2Y -= work->middleY;
        work->corner2Z -= work->middleZ;
        work->pieceShiftX = work->middleX;
        work->pieceShiftY = work->middleY + satanSlamPieces[pieceNumber].risenY;
        work->pieceShiftZ = work->middleZ;
        if (satanSlamPieces[pieceNumber].delay < time && !battlePaused) {
            satanSlamPieces[pieceNumber].turnX += satanSlamPieces[pieceNumber].spinX;
            satanSlamPieces[pieceNumber].turnZ += satanSlamPieces[pieceNumber].spinZ;
            satanSlamPieces[pieceNumber].risenY += satanSlamPieces[pieceNumber].riseStep;
            satanSlamPieces[pieceNumber].age++;
        }
        PsxRotMatrix((EffectScratchVector *)(pieceNumber * 24 + (int)&satanSlamPieces[0].turnX), (PsxTurnMatrix *)((int)work + 78));
        PsxCompMatrix((PsxMatrix *)((int)work + 48), (char *)((int)work + 78), (PsxMatrixNode *)((int)work + 78));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 78));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 78));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 108), (TracedPoint *)((int)work + 116), (TracedPoint *)((int)work + 124));
        GteTransformTriangle();
        thePacket->tag = thePacket->tag & 0xffffff | 0x7000000;
        *(int *)((char *)thePacket + 20) = face->uv1 | work->textureBits;
        *(int *)((char *)thePacket + 12) = face->uv0;
        if (satanSlamPieces[pieceNumber].age <= 4) {
            fadeShare = 0;
            packetCode = 36;
        } else {
            fadeShare = (satanSlamPieces[pieceNumber].age - 4) * 512;
            packetCode = 38;
        }
        GteStoreFlag((int *)((int)work + 36));
        if (work->projectionFlags & 0x60000) {
            satanSlamPieces[pieceNumber].age = 12;
            continue;
        }
        *(s16 *)((char *)thePacket + 28) = face->uv2;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facing) {
            GteStoreAverageDepth((int *)((int)work + 32));
            theShade = face->shade & 0xff;
            work->baseColour = theShade << 16 | theShade * 256 | theShade;
            PsxDpqColour((ColourBytes *)((int)work + 40), fadeShare, (ColourBytes *)((int)thePacket + 4));
            thePacket->code = packetCode;
            if (battleResolutionMode != 2) {
                thePacket->u0 >>= 1;
                thePacket->v0 >>= 1;
                thePacket->u1 >>= 1;
                thePacket->v1 >>= 1;
                thePacket->u2 >>= 1;
                thePacket->v2 >>= 1;
            }
            DrawPsxPrimitive((PsxPacket *)thePacket);
        }
    }
    work->pieceNumber = pieceNumber;
    work->packet = (PsxTexturedPacket *)thePacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the faces with four corners of the ground of Satan Slam while it breaks
 *      up, each one flying off by itself.
 * HOW: A piece whose delay is over turns about its own middle and rises for 12 frames, then it
 *      is gone. From its fifth frame it is drawn blended and fades. A piece that cannot be
 *      projected is gone at once. Both sides are seen. In low screen modes the texture places
 *      are halved.
 * Entry: the drawing record with the number of the next piece, the points, the list of faces
 *        with their number first, and the frames since the ground began to break up.
 * Exit: where the list ends; the number of the next piece goes on. */
/* @implements 0x0045F917 ff7 DrawSatanSlamQuadPieces */
int *DrawSatanSlamQuadPieces(SatanSlamDrawWork *work, int points, int *faces, int time)
{
    int myFaceCount;
    int fadeShare;
    int pieceNumber;
    int index;
    PsxTexturedQuadBytes *thePacket;
    int packetCode;
    SatanSlamQuadPiece *face;
    int depthDifference;
    int theShade;

    myFaceCount = *faces;
    pieceNumber = work->pieceNumber;
    depthDifference = 14 - work->depthShift;
    face = (SatanSlamQuadPiece *)((int)faces + 4);
    thePacket = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    for (index = 0; index < myFaceCount; index++, pieceNumber++, face++) {
        if (satanSlamPieces[pieceNumber].age >= 12) {
            continue;
        }
        *(Block8 *)((char *)work + 140) = *(Block8 *)((char *)satanSlamPieces + pieceNumber * 24);
        *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + face->corner0);
        work->corner0X -= work->middleX;
        work->corner0Y -= work->middleY;
        work->corner0Z -= work->middleZ;
        *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + face->corner1);
        work->corner1X -= work->middleX;
        work->corner1Y -= work->middleY;
        work->corner1Z -= work->middleZ;
        *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + face->corner2);
        work->corner2X -= work->middleX;
        work->corner2Y -= work->middleY;
        work->corner2Z -= work->middleZ;
        *(Block8 *)((char *)work + 132) = *(Block8 *)((char *)points + face->corner3);
        work->corner3X -= work->middleX;
        work->corner3Y -= work->middleY;
        work->corner3Z -= work->middleZ;
        work->pieceShiftX = work->middleX;
        work->pieceShiftY = work->middleY + satanSlamPieces[pieceNumber].risenY;
        work->pieceShiftZ = work->middleZ;
        if (satanSlamPieces[pieceNumber].delay < time && !battlePaused) {
            satanSlamPieces[pieceNumber].turnX += satanSlamPieces[pieceNumber].spinX;
            satanSlamPieces[pieceNumber].turnZ += satanSlamPieces[pieceNumber].spinZ;
            satanSlamPieces[pieceNumber].risenY += satanSlamPieces[pieceNumber].riseStep;
            satanSlamPieces[pieceNumber].age++;
        }
        PsxRotMatrix((EffectScratchVector *)(pieceNumber * 24 + (int)&satanSlamPieces[0].turnX), (PsxTurnMatrix *)((int)work + 78));
        PsxCompMatrix((PsxMatrix *)((int)work + 48), (char *)((int)work + 78), (PsxMatrixNode *)((int)work + 78));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 78));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 78));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 108), (TracedPoint *)((int)work + 116), (TracedPoint *)((int)work + 124));
        GteTransformTriangle();
        thePacket->tag = thePacket->tag & 0xffffff | 0x9000000;
        *(int *)((char *)thePacket + 20) = face->uv1 | work->textureBits;
        *(int *)((char *)thePacket + 12) = face->uv0;
        if (satanSlamPieces[pieceNumber].age <= 4) {
            fadeShare = 0;
            packetCode = 44;
        } else {
            fadeShare = (satanSlamPieces[pieceNumber].age - 4) * 512;
            packetCode = 46;
        }
        GteStoreFlag((int *)((int)work + 36));
        if (work->projectionFlags & 0x60000) {
            satanSlamPieces[pieceNumber].age = 12;
            continue;
        }
        *(s16 *)((char *)thePacket + 28) = face->uv2;
        *(s16 *)((char *)thePacket + 36) = face->uv3;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facing) {
            GteLoadVertex3((ScratchCorners *)((int)work + 132));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            theShade = face->shade & 0xff;
            work->baseColour = theShade << 16 | theShade * 256 | theShade;
            PsxDpqColour((ColourBytes *)((int)work + 40), fadeShare, (ColourBytes *)((int)thePacket + 4));
            thePacket->code = packetCode;
            if (battleResolutionMode != 2) {
                thePacket->u0 >>= 1;
                thePacket->v0 >>= 1;
                thePacket->u1 >>= 1;
                thePacket->v1 >>= 1;
                thePacket->u2 >>= 1;
                thePacket->v2 >>= 1;
                thePacket->u3 >>= 1;
                thePacket->v3 >>= 1;
            }
            DrawPsxPrimitive((PsxPacket *)thePacket);
        }
    }
    work->pieceNumber = pieceNumber;
    work->packet = (PsxTexturedPacket *)thePacket;
    return (int *)face;
}

/* WHAT IT DOES: Task that starts the ghosts of Satan Slam, each on its own frame.
 * HOW: A table gives the start frame, the start place, two goals, the first direction, the
 *      speed and the largest turn for each ghost. Places and directions are turned with the
 *      ground. The start place is the first entry of the trail. The task ends at frame 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0045FECC ff7 StartSatanSlamGhosts */
void StartSatanSlamGhosts(void)
{
    EffectTask *task;
    MovingEffectTask *started;
    int direction[5];
    int curGhost;
    int path;
    s16 thePoint[2];
    s16 pointZ;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame >= 0 && task->frame < 10) {
            curGhost = satanSlamGhostCount;
            for (path = 0; path < 8; path++) {
                if (satanSlamGhostPaths[path].startFrame != task->frame) {
                    continue;
                }
                satanSlamGhostPaths[path].startFrame = -1;
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateSatanSlamGhost)];
                started->stepX = 0x1b85;
                started->stepY = path;
                started->valueC = 0;
                started->stepC = curGhost;
                satanSlamGhosts[curGhost].flags |= 0x4000000;
                PsxApplyMatrixSV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchVector *)(path * 56 + (int)satanSlamGhostStarts), (PointWork *)thePoint);
                satanSlamGhosts[curGhost].x = thePoint[0] + satanSlamGroundX;
                satanSlamGhosts[curGhost].y = thePoint[1] + satanSlamGroundY;
                satanSlamGhosts[curGhost].z = pointZ + satanSlamGroundZ;
                PsxApplyMatrixSV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchVector *)(path * 56 + (int)satanSlamGhostFirstGoals), (PointWork *)thePoint);
                satanSlamGhosts[curGhost].goalX = thePoint[0] + satanSlamGroundX;
                satanSlamGhosts[curGhost].goalY = thePoint[1] + satanSlamGroundY;
                satanSlamGhosts[curGhost].goalZ = pointZ + satanSlamGroundZ;
                PsxVectorNormal((EffectScratchWork *)(path * 56 + (int)satanSlamGhostDirections), (EffectScratchWork *)direction);
                PsxApplyMatrixLV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchWork *)direction, (EffectScratchWork *)(curGhost * 152 + (int)satanSlamGhostFlight));
                satanSlamGhosts[curGhost].turnLimit = satanSlamGhostPaths[path].firstTurnLimit;
                satanSlamGhosts[curGhost].speed = satanSlamGhostPaths[path].speed;
                satanSlamGhosts[curGhost].goalReach = 0x4b0;
                PsxApplyMatrixLV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchWork *)satanSlamGhostForward, (EffectScratchWork *)(curGhost * 152 + (int)satanSlamGhostModelAxis));
                *(Block8 *)((char *)satanSlamTrailPlaces + curGhost * 64) = *(Block8 *)((char *)satanSlamGhosts + curGhost * 152 + 4);
                AddSatanSlamTrailPlace((int *)(curGhost * 44 + (int)&satanSlamTrails[0].nextPlace), (EffectScratchVector *)(curGhost * 64 + (int)satanSlamTrailPlaces));
                curGhost++;
            }
            satanSlamGhostCount = curGhost;
        }
        if (task->frame >= 12) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Adds a place to the ring of the last places of a ghost of Satan Slam.
 * HOW: The ring has eight entries. When it is full, the oldest one is dropped, so that seven
 *      are kept.
 * Entry: the ring and the place.
 * Exit: nothing; the ring is changed. */
/* @implements 0x004601C8 ff7 AddSatanSlamTrailPlace */
void AddSatanSlamTrailPlace(int *trail, EffectScratchVector *place)
{
    int theCount;
    int oldest;
    int slot;

    slot = *trail;
    oldest = trail[1];
    theCount = trail[2];
    trail[slot + 3] = (int)place;
    slot++;
    theCount++;
    if (theCount >= 8) {
        theCount = 8;
    }
    if (slot >= 8) {
        slot = 0;
    }
    if (slot == oldest) {
        oldest++;
        theCount--;
        if (theCount < 0) {
            theCount = 0;
        }
        if (oldest >= 8) {
            oldest = 0;
        }
    }
    *trail = slot;
    trail[1] = oldest;
    trail[2] = theCount;
}

/* WHAT IT DOES: Task of a ghost of Satan Slam: it flies to its first goal, then away past the
 *      second, with smoke behind it.
 * HOW: When the first goal is reached, the next one is put 1200 ahead in the flat direction of
 *      the second goal and gets 5 higher each frame, and the ghost may turn by another amount.
 *      The model is drawn at the place with the turn of the flight, and one picture of smoke
 *      for each place of the trail. From frame 43 it fades; the task ends at 55.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00460273 ff7 UpdateSatanSlamGhost */
void UpdateSatanSlamGhost(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    int *trailHere;
    int theHeadingX;
    int headingY;
    int aheadZ;
    int notUsed;
    int indexHeld;
    int puffSizeValue;
    int fadeFramesLocal;
    SatanSlamGhost *ghost;
    s16 goalPoint[2];
    s16 goalDepth;
    int unused[6];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    u8 oneLight;

    satanSlamSmokeSprite = GetSecondOfSet(0, satanSlamDrawings);
    satanSlamSmokeTexture = GetSpriteOfSet(0, satanSlamDrawings);
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ghost = &satanSlamGhosts[task->stepC];
    trailHere = (int *)(task->stepC * 44 + (int)&satanSlamTrails[0].nextPlace);
    if (!battlePaused) {
        MoveSatanSlamGhost(ghost);
        *(Block8 *)((char *)satanSlamTrailPlaces + task->stepC * 64 + *trailHere * 8) = *(Block8 *)((char *)ghost + 4);
        AddSatanSlamTrailPlace(trailHere, (EffectScratchVector *)((int)satanSlamTrailPlaces + task->stepC * 64 + *trailHere * 8));
    }
    switch (task->valueC) {
    case 0:
        if (ghost->flags < 0) {
            PsxApplyMatrixSV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchVector *)(task->stepY * 56 + (int)satanSlamGhostSecondGoals), (PointWork *)goalPoint);
            goalPoint[0] += satanSlamGroundX;
            goalPoint[1] += satanSlamGroundY;
            goalDepth += satanSlamGroundZ;
            theHeadingX = goalPoint[0] - ghost->x;
            headingY = 0;
            aheadZ = goalDepth - ghost->z;
            PsxVectorNormal((EffectScratchWork *)&theHeadingX, (EffectScratchWork *)&theHeadingX);
            indexHeld = 0x4b0;
            ghost->goalX = ghost->x + (indexHeld * theHeadingX >> 12);
            ghost->goalY = ghost->y;
            ghost->goalZ = ghost->z + (indexHeld * aheadZ >> 12);
            ghost->turnLimit = satanSlamGhostPaths[task->stepY].secondTurnLimit;
            ghost->flags |= 0x40000000;
            task->valueC = 1;
        }
        break;
    case 1:
        ghost->goalY -= 5;
    }
    *(Block30 *)turnMatrix = *(Block30 *)satanSlamGroundMatrix;
    PsxMulMatrix2((PsxMatrix *)((int)ghost + 120), (PsxMatrixNode *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = ghost->x;
    *(int *)((char *)shiftXY + 6) = ghost->y;
    *(int *)((char *)shiftDepth + 2) = ghost->z;
    scaleZ = task->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, satanSlamDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 43) {
        fadeFramesLocal = task->frame - 43;
        request->fade = fadeFramesLocal * 341;
        oneLight = 64 - fadeFramesLocal * 5;
    } else {
        request->fade = 0;
        oneLight = 64;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    satanSlamSmokeBlue = oneLight;
    satanSlamSmokeGreen = satanSlamSmokeBlue;
    satanSlamSmokeRed = satanSlamSmokeGreen;
    puffSizeValue = 0x1f40;
    fadeFramesLocal = trailHere[1];
    for (indexHeld = 0; indexHeld < trailHere[2]; fadeFramesLocal++, indexHeld++) {
        if (fadeFramesLocal >= 8) {
            fadeFramesLocal = 0;
        }
        satanSlamSmokeFrame = indexHeld * 2;
        PlaceScaledBillboard((EffectScratchVector *)trailHere[fadeFramesLocal + 3], puffSizeValue, -(puffSizeValue >> 4));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&satanSlamSmokeSprite, battleOrderingTable + 112, 12, effectPacketPointer);
    }
    if (task->frame >= 55) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Moves a ghost of Satan Slam by one frame: it turns towards its goal and flies
 *      on.
 * HOW: Works out the direction and the distance to the goal and notes when it is near enough.
 *      The direction of flight turns towards the goal, by no more than the limit when flag
 *      0x4000000 is set. The speed is always the whole step; the limit by the distance is
 *      worked out but overwritten. The turn of the model is made in one step, or as a flat turn
 *      and a tilt, so that it does not roll.
 * Entry: the ghost.
 * Exit: nothing; its place, direction and matrix are changed. */
/* @implements 0x004606D0 ff7 MoveSatanSlamGhost */
void MoveSatanSlamGhost(SatanSlamGhost *ghost)
{
    int turnMatrix[8];
    int axisX;
    int curAxisY;
    int flatZ;
    int notUsed;
    int oneDistance;
    int angle;
    int turnAngle;
    int tiltMatrix[8];
    int secondAxisHeld[4];

    ghost->towardsX = ghost->goalX - ghost->x;
    ghost->towardsY = ghost->goalY - ghost->y;
    ghost->towardsZ = ghost->goalZ - ghost->z;
    oneDistance = PsxVectorNormal((EffectScratchWork *)((int)ghost + 60), (EffectScratchWork *)((int)ghost + 60));
    oneDistance = PsxSquareRoot0(oneDistance);
    if (oneDistance <= ghost->goalReach) {
        if (!(ghost->flags & 0x40000000)) {
            ghost->flags |= ~0x7fffffff;
        }
    } else {
        ghost->flags &= 0x3fffffff;
    }
    ghost->goalDistance = oneDistance;
    if (ghost->flags & 0x8000000 && oneDistance > ghost->speed) {
        oneDistance = ghost->speed;
    }
    oneDistance = ghost->speed;
    ghost->distanceMoved = oneDistance;
    turnAngle = AngleBetweenVectors((ScaleWork *)((int)ghost + 20), (ScaleWork *)((int)ghost + 60), (EffectScratchWork *)&axisX);
    ghost->turnNeeded = turnAngle;
    if (ghost->flags & 0x4000000 && ghost->turnLimit < turnAngle) {
        turnAngle = ghost->turnLimit;
    }
    ghost->turnTaken = turnAngle;
    BuildAxisAngleMatrix(turnAngle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&axisX);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)((int)ghost + 20), (EffectScratchWork *)((int)ghost + 20));
    *(Block8 *)((char *)ghost + 12) = *(Block8 *)((char *)ghost + 4);
    ghost->x += oneDistance * ghost->directionX >> 12;
    ghost->y += oneDistance * ghost->directionY >> 12;
    ghost->z += oneDistance * ghost->directionZ >> 12;
    if (ghost->flags & 0x10000000) {
        angle = AngleBetweenVectors((ScaleWork *)((int)ghost + 104), (ScaleWork *)((int)ghost + 20), (EffectScratchWork *)&axisX);
        BuildAxisAngleMatrix(angle, (PsxMatrix *)((int)ghost + 120), (EffectScratchWork *)&axisX);
    } else {
        axisX = ghost->directionX;
        curAxisY = 0;
        flatZ = ghost->directionZ;
        PsxVectorNormal((EffectScratchWork *)&axisX, (EffectScratchWork *)&axisX);
        angle = AngleBetweenVectors((ScaleWork *)((int)ghost + 104), (ScaleWork *)&axisX, (EffectScratchWork *)secondAxisHeld);
        BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)secondAxisHeld);
        angle = AngleBetweenVectors((ScaleWork *)&axisX, (ScaleWork *)((int)ghost + 20), (EffectScratchWork *)secondAxisHeld);
        BuildAxisAngleMatrix(angle, (PsxMatrix *)tiltMatrix, (EffectScratchWork *)secondAxisHeld);
        PsxMulMatrix0((PsxMatrix *)tiltMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)((int)ghost + 120));
    }
}

/* WHAT IT DOES: Task of the two flashes side by side on the raised ground of Satan Slam.
 * HOW: The two points lie 870 to the left and the right, 1370 high and 970 in front of the
 *      middle of the ground. They are taken into the camera's space and moved nearer to the
 *      camera by an eighth of the size. The model grows for 4 frames and then halves its size
 *      each frame; the task ends at 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0046098D ff7 UpdateSatanSlamFlashes */
void UpdateSatanSlamFlashes(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int nearerUsed;
    EffectTask *flashesUsed;
    int myLeftX;
    int curLeftY;
    int thisLeftZ;
    int leftPadValue;
    int thisSightX;
    int sightYHeld;
    int sightZ;
    int notUsed;
    s16 thisTurn[2];
    s16 leanZ;
    int rightX;
    int secondY;
    int oneRightZ;
    int secondPadVar;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    flashesUsed = &effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = 0;
    leanZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    myLeftX = -870;
    curLeftY = -0x55a;
    thisLeftZ = -970;
    rightX = 870;
    secondY = -0x55a;
    oneRightZ = -970;
    scaleZ = flashesUsed->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxApplyMatrixLV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchWork *)&myLeftX, (EffectScratchWork *)&myLeftX);
    PsxApplyMatrixLV((PsxMatrix *)satanSlamGroundMatrix, (EffectScratchWork *)&rightX, (EffectScratchWork *)&rightX);
    myLeftX += satanSlamGroundX;
    curLeftY += satanSlamGroundY;
    thisLeftZ += satanSlamGroundZ;
    rightX += satanSlamGroundX;
    secondY += satanSlamGroundY;
    oneRightZ += satanSlamGroundZ;
    PsxApplyMatrixLV((PsxMatrix *)battleCameraMatrix, (EffectScratchWork *)&myLeftX, (EffectScratchWork *)&myLeftX);
    PsxApplyMatrixLV((PsxMatrix *)battleCameraMatrix, (EffectScratchWork *)&rightX, (EffectScratchWork *)&rightX);
    myLeftX += battleCameraTransX;
    curLeftY += battleCameraTransY;
    thisLeftZ += battleCameraTransZ;
    rightX += battleCameraTransX;
    secondY += battleCameraTransY;
    oneRightZ += battleCameraTransZ;
    nearerUsed = -(flashesUsed->stepX >> 3);
    PsxVectorNormal((EffectScratchWork *)&myLeftX, (EffectScratchWork *)&thisSightX);
    myLeftX += nearerUsed * thisSightX >> 12;
    curLeftY += nearerUsed * sightYHeld >> 12;
    thisLeftZ += nearerUsed * sightZ >> 12;
    PsxVectorNormal((EffectScratchWork *)&rightX, (EffectScratchWork *)&thisSightX);
    rightX += nearerUsed * thisSightX >> 12;
    secondY += nearerUsed * sightYHeld >> 12;
    oneRightZ += nearerUsed * sightZ >> 12;
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, satanSlamDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    PsxSetFarColour(0, 0, 0);
    *(int *)((char *)shiftXY + 2) = myLeftX;
    *(int *)((char *)shiftXY + 6) = curLeftY;
    *(int *)((char *)shiftDepth + 2) = thisLeftZ;
    *(int *)((char *)shiftDepth + 6) = leftPadValue;
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    *(int *)((char *)shiftXY + 2) = rightX;
    *(int *)((char *)shiftXY + 6) = secondY;
    *(int *)((char *)shiftDepth + 2) = oneRightZ;
    *(int *)((char *)shiftDepth + 6) = secondPadVar;
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flashesUsed->frame >= 12) {
        flashesUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (flashesUsed->frame < 4) {
            flashesUsed->stepX += flashesUsed->stepY;
        } else {
            flashesUsed->stepX >>= 1;
        }
        flashesUsed->frame++;
    }
}

/* WHAT IT DOES: Puts the points of the ground of Satan Slam back to the first shape.
 * HOW: Copies 309 points of 8 bytes.
 * Entry: the untouched points.
 * Exit: nothing. */
/* @implements 0x00460CFA ff7 ResetSatanSlamPoints */
void ResetSatanSlamPoints(int source)
{
    int groundPoints;
    int index;

    groundPoints = (int)satanSlamGroundPoints;
    for (index = 0; index < 309; index++) {
        ((Block8 *)groundPoints)[index] = ((Block8 *)source)[index];
    }
}

/* WHAT IT DOES: Puts every actor that stands on the ground of Satan Slam on top of it.
 * HOW: An actor inside the rectangle of the ground is looked up in the grid. When a face is
 *      found, the height of the actor over it, times the height the ground has grown to, is
 *      taken off its old height. A lifted actor has no shadow; when it is down again it gets it
 *      back if it had one.
 * Entry: the drawing record and the height the ground has grown to, 0x1000 being the height in
 *        the model.
 * Exit: nothing; the heights and the shadow flags of the actors are changed. */
/* @implements 0x00460D44 ff7 LiftActorsOnSatanSlamGround */
void LiftActorsOnSatanSlamGround(SatanSlamDrawWork *work, int heightShare)
{
    int nearEdge;
    int curUnused;
    int lowestX;
    int theLift;
    int thisSlot;
    int farEdge;
    PsxShortVector *actorPlace;
    int ownRightEdge;

    work->model = (DrawingList *)satanSlamGroundModel;
    work->drawOptions = satanSlamGroundReversed;
    if (satanSlamGroundReversed) {
        lowestX = satanSlamGroundX - 0x888;
        ownRightEdge = satanSlamGroundX + 0x888;
        nearEdge = satanSlamGroundZ - 0xd58;
        farEdge = satanSlamGroundZ + 0xe70;
    } else {
        lowestX = satanSlamGroundX - 0x888;
        ownRightEdge = satanSlamGroundX + 0x888;
        nearEdge = satanSlamGroundZ - 0xe70;
        farEdge = satanSlamGroundZ + 0xd58;
    }
    for (thisSlot = 0; thisSlot < 10; thisSlot++) {
        actorPlace = (PsxShortVector *)(thisSlot * 0x1aec + (int)&battleActorStates[0].x);
        if (actorPlace->x >= lowestX && (actorPlace->x <= ownRightEdge && (actorPlace->z >= nearEdge && actorPlace->z <= farEdge))) {
            FindSatanSlamGroundUnder(work, actorPlace);
            if (work->facesFound) {
                work->actorY = satanSlamActorYs[thisSlot].y;
                theLift = DistanceDownToPlane((PsxShortVector *)((int)work + 148), (PsxShortVector *)((int)work + 156), (PlaneNormal *)((int)work + 164));
                theLift = theLift * heightShare >> 12;
                battleActorStates[thisSlot].y = satanSlamActorYs[thisSlot].y - theLift;
                if (theLift) {
                    battleActorStates[thisSlot].displayFlags |= 0x10;
                } else if (!(satanSlamActorFlags[thisSlot] & 0x10)) {
                    battleActorStates[thisSlot].displayFlags &= 0xef;
                }
            }
        }
    }
}

/* WHAT IT DOES: Finds the highest face of the ground of Satan Slam under an actor.
 * HOW: Takes the place of the actor from the middle of the ground, turned round when the ground
 *      is, and looks through the squares of the grid round it, one further on each side. A face
 *      counts when the actor is inside one of its triangles as seen from above, when its middle
 *      is higher than that of the last one found, and when it looks up. Its first corner and
 *      its direction are kept.
 * Entry: the drawing record and the place of the actor.
 * Exit: nothing; the record holds the number of faces found, a point of the best one and its
 *        direction. */
/* @implements 0x00460F36 ff7 FindSatanSlamGroundUnder */
void FindSatanSlamGroundUnder(SatanSlamDrawWork *work, PsxShortVector *place)
{
    int points;
    int cornerHeights;
    int theInside;
    int column;
    int row;
    int thePlaceZ;
    int bestHeight;
    int placeXNow;
    PsxShortVector *faceCorners;
    int rowEndWord;
    int first_row_here;
    SatanSlamGridNode *nodeHeld;
    int curLastColumn;
    int columnStart;

    points = (int)work->model + 4;
    placeXNow = place->x - satanSlamGroundX;
    bestHeight = 1;
    thePlaceZ = place->z - satanSlamGroundZ;
    if (work->drawOptions) {
        placeXNow *= -1;
        thePlaceZ *= -1;
    }
    work->actorX = placeXNow;
    work->actorY = place->y;
    work->actorZ = thePlaceZ;
    placeXNow += 0x888;
    thePlaceZ += 0xe70;
    placeXNow /= 512;
    thePlaceZ /= 512;
    columnStart = placeXNow - 1;
    curLastColumn = placeXNow + 2;
    first_row_here = thePlaceZ - 1;
    rowEndWord = thePlaceZ + 2;
    columnStart = columnStart < 0 ? 0 : columnStart > 8 ? 8 : columnStart;
    curLastColumn = curLastColumn < 0 ? 0 : curLastColumn > 8 ? 8 : curLastColumn;
    first_row_here = first_row_here < 0 ? 0 : first_row_here > 13 ? 13 : first_row_here;
    rowEndWord = rowEndWord < 0 ? 0 : rowEndWord > 13 ? 13 : rowEndWord;
    work->squaresSearched = 0;
    work->facesFound = 0;
    for (row = first_row_here; row < rowEndWord; row++) {
        for (column = columnStart; column < curLastColumn; column++) {
            if (*(int *)((char *)satanSlamGrid + row * 36 + column * 4) == 1) {
                continue;
            }
            work->squaresSearched++;
            nodeHeld = (SatanSlamGridNode *)*(int *)((char *)satanSlamGrid + row * 36 + column * 4);
            for (;;) {
                faceCorners = nodeHeld->corners;
                *(Block8 *)((char *)work + 108) = *(Block8 *)((char *)points + *(u16 *)&faceCorners->x);
                *(Block8 *)((char *)work + 116) = *(Block8 *)((char *)points + *(u16 *)&faceCorners->y);
                *(Block8 *)((char *)work + 124) = *(Block8 *)((char *)points + *(u16 *)&faceCorners->z);
                *(Block8 *)((char *)work + 132) = *(Block8 *)((char *)points + *(u16 *)&faceCorners->height);
                theInside = IsInSatanSlamTriangle((SatanSlamTestPoint *)((int)work + 148), (SatanSlamTestCornerA *)((int)work + 108), (SatanSlamTestCornerB *)((int)work + 116), (SatanSlamTestCornerC *)((int)work + 124));
                cornerHeights = work->corner0Y + work->corner1Y + work->corner2Y;
                if (nodeHeld->hasFourCorners) {
                    if (!theInside) {
                        theInside = IsInSatanSlamTriangle((SatanSlamTestPoint *)((int)work + 148), (SatanSlamTestCornerA *)((int)work + 116), (SatanSlamTestCornerB *)((int)work + 132), (SatanSlamTestCornerC *)((int)work + 124));
                    }
                    cornerHeights += work->corner3Y;
                    cornerHeights /= 4;
                } else {
                    cornerHeights /= 3;
                }
                if (theInside == 1 && cornerHeights < bestHeight) {
                    work->edgeAX = work->corner1X - work->corner2X;
                    work->edgeAY = work->corner1Y - work->corner2Y;
                    work->edgeAZ = work->corner1Z - work->corner2Z;
                    work->edgeBX = work->corner0X - work->corner1X;
                    work->edgeBY = work->corner0Y - work->corner1Y;
                    work->edgeBZ = work->corner0Z - work->corner1Z;
                    PsxOuterProduct12((ScaleWork *)((int)work + 180), (ScaleWork *)((int)work + 196), (EffectScratchWork *)((int)work + 164));
                    if (work->normalY <= 0) {
                        PsxVectorNormal((EffectScratchWork *)((int)work + 164), (EffectScratchWork *)((int)work + 164));
                        bestHeight = cornerHeights;
                        *(Block8 *)((char *)work + 156) = *(Block8 *)((char *)work + 108);
                        work->facesFound++;
                    }
                }
                if ((int)nodeHeld->next == 1) {
                    break;
                }
                nodeHeld = nodeHeld->next;
            }
        }
    }
}

/* WHAT IT DOES: Tells whether a point lies in a triangle of the ground of Satan Slam as seen
 *      from above.
 * HOW: Works out on which side of each edge the point lies and asks whether all three are below
 *      0. A point on an edge counts as below 0.
 * Entry: the point and the three corners.
 * Exit: 1 when it is inside, otherwise 0. */
/* @implements 0x004613EE ff7 IsInSatanSlamTriangle */
int IsInSatanSlamTriangle(SatanSlamTestPoint *point, SatanSlamTestCornerA *cornerA, SatanSlamTestCornerB *cornerB, SatanSlamTestCornerC *cornerC)
{
    int theThirdSide;
    int secondSide;
    int firstSide;

    firstSide = (point->x - cornerA->x) * -(cornerB->z - cornerA->z) + (point->z - cornerA->z) * (cornerB->x - cornerA->x);
    secondSide = (point->x - cornerB->x) * -(cornerC->z - cornerB->z) + (point->z - cornerB->z) * (cornerC->x - cornerB->x);
    theThirdSide = (point->x - cornerC->x) * -(cornerA->z - cornerC->z) + (point->z - cornerC->z) * (cornerA->x - cornerC->x);
    if (!firstSide) {
        firstSide = -1;
    }
    if (!secondSide) {
        secondSide = -1;
    }
    if (!theThirdSide) {
        theThirdSide = -1;
    }
    firstSide = firstSide & secondSide & theThirdSide;
    return firstSide < 0;
}

/* WHAT IT DOES: Task that keeps the battle waiting until a part of Satan Slam is over.
 * HOW: Does nothing until the flag it was given is set, and then ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00461511 ff7 WaitForSatanSlam */
void WaitForSatanSlam(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (satanSlamFlags & task->valueC) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draw task that ends itself when Satan Slam is over.
 * HOW: The sign bit of the flags means that all is over.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00461545 ff7 EndSatanSlamPacketTask */
void EndSatanSlamPacketTask(void)
{
    if (satanSlamFlags < 0) {
        *effectPacketTask = -1;
    }
}

/* WHAT IT DOES: Lets Satan Slam go on with its second part.
 * HOW: Starts a task that waits for flag 0x80. If the only target left is the attacker, the
 *      stop flag is set.
 * Entry: the mask of the targets that are left and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0046155E ff7 ResumeSatanSlam */
void ResumeSatanSlam(int targetMask, int actor)
{
    ShownEffectTask *waiter;

    waiter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)WaitForSatanSlam)];
    waiter->valueC = 128;
    satanSlamFlags &= ~0x40000000;
    if (targetMask == (1 << actor)) {
        satanSlamFlags |= 0x20000000;
    }
    satanSlamTargets = targetMask;
    satanSlamActor = actor;
}
