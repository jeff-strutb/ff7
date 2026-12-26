#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Tifa's limit breaks.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 16 entries from the folder `limit2/tifa1` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004E14F0 ff7 LoadTifaLimitDrawings */
void LoadTifaLimitDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !tifaLimitDrawings) {
        fileCount = 16;
        theFileList = tifaLimitDrawingFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("limit2/tifa1", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&tifaLimitDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Gets Tifa's chain of limit breaks ready; it stands in the table of limit break
 *      effects at her first one. The blows themselves are started one by one from her action
 *      script.
 * HOW: Passes the targets and the attacker on; neither is used.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004E1580 ff7 StartTifaLimitAction */
int StartTifaLimitAction(int targets, int attacker)
{
    PrepareTifaLimits(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts Beat Rush, the first of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 1.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E1597 ff7 StartBeatRush */
void StartBeatRush(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 1);
}

/* WHAT IT DOES: Starts Somersault, the second of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 2.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E15AE ff7 StartSomersault */
void StartSomersault(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 2);
}

/* WHAT IT DOES: Starts Waterkick, the third of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 3.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E15C5 ff7 StartWaterkick */
void StartWaterkick(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 3);
}

/* WHAT IT DOES: Starts Meteodrive, the fourth of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 4.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E15DC ff7 StartMeteodrive */
void StartMeteodrive(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 4);
}

/* WHAT IT DOES: Starts Dolphin Blow, the fifth of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 5.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E15F3 ff7 StartDolphinBlow */
void StartDolphinBlow(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 5);
}

/* WHAT IT DOES: Starts Meteor Strike, the sixth of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 6.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E160A ff7 StartMeteorStrike */
void StartMeteorStrike(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 6);
}

/* WHAT IT DOES: Starts Final Heaven, the last of Tifa's limit breaks.
 * HOW: Starts the shared routine with the number 7.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004E1621 ff7 StartFinalHeaven */
void StartFinalHeaven(int targets, int attacker)
{
    StartTifaBlow(targets, attacker, 7);
}

/* WHAT IT DOES: Empties the trail that a kick of Tifa leaves behind.
 * HOW: Sets the counts of points and of measured points of both edges to 0, and the start of
 *      the part that is shown.
 * Entry: nothing.
 * Exit: nothing; the trail is empty. */
/* @implements 0x004E1638 ff7 ClearTifaKickTrail */
void ClearTifaKickTrail(void)
{
    tifaTrailPointCounts[0] = 0;
    tifaTrailAnchorCounts[0] = tifaTrailPointCounts[0];
    tifaTrailPointCountB = tifaTrailAnchorCounts[0];
    tifaTrailAnchorCountB = tifaTrailPointCountB;
    tifaTrailStart = tifaTrailAnchorCountB;
}

/* WHAT IT DOES: Adds a measured point to one edge of Tifa's kick trail.
 * HOW: Writes it behind the last one and counts it. There is no check for a full list, which
 *      holds 20.
 * Entry: the edge, 0 or 1; the point.
 * Exit: nothing; the list is one longer. */
/* @implements 0x004E1673 ff7 AddTifaTrailAnchor */
void AddTifaTrailAnchor(int edge, PointWork *point)
{
    *(s16 *)((char *)tifaTrailAnchors + edge * 160 + tifaTrailAnchorCounts[edge] * 8) = point->x;
    *(s16 *)((char *)tifaTrailAnchors + edge * 160 + tifaTrailAnchorCounts[edge] * 8 + 2) = point->y;
    *(s16 *)((char *)tifaTrailAnchors + edge * 160 + tifaTrailAnchorCounts[edge] * 8 + 4) = point->z;
    tifaTrailAnchorCounts[edge]++;
}

/* WHAT IT DOES: Adds a point that is drawn to one edge of Tifa's kick trail.
 * HOW: Writes it behind the last one and counts it. There is no check for a full list, which
 *      holds 60.
 * Entry: the edge, 0 or 1; the point.
 * Exit: nothing; the list is one longer. */
/* @implements 0x004E16F4 ff7 AddTifaTrailPoint */
void AddTifaTrailPoint(int edge, PointWork *point)
{
    *(s16 *)((char *)tifaTrailPoints + edge * 480 + tifaTrailPointCounts[edge] * 8) = point->x;
    *(s16 *)((char *)tifaTrailPoints + edge * 480 + tifaTrailPointCounts[edge] * 8 + 2) = point->y;
    *(s16 *)((char *)tifaTrailPoints + edge * 480 + tifaTrailPointCounts[edge] * 8 + 4) = point->z;
    tifaTrailPointCounts[edge]++;
}

/* WHAT IT DOES: Lengthens one edge of a kick trail to where the foot is now, along an arc, so
 *      that a fast kick leaves a round trail and not corners.
 * HOW: The first point is only noted. After that the direction from the centre to the last
 *      measured point is turned step by step towards the direction to the new one, and the
 *      distance goes over evenly from the old to the new. With more than three steps one is
 *      left out. Then the new point itself is added.
 * Entry: the edge; the new point; the centre of the kick; the angle of one step.
 * Exit: nothing; points are added to the edge. */
/* @implements 0x004E1775 ff7 ExtendTifaKickTrail */
void ExtendTifaKickTrail(int edge, PointWork *point, PsxShortVector *centre, int stepAngle)
{
    PsxShortVector *formerPoint;
    int turnMatrix[10];
    int newX;
    int thisNewY;
    int nextZ;
    int unusedWord;
    s16 pointRoom[2];
    s16 arcPointZ;
    int notUsed;
    int growth;
    int thisNewLength;
    int myUnused[2];
    int arcX;
    int wayY;
    int wayZNow;
    int theUnused;
    int length;
    int thisOldX;
    int oldYNow;
    int oldZ;
    int spare;
    int turnAxis[5];
    int iNow;
    int myStepCount;
    int angle;
    int unused[2];

    if (!tifaTrailAnchorCounts[edge]) {
        AddTifaTrailAnchor(edge, point);
    } else {
        AddTifaTrailPoint(edge, (PointWork *)((int)tifaTrailAnchorsBefore + edge * 160 + tifaTrailAnchorCounts[edge] * 8));
        formerPoint = (PsxShortVector *)((int)tifaTrailAnchorsBefore + edge * 160 + tifaTrailAnchorCounts[edge] * 8);
        thisOldX = formerPoint->x - centre->x;
        oldYNow = formerPoint->y - centre->y;
        oldZ = formerPoint->z - centre->z;
        length = PsxVectorNormal((EffectScratchWork *)&thisOldX, (EffectScratchWork *)&thisOldX);
        length = PsxSquareRoot0(length);
        newX = point->x - centre->x;
        thisNewY = point->y - centre->y;
        nextZ = point->z - centre->z;
        thisNewLength = PsxVectorNormal((EffectScratchWork *)&newX, (EffectScratchWork *)&newX);
        thisNewLength = PsxSquareRoot0(thisNewLength);
        angle = AngleBetweenVectors((ScaleWork *)&thisOldX, (ScaleWork *)&newX, (EffectScratchWork *)turnAxis);
        myStepCount = angle / stepAngle;
        if (myStepCount > 1) {
            if (myStepCount > 3) {
                myStepCount--;
            }
            growth = (thisNewLength - length) / myStepCount;
            for (iNow = 1; iNow < myStepCount; iNow++) {
                length += growth;
                BuildAxisAngleMatrix(iNow * stepAngle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)turnAxis);
                PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)&thisOldX, (EffectScratchWork *)&arcX);
                pointRoom[0] = (length * arcX >> 12) + centre->x;
                pointRoom[1] = (length * wayY >> 12) + centre->y;
                arcPointZ = (length * wayZNow >> 12) + centre->z;
                AddTifaTrailPoint(edge, (PointWork *)pointRoom);
            }
        }
        AddTifaTrailPoint(edge, point);
        AddTifaTrailAnchor(edge, point);
    }
}

/* WHAT IT DOES: Draws the trail of a kick as a band that gets brighter towards the foot.
 * HOW: Each step of the two edges gives a face with four corners. The brightness rises evenly
 *      from 0 at the old end to almost 255 at the new one; one edge is grey and the other blue.
 *      A face whose corners leave the screen too far is left out.
 * Entry: none; reads the trail, whose matrix is loaded already.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004E19BF ff7 DrawTifaKickTrail */
void DrawTifaKickTrail(void)
{
    int clipFlags;
    int farAway[9];
    int shadeStep;
    int ownI;
    int curSpare[8];
    PsxShadedQuadBytes *theQuad;
    int thisUnused;
    int oneShade;
    int unused;

    shadeStep = 256 / (tifaTrailPointCounts[0] - tifaTrailStart);
    theQuad = (PsxShadedQuadBytes *)GetPrimitiveBuffer();
    oneShade = 0;
    for (ownI = tifaTrailStart; ownI < tifaTrailPointCounts[0] - 1; ownI++) {
        GteLoadVertices((ScratchCorners *)((int)&tifaTrailPoints[0].corner0X + ownI * 8), (TracedPoint *)((int)tifaTrailPointsNext + ownI * 8), (TracedPoint *)((int)tifaTrailPointsB + ownI * 8));
        GteTransformTriangle();
        GteStoreFlag(&clipFlags);
        if (!(clipFlags & 0x60000)) {
            GteLoadVertex3((ScratchCorners *)((int)tifaTrailPointsBNext + ownI * 8));
            GteTransformVertex3();
            GteStoreAverageDepth(farAway);
            theQuad->code = 58;
            theQuad->tag = 0x8000000;
            theQuad->red0 = oneShade;
            theQuad->red2 = 0;
            theQuad->red1 = oneShade + shadeStep;
            theQuad->red3 = 0;
            theQuad->green0 = oneShade;
            theQuad->green2 = 0;
            theQuad->green1 = oneShade + shadeStep;
            theQuad->green3 = 0;
            theQuad->blue0 = oneShade;
            theQuad->blue2 = oneShade;
            theQuad->blue1 = oneShade + shadeStep;
            theQuad->blue3 = oneShade + shadeStep;
            oneShade += shadeStep;
            theQuad->code |= 2;
            DrawPsxPrimitive((PsxPacket *)theQuad);
        }
    }
}

/* WHAT IT DOES: Gets the things ready that all of Tifa's limit breaks use.
 * HOW: Points the particles at their store, takes two places for drawing packets, loads the
 *      drawings and makes the circles the rings and round particles are drawn with.
 * Entry: the targets and the attacker; neither is used.
 * Exit: nothing; the store is ready. */
/* @implements 0x004E1B2C ff7 PrepareTifaLimits */
void PrepareTifaLimits(int targets, int attacker)
{
    tifaSparkStart = (TifaSpark *)tifaSparkStore;
    tifaSparks = tifaSparkStart;
    tifaShadowPacketPointer = (int)GetPrimitiveBuffer();
    tifaPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    LoadTifaLimitDrawings();
    MakeTifaCirclePoints(8, 256);
    MakeTifaRingPoints(32, 512, (TifaRingPoint *)tifaOuterRing);
    MakeTifaRingPoints(32, 384, (TifaRingPoint *)tifaInnerRing);
}

/* WHAT IT DOES: Works out points on an upright circle, used to draw round particles and the
 *      ball of light.
 * HOW: Divides a full turn of 4096 by the number of points.
 * Entry: the number of points, 32 at most; the radius.
 * Exit: nothing; the points are set. */
/* @implements 0x004E1B95 ff7 MakeTifaCirclePoints */
void MakeTifaCirclePoints(int pointCount, int radius)
{
    int angleStep;
    int i;

    angleStep = 0x1000 / pointCount;
    for (i = 0; i < pointCount; i++) {
        tifaCircle[i].x = radius * PsxCos(angleStep * i) >> 12;
        tifaCircle[i].y = radius * PsxSin(angleStep * i) >> 12;
        tifaCircle[i].z = 0;
    }
}

/* WHAT IT DOES: Works out points on an upright circle in a given list, for the edges of a ring.
 * HOW: Divides a full turn of 4096 by the number of points.
 * Entry: the number of points; the radius; where the points go.
 * Exit: nothing; the points are set. */
/* @implements 0x004E1C1C ff7 MakeTifaRingPoints */
void MakeTifaRingPoints(int pointCount, int radius, TifaRingPoint *ringPoints)
{
    int angleStep;
    int i;

    angleStep = 0x1000 / pointCount;
    for (i = 0; i < pointCount; i++) {
        ringPoints[i].x = radius * PsxCos(angleStep * i) >> 12;
        ringPoints[i].y = radius * PsxSin(angleStep * i) >> 12;
        ringPoints[i].z = 0;
    }
}

/* WHAT IT DOES: Starts the directing task of one of Tifa's limit breaks.
 * HOW: The number 1 to 7 chooses the task; the last one also takes over the camera. The task
 *      gets the first target and the number. The targets and the attacker are noted and the
 *      trails start again at the first place.
 * Entry: the targets, one bit each; the attacker; the number of the limit break, 1 to 7.
 * Exit: nothing; the task runs. */
/* @implements 0x004E1CA2 ff7 StartTifaBlow */
void StartTifaBlow(int targets, int attacker, int blow)
{
    ShownEffectTask *newTask;

    switch (blow) {
    case 0:
        break;
    case 1:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectBeatRushTask)];
        break;
    case 2:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectSomersaultTask)];
        break;
    case 3:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectWaterkickTask)];
        break;
    case 4:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectMeteodriveTask)];
        break;
    case 5:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectDolphinBlowTask)];
        break;
    case 6:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectMeteorStrikeTask)];
        break;
    case 7:
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectFinalHeavenTask)];
        cinematicEffectActive = 1;
    }
    newTask->valueC = FirstOfTargets(targets);
    newTask->stepC = blow;
    newTask->valueD = 0;
    tifaTargets = targets;
    tifaActor = attacker;
    tifaNextTrail = 0;
}

/* WHAT IT DOES: Directs Beat Rush: the flashes of the punches, the trail of the fists and the
 *      hit.
 * HOW: Flashes with a sound come at the frames 5, 9 and 12, the last one larger, at the
 *      attacker's hand moved a little at random. Trails start at frame 1 and at frame 7, each
 *      with three lines, and dust at the frames 5 and 12. The hit is told at frame 12 and the
 *      task ends at frame 20.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E1E08 ff7 DirectBeatRushTask */
void DirectBeatRushTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int unused;
    int factor;
    ScreenSpriteRequest *workArea;
    int size;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        workArea = (ScreenSpriteRequest *)GetScratchpad(0);
        if (task->frame == 5 || (task->frame == 9 || task->frame == 12)) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaHitFlashTask)];
            workArea->offsetX = 0;
            workArea->offsetY = 0;
            workArea->offsetZ = 0xfed4;
            GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)workArea + 52), (PointWork *)((int)part + 4));
            part->x += rand() % 100 - 50;
            part->y += rand() % 100 - 50;
            part->z += rand() % 100 - 50;
            size = 0x1400;
            if (task->frame == 12) {
                factor = rand() % 0x600 + 0x1000;
            } else {
                factor = rand() % 0x800 + 0xa00;
            }
            part->stepX = size * factor >> 12;
            part->valueD = 2;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 4)), 347);
        }
        if (task->frame == 1) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBeatRushTrailTask)];
            part->valueD = tifaNextTrail;
            part->stepD = 4;
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 5;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 5;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 5;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
        }
        if (task->frame == 7) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBeatRushTrailTask)];
            part->valueD = tifaNextTrail;
            part->stepD = 6;
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 7;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 7;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
            tifaTrails[tifaNextTrail].pointCount = 0;
            tifaTrails[tifaNextTrail].firstIndex = 0;
            tifaTrails[tifaNextTrail].writeIndex = 0;
            tifaTrails[tifaNextTrail].capacity = 7;
            tifaNextTrail++;
            if (tifaNextTrail >= 8) {
                tifaNextTrail = 0;
            }
        }
        if (task->frame == 5 || task->frame == 12) {
            StartFootDust(tifaActor);
        }
        if (task->frame == 12) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Turns a point given beside a bone of an actor into a place in the battle.
 * HOW: The bone's matrix has the camera in it already. The camera's shift is taken off, the
 *      camera's turn is undone with its transposed matrix, and the point is turned by what is
 *      left.
 * Entry: the actor; the bone; the point beside the bone; where the place goes.
 * Exit: nothing; the place is set. */
/* @implements 0x004E2361 ff7 GetTifaBonePoint */
void GetTifaBonePoint(int actor, int bone, EffectScratchVector *offset, PointWork *place)
{
    int thirdMatrix[8];
    s16 curOrigin[2];
    s16 originZ;
    int turnBase[8];
    int matrix[4];
    int moveXY[2];
    int shiftZ[2];

    GetActorBoneMatrix(actor, bone, (PsxTurnMatrix *)matrix);
    curOrigin[0] = *(int *)((char *)moveXY + 2) - battleCameraTransX;
    curOrigin[1] = *(int *)((char *)moveXY + 6) - battleCameraTransY;
    originZ = *(int *)((char *)shiftZ + 2) - battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)turnBase);
    PsxApplyMatrixSV((PsxMatrix *)turnBase, (EffectScratchVector *)curOrigin, (PointWork *)curOrigin);
    PsxMulMatrix0((PsxMatrix *)turnBase, (PsxMatrix *)matrix, (PsxTurnMatrix *)thirdMatrix);
    PsxApplyMatrixSV((PsxMatrix *)thirdMatrix, offset, place);
    place->x += curOrigin[0];
    place->y += curOrigin[1];
    place->z += originZ;
}

/* WHAT IT DOES: Draws the flash of a hit, used by the first three of Tifa's limit breaks.
 * HOW: The picture faces the camera and has eight frames; the task says which row of colours it
 *      takes.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E2427 ff7 DrawTifaHitFlashTask */
void DrawTifaHitFlashTask(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    tifaHitFlashAnimation = GetSecondOfSet(0, tifaLimitDrawings);
    tifaHitFlashTexture = GetSpriteOfSet(0, tifaLimitDrawings);
    tifaHitFlashFrame = task->frame | 0x8000;
    tifaHitFlashPaletteShift = task->valueD * 64;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&tifaHitFlashAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the trail that Tifa's fists leave behind during Beat Rush.
 * HOW: For the first frames three points beside the hand are followed, two at the sides and one
 *      at the back. Later the trail loses its oldest step each frame until nothing is left. The
 *      point at the back is worked out into a place that is thrown away, while the list is told
 *      of a place nobody writes; so the back line keeps what the memory held.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E250A ff7 DrawBeatRushTrailTask */
void DrawBeatRushTrailTask(void)
{
    ShownEffectTask *task;
    int stepCount;
    int *backTrailUsed;
    int *ownRightTrail;
    int unusedWord;
    int *leftLine;
    int notUsed;
    int backPlaceBuffer[2];
    int part;
    int backStore;
    int following;
    ModelDrawWork *work;
    int indexValue;
    int rightPoints;
    int leftPlaces;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    work = (ModelDrawWork *)GetScratchpad(0);
    backTrailUsed = (int *)(task->valueD * 216 + (int)&tifaTrails[0].writeIndex);
    leftLine = (int *)((task->valueD + 1) * 216 + (int)&tifaTrails[0].writeIndex);
    ownRightTrail = (int *)((task->valueD + 2) * 216 + (int)&tifaTrails[0].writeIndex);
    backStore = task->valueD * 384 + (int)tifaTrailPlaces;
    leftPlaces = (task->valueD + 1) * 384 + (int)tifaTrailPlaces;
    rightPoints = (task->valueD + 2) * 384 + (int)tifaTrailPlaces;
    if (!battlePaused && task->frame < task->stepD) {
        work->offsetX = 0xff56;
        work->offsetY = 0;
        work->offsetZ = 0xffb0;
        GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)work + 52), (PointWork *)backPlaceBuffer);
        AddTifaTrailRecordPoint(backTrailUsed, (ScratchCorners *)(backStore + *backTrailUsed * 8));
        work->offsetX = 0xff92;
        work->offsetY = 0xff88;
        work->offsetZ = 0xffb0;
        GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)work + 52), (PointWork *)(leftPlaces + *backTrailUsed * 8));
        AddTifaTrailRecordPoint(leftLine, (ScratchCorners *)(leftPlaces + *leftLine * 8));
        work->offsetX = 0xff92;
        work->offsetY = 120;
        work->offsetZ = 0xffb0;
        GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)work + 52), (PointWork *)(rightPoints + *backTrailUsed * 8));
        AddTifaTrailRecordPoint(ownRightTrail, (ScratchCorners *)(rightPoints + *ownRightTrail * 8));
    }
    if (!task->frame) {
        task->frame++;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        work->sideFarColour = 0x201010;
        work->sideColour = 0x60000;
        work->sideBaseColour = 0x60000;
        work->backFarColour = 0x785858;
        work->secondBlend = 0x280202;
        work->firstBlend = 0x280202;
        indexValue = backTrailUsed[1];
        stepCount = backTrailUsed[2] - 1;
        TransformBeatRushPoints(work, (ScratchCorners *)leftLine[indexValue + 6], (TracedPoint *)ownRightTrail[indexValue + 6], (TracedPoint *)backTrailUsed[indexValue + 6]);
        for (part = 1; part <= stepCount; indexValue++, part++) {
            if (indexValue >= backTrailUsed[3]) {
                indexValue = 0;
            }
            following = indexValue + 1;
            if (following >= backTrailUsed[3]) {
                following = 0;
            }
            work->lastSpareX = work->spareX;
            work->lastSpareY = work->spareY;
            work->lastSpareZ = work->spareZ;
            *(Block16 *)((char *)work + 456) = *(Block16 *)((char *)work + 328);
            *(Block16 *)((char *)work + 472) = *(Block16 *)((char *)work + 344);
            *(Block16 *)((char *)work + 488) = *(Block16 *)((char *)work + 360);
            work->lastDepth = work->faceIndex;
            work->lastSideColour = work->sideColour;
            work->blendedColour = work->secondBlend;
            TransformBeatRushPoints(work, (ScratchCorners *)leftLine[following + 6], (TracedPoint *)ownRightTrail[following + 6], (TracedPoint *)backTrailUsed[following + 6]);
            DrawBeatRushTrailStep(work, part, stepCount);
        }
        if (battlePaused) {
        } else {
            if (task->frame >= task->stepD) {
                backTrailUsed[1]++;
                leftLine[1]++;
                ownRightTrail[1]++;
                backTrailUsed[2]--;
                leftLine[2]--;
                ownRightTrail[2]--;
                if (backTrailUsed[1] >= backTrailUsed[3]) {
                    ownRightTrail[1] = 0;
                    leftLine[1] = 0;
                    backTrailUsed[1] = 0;
                }
                if (!backTrailUsed[2]) {
                    task->state = 0xffff;
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws one step of the trail of the fists.
 * HOW: Works out the colours of the outer and the inner line for this step, brighter towards
 *      the hand, and keeps those of the step before. Two faces with four corners are drawn, one
 *      from each side line to the back line. Drawing goes through a second set of far colours
 *      for the inner line.
 * Entry: the work area; the number of the step; how many steps there are.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004E29F1 ff7 DrawBeatRushTrailStep */
void DrawBeatRushTrailStep(ModelDrawWork *trailWork, int step, int stepCount)
{
    int depthHere;
    int ownUnused;
    int blend;
    TifaTrailColour *farColour;
    PsxShadedQuad *primitive;
    int lastSide;
    int oldBackColour;
    int outerColour;
    int innerColour;

    blend = 0x1000 / stepCount * step;
    farColour = (TifaTrailColour *)((int)trailWork + 180);
    PsxSetFarColour(farColour->red, farColour->green, farColour->blue);
    PsxDpqColour((ColourBytes *)((int)trailWork + 184), blend, (ColourBytes *)((int)trailWork + 188));
    outerColour = trailWork->sideColour;
    lastSide = trailWork->lastSideColour;
    farColour = (TifaTrailColour *)((int)trailWork + 196);
    PsxSetFarColour(farColour->red, farColour->green, farColour->blue);
    PsxDpqColour((ColourBytes *)((int)trailWork + 200), blend, (ColourBytes *)((int)trailWork + 204));
    innerColour = trailWork->secondBlend;
    oldBackColour = trailWork->blendedColour;
    primitive = GetPrimitiveBuffer();
    depthHere = trailWork->faceIndex + trailWork->lastDepth >> 1 >> 2;
    primitive->colour0 = outerColour;
    primitive->colour1 = innerColour;
    primitive->colour2 = lastSide;
    primitive->colour3 = oldBackColour;
    primitive->tag = primitive->tag & 0xffffff | 0x8000000;
    *(u8 *)((char *)primitive + 7) = 58;
    StoreClipCorner(0, (int)trailWork + 328);
    StoreClipCorner(1, (int)trailWork + 360);
    StoreClipCorner(2, (int)trailWork + 456);
    StoreClipCorner(3, (int)trailWork + 488);
    DrawPsxPrimitive((PsxPacket *)primitive);
    primitive->colour0 = innerColour;
    primitive->colour1 = outerColour;
    primitive->colour2 = oldBackColour;
    primitive->colour3 = lastSide;
    primitive->tag = primitive->tag & 0xffffff | 0x8000000;
    *(u8 *)((char *)primitive + 7) = 58;
    StoreClipCorner(0, (int)trailWork + 360);
    StoreClipCorner(1, (int)trailWork + 344);
    StoreClipCorner(2, (int)trailWork + 488);
    StoreClipCorner(3, (int)trailWork + 472);
    DrawPsxPrimitive((PsxPacket *)primitive);
    tifaPacketPointer = (PsxTexturedQuad *)primitive;
}

/* WHAT IT DOES: Puts the three points of one step of the fist trail on the screen.
 * HOW: Transforms them together, copies the three corners to the work area and notes the depth.
 * Entry: the work area; the point on the left line; the one on the right line; the one on the
 *        back line.
 * Exit: nothing; corners and depth are set. */
/* @implements 0x004E2C2E ff7 TransformBeatRushPoints */
void TransformBeatRushPoints(ModelDrawWork *trailWork, ScratchCorners *leftPoint, TracedPoint *rightPoint, TracedPoint *backPoint)
{
    GteLoadVertices(leftPoint, rightPoint, backPoint);
    GteTransformTriangle();
    ReadClipCorner(0, (int)trailWork + 328);
    ReadClipCorner(1, (int)trailWork + 344);
    ReadClipCorner(2, (int)trailWork + 360);
    GteStoreVertexDepth((int *)((int)trailWork + 36));
}

/* WHAT IT DOES: Adds a point to a trail that is kept in a ring.
 * HOW: The record holds the next place to write, the first point, the number of points, how
 *      many fit, the last two places written, and then the addresses of the points. When the
 *      ring is full the oldest point falls out.
 * Entry: the trail record; the point.
 * Exit: nothing; the record is changed. */
/* @implements 0x004E2C96 ff7 AddTifaTrailRecordPoint */
void AddTifaTrailRecordPoint(int *trail, ScratchCorners *point)
{
    int capacity;
    int total;
    int oldest;
    int slot;

    trail[5] = trail[4];
    trail[4] = *trail;
    slot = trail[4];
    oldest = trail[1];
    total = trail[2];
    capacity = trail[3];
    trail[slot + 6] = (int)point;
    slot++;
    total++;
    if (slot >= capacity) {
        slot = 0;
    }
    if (total >= capacity) {
        total = capacity;
    }
    if (slot == oldest) {
        oldest++;
        total--;
        if (oldest >= capacity) {
            oldest = 0;
        }
    }
    *trail = slot;
    trail[1] = oldest;
    trail[2] = total;
    trail[3] = capacity;
}

/* WHAT IT DOES: Directs Somersault: the trail of the kick, the flash, the particles, the rays
 *      and the hit.
 * HOW: The trail starts at frame 11. At frame 12 a flash appears at the target's middle, not
 *      higher than the foot, with two sounds, and round particles fly off. Frames 12 and 13
 *      throw eight rays each in random directions; a direction at right angles to each ray
 *      opens it. A star follows at frame 14 with the dust. The hit is told at frame 13 and the
 *      task ends at frame 28.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E2D63 ff7 DirectSomersaultTask */
void DirectSomersaultTask(void)
{
    int panHeld;
    int turnMatrix[8];
    ShownEffectTask *curTask;
    MovingEffectTask *spawned;
    MovingEffectTask *child;
    int notUsed[2];
    int directionX;
    int directionY;
    int wayZ;
    int spare[2];
    int angle;
    ScreenSpriteRequest *scratchKept;
    int iNow;
    int sideX;
    int ownSideY;
    int ownSideZ;
    int unused;

    if (battlePaused) {
    } else {
        curTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
        scratchKept = (ScreenSpriteRequest *)GetScratchpad(0);
        if (curTask->frame == 12) {
            GetActorBonePosition(curTask->valueC, battleActorStates[curTask->valueC].centerPart, (PointWork *)((int)curTask + 4));
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaHitFlashTask)];
            scratchKept->offsetX = 0;
            scratchKept->offsetY = 0;
            scratchKept->offsetZ = 0;
            GetTifaBonePoint(tifaActor, 23, (EffectScratchVector *)((int)scratchKept + 52), (PointWork *)((int)scratchKept + 60));
            if (curTask->y < scratchKept->pointY) {
                curTask->y = scratchKept->pointY;
            }
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
            spawned->x += rand() % 100 - 50;
            spawned->y += rand() % 100 - 50;
            spawned->z += rand() % 100 - 50;
            iNow = 0x1400;
            angle = rand() % 0x800 + 0x1000;
            spawned->stepX = iNow * angle >> 12;
            spawned->valueD = 1;
            panHeld = GetSoundPan((EffectScratchVector *)((int)curTask + 4));
            PlayEffectSound(40, panHeld, 293);
            PlayEffectSound(41, panHeld, 231);
        }
        if (curTask->frame == 12) {
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)TifaSparkBurstTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
            spawned->stepX = 50;
            spawned->stepY = 140;
            spawned->stepZ = 3;
            spawned->valueB = 20;
            spawned->valueD = 8;
            spawned->stepD = 5;
            for (iNow = 0; iNow < 100; iNow++) {
                tifaSparks[iNow].inUse = 0;
            }
        }
        if (curTask->frame >= 12 && curTask->frame <= 13) {
            *(Block8 *)&tifaHitX = *(Block8 *)((char *)curTask + 4);
            for (iNow = 0; iNow < 8; iNow++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaRayTask)];
                child->target = 3;
                child->otherActor = 0;
                directionX = rand() % 0x1000 - 0x800;
                directionY = rand() % 0x1000 - 0x800;
                wayZ = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                child->x = directionX;
                child->y = directionY;
                child->z = wayZ;
                child->valueA = rand() % 32 + 16;
                child->stepC = rand() % 100 + 400;
                child->valueC = child->stepC;
                child->stepD = rand() % 200 + 900;
                child->valueD = child->stepD;
                sideX = -directionY - wayZ;
                ownSideY = directionX - wayZ;
                ownSideZ = directionX + directionY;
                PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                angle = rand() % 0x1000;
                BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&directionX);
                PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
                child->stepX = sideX;
                child->stepY = ownSideY;
                child->stepZ = ownSideZ;
            }
        }
        if (curTask->frame == 14) {
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaStarTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
            spawned->stepX = 0x1000;
        }
        if (curTask->frame == 11) {
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSomersaultTrailTask)];
            spawned->stepD = 6;
            ClearTifaKickTrail();
        }
        if (curTask->frame == 14) {
            StartFootDust(tifaActor);
        }
        if (curTask->frame == 13) {
            ShowTargetHit(curTask->valueC);
        }
        if (curTask->frame >= 28) {
            curTask->state = 0xffff;
        }
        curTask->frame++;
    }
}

/* WHAT IT DOES: Draws a star of light that flares up and goes out, used by Somersault and
 *      Dolphin Blow.
 * HOW: Its size follows a table for five frames and it faces the camera.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E32A8 ff7 DrawTifaStarTask */
void DrawTifaStarTask(void)
{
    EffectTask *task;
    int thisSize;
    ModelDrawRequest *request;

    task = &effectTasks[currentEffectTask];
    thisSize = task->stepX * tifaStarSizes[task->frame] >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), thisSize, -(thisSize >> 4));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, tifaLimitDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (task->frame >= 4) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Runs a burst of round particles that fly off from a hit.
 * HOW: There are a hundred places. The first frames fill free ones with particles in random
 *      directions, with a random speed, size and brightness. Each particle moves in a straight
 *      line, shrinks faster the older it gets and disappears after a set number of frames.
 *      Particles behind the camera are not drawn.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E33A6 ff7 TifaSparkBurstTask */
void TifaSparkBurstTask(void)
{
    MovingEffectTask *task;
    int notUsed[2];
    int sizeUnit;
    int place;
    int colour;
    EffectScratchWork *work;
    int row;
    PsxTurnMatrix *billboardHere;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    work->coreColour = 0x523020;
    work->rimColour = 0x100402;
    for (row = 0; row < 100; row++) {
        if (tifaSparks[row].inUse) {
            billboardHere = PlaceScaledBillboard((EffectScratchVector *)((int)tifaSparks + row * 24 + 4), tifaSparks[row].size, -(tifaSparks[row].size >> 3));
            colour = work->coreColour + tifaSparks[row].brighter;
            if (billboardHere->transZ > 0) {
                DrawTifaDisc((TifaDiscWork *)work, 8, colour, work->rimColour);
            }
            if (!battlePaused) {
                tifaSparks[row].x += tifaSparks[row].stepX;
                tifaSparks[row].y += tifaSparks[row].stepY;
                tifaSparks[row].z += tifaSparks[row].stepZ;
                tifaSparks[row].size -= tifaSparks[row].age * 2;
                if (tifaSparks[row].age >= task->stepD) {
                    tifaSparks[row].inUse = 0;
                }
                tifaSparks[row].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= task->valueD) {
            task->state = 0xffff;
        }
        if (task->frame < task->stepZ) {
            sizeUnit = (task->stepX << 12) / 256;
            for (row = 0; row < task->valueB; row++) {
                for (place = 0; place < 100 && tifaSparks[place].inUse; place++) {
                }
                if (place >= 100) {
                    break;
                }
                tifaSparks[place].inUse = 1;
                tifaSparks[place].age = 0;
                *(Block8 *)((char *)tifaSparks + place * 24 + 4) = *(Block8 *)((char *)task + 4);
                work->particleX = rand() % 0x1000 - 0x800;
                work->particleY = rand() % 0x1000 - 0x800;
                work->particleZ = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)((int)work + 280), (EffectScratchWork *)((int)work + 280));
                colour = task->stepY + rand() % (task->stepY >> 1);
                tifaSparks[place].stepX = colour * work->particleX >> 12;
                tifaSparks[place].stepY = colour * work->particleY >> 12;
                tifaSparks[place].stepZ = colour * work->particleZ >> 12;
                tifaSparks[place].brighter = rand() % 48;
                colour = rand() % 0x800 + 0xa00;
                tifaSparks[place].size = sizeUnit * colour >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a round spot of light with a bright middle.
 * HOW: Triangles go from the middle to each pair of points on the circle. Only the first point
 *      of the circle and the middle are worked out before the loop.
 * Entry: the work area; the number of points on the circle; the colour of the middle; the
 *        colour of the edge.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004E383E ff7 DrawTifaDisc */
void DrawTifaDisc(TifaDiscWork *discWork, int pointCount, int centreColour, int edgeColour)
{
    int myOldX;
    int oldYHere;
    int oneLastZ;
    int lastW;
    int index;
    PsxShadedQuad *triangle;
    int cornerX;
    int cornerY;
    int edgeZ;
    int cornerW;
    int centre[4];

    UpdateGteMatrices();
    discWork->centreZ = 0;
    discWork->centreY = 0;
    discWork->centreX = 0;
    GteLoadVertex0((ScratchCorners *)((int)discWork + 52));
    GteTransformVertex();
    GteStoreVertexDepth((int *)((int)discWork + 36));
    ReadClipCorner(0, (int)centre);
    triangle = GetPrimitiveBuffer();
    GteLoadVertex0((ScratchCorners *)&tifaCircle[0].x);
    GteTransformVertex();
    ReadClipCorner(0, (int)&cornerX);
    for (index = 1; index <= pointCount; index++) {
        discWork->lastSpareValue = discWork->spareValue;
        myOldX = cornerX;
        oldYHere = cornerY;
        oneLastZ = edgeZ;
        lastW = cornerW;
        GteLoadVertex0((ScratchCorners *)((int)&tifaCircle[0].x + (index - pointCount ? index : 0) * 8));
        GteTransformVertex();
        ReadClipCorner(0, (int)&cornerX);
        StoreClipCorner(0, (int)centre);
        StoreClipCorner(1, (int)&cornerX);
        StoreClipCorner(2, (int)&myOldX);
        triangle->colour0 = centreColour;
        triangle->colour2 = edgeColour;
        triangle->colour1 = edgeColour;
        triangle->tag = triangle->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)triangle + 7) = 50;
        DrawPsxPrimitive((PsxPacket *)triangle);
    }
    tifaPacketPointer = (PsxTexturedQuad *)triangle;
}

/* WHAT IT DOES: Draws a ray of light that shoots out from the place of a hit, used by
 *      Somersault and Final Heaven.
 * HOW: The ray is a triangle from the centre to a point on its direction and to a second point
 *      beside it. It opens for half of its time and closes in the other half, and gets longer
 *      all the while. Each frame it is turned a little about its own direction by a random
 *      angle. When the task asks for it, the direction itself drifts too.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E39B4 ff7 DrawTifaRayTask */
void DrawTifaRayTask(void)
{
    int theClipFlags;
    int matrix[8];
    MovingEffectTask *task;
    int spinX;
    int aroundY;
    int aroundZ;
    int unused[2];
    int turn;
    int distance;
    s16 sidePointBuffer[2];
    s16 sidePointZ;
    s16 farPointRoom[2];
    s16 endPointZ;
    PsxShadedQuad *packetRef;
    int depth;
    int cue;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    distance = task->valueD;
    farPointRoom[0] = tifaHitX + (distance * task->x >> 12);
    farPointRoom[1] = tifaHitY + (distance * task->y >> 12);
    endPointZ = tifaHitZ + (distance * task->z >> 12);
    distance = task->valueC;
    sidePointBuffer[0] = farPointRoom[0] + (distance * task->stepX >> 12);
    sidePointBuffer[1] = farPointRoom[1] + (distance * task->stepY >> 12);
    sidePointZ = endPointZ + (distance * task->stepZ >> 12);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    packetRef = GetPrimitiveBuffer();
    depth = PsxRotAverage3((ScratchCorners *)&tifaHitX, (TracedPoint *)farPointRoom, (TracedPoint *)sidePointBuffer, (int)&cue, &theClipFlags);
    if (depth > 0) {
        packetRef->colour0 = 0xa08080;
        packetRef->colour1 = 0x40404;
        packetRef->colour2 = 0x40404;
        packetRef->tag = packetRef->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)packetRef + 7) = 50;
        DrawPsxPrimitive((PsxPacket *)packetRef);
    }
    tifaPacketPointer = (PsxTexturedQuad *)packetRef;
    if (task->frame >= task->target) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < task->target >> 1) {
            task->valueC += task->stepC;
        } else {
            task->valueC -= task->stepC;
        }
        task->valueD += task->stepD;
        spinX = task->x;
        aroundY = task->y;
        aroundZ = task->z;
        turn = rand() % 60 + 30;
        BuildAxisAngleMatrix(turn, (PsxMatrix *)matrix, (EffectScratchWork *)&spinX);
        PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)((int)task + 12), (PointWork *)((int)task + 12));
        if (task->otherActor) {
            distance = task->valueA;
            farPointRoom[0] += distance * task->stepX >> 12;
            farPointRoom[1] += distance * task->stepY >> 12;
            endPointZ += distance * task->stepZ >> 12;
            farPointRoom[0] -= tifaHitX;
            farPointRoom[1] -= tifaHitY;
            endPointZ -= tifaHitZ;
            PsxVectorNormalSS((TracedPoint *)farPointRoom, (PsxMatrix *)((int)task + 4));
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the trail of the foot during Somersault.
 * HOW: For its first frames it measures the foot and the middle of the body. The two edges of
 *      the trail lie on that line, 600 and 300 from the body. After that the old end catches up
 *      by four points a frame until the trail is gone.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E3CC1 ff7 DrawSomersaultTrailTask */
void DrawSomersaultTrailTask(void)
{
    EffectTask *task;
    int notUsed[7];
    int directionX;
    int directionY;
    int wayZ;
    int thisUnused[6];
    ScreenSpriteRequest *work;
    s16 theInnerPoint[2];
    s16 thisInnerPointZ;
    int unused;
    s16 ownOuterPoint[2];
    s16 outerPointZ;
    int unusedNow[4];

    task = &effectTasks[currentEffectTask];
    work = (ScreenSpriteRequest *)GetScratchpad(0);
    if (!battlePaused && task->frame < task->pictureIndex) {
        work->offsetX = 0;
        work->offsetY = 0;
        work->offsetZ = 0;
        GetTifaBonePoint(tifaActor, 1, (EffectScratchVector *)((int)work + 52), (PointWork *)((int)work + 76));
        work->offsetX = 0;
        work->offsetY = 0;
        work->offsetZ = 0;
        GetTifaBonePoint(tifaActor, 23, (EffectScratchVector *)((int)work + 52), (PointWork *)((int)work + 68));
        directionX = work->footX - work->pivotX;
        directionY = work->footY - work->pivotY;
        wayZ = work->footZ - work->pivotZ;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        work->pointX = work->pivotX + (directionX * 600 >> 12);
        ownOuterPoint[0] = work->pointX;
        work->pointY = work->pivotY + (directionY * 600 >> 12);
        ownOuterPoint[1] = work->pointY;
        work->pointZ = work->pivotZ + (wayZ * 600 >> 12);
        outerPointZ = work->pointZ;
        ExtendTifaKickTrail(0, (PointWork *)((int)work + 60), (PsxShortVector *)((int)work + 76), 192);
        work->pointX = work->pivotX + (directionX * 300 >> 12);
        theInnerPoint[0] = work->pointX;
        work->pointY = work->pivotY + (directionY * 300 >> 12);
        theInnerPoint[1] = work->pointY;
        work->pointZ = work->pivotZ + (wayZ * 300 >> 12);
        thisInnerPointZ = work->pointZ;
        ExtendTifaKickTrail(1, (PointWork *)((int)work + 60), (PsxShortVector *)((int)work + 76), 192);
    }
    if (!task->frame) {
        task->frame++;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        DrawTifaKickTrail();
        if (battlePaused) {
        } else {
            if (task->frame >= task->pictureIndex) {
                tifaTrailStart += 4;
                if (tifaTrailStart >= tifaTrailPointCounts[0] - 1) {
                    task->state = 0xffff;
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Directs Waterkick: the trail of the low kick, the splashes, two rings and the
 *      hit.
 * HOW: The trail starts at once with its sound. At frame 5 the place of the hit is taken from
 *      the target's middle and the height of the foot, 320 above it, and particles fly off.
 *      Frame 6 shows a flash and six to nine splashes round it, tells the hit and starts a
 *      ring; a smaller ring follows at frame 8. The task ends at frame 16.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E3F8E ff7 DirectWaterkickTask */
void DirectWaterkickTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int factor;
    int size;
    int value;
    ScreenSpriteRequest *scratch;
    int indexKept;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        scratch = (ScreenSpriteRequest *)GetScratchpad(0);
        if (task->frame == 6) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaHitFlashTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->x += rand() % 100 - 50;
            part->y += rand() % 100 - 50;
            part->z += rand() % 100 - 50;
            indexKept = 0x1400;
            value = rand() % 0x800 + 0x1100;
            part->stepX = indexKept * value >> 12;
            part->valueD = 1;
            value = rand() % 4 + 6;
            for (indexKept = 0; indexKept < value; indexKept++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaSplashTask)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->x += rand() % 700 - 350;
                part->y += rand() % 700 - 350;
                part->z += rand() % 700 - 350;
                size = 0xdc0;
                factor = rand() % 0x500 + 0xa00;
                part->stepX = size * factor >> 12;
                part->valueD = 1;
            }
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 293);
        }
        if (task->frame == 5) {
            scratch->offsetX = 0;
            scratch->offsetY = 200;
            scratch->offsetZ = 0;
            GetTifaBonePoint(tifaActor, 23, (EffectScratchVector *)((int)scratch + 52), (PointWork *)&tifaHitX);
            GetActorBonePosition(task->valueC, battleActorStates[task->valueC].centerPart, (PointWork *)((int)task + 4));
            task->y = tifaHitY - 320;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)TifaSparkBurstTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepX = 50;
            part->stepY = 270;
            part->stepZ = 3;
            part->valueB = 20;
            part->valueD = 10;
            part->stepD = 6;
            for (indexKept = 0; indexKept < 100; indexKept++) {
                tifaSparks[indexKept].inUse = 0;
            }
        }
        if (task->frame == 6) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaterkickRingTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepY = 0xb75;
            part->stepX = 0xb75;
            part->valueD = 9;
            part->stepD = 5;
        }
        if (task->frame == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaterkickRingTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepY = 0x898;
            part->stepX = 0x898;
            part->valueD = 7;
            part->stepD = 3;
        }
        if (!task->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaterkickTrailTask)];
            part->stepD = 7;
            ClearTifaKickTrail();
            PlayEffectSound(32, GetTargetsSoundPan(tifaTargets), 231);
        }
        if (task->frame == 6) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 16) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the second picture of a hit, used for the splashes of Waterkick and the
 *      burst of Meteodrive.
 * HOW: The picture faces the camera and has eight frames; the task says which row of colours it
 *      takes.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E4436 ff7 DrawTifaSplashTask */
void DrawTifaSplashTask(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    tifaSplashAnimation = GetSecondOfSet(1, tifaLimitDrawings);
    tifaSplashTexture = GetSpriteOfSet(1, tifaLimitDrawings);
    tifaSplashFrame = task->frame | 0x8000;
    tifaSplashPaletteShift = task->valueD * 64;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&tifaSplashAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a ring of light that spreads from the hit of Waterkick.
 * HOW: The ring faces the camera and grows by a step that loses a quarter each frame. From a
 *      set frame on both its colours go to black.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E4519 ff7 DrawWaterkickRingTask */
void DrawWaterkickRingTask(void)
{
    MovingEffectTask *task;
    PsxTurnMatrix *thisBillboard;
    int thisOuterColour;
    int innerBase;
    EffectScratchWork *work;
    int outerBase;
    int innerColour;
    int fadeAmountKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    thisBillboard = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
    if (task->frame >= task->stepD) {
        fadeAmountKept = 0x1000 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    } else {
        fadeAmountKept = 0;
    }
    outerBase = 0x785858;
    innerBase = 0x280202;
    PsxSetFarColour(0, 0, 0);
    PsxDpqColour((ColourBytes *)&outerBase, fadeAmountKept, (ColourBytes *)&thisOuterColour);
    PsxDpqColour((ColourBytes *)&innerBase, fadeAmountKept, (ColourBytes *)&innerColour);
    if (thisBillboard->transZ > 0) {
        DrawTifaRing(work, 32, thisOuterColour, innerColour);
    }
    if (task->frame >= task->valueD) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepY -= task->stepY >> 2;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a flat ring of light between two circles.
 * HOW: Goes round both circles and draws a face with four corners for each step. Two pairs of
 *      colours in the work area are moved on in each step though nothing uses them.
 * Entry: the work area; the number of points on the circles; the colour of the outer edge; the
 *        colour of the inner edge.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004E467F ff7 DrawTifaRing */
void DrawTifaRing(EffectScratchWork *ringWork, int pointCount, int outerColour, int innerColour)
{
    int lastOuterX;
    int lastOuterY;
    int lastOuterZ;
    int curOldOuterW;
    int lastInnerXUsed;
    int oldInnerY;
    int formerInnerZ;
    int lastInnerW;
    int iHeld;
    PsxShadedQuad *packetNow;
    int wideX;
    int myOuterY;
    int oneOuterZ;
    int wideW;
    int narrowX;
    int innerY;
    int ownInnerZ;
    int thisInnerW;

    packetNow = GetPrimitiveBuffer();
    GteLoadVertex0((ScratchCorners *)tifaOuterRing);
    GteTransformVertex();
    ReadClipCorner(0, (int)&wideX);
    GteLoadVertex0((ScratchCorners *)tifaInnerRing);
    GteTransformVertex();
    ReadClipCorner(0, (int)&narrowX);
    GteStoreVertexDepth((int *)((int)ringWork + 36));
    for (iHeld = 1; iHeld <= pointCount; iHeld++) {
        ringWork->lastSpareInner = ringWork->spareInner;
        ringWork->lastRimColour = ringWork->rimColour;
        lastOuterX = wideX;
        lastOuterY = myOuterY;
        lastOuterZ = oneOuterZ;
        curOldOuterW = wideW;
        lastInnerXUsed = narrowX;
        oldInnerY = innerY;
        formerInnerZ = ownInnerZ;
        lastInnerW = thisInnerW;
        GteLoadVertex0((ScratchCorners *)((int)tifaOuterRing + (iHeld - pointCount ? iHeld : 0) * 8));
        GteTransformVertex();
        ReadClipCorner(0, (int)&wideX);
        GteLoadVertex0((ScratchCorners *)((int)tifaInnerRing + (iHeld - pointCount ? iHeld : 0) * 8));
        GteTransformVertex();
        ReadClipCorner(0, (int)&narrowX);
        StoreClipCorner(0, (int)&lastOuterX);
        StoreClipCorner(1, (int)&wideX);
        StoreClipCorner(2, (int)&lastInnerXUsed);
        StoreClipCorner(3, (int)&narrowX);
        packetNow->colour1 = outerColour;
        packetNow->colour0 = outerColour;
        packetNow->colour3 = innerColour;
        packetNow->colour2 = innerColour;
        packetNow->tag = packetNow->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)packetNow + 7) = 58;
        DrawPsxPrimitive((PsxPacket *)packetNow);
    }
    tifaPacketPointer = (PsxTexturedQuad *)packetNow;
}

/* WHAT IT DOES: Draws the trail of the foot during Waterkick, a flat fan close to the ground.
 * HOW: It measures the kicking foot and the standing foot in every frame. One edge of the trail
 *      goes 300 beyond the foot, the other runs at the foot itself, 60 above the ground. After
 *      a set number of frames the old end catches up by four points a frame; at frame 12 the
 *      task ends in any case.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E4844 ff7 DrawWaterkickTrailTask */
void DrawWaterkickTrailTask(void)
{
    EffectTask *task;
    int notUsed[6];
    int directionX;
    int directionY;
    int wayZ;
    int thisUnused[4];
    ScreenSpriteRequest *work;
    int unused[3];

    task = &effectTasks[currentEffectTask];
    work = (ScreenSpriteRequest *)GetScratchpad(0);
    if (!battlePaused) {
        work->offsetX = 0;
        work->offsetY = 0;
        work->offsetZ = 0;
        GetTifaBonePoint(tifaActor, 16, (EffectScratchVector *)((int)work + 52), (PointWork *)((int)work + 76));
        work->pivotY = 0;
        work->offsetX = 0;
        work->offsetY = 0;
        work->offsetZ = 0;
        GetTifaBonePoint(tifaActor, 23, (EffectScratchVector *)((int)work + 52), (PointWork *)((int)work + 68));
        directionX = work->footX - work->pivotX;
        directionY = 0;
        wayZ = work->footZ - work->pivotZ;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        work->footX += directionX * 300 >> 12;
        work->footZ += wayZ * 300 >> 12;
        ExtendTifaKickTrail(0, (PointWork *)((int)work + 68), (PsxShortVector *)((int)work + 76), 128);
        work->offsetX = 0;
        work->offsetY = 0;
        work->offsetZ = 0;
        GetTifaBonePoint(tifaActor, 23, (EffectScratchVector *)((int)work + 52), (PointWork *)((int)work + 68));
        work->footY = 0xffc4;
        ExtendTifaKickTrail(1, (PointWork *)((int)work + 68), (PsxShortVector *)((int)work + 76), 128);
        work->footY = 0xfff6;
    }
    if (!task->frame) {
        task->frame++;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        DrawTifaKickTrail();
        if (task->frame >= 12) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame >= task->pictureIndex) {
                tifaTrailStart += 4;
                if (tifaTrailStart >= tifaTrailPointCounts[0] - 1) {
                    task->state = 0xffff;
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Directs Meteodrive, in which Tifa throws the target over her back: the throw,
 *      the shock wave, the splashes and the shaking of the camera.
 * HOW: Frame 0 starts the task that carries the target. The wave starts at frame 42 where Tifa
 *      holds the target, and frames 42 and 43 start six splashes each. All sizes follow the
 *      radius of the target's body. The camera shakes at the frames 43 to 46, the hit is told
 *      at frame 43 and the task ends at frame 47.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E4AAB ff7 DirectMeteodriveTask */
void DirectMeteodriveTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int unused;
    int splashSize;
    int factor;
    int twice;
    int half;
    EffectScratchWork *scratch;
    int indexKept;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        scratch = (EffectScratchWork *)GetScratchpad(0);
        if (!task->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)CarryMeteodriveTargetTask)];
            part->valueC = task->valueC;
        }
        if (task->frame == 36) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaHandX), 231);
        }
        if (task->frame == 42) {
            indexKept = battleActorStates[task->valueC].bodyRadius + 320;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteodriveWaveTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)&tifaHandX;
            part->y = 0;
            part->stepY = (indexKept << 12) / 900 / 4;
            part->stepX = part->stepY;
            part->valueD = 10;
            part->stepD = 6;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaHandX), 20);
        }
        if (task->frame >= 42 && task->frame <= 43) {
            half = battleActorStates[task->valueC].bodyRadius + 320;
            twice = half * 2;
            splashSize = half >> 1;
            if (splashSize < 320) {
                splashSize = 320;
            }
            for (indexKept = 0; indexKept < 6; indexKept++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaSplashTask)];
                part->x = tifaHandX + rand() % twice - half;
                part->y = -(rand() % half);
                part->z = tifaHandZ + rand() % twice - half;
                factor = rand() % 0xa00 + 0x800;
                part->stepX = (splashSize << 12) / 256 * factor >> 12;
                part->valueD = 0;
            }
        }
        if (task->frame == 34) {
            StartFootDust(tifaActor);
            StartTifaFootDust(1);
        }
        if (task->frame >= 43 && task->frame <= 46) {
            cameraShakeY = (task->frame & 1) * 160;
        }
        if (task->frame == 43) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 47) {
            cameraShakeY = 0;
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts two puffs of dust at one of Tifa's feet.
 * HOW: The second puff is moved a little to the side at random. Both have the full size.
 * Entry: 1 for the one foot, 0 for the other.
 * Exit: nothing; the dust is started. */
/* @implements 0x004E4DC1 ff7 StartTifaFootDust */
void StartTifaFootDust(int otherFoot)
{
    s16 place[2];
    s16 placeZ;

    if (otherFoot) {
        GetActorBonePosition(tifaActor, 23, (PointWork *)place);
    } else {
        GetActorBonePosition(tifaActor, 16, (PointWork *)place);
    }
    StartDustPuff((int)place, 0x1000, 0x1000);
    place[0] += rand() % 100 - 50;
    place[1] += rand() % 30;
    placeZ += rand() % 100 - 50;
    StartDustPuff((int)place, 0x1000, 0x1000);
}

/* WHAT IT DOES: Draws the shock wave on the ground when the target of Meteodrive comes down.
 * HOW: It grows evenly and fades to black at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E4E76 ff7 DrawMeteodriveWaveTask */
void DrawMeteodriveWaveTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(7, tifaLimitDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 0x1000 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    PsxSetFarColour(0, 0, 0);
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->frame++;
    }
}

/* WHAT IT DOES: Holds the target of Meteodrive in Tifa's arms and turns it over as she throws
 *      it.
 * HOW: The first frame notes the target's place, turn and shadow, takes its shadow and cursor
 *      away and looks for other actors on the same spot, which are parts of the same enemy and
 *      go along. The second frame works out the axis the target is turned about, from the body
 *      part it is held by, and the side Tifa stands on. The turn takes 14 frames. In every
 *      frame the target is put where the held part lies between Tifa's hands, a quarter of the
 *      way from the one to the other. At frame 47 everything is put back.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E503A ff7 CarryMeteodriveTargetTask */
void CarryMeteodriveTargetTask(void)
{
    int matrix[8];
    MovingEffectTask *task;
    int notUsed;
    int side;
    int myI;
    s16 place[2];
    s16 placeZ;
    s16 movedPlace[2];
    s16 curNewPlaceZ;
    int unused[8];
    s16 turned[2];
    s16 turnedOffsetZ;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (!task->frame) {
            *(Block8 *)&tifaTargetHomeX = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
            *(Block8 *)tifaTargetHomeTurn = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            tifaTargetFlags = battleActorStates[task->valueC].displayFlags;
            battleActorStates[task->valueC].turnY = battleActorStates[task->valueC].homeFacing;
            battleActorStates[task->valueC].displayFlags |= 0x11;
            myI = 0;
            for (tifaCompanionCount = 0; myI < 10; myI++) {
                if (myI == task->valueC) {
                    continue;
                }
                if (battleActorStates[myI].x != tifaTargetHomeX) {
                    continue;
                }
                if (battleActorStates[myI].z != tifaTargetHomeZ) {
                    continue;
                }
                tifaCompanionFlags[myI] = battleActorStates[myI].displayFlags;
                battleActorStates[myI].displayFlags |= 0x11;
                tifaCompanions[tifaCompanionCount] = myI;
                tifaCompanionCount++;
            }
            task->frame++;
        } else {
            if (task->frame == 1) {
                place[0] = 0;
                place[1] = 0;
                placeZ = 0xff9c;
                GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)place, (PointWork *)&tifaHandX);
                GetActorBonePosition(tifaActor, 28, (PointWork *)place);
                tifaHandX += (place[0] - tifaHandX) / 4;
                tifaHandY += (place[1] - tifaHandY) / 4;
                tifaHandZ += (placeZ - tifaHandZ) / 4;
                GetActorBonePosition(task->valueC, battleActorStates[task->valueC].attachPart10, (PointWork *)&tifaGripX);
                meteodriveUprightX = 0;
                meteodriveUprightY = 0x1000;
                meteodriveUprightZ = 0;
                meteodriveGripWayX = 0;
                meteodriveGripWayY = tifaGripY - tifaTargetHomeY;
                meteodriveGripWayZ = tifaGripZ - tifaTargetHomeZ;
                if (!meteodriveGripWayZ) {
                    meteodriveGripWayZ = -1;
                }
                PsxVectorNormal((EffectScratchWork *)&meteodriveGripWayX, (EffectScratchWork *)meteodriveGripDirection);
                myI = AngleBetweenVectors((ScaleWork *)meteodriveGripDirection, (ScaleWork *)&meteodriveUprightX, (EffectScratchWork *)&meteodriveAxisX);
                meteodriveFromTargetX = battleActorStates[tifaActor].x - tifaTargetHomeX;
                meteodriveFromTargetY = battleActorStates[tifaActor].y;
                meteodriveFromTargetZ = battleActorStates[tifaActor].z - tifaTargetHomeZ;
                PsxVectorNormal((EffectScratchWork *)&meteodriveFromTargetX, (EffectScratchWork *)meteodriveThrowDirection);
                side = meteodriveFromTargetY * meteodriveGripWayY + meteodriveFromTargetZ * meteodriveGripWayZ;
                if (side <= 0) {
                    meteodriveAxisX = -meteodriveAxisX;
                    meteodriveAxisY = -meteodriveAxisY;
                    meteodriveAxisZ = -meteodriveAxisZ;
                    myI = 0x1000 - myI;
                    meteodriveOtherSide = 1;
                } else {
                    meteodriveOtherSide = 0;
                }
                task->stepX = myI / 14;
            }
            place[0] = 0;
            place[1] = 0;
            placeZ = 0xff9c;
            GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)place, (PointWork *)&tifaHandX);
            GetActorBonePosition(tifaActor, 28, (PointWork *)place);
            tifaHandX += (place[0] - tifaHandX) / 4;
            tifaHandY += (place[1] - tifaHandY) / 4;
            tifaHandZ += (placeZ - tifaHandZ) / 4;
            tifaCarryX = tifaHandX - tifaGripX;
            tifaCarryY = tifaHandY - tifaGripY;
            tifaCarryZ = tifaHandZ - tifaGripZ;
            if (task->frame < 15) {
                battleActorStates[task->valueC].turnX += task->stepX;
            }
            BuildAxisAngleMatrix(battleActorStates[task->valueC].turnX, (PsxMatrix *)matrix, (EffectScratchWork *)&meteodriveAxisX);
            place[0] = tifaGripX - tifaTargetHomeX;
            place[1] = tifaGripY - tifaTargetHomeY;
            placeZ = tifaGripZ - tifaTargetHomeZ;
            PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)turned);
            movedPlace[0] = tifaTargetHomeX + place[0] - turned[0] + tifaCarryX;
            movedPlace[1] = tifaTargetHomeY + place[1] - turned[1] + tifaCarryY;
            curNewPlaceZ = tifaTargetHomeZ + placeZ - turnedOffsetZ + tifaCarryZ;
            *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)movedPlace;
            for (myI = 0; myI < tifaCompanionCount; myI++) {
                *(Block8 *)((char *)battleActorStates + tifaCompanions[myI] * 6892 + 358) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
                *(Block8 *)((char *)battleActorStates + tifaCompanions[myI] * 6892 + 350) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            }
            if (task->frame >= 47) {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                if (!(tifaTargetFlags & 0x10)) {
                    battleActorStates[task->valueC].displayFlags &= 0xef;
                }
                if (!(tifaTargetFlags & 1)) {
                    battleActorStates[task->valueC].displayFlags &= 0xfe;
                }
                task->state = 0xffff;
                for (myI = 0; myI < tifaCompanionCount; myI++) {
                    side = tifaCompanions[myI];
                    *(Block8 *)((char *)battleActorStates + side * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                    *(Block8 *)((char *)battleActorStates + side * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                    if (!(tifaCompanionFlags[side] & 0x10)) {
                        battleActorStates[side].displayFlags &= 0xef;
                    }
                    if (!(tifaCompanionFlags[side] & 1)) {
                        battleActorStates[side].displayFlags &= 0xfe;
                    }
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Directs Dolphin Blow: the dolphin that leaps up in front of Tifa, the column of
 *      water, the spray, the stars and the hit.
 * HOW: Tifa's own size sets the size of everything, held between 256 and 1600. At frame 10 the
 *      dolphin, the column and the water on the ground start in front of her, 300 parts from
 *      her middle. Frames 10 to 13 start 18 drops of spray each. Stars flash one above the
 *      other over the target at the six frames of a table. The hit is told at frame 11 and the
 *      task ends at frame 23.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E58D2 ff7 DirectDolphinBlowTask */
void DirectDolphinBlowTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    MovingEffectTask *part;
    int slowingKept;
    int theSpeed;
    int spread;
    int distance;
    int size;
    EffectScratchWork *workArea;
    int theI;
    int curHeight;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        workArea = (EffectScratchWork *)GetScratchpad(0);
        GetActorBonePosition(tifaActor, 1, (PointWork *)&tifaPlaceX);
        if (task->frame == 10) {
            theI = battleActorStates[tifaActor].turnY;
            size = battleActorStates[tifaActor].bodyRadius + 50;
            if (size > 0x640) {
                size = 0x640;
            }
            if (size < 256) {
                size = 256;
            }
            task->stepX = size;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDolphinTask)];
            distance = -(size * 300 / 256);
            part->x = tifaPlaceX + (distance * PsxSin(theI) >> 12);
            part->z = tifaPlaceZ + (distance * PsxCos(theI) >> 12);
            part->y -= size * 400 / 256;
            part->stepX = (tifaPlaceX - part->x) / 20;
            part->stepY = size * -480 / 256;
            part->stepZ = (tifaPlaceZ - part->z) / 20;
            part->valueB = size * 60 / 256;
            part->valueC = (size << 12) / 256;
            part->valueD = 0;
            part->stepD = 5;
            part->target = 20;
            part->otherActor = 14;
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDolphinBlowColumnTask)];
            distance = -(size * 300 / 256);
            started->x = tifaPlaceX + (distance * PsxSin(theI) >> 12);
            started->y = 0;
            started->z = tifaPlaceZ + (distance * PsxCos(theI) >> 12);
            started->stepZ = (size << 12) / 750;
            started->stepY = started->stepZ / 3;
            started->stepX = started->stepY;
            started->valueB = -(started->stepZ / 24);
            started->valueD = 20;
            started->stepD = 14;
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDolphinBlowPoolTask)];
            distance = -(size * 300 / 256);
            started->x = tifaPlaceX + (distance * PsxSin(theI) >> 12);
            started->y = 0;
            started->z = tifaPlaceZ + (distance * PsxCos(theI) >> 12);
            started->stepY = (size << 12) / 450 / 3;
            started->stepX = started->stepY;
            started->valueD = 20;
            started->stepD = 14;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaPlaceX), 406);
        }
        if (task->frame >= 10 && task->frame <= 13) {
            theI = battleActorStates[tifaActor].turnY;
            size = battleActorStates[tifaActor].bodyRadius;
            if (size > 0x4f2) {
                size = 0x4f2;
            }
            if (size < 256) {
                size = 256;
            }
            distance = -(task->stepX * 300 / 256);
            tifaHitX = tifaPlaceX + (distance * PsxSin(theI) >> 12);
            tifaHitZ = tifaPlaceZ + (distance * PsxCos(theI) >> 12);
            spread = size * 580 / 256;
            theSpeed = size * 470 / 256;
            slowingKept = size * 58 / 256;
            curHeight = size * 300 / 256;
            for (theI = 0; theI < 18; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDolphinBlowSprayTask)];
                part->x = tifaHitX + rand() % (spread * 2) - spread;
                part->y = -(rand() % curHeight);
                part->z = tifaHitZ + rand() % (spread * 2) - spread;
                part->stepY = -(theSpeed + rand() % (theSpeed >> 2));
                part->valueB = slowingKept + rand() % (slowingKept >> 2);
                distance = rand() % 0x500 + 0x700;
                part->valueC = size * 0x800 / 256 * distance >> 12;
                part->target = 10;
                part->otherActor = rand() % 4;
            }
        }
        if (task->frame >= dolphinStarFrames[0] && task->frame <= dolphinLastStarFrame) {
            GetActorBonePosition(task->valueC, battleActorStates[task->valueC].centerPart, (PointWork *)&tifaHitX);
            for (theI = 0; theI < 6; theI++) {
                if (task->frame == dolphinStarFrames[theI]) {
                    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaStarTask)];
                    started->x = tifaHitX + rand() % 500 + (-250);
                    started->y = dolphinStarHeights[theI].height;
                    started->z = tifaHitZ + rand() % 500 + (-250);
                    size = rand() % 0x400 + 0xd00;
                    started->stepX = size * 0x999 >> 12;
                }
            }
        }
        if (task->frame == 10 || task->frame == 16) {
            StartFootDust(tifaActor);
            StartTifaFootDust(1);
        }
        if (task->frame == 11) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 23) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves a drop of spray of Dolphin Blow and asks for it to be drawn.
 * HOW: It waits a random number of frames first. It rises, slows down and falls at half speed,
 *      and gets darker from its second frame on. Nothing here fills in the frames and the
 *      picture of the drop, so the drawing routine leaves it out.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E6098 ff7 DrawDolphinBlowSprayTask */
void DrawDolphinBlowSprayTask(void)
{
    ShownEffectTask *task;
    u8 brightness;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < task->valueF) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        if (task->frame >= 2) {
            brightness = 128 - (task->frame - 2) * 16;
        } else {
            brightness = 128;
        }
        dolphinSprayBlue = brightness;
        dolphinSprayGreen = dolphinSprayBlue;
        dolphinSprayRed = dolphinSprayGreen;
        PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
        tifaPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)dolphinSprayRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
        if (task->frame >= task->valueE) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            task->y += task->stepY;
            task->stepY += task->valueB;
            if (task->stepY > 0) {
                task->stepY >>= 1;
            }
            task->valueB += task->valueB >> 5;
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws the water that spreads on the ground at Dolphin Blow.
 * HOW: It grows by a step that loses an eighth each frame and gets darker at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E6215 ff7 DrawDolphinBlowPoolTask */
void DrawDolphinBlowPoolTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(10, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 128 - 128 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY >> 3;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the column of water that rises at Dolphin Blow.
 * HOW: Its width grows by a step that loses an eighth each frame, while its height, large at
 *      first, shrinks evenly. It gets darker at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E63ED ff7 DrawDolphinBlowColumnTask */
void DrawDolphinBlowColumnTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    scaleX = scaleZ;
    curScaleY = effect->stepZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(9, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 128 - 128 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY >> 3;
        effect->stepZ += effect->valueB;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the dolphin of Dolphin Blow as it leaps.
 * HOW: There are thirteen lists of points, one for each frame, and one list of faces; the last
 *      points stay. The dolphin is turned by half a turn from Tifa and moves towards her. It
 *      rises, slows down, and from frame 8 on tips over faster and faster. Its colours go to
 *      black at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E65DE ff7 DrawDolphinTask */
void DrawDolphinTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    ModelDrawWork *work;
    s16 myTurns[2];
    s16 turnAboutZ;
    int unused;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    int fadeAmountKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = effect->valueD;
    myTurns[1] = battleActorStates[tifaActor].turnY + 0x800;
    turnAboutZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)myTurns, (PsxMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    work = (ModelDrawWork *)GetScratchpad(0);
    work->model = (int *)dolphinPointLists[effect->frame > 12 ? 12 : effect->frame];
    work->orderingTable = (int)dolphinFaces;
    work->depthShift = battleOrderingTable + 112;
    work->packet = 12;
    work->textureBits = (int)tifaPacketPointer;
    work->textureBits = (int)tifaPacketPointer;
    if (effect->frame >= effect->otherActor) {
        fadeAmountKept = 0x1000 / (effect->target - effect->otherActor) * (effect->frame - effect->otherActor);
    } else {
        fadeAmountKept = 0;
    }
    PsxSetFarColour(0, 0, 0);
    tifaPacketPointer = DrawDolphinModel(work, fadeAmountKept);
    if (effect->frame >= effect->target) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->x += effect->stepX;
        effect->y += effect->stepY;
        effect->z += effect->stepZ;
        effect->stepY += effect->valueB;
        if (effect->stepY > 0) {
            effect->stepY >>= 2;
        }
        effect->valueB += effect->valueB / 14;
        if (effect->frame >= 8) {
            effect->valueD += effect->stepD;
            effect->stepD += 5;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws a model file with one texture, here the dolphin.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. The high half of the first word of the faces goes into the record, the next word
 *      is passed over.
 * Entry: the drawing record; how far the colours go to black.
 * Exit: the drawing buffer after the last face (the packet of the record). */
/* @implements 0x004E688F ff7 DrawDolphinModel */
PsxTexturedQuad *DrawDolphinModel(ModelDrawWork *modelWork, int blend)
{
    int points;
    int *faces;

    points = (int)modelWork->model;
    faces = (int *)(4 + modelWork->orderingTable + *(int *)modelWork->orderingTable);
    modelWork->fileTextureBits = *faces & ~0xffff;
    faces++;
    faces++;
    faces = DrawDolphinFaces(modelWork, points, faces, blend);
    return (PsxTexturedQuad *)modelWork->textureBits;
}

/* WHAT IT DOES: Draws the triangles of the dolphin.
 * HOW: Each face has three point offsets and three colours, 20 bytes in all. The colours are
 *      faded together and a face that is faded at all is drawn see-through. The place for the
 *      packet is the same for all of them.
 * Entry: the drawing record; the points; the faces; how far the colours go to black.
 * Exit: the place after the last face. */
/* @implements 0x004E68FA ff7 DrawDolphinFaces */
int *DrawDolphinFaces(ModelDrawWork *modelWork, int points, int *faces, int blend)
{
    int theFaceCount;
    int notUsed;
    int i;
    PsxPacket *primitive;
    PsxShortVector *reader;
    int shift;

    theFaceCount = *faces;
    shift = 14 - modelWork->packet;
    reader = (PsxShortVector *)((int)faces + 4);
    primitive = (PsxPacket *)modelWork->textureBits;
    for (i = 0; i < theFaceCount; i++, *(int *)&reader += 20) {
        GteLoadVertices((ScratchCorners *)(points + *(u16 *)&reader->x), (TracedPoint *)(points + *(u16 *)&reader->y), (TracedPoint *)(points + *(u16 *)&reader->z));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)modelWork + 28));
        if (modelWork->triangleFacing > 0) {
            GteStoreAverageDepth((int *)((int)modelWork + 36));
            PsxDpqColour3((ColourBytes *)((int)reader + 8), (ColourBytes *)((int)reader + 12), (ColourBytes *)((int)reader + 16), blend, (ColourBytes *)((int)primitive + 4), (ColourBytes *)((int)primitive + 12), (ColourBytes *)((int)primitive + 20));
            primitive->tag = primitive->tag & 0xffffff | 0x6000000;
            if (blend) {
                primitive->code = 50;
            } else {
                primitive->code = 48;
            }
            DrawPsxPrimitive(primitive);
        }
    }
    return (int *)reader;
}

/* WHAT IT DOES: Directs Meteor Strike, in which Tifa jumps up with the target and throws it
 *      down in flames.
 * HOW: Frame 0 starts the task that moves both. The flames start at frame 45; the size, from
 *      the target's radius, is 1900 at most. At frame 50 two blasts turning against each other
 *      and a wave start where the target stood, and until frame 60 a ring follows at every
 *      second frame, each higher than the one before. The camera shakes at the frames 49 to 56,
 *      the hit is told at frame 55 and the task ends at frame 60.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E6A27 ff7 DirectMeteorStrikeTask */
void DirectMeteorStrikeTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *part;
    int unused[2];
    EffectScratchWork *work;
    int value;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        work = (EffectScratchWork *)GetScratchpad(0);
        if (!task->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveMeteorStrikeTask)];
            part->valueC = task->valueC;
        }
        if (task->frame == 9) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaHandX), 21);
        } else if (task->frame == 31) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaHandX), 33);
        }
        if (task->frame == 45) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteorStrikeFlameTask)];
            value = battleActorStates[task->valueC].bodyRadius + 680;
            if (value > 0x76c) {
                value = 0x76c;
            }
            task->stepX = value;
            part->stepX = value;
            part->valueC = task->valueC;
            part->valueD = 5;
        }
        if (task->frame == 50) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteorStrikeBlastTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)&tifaTargetHomeX;
            part->y = 0;
            part->stepY = (task->stepX << 12) / 900 / 3;
            part->stepX = part->stepY;
            part->stepZ = rand() % 0x1000;
            part->valueB = rand() % 180 + 262;
            part->stepC = 0;
            part->valueD = 18;
            part->stepD = 12;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteorStrikeBlastTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)&tifaTargetHomeX;
            part->y = 0;
            part->stepY = (task->stepX << 12) / 0x44c / 3;
            part->stepX = part->stepY;
            part->stepZ = rand() % 0x1000;
            part->valueB = -(rand() % 180 + 262);
            part->stepC = 64;
            part->valueD = 18;
            part->stepD = 12;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteorStrikeWaveTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)&tifaTargetHomeX;
            part->y = 0;
            part->stepY = (task->stepX << 12) / 0x46a / 3;
            part->stepX = part->stepY;
            part->valueD = 18;
            part->stepD = 12;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaTargetHomeX), 250);
        }
        if (task->frame >= 50 && (task->frame <= 60 && task->frame & 1)) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMeteorStrikeRingTask)];
            part->x = tifaTargetHomeX;
            part->z = tifaTargetHomeZ;
            value = (task->frame - 50) * (rand() % 55 + 190) + 290;
            part->y = -(task->stepX * value / 800);
            value = rand() % 300 + (task->frame - 50) * (rand() % 25) + 220;
            part->stepY = (task->stepX << 12) / value / 4;
            part->stepX = part->stepY;
            part->valueB = 5;
            part->valueD = 10;
            part->stepD = 4;
        }
        if (task->frame == 28 || task->frame == 58) {
            StartFootDust(tifaActor);
            StartTifaFootDust(1);
            StartTifaFootDust(0);
        }
        if (task->frame >= 49 && task->frame <= 56) {
            cameraShakeY = (task->frame & 1) * 250;
        }
        if (task->frame == 55) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 60) {
            cameraShakeY = 0;
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the rings that rise from the place where the target of Meteor
 *      Strike came down.
 * HOW: It grows by a step that loses a fifth each frame and fades to black at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E6F5C ff7 DrawMeteorStrikeRingTask */
void DrawMeteorStrikeRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(7, tifaLimitDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 0x1000 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    PsxSetFarColour(0, 0, 0);
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY / effect->valueB;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the wave on the ground when the target of Meteor Strike comes down.
 * HOW: It grows by a step that loses a sixth each frame and gets darker at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E7142 ff7 DrawMeteorStrikeWaveTask */
void DrawMeteorStrikeWaveTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(8, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 128 - 128 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY / 6;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws a turning blast where the target of Meteor Strike came down.
 * HOW: It is a quarter higher than wide. The growth and the turning both lose a sixth each
 *      frame; it gets darker at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E731F ff7 DrawMeteorStrikeBlastTask */
void DrawMeteorStrikeBlastTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = effect->stepZ;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    curScaleY += effect->stepX >> 2;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = effect->stepC;
    if (effect->frame >= effect->stepD) {
        request->fade = 128 - 128 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY / 6;
        effect->stepZ += effect->valueB;
        effect->valueB -= effect->valueB / 6;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the flames round the target of Meteor Strike while it falls.
 * HOW: The model points along the line to the place where the target comes down and stands two
 *      thirds of its size ahead, lower than the target's place by the height of its body. Its
 *      two rows of colours change each frame.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E754C ff7 DrawMeteorStrikeFlameTask */
void DrawMeteorStrikeFlameTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 ownTargetPlace[2];
    s16 targetPlaceZ;
    int myDirectionX;
    int directionY;
    int wayZ;
    int spare[3];
    int angle;
    s16 thisTurns[2];
    s16 angleZValue;
    int otherMatrixNow[8];
    int turnAxis[4];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    *(Block8 *)ownTargetPlace = *(Block8 *)((char *)battleActorStates + effect->valueC * 6892 + 358);
    myDirectionX = tifaTargetHomeX - battleActorStates[effect->valueC].x;
    directionY = tifaTargetHomeY - battleActorStates[effect->valueC].y;
    wayZ = tifaTargetHomeZ - battleActorStates[effect->valueC].z;
    PsxVectorNormal((EffectScratchWork *)&myDirectionX, (EffectScratchWork *)&myDirectionX);
    angle = AngleBetweenVectors((ScaleWork *)meteorStrikeFlameAxis, (ScaleWork *)&myDirectionX, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)otherMatrixNow, (EffectScratchWork *)turnAxis);
    angle = effect->stepX / 3 * 2;
    thisTurns[0] = 0;
    thisTurns[1] = 0;
    angleZValue = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurns, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = ownTargetPlace[0] + (angle * myDirectionX >> 12);
    *(int *)((char *)shiftXY + 6) = ownTargetPlace[1] + (angle * directionY >> 12) - tifaGripY + meteorStrikeBodyBottom;
    *(int *)((char *)moveZ + 2) = targetPlaceZ + (angle * wayZ >> 12);
    PsxMulMatrix2((PsxMatrix *)otherMatrixNow, (PsxMatrixNode *)turnMatrix);
    scaleZ = (effect->stepX << 12) / 840;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(6, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = (effect->frame & 1) * 64;
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->frame++;
    }
}

/* WHAT IT DOES: Moves Tifa and the target through Meteor Strike: she lifts it, jumps, and
 *      throws it to the ground.
 * HOW: The first frame measures how high and low the target and the other actors on the same
 *      spot reach, notes their places and takes their shadows and cursors away. Tifa rises by
 *      840 a frame at the frames 31 to 35 and sinks by 466 at 48 to 56. The target hangs at her
 *      hand from frame 8 and turns with her from frame 19. From frame 45 it falls in five steps
 *      back to its place, upside down, and then spins on the ground, slower and slower. At
 *      frame 60 all are put back.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E77E5 ff7 MoveMeteorStrikeTask */
void MoveMeteorStrikeTask(void)
{
    ShownEffectTask *task;
    int notUsed;
    int theCompanion;
    int i;
    s16 place[2];
    s16 placeZ[6];

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (!task->frame) {
            MeasureActorHeight(task->valueC, &tifaGripY, &meteorStrikeBodyBottom);
            *(Block8 *)&tifaPlaceX = *(Block8 *)((char *)battleActorStates + tifaActor * 6892 + 358);
            task->stepZ = 840;
            task->valueB = 466;
            *(Block8 *)&tifaTargetHomeX = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
            *(Block8 *)tifaTargetHomeTurn = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            tifaTargetFlags = battleActorStates[task->valueC].displayFlags;
            battleActorStates[task->valueC].displayFlags |= 0x11;
            i = 0;
            for (tifaCompanionCount = 0; i < 10; i++) {
                if (i == task->valueC) {
                    continue;
                }
                if (battleActorStates[i].x != tifaTargetHomeX) {
                    continue;
                }
                if (battleActorStates[i].z != tifaTargetHomeZ) {
                    continue;
                }
                tifaCompanionFlags[i] = battleActorStates[i].displayFlags;
                battleActorStates[i].displayFlags |= 0x11;
                tifaCompanions[tifaCompanionCount] = i;
                tifaCompanionCount++;
            }
            for (i = 0; i < tifaCompanionCount; i++) {
                MeasureActorHeight(tifaCompanions[i], place, placeZ);
                if (place[0] < tifaGripY) {
                    tifaGripY = place[0];
                }
                if (placeZ[0] > meteorStrikeBodyBottom) {
                    meteorStrikeBodyBottom = placeZ[0];
                }
            }
            task->frame++;
        } else {
            place[0] = 0;
            place[1] = 0;
            placeZ[0] = 0xff9c;
            GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)place, (PointWork *)&tifaHandX);
            if (task->frame < 31) {
            } else if (task->frame < 36) {
                battleActorStates[tifaActor].y -= task->stepZ;
                tifaHandY -= task->stepZ;
            } else if (task->frame < 48) {
            } else if (task->frame < 57) {
                battleActorStates[tifaActor].y += task->valueB;
            }
            if (task->frame < 8) {
            } else if (task->frame < 19) {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaHandX;
                battleActorStates[task->valueC].y -= -tifaTargetHomeY + meteorStrikeBodyBottom;
            } else if (task->frame <= 44) {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaHandX;
                battleActorStates[task->valueC].y -= -tifaTargetHomeY + meteorStrikeBodyBottom;
                battleActorStates[task->valueC].turnY = GetWeaponFrameAngle(tifaActor);
                if (task->frame == 30) {
                    battleActorStates[task->valueC].y -= task->stepZ;
                }
                if (task->frame == 44) {
                    *(Block8 *)((char *)task + 4) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
                    task->y -= meteorStrikeBodyBottom;
                    tifaCarryX = (tifaTargetHomeX - battleActorStates[task->valueC].x) / 5;
                    tifaCarryY = -battleActorStates[task->valueC].y / 5;
                    tifaCarryZ = (tifaTargetHomeZ - battleActorStates[task->valueC].z) / 5;
                }
            } else if (task->frame < 50) {
                task->x += tifaCarryX;
                task->y += tifaCarryY;
                task->z += tifaCarryZ;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)((char *)task + 4);
                battleActorStates[task->valueC].y += tifaGripY + meteorStrikeBodyBottom;
                battleActorStates[task->valueC].turnX = 0x800;
            } else {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                battleActorStates[task->valueC].y = tifaGripY;
                battleActorStates[task->valueC].turnX = 0x800;
                battleActorStates[task->valueC].turnY += (60 - task->frame) * 128;
            }
            for (i = 0; i < tifaCompanionCount; i++) {
                *(Block8 *)((char *)battleActorStates + tifaCompanions[i] * 6892 + 358) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
                *(Block8 *)((char *)battleActorStates + tifaCompanions[i] * 6892 + 350) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            }
            if (task->frame >= 60) {
                battleActorStates[tifaActor].y = tifaPlaceY;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                if (!(tifaTargetFlags & 0x10)) {
                    battleActorStates[task->valueC].displayFlags &= 0xef;
                }
                if (!(tifaTargetFlags & 1)) {
                    battleActorStates[task->valueC].displayFlags &= 0xfe;
                }
                for (i = 0; i < tifaCompanionCount; i++) {
                    theCompanion = tifaCompanions[i];
                    *(Block8 *)((char *)battleActorStates + theCompanion * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                    *(Block8 *)((char *)battleActorStates + theCompanion * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                    if (!(tifaCompanionFlags[theCompanion] & 0x10)) {
                        battleActorStates[theCompanion].displayFlags &= 0xef;
                    }
                    if (!(tifaCompanionFlags[theCompanion] & 1)) {
                        battleActorStates[theCompanion].displayFlags &= 0xfe;
                    }
                }
                task->state = 0xffff;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Finds the highest and the lowest point of an actor's body.
 * HOW: Looks at the place of every body part. Up is negative, so the top is the smallest value.
 * Entry: the actor; where the top goes; where the bottom goes.
 * Exit: nothing; both heights are set. */
/* @implements 0x004E80D5 ff7 MeasureActorHeight */
void MeasureActorHeight(s16 actor, s16 *topResult, s16 *bottomResult)
{
    int bottom;
    int index;
    int top;
    s16 place[4];

    top = 0x7fff;
    bottom = -0x8000;
    for (index = 0; index < battleActorStates[actor].partCount; index++) {
        GetActorBonePosition(actor, index, (PointWork *)place);
        if (place[1] < top) {
            top = place[1];
        }
        if (place[1] > bottom) {
            bottom = place[1];
        }
    }
    *topResult = top;
    *bottomResult = bottom;
}

/* WHAT IT DOES: Directs Final Heaven: Tifa gathers light in her fist, rushes at the target and
 *      blows it up.
 * HOW: A list of tests on the frame number of the slot. A ball of light starts at frame 0.
 *      Frames 12 to 61 start up to six streaks each that fly into the hand, as long as fewer
 *      than 90 tasks run. Frame 68 sizes the blast to the target, sets the flag 2 of the ten
 *      records actorLooks, copies the ground under the target into a texture and sends message
 *      7; 68 to 70 throw rays, 82 clears the flag and starts a trail, and 84 to 86 move Tifa
 *      towards the target. The flash comes at frame 85, and at 89 the blast, three rings and
 *      the target's flight, with twelve rocks a frame until 94. The camera shakes at the frames
 *      85 to 94. The stage is dark up to frame 117, and at 125 the camera and the texture are
 *      given back. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E8160 ff7 DirectFinalHeavenTask */
void DirectFinalHeavenTask(void)
{
    int turnMatrix[8];
    MovingEffectTask *curTask;
    MovingEffectTask *spawned;
    MovingEffectTask *child;
    int sizeFactor;
    int myRockSize;
    int rock;
    int directionX;
    int myDirectionY;
    int ownRayZ;
    int notUsed;
    int range;
    int ownAmount;
    EffectScratchWork *theWork;
    int i;
    s16 handOffsetBuffer[2];
    s16 handOffsetZ;
    s16 area[2];
    s16 groundSizeNow[2];
    int openX;
    int sideY;
    int ownSideZ;
    int unused;
    ImpactRecord *note;
    s16 darkness;

    handOffsetBuffer[0] = 0;
    handOffsetBuffer[1] = 0;
    handOffsetZ = 0xff4c;
    GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)handOffsetBuffer, (PointWork *)&tifaHandX);
    if (battlePaused) {
        return;
    }
    curTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theWork = (EffectScratchWork *)GetScratchpad(0);
    if (!curTask->frame) {
        spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenBallTask)];
        spawned->stepX = 0;
        spawned->stepY = 150;
        spawned->stepZ = 0;
        MakeTifaCirclePoints(32, 0x400);
    }
    if (curTask->frame == 12) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tifaHandX), 577);
    }
    if (curTask->frame >= 12 && curTask->frame <= 61) {
        range = curTask->frame >> 2;
        if (range > 8) {
            range = 8;
        }
        for (i = 0; i < 6; i++) {
            if (effectTaskCount >= 90) {
                break;
            }
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenStreakTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)&tifaHandX;
            directionX = rand() % 0x1000 - 0x800;
            myDirectionY = rand() % 0x1000 - 0x800;
            ownRayZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            ownAmount = curTask->frame * 9 + rand() % 240 + 350;
            spawned->x += ownAmount * directionX >> 12;
            spawned->y += ownAmount * myDirectionY >> 12;
            spawned->z += ownAmount * ownRayZ >> 12;
            spawned->stepX = rand() % 100 + 210;
            spawned->stepY = (curTask->frame >> 1) + rand() % 16 + 16;
            spawned->stepZ = (curTask->frame >> 1) + rand() % 26 + 22;
            spawned->valueB = (curTask->frame >> 1) + rand() % 56 + 10;
            spawned->stepD = 0x2710;
            spawned->valueD = 0x2710;
        }
    }
    if (curTask->frame == 68) {
        for (i = 0; i < 10; i++) {
            actorLooks[i].flags |= 2;
        }
        GetActorBonePosition(curTask->valueC, battleActorStates[curTask->valueC].centerPart, (PointWork *)((int)curTask + 4));
        i = battleActorStates[curTask->valueC].bodyRadius + 300;
        if (i < 1000) {
            i = 1000;
        }
        if (i > 0x76c) {
            i = 0x76c;
        }
        curTask->stepX = i + (i >> 1);
        area[0] = curTask->x;
        area[1] = curTask->z;
        groundSizeNow[1] = i * 2;
        groundSizeNow[0] = groundSizeNow[1];
        CopyFinalHeavenGround((PsxShortVector *)area, (FinalHeavenGroundPicture *)finalHeavenGroundRect);
        GetActorBonePosition(tifaActor, battleActorStates[tifaActor].centerPart, (PointWork *)&tifaPlaceX);
        finalHeavenRushX = (curTask->x - tifaPlaceX) / 3;
        finalHeavenRushZ = (curTask->z - tifaPlaceZ) / 3;
        note = NewEffectMessage(7);
        note->angle = 26;
        note->pattern = 0;
    }
    if (curTask->frame >= 68 && curTask->frame <= 70) {
        *(int *)&tifaHitX = *(int *)&tifaHandX;
        *(int *)&tifaHitZ = *(int *)&tifaHandZ;
        for (i = 0; i < 7; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTifaRayTask)];
            child->target = 10;
            child->otherActor = 1;
            directionX = rand() % 0x1000 - 0x800;
            myDirectionY = rand() % 0x1000 - 0x800;
            ownRayZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            child->x = directionX;
            child->y = myDirectionY;
            child->z = ownRayZ;
            child->valueA = rand() % 96 + 126;
            child->stepC = (rand() % 300 + 1000) / child->target;
            child->valueC = child->stepC;
            child->valueD = 0x1194;
            child->stepD = 0;
            openX = -myDirectionY - ownRayZ;
            sideY = directionX - ownRayZ;
            ownSideZ = directionX + myDirectionY;
            PsxVectorNormal((EffectScratchWork *)&openX, (EffectScratchWork *)&openX);
            ownAmount = rand() % 0x1000;
            BuildAxisAngleMatrix(ownAmount, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&directionX);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)&openX, (EffectScratchWork *)&openX);
            child->stepX = openX;
            child->stepY = sideY;
            child->stepZ = ownSideZ;
        }
    }
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    if (curTask->frame == 82) {
        for (i = 0; i < 10; i++) {
            actorLooks[i].flags &= 0xfffd;
        }
    }
    if (curTask->frame == 85) {
        spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenFlashTask)];
        *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
        spawned->stepX = (curTask->stepX * 3 << 12) / 1000;
    }
    if (curTask->frame == 89) {
        spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenBlastTask)];
        *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
        spawned->y = 0;
        spawned->stepY = (curTask->stepX << 12) / 0x596 / 3;
        spawned->stepX = spawned->stepY;
        spawned->stepZ = rand() % 0x1000;
        spawned->valueD = 18;
        spawned->stepD = 12;
        for (i = 0; i < 3; i++) {
            range = rand() % 100;
            ownAmount = curTask->stepX + 100 + i * (range + 100) + rand() % 200;
            spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenRingTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
            spawned->y = -(i * (range * 4 + 700) + rand() % 650 + 500);
            spawned->valueA = 0x8f5;
            spawned->stepY = (ownAmount << 12) / 0x4e2 / 3;
            spawned->stepX = spawned->stepY;
            spawned->stepZ = rand() % 0x1000;
            spawned->valueB = rand() % 64 + 46;
            spawned->valueD = 18;
            spawned->stepD = 12;
        }
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)curTask + 4)), 374);
    }
    if (curTask->frame >= 89 && curTask->frame <= 94) {
        ownAmount = curTask->stepX + (curTask->stepX >> 1);
        range = ownAmount * 2;
        for (i = 0; i < 12; i++) {
            rock = rand() % 3;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenRockTask)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)curTask + 4);
            child->x += rand() % range - ownAmount;
            child->y += -(rand() % (ownAmount >> 2) + 450);
            child->z += rand() % range - ownAmount;
            child->stepY = -(rand() % 240 + 380);
            child->valueB = rand() % 16 + 24;
            child->stepZ = rand() % 0x1000;
            child->stepX = child->stepZ;
            child->valueA = child->stepX;
            child->stepC = rand() % 180 + 96;
            child->stepD = rand() % 200 + 78;
            myRockSize = (finalHeavenRockSizes[rock] << 12) / finalHeavenRockWidths[rock];
            sizeFactor = rand() % 0x1600 + 0x500;
            child->valueC = myRockSize * sizeFactor >> 12;
            child->valueD = rock;
            child->target = rand() % 10 + 12;
            child->otherActor = child->target - 6;
        }
    }
    if (curTask->frame == 89) {
        spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)ThrowFinalHeavenTargetTask)];
        spawned->valueC = curTask->valueC;
    }
    if (curTask->frame == 11 || curTask->frame == 69) {
        StartFootDust(tifaActor);
    }
    if (curTask->frame >= 82 && curTask->frame <= 87) {
        StartFootDust(tifaActor);
    }
    if (curTask->frame >= 85 && curTask->frame <= 94) {
        cameraShakeY = (curTask->frame & 1) * 340;
    }
    if (curTask->frame >= 84 && curTask->frame <= 86) {
        battleActorStates[tifaActor].x += finalHeavenRushX;
        battleActorStates[tifaActor].z += finalHeavenRushZ;
    }
    if (curTask->frame == 82) {
        spawned = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFinalHeavenTrailTask)];
        spawned->valueD = tifaNextTrail;
        spawned->stepD = 10;
        tifaTrails[tifaNextTrail].pointCount = 0;
        tifaTrails[tifaNextTrail].firstIndex = 0;
        tifaTrails[tifaNextTrail].writeIndex = 0;
        tifaTrails[tifaNextTrail].capacity = 15;
        tifaNextTrail++;
        if (tifaNextTrail >= 8) {
            tifaNextTrail = 0;
        }
        tifaTrails[tifaNextTrail].pointCount = 0;
        tifaTrails[tifaNextTrail].firstIndex = 0;
        tifaTrails[tifaNextTrail].writeIndex = 0;
        tifaTrails[tifaNextTrail].capacity = 15;
        tifaNextTrail++;
        if (tifaNextTrail >= 8) {
            tifaNextTrail = 0;
        }
        tifaTrails[tifaNextTrail].pointCount = 0;
        tifaTrails[tifaNextTrail].firstIndex = 0;
        tifaTrails[tifaNextTrail].writeIndex = 0;
        tifaTrails[tifaNextTrail].capacity = 15;
        tifaNextTrail++;
        if (tifaNextTrail >= 8) {
            tifaNextTrail = 0;
        }
        ClearTifaKickTrail();
    }
    if (curTask->frame < 16) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        darkness = curTask->frame * 128;
    } else if (curTask->frame >= 117) {
        darkness = 0x800 - (curTask->frame - 117) * 256;
    } else {
        darkness = 0x800;
    }
    if (curTask->frame >= 125) {
        cameraShakeY = 0;
        darkness = 0;
        curTask->state = 0xffff;
        cinematicEffectActive = 0;
        if (finalHeavenGroundSlot >= 0) {
            ReleaseEffectTexture(finalHeavenGroundSlot);
            finalHeavenGroundSlot = -1;
        }
    }
    stageFadeLevel = darkness;
    curTask->frame++;
}

/* WHAT IT DOES: Copies the ground under the target into a texture, so that the rocks Final
 *      Heaven throws up look like it.
 * HOW: Works out how much ground one pixel of the texture shows, looks straight down on the
 *      stage and draws its ground part into a free texture place. The picture is laid the other
 *      way round when Tifa does not look along the axis. Without a free place nothing is done.
 * Entry: the area on the ground as place and size; the part of the texture memory as width and
 *        height.
 * Exit: nothing; the number of the texture place is kept. */
/* @implements 0x004E8FEA ff7 CopyFinalHeavenGround */
void CopyFinalHeavenGround(PsxShortVector *ground, FinalHeavenGroundPicture *picture)
{
    int stageData;
    PictureCopyRequest *copyRequestHeld;
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    int perRow;
    int groundPerColumn;
    int notUsed;
    int facing;
    s16 curAngles[2];
    s16 turnAboutZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    groundPerColumn = ground->z / picture->width;
    perRow = ground->height / picture->height;
    facing = battleActorStates[tifaActor].turnY + 0x800 & 0xfff;
    if (facing) {
        curAngles[0] = 0x400;
        curAngles[1] = 0x800;
        turnAboutZ = 0;
        *(int *)((char *)shiftXY + 2) = ground->x / groundPerColumn;
        *(int *)((char *)shiftXY + 6) = -(ground->y / perRow);
    } else {
        curAngles[0] = 0x400;
        curAngles[1] = 0;
        turnAboutZ = 0;
        *(int *)((char *)shiftXY + 2) = -(ground->x / groundPerColumn);
        *(int *)((char *)shiftXY + 6) = ground->y / perRow;
    }
    *(int *)((char *)curMoveZ + 2) = 512;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    scaleX = 0x1000 / groundPerColumn;
    scaleZ = 0x1000 / perRow;
    curScaleY = 1;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    if (battleResources && *(int *)battleResources) {
        stageData = *(int *)battleResources;
        copyRequestHeld = TakeEffectTexture();
        if (copyRequestHeld) {
            copyRequestHeld->source = 1;
            copyRequestHeld->model = GetStagePart(1, stageData);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)turnMatrix, (Matrix4 *)((int)copyRequestHeld + 136));
            copyRequestHeld->colourKeyOn = 1;
            copyRequestHeld->textureKind = 12;
            copyRequestHeld->blendKind = 1;
            copyRequestHeld->blendKind = 4;
            copyRequestHeld->left = 0;
            copyRequestHeld->top = 0;
            copyRequestHeld->width = picture->width;
            copyRequestHeld->height = picture->height;
            copyRequestHeld->stepX = 1;
            copyRequestHeld->stepY = 1;
            finalHeavenGroundSlot = copyRequestHeld->slot;
        }
    }
}

/* WHAT IT DOES: Draws the flash when Tifa hits the target with Final Heaven.
 * HOW: Its size follows a table for three frames and it faces the camera.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E9202 ff7 DrawFinalHeavenFlashTask */
void DrawFinalHeavenFlashTask(void)
{
    EffectTask *task;
    int flashSize;
    ModelDrawRequest *request;

    task = &effectTasks[currentEffectTask];
    flashSize = task->stepX * finalHeavenFlashSizes[task->frame] >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), flashSize, -(flashSize >> 4));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, tifaLimitDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (task->frame >= 2) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the trail of Tifa's fist as she rushes at the target.
 * HOW: For the first frames it adds the point behind the hand to the one edge and a point
 *      beside it to the other. After that the trail loses its oldest step each frame. It works
 *      out the addresses of the three-line trail that Beat Rush uses too, but does not use
 *      them.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E9300 ff7 DrawFinalHeavenTrailTask */
void DrawFinalHeavenTrailTask(void)
{
    ShownEffectTask *task;
    int notUsed;
    int backLine;
    int thisRightTrail;
    int spare;
    int leftTrail;
    int curSpare[2];
    int backPointsHeld;
    int thisUnused;
    ScreenSpriteRequest *work;
    int unused;
    int handPointKept[2];
    int rightPoints;
    int leftPlaces;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    work = (ScreenSpriteRequest *)GetScratchpad(0);
    backLine = task->valueD * 216 + (int)&tifaTrails[0].writeIndex;
    leftTrail = (task->valueD + 1) * 216 + (int)&tifaTrails[0].writeIndex;
    thisRightTrail = (task->valueD + 2) * 216 + (int)&tifaTrails[0].writeIndex;
    backPointsHeld = task->valueD * 384 + (int)tifaTrailPlaces;
    leftPlaces = (task->valueD + 1) * 384 + (int)tifaTrailPlaces;
    rightPoints = (task->valueD + 2) * 384 + (int)tifaTrailPlaces;
    if (!battlePaused && task->frame < task->stepD) {
        work->offsetX = 0xff56;
        work->offsetY = 0;
        work->offsetZ = 0xff7e;
        GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)work + 52), (PointWork *)handPointKept);
        AddTifaTrailPoint(0, (PointWork *)handPointKept);
        work->offsetX = 0xff92;
        work->offsetY = 0xff88;
        work->offsetZ = 0xff7e;
        GetTifaBonePoint(tifaActor, 32, (EffectScratchVector *)((int)work + 52), (PointWork *)handPointKept);
        AddTifaTrailPoint(1, (PointWork *)handPointKept);
        work->offsetX = 0xff92;
        work->offsetY = 120;
        work->offsetZ = 0xff7e;
    }
    if (!task->frame) {
        task->frame++;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        DrawTifaKickTrail();
        if (battlePaused) {
        } else {
            if (task->frame >= task->stepD) {
                tifaTrailStart++;
                if (tifaTrailStart >= tifaTrailPointCounts[0] - 1) {
                    task->state = 0xffff;
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Throws the target of Final Heaven into the air and lets it come down.
 * HOW: The first frame notes the target's place, turn and shadow, finds the other actors on the
 *      same spot, which go along, and rolls random speeds for the throw and the turning. The
 *      target turns about its middle as it flies. When it is back at its height it lies upside
 *      down on the ground, the hit is told and the camera shakes for a few frames. At frame 31
 *      everything is put back. The bottom of the body is measured into a place that Meteor
 *      Strike uses for something else.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E951C ff7 ThrowFinalHeavenTargetTask */
void ThrowFinalHeavenTargetTask(void)
{
    int matrix[8];
    MovingEffectTask *task;
    int notUsed;
    int theCompanion;
    int i;
    s16 offset[2];
    s16 oneOffsetZ;
    s16 movedPlace[2];
    s16 curNewPlaceZ;
    s16 turned[2];
    s16 turnedOffsetZ;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (!task->frame) {
            *(Block8 *)&tifaTargetHomeX = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
            *(Block8 *)tifaTargetHomeTurn = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            tifaTargetFlags = battleActorStates[task->valueC].displayFlags;
            battleActorStates[task->valueC].displayFlags |= 0x11;
            i = 0;
            for (tifaCompanionCount = 0; i < 10; i++) {
                if (i == task->valueC) {
                    continue;
                }
                if (battleActorStates[i].x != tifaTargetHomeX) {
                    continue;
                }
                if (battleActorStates[i].z != tifaTargetHomeZ) {
                    continue;
                }
                tifaCompanionFlags[i] = battleActorStates[i].displayFlags;
                battleActorStates[i].displayFlags |= 0x11;
                tifaCompanions[tifaCompanionCount] = i;
                tifaCompanionCount++;
            }
            MeasureActorHeight(task->valueC, &tifaGripX, (s16 *)tifaTrailAnchorsBefore);
            GetActorBonePosition(task->valueC, battleActorStates[task->valueC].centerPart, (PointWork *)&finalHeavenCentreX);
            task->stepX = rand() % 180 + 168;
            task->stepY = rand() % 208 + 150;
            task->stepZ = -(rand() % 100 + 650);
            task->valueB = rand() % 14 + 38;
            tifaCarryY = tifaTargetHomeY;
            task->frame++;
        } else {
            tifaCarryY += task->stepZ;
            task->stepZ += task->valueB;
            task->valueB += task->valueB >> 4;
            battleActorStates[task->valueC].turnX += task->stepX;
            battleActorStates[task->valueC].turnZ += task->stepY;
            PsxRotMatrixYXZ((EffectScratchVector *)(task->valueC * 0x1aec + (int)&battleActorStates[0].turnX), (PsxMatrix *)matrix);
            offset[0] = finalHeavenCentreX - tifaTargetHomeX;
            offset[1] = finalHeavenCentreY - tifaTargetHomeY;
            oneOffsetZ = finalHeavenCentreZ - tifaTargetHomeZ;
            PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offset, (PointWork *)turned);
            movedPlace[0] = tifaTargetHomeX + offset[0] - turned[0];
            movedPlace[1] = tifaTargetHomeY + offset[1] - turned[1] + tifaCarryY - finalHeavenCentreY;
            curNewPlaceZ = tifaTargetHomeZ + oneOffsetZ - turnedOffsetZ;
            if (tifaCarryY < tifaTargetHomeY && task->stepX) {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)movedPlace;
            } else if (task->stepX && task->stepY) {
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                battleActorStates[task->valueC].y = tifaGripY;
                battleActorStates[task->valueC].turnX = 0x800;
                battleActorStates[task->valueC].turnY = (task->stepX + task->stepY) * 4;
                battleActorStates[task->valueC].turnZ = 0;
                task->stepY = 0;
                task->stepX = 0;
                ShowTargetHit(task->valueC);
            }
            if (task->stepY < 6) {
                cameraShakeY = (task->frame & 1) * 300;
                task->stepY++;
            } else if (task->stepY < 8 && !(task->frame & 1)) {
                cameraShakeY = 0;
            }
            for (i = 0; i < tifaCompanionCount; i++) {
                *(Block8 *)((char *)battleActorStates + tifaCompanions[i] * 6892 + 358) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358);
                *(Block8 *)((char *)battleActorStates + tifaCompanions[i] * 6892 + 350) = *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350);
            }
            if (task->frame >= 31) {
                cameraShakeY = 0;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                *(Block8 *)((char *)battleActorStates + task->valueC * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                if (!(tifaTargetFlags & 0x10)) {
                    battleActorStates[task->valueC].displayFlags &= 0xef;
                }
                if (!(tifaTargetFlags & 1)) {
                    battleActorStates[task->valueC].displayFlags &= 0xfe;
                }
                for (i = 0; i < tifaCompanionCount; i++) {
                    theCompanion = tifaCompanions[i];
                    *(Block8 *)((char *)battleActorStates + theCompanion * 6892 + 358) = *(Block8 *)&tifaTargetHomeX;
                    *(Block8 *)((char *)battleActorStates + theCompanion * 6892 + 350) = *(Block8 *)tifaTargetHomeTurn;
                    if (!(tifaCompanionFlags[theCompanion] & 0x10)) {
                        battleActorStates[theCompanion].displayFlags &= 0xef;
                    }
                    if (!(tifaCompanionFlags[theCompanion] & 1)) {
                        battleActorStates[theCompanion].displayFlags &= 0xfe;
                    }
                }
                task->state = 0xffff;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws a rock that Final Heaven throws up, and its shadow.
 * HOW: The rock takes the picture of the ground that was copied. The shadow is the same model
 *      pressed flat on the ground and drawn all black; it shrinks in the last four frames. The
 *      rock flies up, falls faster and faster and turns about two axes. It ends when it is
 *      below the ground or its time is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004E9C8D ff7 DrawFinalHeavenRockTask */
void DrawFinalHeavenRockTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    MovingEffectTask *taskPointer;
    int packetPlace;
    int thisBufferLimit;
    s16 rotation[2];
    s16 angleZ;
    int turnBase[4];
    int otherMoveXY[2];
    int otherMoveZNow[2];
    int theShadowSize;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    taskPointer = (MovingEffectTask *)&effectTasks[currentEffectTask];
    rotation[0] = taskPointer->stepX;
    rotation[1] = 0;
    angleZ = taskPointer->stepZ;
    PsxRotMatrix((EffectScratchVector *)rotation, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = taskPointer->x;
    *(int *)((char *)shiftXY + 6) = taskPointer->y;
    *(int *)((char *)curMoveZ + 2) = taskPointer->z;
    scaleZ = taskPointer->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(finalHeavenRockModels[taskPointer->valueD], tifaLimitDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 32;
    request->palette = 0;
    PsxSetFarColour(0, 0, 0);
    SetNextModelTexture((int)GetEffectTexture(finalHeavenGroundSlot));
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    thisBufferLimit = drawBufferIndex ? 0x184000 : 0x168000;
    thisBufferLimit += 0x1b000;
    packetPlace = tifaShadowPacketPointer & 0x7fffffff;
    if (1) {
        rotation[0] = 0;
        rotation[1] = taskPointer->valueA;
        angleZ = 0;
        PsxRotMatrix((EffectScratchVector *)rotation, (PsxTurnMatrix *)turnBase);
        *(int *)((char *)otherMoveXY + 2) = taskPointer->x;
        *(int *)((char *)otherMoveXY + 6) = 0;
        *(int *)((char *)otherMoveZNow + 2) = taskPointer->z;
        if (taskPointer->frame < taskPointer->target - 4) {
            theShadowSize = taskPointer->valueC;
        } else {
            theShadowSize = taskPointer->valueC - taskPointer->valueC / 4 * (taskPointer->frame - (taskPointer->target - 4));
        }
        scaleZ = theShadowSize;
        scaleX = scaleZ;
        curScaleY = 0;
        PsxScaleMatrix((PsxMatrix *)turnBase, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnBase, (PsxMatrixNode *)turnBase);
        PsxSetRotMatrix((PsxTurnMatrix *)turnBase);
        PsxSetTransMatrix((PsxMatrixNode *)turnBase);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(finalHeavenRockModels[taskPointer->valueD], tifaLimitDrawings);
        request->flags = 128;
        request->textureScroll = 0;
        request->fade = 0x1000;
        request->texturePage = 32;
        request->palette = 0;
        PsxSetFarColour(0, 0, 0);
        tifaShadowPacketPointer = (int)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaShadowPacketPointer);
    }
    if (taskPointer->y > 0) {
        taskPointer->state = 0xffff;
    }
    if (taskPointer->frame >= taskPointer->target) {
        taskPointer->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        taskPointer->y += taskPointer->stepY;
        taskPointer->stepY += taskPointer->valueB;
        taskPointer->valueB += taskPointer->valueB >> 4;
        taskPointer->stepX += taskPointer->stepC;
        taskPointer->stepZ += taskPointer->stepD;
        taskPointer->frame++;
    }
}

/* WHAT IT DOES: Draws one of the three rings that spread in the air round the blast of Final
 *      Heaven.
 * HOW: It grows by a step that loses a sixth each frame while its height stays, turns evenly
 *      and fades to black at the end.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EA062 ff7 DrawFinalHeavenRingTask */
void DrawFinalHeavenRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = effect->stepZ;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    scaleX = scaleZ;
    curScaleY = effect->valueA;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(12, tifaLimitDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 0x1000 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    PsxSetFarColour(0, 0, 0);
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY / 6;
        effect->stepZ += effect->valueB;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the blast of Final Heaven.
 * HOW: It grows by a step that loses a sixth each frame and gets darker at the end. It stands
 *      turned at random.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EA264 ff7 DrawFinalHeavenBlastTask */
void DrawFinalHeavenBlastTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = effect->stepZ;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(11, tifaLimitDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame >= effect->stepD) {
        request->fade = 128 - 128 / (effect->valueD - effect->stepD) * (effect->frame - effect->stepD);
    }
    tifaPacketPointer = (PsxTexturedQuad *)DrawEffectModel(request, battleOrderingTable + 112, 12, (PsxTexturedPacket *)tifaPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY / 6;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the ball of light that Tifa gathers in her fist.
 * HOW: It appears at frame 12, grows for six frames, then swells and shrinks a little until
 *      frame 68 and loses an eighth of its size each frame after that. Its colours go to black
 *      at the frames 84 to 88.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EA445 ff7 DrawFinalHeavenBallTask */
void DrawFinalHeavenBallTask(void)
{
    MovingEffectTask *task;
    int brightNow;
    int rimBase;
    EffectScratchWork *scratch;
    int coreStart;
    int darkNow;
    int fadeAmountLocal;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    if (task->frame < 12) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        if (task->frame >= 84) {
            fadeAmountLocal = (task->frame - 84) * 0x400;
        } else {
            fadeAmountLocal = 0;
        }
        coreStart = 0x108888;
        rimBase = 0x404;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour((ColourBytes *)&coreStart, fadeAmountLocal, (ColourBytes *)&brightNow);
        PsxDpqColour((ColourBytes *)&rimBase, fadeAmountLocal, (ColourBytes *)&darkNow);
        PlaceScaledBillboard((EffectScratchVector *)&tifaHandX, task->stepX, -(task->stepX >> 4));
        DrawTifaDisc((TifaDiscWork *)scratch, 32, brightNow, darkNow);
        if (task->frame >= 88) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame < 18) {
                task->stepX += task->stepY;
            } else if (task->frame < 68) {
                task->stepX += PsxSin(task->stepZ) * 240 >> 12;
                task->stepZ += 380;
            } else {
                task->stepX -= task->stepX >> 3;
                if (task->stepX < 0) {
                    task->stepX = 0;
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws a streak of light that flies into Tifa's fist.
 * HOW: It is a line whose tail lies away from the hand and gets shorter as it goes. It ends
 *      when it is within 60 of the hand, when it gets further away again, or when its tail is
 *      used up. It grows greener with time.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004EA610 ff7 DrawFinalHeavenStreakTask */
void DrawFinalHeavenStreakTask(void)
{
    int theClipFlags;
    MovingEffectTask *curTask;
    s16 lineEnd[2];
    s16 tailZ;
    int directionX;
    int directionY;
    int wayZ;
    int unused[2];
    int oneColour;
    int distance;
    PsxShadedQuad *packetRef;
    int depth;
    int cue;

    curTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    directionX = tifaHandX - curTask->x;
    directionY = tifaHandY - curTask->y;
    wayZ = tifaHandZ - curTask->z;
    distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    distance = PsxSquareRoot0(distance);
    lineEnd[0] = curTask->x + (-curTask->stepX * directionX >> 12);
    lineEnd[1] = curTask->y + (-curTask->stepX * directionY >> 12);
    tailZ = curTask->z + (-curTask->stepX * wayZ >> 12);
    oneColour = (curTask->valueB + 56) * 256 | 0x200020;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    packetRef = GetPrimitiveBuffer();
    depth = PsxTransformCorner0((ScratchCorners *)((int)curTask + 4), (int)&cue, &theClipFlags);
    PsxTransformCorner1((EffectScratchVector *)lineEnd, (int)&cue, &theClipFlags);
    packetRef->colour1 = oneColour;
    packetRef->colour0 = oneColour;
    packetRef->tag = packetRef->tag & 0xffffff | 0x4000000;
    *(u8 *)((char *)packetRef + 7) = 82;
    DrawPsxPrimitive((PsxPacket *)packetRef);
    curTask->valueD = curTask->stepD;
    curTask->stepD = distance;
    if (distance < 60 || (curTask->valueD < curTask->stepD || curTask->stepX < 0)) {
        curTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curTask->x += curTask->stepZ * directionX >> 12;
        curTask->y += curTask->stepZ * directionY >> 12;
        curTask->z += curTask->stepZ * wayZ >> 12;
        curTask->stepX -= curTask->stepY;
        curTask->stepY += curTask->stepY >> 3;
        curTask->valueB++;
        curTask->frame++;
    }
}

/* WHAT IT DOES: Gives the first target of a target mask.
 * HOW: Looks at the ten bits in order. With no bit set the result is whatever was in memory.
 * Entry: the targets, one bit each.
 * Exit: the number of the lowest bit that is set. */
/* @implements 0x004EA889 ff7 FirstOfTargets */
int FirstOfTargets(int targets)
{
    int found;
    int count;
    int theActor;

    theActor = 0;
    for (count = 0; theActor < 10; theActor++) {
        if (targets & 1 << theActor) {
            count++;
            if (count == 1) {
                found = theActor;
            }
        }
    }
    return found;
}
