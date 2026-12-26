#include "game.h"

/* WHAT IT DOES: Works out how far each torpedo is from its target and where it has to point to
 *      reach it.
 * HOW: For all 32 records, takes the vector to the target, makes a unit vector of it and keeps
 *      its length as the distance. The cross product with the up vector, or with another axis
 *      where the two are parallel, gives the wanted yaw, the vector itself the wanted pitch;
 *      the wanted roll is zero.
 * Entry: nothing.
 * Exit: nothing; the records of the torpedoes are changed. */
/* @implements 0x007921E0 ff7 AimTorpedoes */
void AimTorpedoes(void)
{
    int leadBitsUsed;
    int curHalfShift;
    DrawingList *squareZ;
    int flatLength;
    Torpedo *myTorpedo;
    int axisX;
    int curAxisY;
    int ownAxisZ;
    int notUsed;
    DrawingList *directionX;
    DrawingList *directionY;
    DrawingList *myDirectionZ;
    int thisUnused;
    EffectScratchWork *work;
    DrawingList *productX;
    int productYWord;
    DrawingList *myProductZ;
    int unused;

    work = (EffectScratchWork *)GetScratchpad(0);
    myTorpedo = (Torpedo *)&torpedoes[0].x;
    do {
        work->x = myTorpedo->targetX - myTorpedo->x >> 12;
        work->y = myTorpedo->targetY - myTorpedo->y >> 12;
        work->z = myTorpedo->targetZ - myTorpedo->z >> 12;
        myTorpedo->targetDistance = MakeTorpedoUnitVector(work);
        directionX = (DrawingList *)work->x;
        directionY = (DrawingList *)work->y;
        myDirectionZ = (DrawingList *)work->z;
        axisX = subDownAxisX;
        curAxisY = subDownAxisY;
        ownAxisZ = subDownAxisZ;
        PsxOuterProduct12((ScaleWork *)&directionX, (ScaleWork *)&axisX, (EffectScratchWork *)&productX);
        work->secondX = (int)productX;
        work->secondY = productYWord;
        work->secondZ = (int)myProductZ;
        if (!MakeTorpedoUnitVector((EffectScratchWork *)((int)work + 16))) {
            axisX = subBackAxis;
            curAxisY = subBackAxisY;
            ownAxisZ = subBackAxisZ;
            PsxOuterProduct12((ScaleWork *)&directionX, (ScaleWork *)&axisX, (EffectScratchWork *)&productX);
            work->secondX = (int)productX;
            work->secondY = productYWord;
            work->secondZ = (int)myProductZ;
            if (!MakeTorpedoUnitVector((EffectScratchWork *)((int)work + 16))) {
                axisX = subLeftAxis;
                curAxisY = subLeftAxisY;
                ownAxisZ = subLeftAxisZ;
                PsxOuterProduct12((ScaleWork *)&directionX, (ScaleWork *)&axisX, (EffectScratchWork *)&productX);
                work->secondX = (int)productX;
                work->secondY = productYWord;
                work->secondZ = (int)myProductZ;
                MakeTorpedoUnitVector((EffectScratchWork *)((int)work + 16));
            }
        }
        axisX = work->x;
        curAxisY = 0;
        ownAxisZ = work->z;
        productX = (DrawingList *)(axisX * axisX);
        productYWord = 0;
        myProductZ = (DrawingList *)(ownAxisZ * ownAxisZ);
        flatLength = (int)productX;
        squareZ = myProductZ;
        flatLength += (int)squareZ;
        leadBitsUsed = CountLeadingSignBits(flatLength);
        leadBitsUsed = (leadBitsUsed >> 1) * 2;
        curHalfShift = (31 - leadBitsUsed) / 2;
        if (leadBitsUsed == 32) {
            flatLength = 0;
        }
        if (leadBitsUsed < 24) {
            flatLength >>= 24 - leadBitsUsed;
        } else {
            flatLength <<= leadBitsUsed - 24;
        }
        flatLength = seaRootTable[flatLength] << curHalfShift >> 12;
        myTorpedo->wantedPitch = -GetTorpedoAngle((DrawingList *)work->y, (DrawingList *)flatLength);
        myTorpedo->wantedYaw = -GetTorpedoAngle((DrawingList *)work->secondZ, (DrawingList *)work->secondX);
        myTorpedo->wantedRoll = 0;
    } while ((u32)(*(int *)&myTorpedo += 200) < (u32)torpedoesEnd);
}

/* WHAT IT DOES: Gives the angle of a direction, for the torpedoes.
 * HOW: Divides the smaller part by the larger one, so that the table of arc tangents covers an
 *      eighth of the circle, and puts the angle back into its quarter by the signs of the two
 *      parts. A full turn is 4096. No direction at all gives 0.
 * Entry: the part across and the part along.
 * Exit: the angle, from -2048 to 2048. */
/* @implements 0x00792493 ff7 GetTorpedoAngle */
int GetTorpedoAngle(DrawingList *across, DrawingList *along)
{
    int theSwapped;
    DrawingList *smaller;
    DrawingList *larger;
    int angle;

    angle = 0;
    if ((int)across < 0) {
        smaller = (DrawingList *)-(int)across;
    } else {
        smaller = across;
    }
    if ((int)along < 0) {
        larger = (DrawingList *)-(int)along;
    } else {
        larger = along;
    }
    if (!larger) {
        if (!smaller) {
            return 0;
        }
        angle = 0x400;
        goto foldAngle;
    }
    theSwapped = 0;
    if ((int)smaller >= (int)larger) {
        theSwapped = (int)larger;
        larger = smaller;
        smaller = (DrawingList *)theSwapped;
        theSwapped = 1;
    }
    angle = PsxArcTan((int)smaller, (int)larger);
    if (theSwapped == 1) {
        angle = 0x400 - angle;
    }
foldAngle:
    if ((int)along < 0) {
        angle = 0x800 - angle;
    }
    if ((int)across < 0) {
        angle = -angle;
    }
    return angle;
}

/* WHAT IT DOES: Makes a vector of whole numbers one long, 4096 standing for one, and gives the
 *      length it had.
 * HOW: The sum of the squares is moved up or down by an even number of bits until it fits eight
 *      bits, which choose an entry in a table of roots and one in a table of one divided by the
 *      root. The three parts are multiplied by the second and moved back.
 * Entry: the vector.
 * Exit: the length; the vector is changed. */
/* @implements 0x0079255B ff7 MakeTorpedoUnitVector */
int MakeTorpedoUnitVector(EffectScratchWork *vector)
{
    int thisRootShift;
    int curVectorZ;
    int theVectorY;
    int ownScale;
    int theVectorX;
    int leadBits;
    int lengthValue;
    int theProductX;
    int productY;
    int productZ;
    int unused;

    theVectorX = vector->x;
    theVectorY = vector->y;
    curVectorZ = vector->z;
    theProductX = theVectorX * theVectorX;
    productY = theVectorY * theVectorY;
    productZ = curVectorZ * curVectorZ;
    lengthValue = theProductX + productY + productZ;
    leadBits = CountLeadingSignBits(lengthValue);
    leadBits = (leadBits >> 1) * 2;
    thisRootShift = (31 - leadBits) / 2;
    if (leadBits == 32) {
        lengthValue = 0;
    }
    if (leadBits < 24) {
        lengthValue >>= 24 - leadBits;
    } else {
        lengthValue <<= leadBits - 24;
    }
    ownScale = seaInverseRootTable[lengthValue];
    lengthValue = seaRootTable[lengthValue];
    theProductX = theVectorX * ownScale;
    productY = theVectorY * ownScale;
    productZ = curVectorZ * ownScale;
    lengthValue = lengthValue << thisRootShift >> 12;
    theVectorX = theProductX;
    theVectorY = productY;
    curVectorZ = productZ;
    vector->x = theVectorX >> thisRootShift;
    vector->y = theVectorY >> thisRootShift;
    vector->z = curVectorZ >> thisRootShift;
    return lengthValue;
}

/* WHAT IT DOES: Turns one torpedo towards its target, spins it and brings it nearer to its top
 *      speed.
 * HOW: Tilt and turn each go on by a sixteenth of the gap to the wanted angle, or by an eighth,
 *      a quarter, a half or all of it where the smaller part comes to nothing. The roll grows
 *      by 256 a frame. The vectors are made anew, and the product of the vector ahead with the
 *      wanted one tells how nearly the target lies ahead. The cell the torpedo is in is kept
 *      for the tests that follow. The speed gains a quarter of what is missing.
 * Entry: the torpedo.
 * Exit: nothing; the torpedo is changed. */
/* @implements 0x0079268F ff7 SteerTorpedo */
void SteerTorpedo(Torpedo *torpedo)
{
    int theSpeedGap;
    int speedUsed;
    int columnUsed;
    int cell;
    int rowHeld;
    int myShare;
    s16 mySineYaw;
    s16 sinePitch;
    s16 thisCosineYaw;
    s16 pitchCosine;
    int thisAngle;
    int turnNow;
    int wanted;
    int gap;
    s16 oneWantedAhead[2];
    s16 wantedAheadZ;
    s16 ahead[2];
    s16 aheadZ;
    int unused[6];

    turnNow = 0;
    wanted = torpedo->wantedPitch + 0x1000 & 0xfff;
    thisAngle = torpedo->pitch + 0x1000 & 0xfff;
    gap = wanted - thisAngle;
    if (gap > 0x800) {
        gap -= 0x1000;
    }
    if (gap < -0x800) {
        gap += 0x1000;
    }
    if (gap > 0) {
        turnNow = gap / 16;
        if (!turnNow) {
            turnNow = gap / 8;
        }
        if (!turnNow) {
            turnNow = gap / 4;
        }
        if (!turnNow) {
            turnNow = gap / 2;
        }
        if (!turnNow) {
            turnNow = gap;
        }
    } else if (gap < 0) {
        turnNow = gap / 16;
        if (!turnNow) {
            turnNow = gap / 8;
        }
        if (!turnNow) {
            turnNow = gap / 4;
        }
        if (!turnNow) {
            turnNow = gap / 2;
        }
        if (!turnNow) {
            turnNow = gap;
        }
    }
    thisAngle += turnNow;
    if (thisAngle > 0x800) {
        thisAngle -= 0x1000;
    }
    if (thisAngle < -0x800) {
        thisAngle += 0x1000;
    }
    torpedo->pitch = thisAngle;
    wanted = torpedo->wantedYaw + 0x1000 & 0xfff;
    thisAngle = torpedo->yaw + 0x1000 & 0xfff;
    gap = wanted - thisAngle;
    if (gap > 0x800) {
        gap -= 0x1000;
    } else if (gap < -0x800) {
        gap += 0x1000;
    }
    if (gap > 0) {
        turnNow = gap / 16;
        if (!turnNow) {
            turnNow = gap / 8;
        }
        if (!turnNow) {
            turnNow = gap / 4;
        }
        if (!turnNow) {
            turnNow = gap / 2;
        }
        if (!turnNow) {
            turnNow = gap;
        }
    } else if (gap < 0) {
        turnNow = gap / 16;
        if (!turnNow) {
            turnNow = gap / 8;
        }
        if (!turnNow) {
            turnNow = gap / 4;
        }
        if (!turnNow) {
            turnNow = gap / 2;
        }
        if (!turnNow) {
            turnNow = gap;
        }
    }
    thisAngle += turnNow;
    if (thisAngle > 0x800) {
        thisAngle -= 0x1000;
    }
    if (thisAngle < -0x800) {
        thisAngle += 0x1000;
    }
    torpedo->yaw = thisAngle;
    torpedo->roll = torpedo->roll + 256 & 0xfff;
    GetTorpedoAxes((PsxShortVector *)((int)torpedo + 32), (TorpedoAxes *)((int)torpedo + 40));
    sinePitch = PsxSin(torpedo->wantedPitch);
    pitchCosine = PsxCos(torpedo->wantedPitch);
    mySineYaw = PsxSin(torpedo->wantedYaw);
    thisCosineYaw = PsxCos(torpedo->wantedYaw);
    torpedo->wantedAheadX = pitchCosine * mySineYaw >> 12;
    torpedo->wantedAheadY = -sinePitch;
    torpedo->wantedAheadZ = pitchCosine * thisCosineYaw >> 12;
    ahead[0] = torpedo->aheadX;
    ahead[1] = torpedo->aheadY;
    aheadZ = torpedo->aheadZ;
    oneWantedAhead[0] = torpedo->wantedAheadX;
    oneWantedAhead[1] = torpedo->wantedAheadY;
    wantedAheadZ = torpedo->wantedAheadZ;
    myShare = ahead[0] * oneWantedAhead[0] + ahead[1] * oneWantedAhead[1] + aheadZ * wantedAheadZ >> 12;
    torpedo->targetAheadShare = myShare;
    columnUsed = ((torpedo->x >> 12) + 0x800) / 64;
    rowHeld = (0x800 - (torpedo->z >> 12)) / 64;
    cell = columnUsed + rowHeld * 64;
    torpedo->cell = cell;
    speedUsed = torpedo->speed;
    theSpeedGap = torpedo->topSpeed - speedUsed;
    if (theSpeedGap > 4) {
        speedUsed += theSpeedGap / 4;
    } else if (theSpeedGap > 0) {
        speedUsed++;
    } else if (theSpeedGap < 0) {
        speedUsed--;
    }
    torpedo->speed = speedUsed;
}

/* WHAT IT DOES: Works out the three vectors of a torpedo: to its side, downwards and ahead.
 * HOW: Rolls the three axes, sends them through the matrix for the tilt and then through the
 *      one for the turn. One matrix serves for both.
 * Entry: the angles; the place for the three vectors, whose parts are numbers of 1/4096.
 * Exit: nothing. */
/* @implements 0x00792B20 ff7 GetTorpedoAxes */
void GetTorpedoAxes(PsxShortVector *angles, TorpedoAxes *axes)
{
    s16 myCosineY;
    int sineY;
    s16 curCosineZ;
    int curSineZ;
    s16 cosineXHere;
    int sineX;
    int thisSideX;
    int oneRightY;
    int rightZ;
    int curUnused;
    int aheadX;
    int theAheadY;
    int aheadZ;
    int notUsed;
    s16 matrixStart[2];
    s16 ownMatrixSecond[2];
    s16 ownMatrixMiddle[2];
    s16 ownMatrixFourth[2];
    s16 matrixEnd;
    int curSpare[3];
    int downXUsed;
    int myLowerY;
    int downZ;
    int thisUnused;
    int myTurnedX;
    int resultY;
    int turned_z_var;
    int unused;

    *(int *)&cosineXHere = PsxCos(angles->x + 0x1000 & 0xfff);
    sineX = PsxSin(angles->x + 0x1000 & 0xfff);
    matrixStart[0] = 0x1000;
    matrixStart[1] = 0;
    ownMatrixSecond[0] = 0;
    ownMatrixSecond[1] = 0;
    ownMatrixMiddle[0] = cosineXHere;
    ownMatrixMiddle[1] = -sineX;
    ownMatrixFourth[0] = 0;
    ownMatrixFourth[1] = sineX;
    matrixEnd = cosineXHere;
    *(int *)&curCosineZ = PsxCos(angles->z + 0x1000 & 0xfff);
    curSineZ = PsxSin(angles->z + 0x1000 & 0xfff);
    thisSideX = curCosineZ;
    oneRightY = *(s16 *)&curSineZ;
    rightZ = 0;
    downXUsed = (s16)-curSineZ;
    myLowerY = curCosineZ;
    downZ = 0;
    aheadX = 0;
    theAheadY = 0;
    aheadZ = 0x1000;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&thisSideX, (EffectScratchWork *)&myTurnedX);
    thisSideX = myTurnedX;
    oneRightY = resultY;
    rightZ = turned_z_var;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&downXUsed, (EffectScratchWork *)&myTurnedX);
    downXUsed = myTurnedX;
    myLowerY = resultY;
    downZ = turned_z_var;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&aheadX, (EffectScratchWork *)&myTurnedX);
    aheadX = myTurnedX;
    theAheadY = resultY;
    aheadZ = turned_z_var;
    *(int *)&myCosineY = PsxCos(angles->y + 0x1000 & 0xfff);
    sineY = PsxSin(angles->y + 0x1000 & 0xfff);
    matrixStart[0] = myCosineY;
    matrixStart[1] = 0;
    ownMatrixSecond[0] = sineY;
    ownMatrixSecond[1] = 0;
    ownMatrixMiddle[0] = 0x1000;
    ownMatrixMiddle[1] = 0;
    ownMatrixFourth[0] = -sineY;
    ownMatrixFourth[1] = 0;
    matrixEnd = myCosineY;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&thisSideX, (EffectScratchWork *)&myTurnedX);
    axes->sideX = myTurnedX;
    axes->sideY = resultY;
    axes->sideZ = turned_z_var;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&downXUsed, (EffectScratchWork *)&myTurnedX);
    axes->downX = myTurnedX;
    axes->downY = resultY;
    axes->downZ = turned_z_var;
    PsxApplyMatrixLV((PsxMatrix *)matrixStart, (EffectScratchWork *)&aheadX, (EffectScratchWork *)&myTurnedX);
    axes->aheadX = myTurnedX;
    axes->aheadY = resultY;
    axes->aheadZ = turned_z_var;
}

/* WHAT IT DOES: Works out how far a torpedo is from the player and on which side, for its noise
 *      and the warnings.
 * HOW: Keeps the vector from the player to the torpedo and its length, makes it one long and
 *      multiplies it with the player's vector ahead; the opposite vector is multiplied with the
 *      vector to the side. A bug: the third part of the unit vector is made from the second
 *      one, so depth takes the place of the distance along z in both products.
 * Entry: the torpedo.
 * Exit: nothing; the torpedo is changed. */
/* @implements 0x00792DAD ff7 MeasureTorpedoToPlayer */
void MeasureTorpedoToPlayer(Torpedo *torpedo)
{
    int shareUsed;
    int directionZ;
    int oneUnitY;
    int unitXHeld;
    int theBits;
    int curHalfShift;
    int squareZ;
    int squareY;
    int offsetZ;
    int oneOffsetY;
    int curOffsetX;
    s16 ahead[2];
    s16 aheadZ;
    int curVectorX;
    int oneVectorY;
    int partZKept;
    int unusedWord;
    s16 ownDirectionStart[2];
    s16 directionMiddleKept[2];
    s16 theUnitEnd[2];
    int notUsed[5];
    int length_cur;
    int myScale;
    s16 side[2];
    s16 sideZ;
    int sumX;
    int productY;
    int productZ;
    int unused;

    curOffsetX = torpedo->x - playerSubX >> 12;
    oneOffsetY = torpedo->y - playerSubY >> 12;
    offsetZ = torpedo->z - playerSubZ >> 12;
    curVectorX = curOffsetX;
    oneVectorY = oneOffsetY;
    partZKept = offsetZ;
    sumX = curVectorX * curVectorX;
    productY = oneVectorY * oneVectorY;
    productZ = partZKept * partZKept;
    torpedo->playerOffsetX = curOffsetX;
    torpedo->playerOffsetY = oneOffsetY;
    torpedo->playerOffsetZ = offsetZ;
    length_cur = sumX;
    squareY = productY;
    squareZ = productZ;
    length_cur += squareY;
    length_cur += squareZ;
    curVectorX = curOffsetX;
    oneVectorY = oneOffsetY;
    partZKept = offsetZ;
    theBits = CountLeadingSignBits(length_cur);
    theBits = (theBits >> 1) * 2;
    curHalfShift = (31 - theBits) / 2;
    if (theBits == 32) {
        length_cur = 0;
    }
    if (theBits < 24) {
        length_cur >>= 24 - theBits;
    } else {
        length_cur <<= theBits - 24;
    }
    myScale = seaInverseRootTable[length_cur];
    length_cur = seaRootTable[length_cur];
    sumX = curVectorX * myScale;
    productY = oneVectorY * myScale;
    productZ = oneVectorY * myScale;
    length_cur = length_cur << curHalfShift >> 12;
    torpedo->playerDistance = length_cur;
    unitXHeld = sumX;
    oneUnitY = productY;
    directionZ = productZ;
    unitXHeld >>= curHalfShift;
    oneUnitY >>= curHalfShift;
    directionZ >>= curHalfShift;
    ownDirectionStart[0] = unitXHeld;
    ownDirectionStart[1] = oneUnitY;
    directionMiddleKept[0] = directionZ;
    directionMiddleKept[1] = -unitXHeld;
    theUnitEnd[0] = -oneUnitY;
    theUnitEnd[1] = -directionZ;
    ahead[0] = playerSubAheadX;
    ahead[1] = playerSubAheadY;
    aheadZ = playerSubAheadZ;
    sumX = ownDirectionStart[0] * ahead[0] + ownDirectionStart[1] * ahead[1] + directionMiddleKept[0] * aheadZ >> 12;
    side[0] = playerSubSideX;
    side[1] = playerSubSideY;
    sideZ = playerSubSideZ;
    shareUsed = sumX;
    productY = directionMiddleKept[1] * side[0] + theUnitEnd[0] * side[1] + theUnitEnd[1] * sideZ >> 12;
    torpedo->playerAheadShare = shareUsed;
    shareUsed = productY;
    torpedo->playerSideShare = shareUsed;
}

/* WHAT IT DOES: Puts the present place of a torpedo at the front of its trail.
 * HOW: The trail has five points behind five pointers. The oldest point takes the new place,
 *      its pointer goes to the front and the others move back by one, so no point has to be
 *      copied.
 * Entry: the torpedo.
 * Exit: nothing; the trail is changed. */
/* @implements 0x0079304D ff7 AddTorpedoTrailPoint */
void AddTorpedoTrailPoint(Torpedo *torpedo)
{
    int placeY;
    int placeX;
    PsxShortVector *oneOldest;

    oneOldest = torpedo->trailFifth;
    placeX = torpedo->x;
    placeY = torpedo->y;
    oneOldest->x = placeX >> 12;
    placeX = torpedo->z;
    oneOldest->y = placeY >> 12;
    oneOldest->z = placeX >> 12;
    torpedo->trailFifth = torpedo->trailFourth;
    torpedo->trailFourth = torpedo->trailThird;
    torpedo->trailThird = torpedo->trailSecond;
    torpedo->trailSecond = torpedo->trailFirst;
    torpedo->trailFirst = oneOldest;
}

/* WHAT IT DOES: Moves the 32 torpedoes on by one frame and settles what they hit.
 * HOW: State 1 is a free record, 2 a torpedo after its target, 4 one that runs straight on; 8,
 *      16 and 32 are the ways it ends, on the ground or on a mine, by itself or on the target.
 *      The first two of the running states are moved and leave a trail; only the first is
 *      steered. A mine that is hit blows up. A hit takes 512 from the target's hull, and one on
 *      the player shakes the picture. A torpedo that has its target too far to the side loses
 *      it and has 32 frames left at most. An ending one is freed when its time is over. The
 *      camera's matrix is set again last.
 * Entry: nothing.
 * Exit: nothing; the torpedoes, the mines and the hulls are changed. */
/* @implements 0x007930F7 ff7 UpdateTorpedoes */
void UpdateTorpedoes(void)
{
    int curGroundGap;
    int theMineGap;
    int nextZ;
    int nextY;
    int nextX;
    Torpedo *torpedo;

    AimTorpedoes();
    torpedo = (Torpedo *)&torpedoes[0].x;
    do {
        if (torpedo->state & 2) {
            SteerTorpedo(torpedo);
        }
        nextX = torpedo->x;
        nextY = torpedo->y;
        nextZ = torpedo->z;
        if (torpedo->state & 6) {
            nextX += torpedo->aheadX * torpedo->speed >> 12;
            nextY += torpedo->aheadY * torpedo->speed >> 12;
            nextZ += torpedo->aheadZ * torpedo->speed >> 12;
        }
        if (nextX < -0x800000 || (nextX > 0x800000 || (nextZ < -0x800000 || (nextZ > 0x800000 || (nextY < 0 || nextY > 0x400000))))) {
            torpedo->state = 1;
            torpedo->timeLeft = 0;
            torpedo->target = 0;
        } else {
            torpedo->x = nextX;
            torpedo->y = nextY;
            torpedo->z = nextZ;
        }
        if (torpedo->state & 6) {
            torpedo->trailTimer--;
            if (torpedo->trailTimer <= 0) {
                AddTorpedoTrailPoint(torpedo);
                torpedo->trailTimer = torpedoTrailTime;
            }
        }
        if (torpedo->state & 6) {
            MeasureTorpedoToPlayer(torpedo);
        }
        if (torpedo->state & 6) {
            if (seaCells[torpedo->cell].flags & 0x2000 && !(seaCells[torpedo->cell].flags & 0x8000)) {
                theMineGap = (torpedo->y >> 12) - seaCells[torpedo->cell].mineDepth;
                if (theMineGap > -64 && theMineGap < 0) {
                    torpedo->state = 8;
                    torpedo->timeLeft = 12;
                    torpedo->target = 0;
                    seaCells[torpedo->cell].flags |= 0x8080;
                    RunSoundCommand(43, 64, 553, 0, 0, 0, 0, 0, 0);
                }
            }
            curGroundGap = seaCells[torpedo->cell].groundDepth - (torpedo->y >> 12);
            if (curGroundGap < 0) {
                torpedo->state = 8;
                torpedo->timeLeft = 12;
                torpedo->target = 0;
            }
        }
        switch ((u32)torpedo->state) {
        case 2:
            if (torpedo->timeLeft > 0) {
                if (torpedo->targetDistance < torpedo->hitDistance) {
                    if (torpedo->target) {
                        RunSoundCommand(43, 64, 554, 0, 0, 0, 0, 0, 0);
                        if ((int)torpedo->target == (int)&playerSubX) {
                            subShake += subShakeStep;
                        }
                        torpedo->target->hull -= 512;
                        torpedo->target = 0;
                    }
                    torpedo->state = 32;
                    torpedo->timeLeft = 12;
                } else if (torpedo->targetAheadShare < 0x800 || (torpedo->target && torpedo->target->hull <= 0)) {
                    torpedo->state = 4;
                    torpedo->target = 0;
                    if (torpedo->timeLeft >= 32) {
                        torpedo->timeLeft = 32;
                    }
                    if ((u32)torpedo < (int)enemyTorpedoes) {
                        torpedoesMissed++;
                    }
                } else {
                    torpedo->targetX = torpedo->target->x;
                    torpedo->targetY = torpedo->target->y;
                    torpedo->targetZ = torpedo->target->z;
                }
                torpedo->timeLeft--;
            } else {
                torpedo->state = 16;
                torpedo->target = 0;
                torpedo->timeLeft = 12;
                if ((u32)torpedo < (int)enemyTorpedoes) {
                    torpedoesMissed++;
                }
            }
            break;
        case 4:
            if (torpedo->timeLeft > 0) {
                if (torpedo->targetDistance < torpedo->hitDistance) {
                    torpedo->state = 16;
                    torpedo->timeLeft = 12;
                }
                torpedo->timeLeft--;
            } else {
                torpedo->state = 16;
                torpedo->timeLeft = 12;
            }
            break;
        case 8:
        case 16:
        case 32:
            torpedo->timeLeft--;
            if (torpedo->timeLeft <= 0) {
                torpedo->state = 1;
                torpedo->timeLeft = 0;
                torpedo->target = 0;
            }
        }
    } while ((u32)(*(int *)&torpedo += 200) < (u32)torpedoesEnd);
    PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
}

/* WHAT IT DOES: Draws the torpedoes of the submarine game as flat bands of light with their
 *      trails.
 * HOW: Every record in use gives a band of five pieces, from its place through the five points
 *      of the trail. Each of the six places is made two corners wide by the torpedo's vector to
 *      the side; as the torpedo spins, the band twists. The first two of the six shades depend
 *      on the state: grey after a target, yellow when it runs on, blue when its time is over,
 *      red on a hit, green on the ground or a mine. A piece is added only when its four corners
 *      lie in front of the camera. Two bugs: both loops that copy the colours take one entry
 *      too many, and the marks for corners in front of the camera are never cleared, so a
 *      corner behind it can count as seen when an earlier one was.
 * Entry: nothing.
 * Exit: nothing; the list for the torpedoes is filled. */
/* @implements 0x0079365D ff7 DrawTorpedoes */
void DrawTorpedoes(void)
{
    ScreenVertex *theBandFiveBackLeft;
    ScreenVertex *thisBandFiveBackRight;
    ScreenVertex *pieceFiveFrontLeft;
    ScreenVertex *pieceFiveFrontRightHere;
    ScreenVertex *pieceFourBackLeft;
    ScreenVertex *theBandFourBackRight;
    ScreenVertex *pieceFourFrontLeft;
    ScreenVertex *ownBandFourFrontRight;
    ScreenVertex *pieceThreeBackLeft;
    ScreenVertex *myPieceThreeBackRight;
    ScreenVertex *pieceThreeFrontLeft;
    ScreenVertex *bandThreeFrontRightNow;
    ScreenVertex *ownBandTwoBackLeft;
    ScreenVertex *myBandTwoBackRight;
    ScreenVertex *pieceTwoFrontLeft;
    ScreenVertex *thisBandTwoFrontRight;
    ScreenVertex *pieceOneBackLeft;
    ScreenVertex *bandOneBackRight;
    ScreenVertex *bandOneFrontLeft;
    ScreenVertex *bandOneFrontRightKept;
    s16 thisLaterSideY;
    s16 lateWideX;
    int curLateZ;
    int laterYUsed;
    int laterX;
    PsxShortVector *laterPointHere;
    s16 ownLaterSideZ;
    s16 sideY;
    s16 wideX;
    int placeZ;
    int curMiddleY;
    int myMiddleX;
    PsxShortVector *early_point;
    s16 sideZNow;
    int torpedoStateUsed;
    int *shadeFromHere;
    int *shadeTo;
    int *colourFrom;
    int *myColourTo;
    float headRightXKept;
    float headRightYWord;
    float headRightZNow;
    float ownNoseLeftX;
    float headLeftYUsed;
    float theHeadLeftZ;
    float trailOneRightXUsed;
    float trailOneRightYVal;
    float trailOneRightZ;
    float theTrailOneLeftX;
    float trailOneLeftY;
    float thisTrailOneLeftZ;
    float curSecondRightX;
    float secondRightYNow;
    float trailTwoRightZ;
    float theSecondLeftX;
    float trailTwoLeftYWord;
    float ownSecondLeftZ;
    float theTrailThreeRightX;
    float thirdRightYHeld;
    float thirdRightZCur;
    float thirdLeftX;
    float myThirdLeftY;
    float trailThreeLeftZ;
    float fourthRightX;
    float fourthRightYKept;
    float trailFourRightZ;
    float trailFourLeftXUsed;
    float trailFourLeftY;
    float curTrailFourLeftZ;
    float curFifthRightX;
    float trailFiveRightY;
    float trailFiveRightZ;
    float curFifthLeftX;
    float trailFiveLeftYValue;
    float theTrailFiveLeftZ;
    int screenMatrixSpace[16];
    float thisInverseW;
    TorpedoShades *shadesHere;
    TorpedoDrawWork *work;
    int viewMatrixRoom[18];
    int curFirstRightSeen;
    int firstLeftSeenHere;
    int mySecondRightSeen;
    int secondLeftSeenValue;
    int oneThirdRightSeen;
    int leftThreeSeen;
    int fourthRightSeenUsed;
    int fourthLeftSeenWord;
    float headRightClipXUsed;
    float headRightClipY;
    float headRightClipZKept;
    float head_right_clip_w_held;
    float noseLeftSeenX;
    float curHeadLeftClipY;
    float headLeftClipZKept;
    float ownHeadLeftClipW;
    float theTrailOneRightSeenX;
    float trailOneRightSeenYHeld;
    float firstRightClipZNow;
    float ownTrailOneRightSeenW;
    float theFirstLeftClipX;
    float thisFirstLeftClipY;
    float myTrailOneLeftSeenZ;
    float first_left_clip_w_now;
    float theTrailTwoRightSeenX;
    float secondRightClipYHere;
    float trailTwoRightSeenZWord;
    float ownTrailTwoRightSeenW;
    float secondLeftClipX;
    float trailTwoLeftSeenY;
    float trailTwoLeftSeenZKept;
    float secondLeftClipW;
    float thisThirdRightClipX;
    float curThirdRightClipY;
    float thirdRightClipZ;
    float third_right_clip_w_here;
    float trailThreeLeftSeenXUsed;
    float third_left_clip_y_used;
    float theTrailThreeLeftSeenZ;
    float trailThreeLeftSeenW;
    float fourth_right_clip_x_held;
    float trailFourRightSeenY;
    float fourthRightClipZ;
    float ownFourthRightClipW;
    float ownFourthLeftClipX;
    float curFourthLeftClipY;
    float oneFourthLeftClipZ;
    float fourthLeftClipWKept;
    float ownFifthRightClipX;
    float cur_trail_five_right_seen_y;
    float curTrailFiveRightSeenZ;
    float myFifthRightClipW;
    float theTrailFiveLeftSeenX;
    float fifthLeftClipYHere;
    float theFifthLeftClipZ;
    float fifthLeftClipWWord;
    u32 indexKept;

    work = (TorpedoDrawWork *)GetScratchpad(0);
    work->drawMemory = subDrawBuffer * 0x1734 + (int)torpedoDrawMemory;
    work->bandMemory = subDrawBuffer * 0x1800 + (int)torpedoBandMemory;
    work->primitiveCode = 0x3a000000;
    colourFrom = (int *)torpedoTrailColours;
    myColourTo = (int *)((int)work + 156);
    indexKept = 0;
    do {
        *myColourTo = *colourFrom;
        myColourTo++;
        colourFrom++;
    } while (indexKept++ < 20);
    shadeFromHere = (int *)torpedoTrailShades;
    shadeTo = (int *)((int)work + 236);
    indexKept = 0;
    do {
        *shadeTo = *shadeFromHere;
        shadeTo++;
        shadeFromHere++;
    } while (indexKept++ < 6);
    work->shades = (TorpedoShades *)((int)work + 236);
    PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)viewMatrixRoom);
    MakePointToScreenMatrix((int)viewMatrixRoom, (int)screenMatrixSpace);
    indexKept = 0;
    do {
        torpedoStateUsed = torpedoes[indexKept].state;
        if (torpedoStateUsed == 1) {
        } else {
            if (torpedoStateUsed == 2) {
                work->shades->headShade = work->seekColour;
                work->shades->firstShade = work->shades->headShade;
            } else if (torpedoStateUsed == 4) {
                work->shades->headShade = work->straightColour;
                work->shades->firstShade = work->shades->headShade;
            } else if (torpedoStateUsed == 32) {
                work->shades->headShade = work->hitColour;
                work->shades->firstShade = work->shades->headShade;
            } else if (torpedoStateUsed == 8) {
                work->shades->headShade = work->groundColour;
                work->shades->firstShade = work->shades->headShade;
            } else {
                work->shades->headShade = work->spentColour;
                work->shades->firstShade = work->shades->headShade;
            }
            shadesHere = work->shades;
            *(int *)&wideX = torpedoes[indexKept].sideX >> 10;
            *(int *)&sideY = torpedoes[indexKept].sideY >> 10;
            *(int *)&sideZNow = torpedoes[indexKept].sideZ >> 10;
            work->sideX = wideX;
            work->sideY = sideY;
            work->sideZ = sideZNow;
            early_point = torpedoes[indexKept].trailFirst;
            myMiddleX = torpedoes[indexKept].x;
            curMiddleY = torpedoes[indexKept].y;
            placeZ = torpedoes[indexKept].z;
            myMiddleX >>= 12;
            curMiddleY >>= 12;
            placeZ >>= 12;
            work->headRightX = myMiddleX + wideX;
            headRightXKept = (float)work->headRightX;
            work->headRightY = curMiddleY + sideY;
            headRightYWord = (float)work->headRightY;
            work->headRightZ = placeZ + sideZNow;
            headRightZNow = (float)work->headRightZ;
            work->headLeftX = myMiddleX - wideX;
            ownNoseLeftX = (float)work->headLeftX;
            work->headLeftY = curMiddleY - sideY;
            headLeftYUsed = (float)work->headLeftY;
            work->headLeftZ = placeZ - sideZNow;
            theHeadLeftZ = (float)work->headLeftZ;
            myMiddleX = early_point->x;
            curMiddleY = early_point->y;
            placeZ = early_point->z;
            work->firstRightX = myMiddleX + wideX;
            trailOneRightXUsed = (float)work->firstRightX;
            work->firstRightY = curMiddleY + sideY;
            trailOneRightYVal = (float)work->firstRightY;
            work->firstRightZ = placeZ + sideZNow;
            trailOneRightZ = (float)work->firstRightZ;
            work->firstLeftX = myMiddleX - wideX;
            theTrailOneLeftX = (float)work->firstLeftX;
            work->firstLeftY = curMiddleY - sideY;
            trailOneLeftY = (float)work->firstLeftY;
            work->firstLeftZ = placeZ - sideZNow;
            thisTrailOneLeftZ = (float)work->firstLeftZ;
            early_point = torpedoes[indexKept].trailSecond;
            myMiddleX = early_point->x;
            curMiddleY = early_point->y;
            placeZ = early_point->z;
            early_point = torpedoes[indexKept].trailThird;
            work->secondRightX = myMiddleX + wideX;
            curSecondRightX = (float)work->secondRightX;
            work->secondRightY = curMiddleY + sideY;
            secondRightYNow = (float)work->secondRightY;
            work->secondRightZ = placeZ + sideZNow;
            trailTwoRightZ = (float)work->secondRightZ;
            work->secondLeftX = myMiddleX - wideX;
            theSecondLeftX = (float)work->secondLeftX;
            work->secondLeftY = curMiddleY - sideY;
            trailTwoLeftYWord = (float)work->secondLeftY;
            work->secondLeftZ = placeZ - sideZNow;
            ownSecondLeftZ = (float)work->secondLeftZ;
            myMiddleX = early_point->x;
            curMiddleY = early_point->y;
            placeZ = early_point->z;
            work->thirdRightX = myMiddleX + wideX;
            theTrailThreeRightX = (float)work->thirdRightX;
            work->thirdRightY = curMiddleY + sideY;
            thirdRightYHeld = (float)work->thirdRightY;
            work->thirdRightZ = placeZ + sideZNow;
            thirdRightZCur = (float)work->thirdRightZ;
            work->thirdLeftX = myMiddleX - wideX;
            thirdLeftX = (float)work->thirdLeftX;
            work->thirdLeftY = curMiddleY - sideY;
            myThirdLeftY = (float)work->thirdLeftY;
            work->thirdLeftZ = placeZ - sideZNow;
            trailThreeLeftZ = (float)work->thirdLeftZ;
            laterPointHere = torpedoes[indexKept].trailFourth;
            laterX = laterPointHere->x;
            laterYUsed = laterPointHere->y;
            curLateZ = laterPointHere->z;
            *(int *)&lateWideX = work->sideX;
            *(int *)&thisLaterSideY = work->sideY;
            *(int *)&ownLaterSideZ = work->sideZ;
            laterPointHere = torpedoes[indexKept].trailFifth;
            work->fourthRightX = laterX + lateWideX;
            fourthRightX = (float)work->fourthRightX;
            work->fourthRightY = laterYUsed + thisLaterSideY;
            fourthRightYKept = (float)work->fourthRightY;
            work->fourthRightZ = curLateZ + ownLaterSideZ;
            trailFourRightZ = (float)work->fourthRightZ;
            work->fourthLeftX = laterX - lateWideX;
            trailFourLeftXUsed = (float)work->fourthLeftX;
            work->fourthLeftY = laterYUsed - thisLaterSideY;
            trailFourLeftY = (float)work->fourthLeftY;
            work->fourthLeftZ = curLateZ - ownLaterSideZ;
            curTrailFourLeftZ = (float)work->fourthLeftZ;
            laterX = laterPointHere->x;
            laterYUsed = laterPointHere->y;
            curLateZ = laterPointHere->z;
            work->fifthRightX = laterX + lateWideX;
            curFifthRightX = (float)work->fifthRightX;
            work->fifthRightY = laterYUsed + thisLaterSideY;
            trailFiveRightY = (float)work->fifthRightY;
            work->fifthRightZ = curLateZ + ownLaterSideZ;
            trailFiveRightZ = (float)work->fifthRightZ;
            work->fifthLeftX = laterX - lateWideX;
            curFifthLeftX = (float)work->fifthLeftX;
            work->fifthLeftY = laterYUsed - thisLaterSideY;
            trailFiveLeftYValue = (float)work->fifthLeftY;
            work->fifthLeftZ = curLateZ - ownLaterSideZ;
            theTrailFiveLeftZ = (float)work->fifthLeftZ;
            TransformPointToClip((int)screenMatrixSpace, (int)&headRightXKept, (int)&headRightClipXUsed);
            if (head_right_clip_w_held > 0.0) {
                TransformPointToClip((int)screenMatrixSpace, (int)&ownNoseLeftX, (int)&noseLeftSeenX);
                if (ownHeadLeftClipW > 0.0) {
                    TransformPointToClip((int)screenMatrixSpace, (int)&trailOneRightXUsed, (int)&theTrailOneRightSeenX);
                    if (ownTrailOneRightSeenW > 0.0) {
                        curFirstRightSeen = 1;
                        TransformPointToClip((int)screenMatrixSpace, (int)&theTrailOneLeftX, (int)&theFirstLeftClipX);
                        if (first_left_clip_w_now > 0.0) {
                            firstLeftSeenHere = 1;
                            thisInverseW = 1.0f / head_right_clip_w_held;
                            headRightClipXUsed *= thisInverseW;
                            headRightClipY *= thisInverseW;
                            headRightClipZKept *= thisInverseW;
                            thisInverseW = 1.0f / ownHeadLeftClipW;
                            noseLeftSeenX *= thisInverseW;
                            curHeadLeftClipY *= thisInverseW;
                            headLeftClipZKept *= thisInverseW;
                            thisInverseW = 1.0f / ownTrailOneRightSeenW;
                            theTrailOneRightSeenX *= thisInverseW;
                            trailOneRightSeenYHeld *= thisInverseW;
                            firstRightClipZNow *= thisInverseW;
                            thisInverseW = 1.0f / first_left_clip_w_now;
                            theFirstLeftClipX *= thisInverseW;
                            thisFirstLeftClipY *= thisInverseW;
                            myTrailOneLeftSeenZ *= thisInverseW;
                            if (ReserveSpritePrimitives(1, torpedoList)) {
                                bandOneFrontRightKept = torpedoList->currentVertices;
                                *(int *)&bandOneFrontRightKept->x = *(int *)&headRightClipXUsed;
                                *(int *)&bandOneFrontRightKept->y = *(int *)&headRightClipY;
                                bandOneFrontRightKept->z = *(int *)&headRightClipZKept;
                                bandOneFrontRightKept->rhw = *(int *)&head_right_clip_w_held;
                                bandOneFrontRightKept->colour = shadesHere->headShade;
                                bandOneFrontLeft = torpedoList->currentVertices + 1;
                                *(int *)&bandOneFrontLeft->x = *(int *)&noseLeftSeenX;
                                *(int *)&bandOneFrontLeft->y = *(int *)&curHeadLeftClipY;
                                bandOneFrontLeft->z = *(int *)&headLeftClipZKept;
                                bandOneFrontLeft->rhw = *(int *)&ownHeadLeftClipW;
                                bandOneFrontLeft->colour = shadesHere->headShade;
                                bandOneBackRight = torpedoList->currentVertices + 2;
                                *(int *)&bandOneBackRight->x = *(int *)&theTrailOneRightSeenX;
                                *(int *)&bandOneBackRight->y = *(int *)&trailOneRightSeenYHeld;
                                bandOneBackRight->z = *(int *)&firstRightClipZNow;
                                bandOneBackRight->rhw = *(int *)&ownTrailOneRightSeenW;
                                bandOneBackRight->colour = shadesHere->firstShade;
                                pieceOneBackLeft = torpedoList->currentVertices + 3;
                                *(int *)&pieceOneBackLeft->x = *(int *)&theFirstLeftClipX;
                                *(int *)&pieceOneBackLeft->y = *(int *)&thisFirstLeftClipY;
                                pieceOneBackLeft->z = *(int *)&myTrailOneLeftSeenZ;
                                pieceOneBackLeft->rhw = *(int *)&first_left_clip_w_now;
                                pieceOneBackLeft->colour = shadesHere->firstShade;
                            }
                        }
                    }
                }
            }
            TransformPointToClip((int)screenMatrixSpace, (int)&curSecondRightX, (int)&theTrailTwoRightSeenX);
            if (ownTrailTwoRightSeenW > 0.0) {
                mySecondRightSeen = 1;
                TransformPointToClip((int)screenMatrixSpace, (int)&theSecondLeftX, (int)&secondLeftClipX);
                if (secondLeftClipW > 0.0) {
                    secondLeftSeenValue = 1;
                    if (curFirstRightSeen && firstLeftSeenHere) {
                        thisInverseW = 1.0f / ownTrailTwoRightSeenW;
                        theTrailTwoRightSeenX *= thisInverseW;
                        secondRightClipYHere *= thisInverseW;
                        trailTwoRightSeenZWord *= thisInverseW;
                        thisInverseW = 1.0f / secondLeftClipW;
                        secondLeftClipX *= thisInverseW;
                        trailTwoLeftSeenY *= thisInverseW;
                        trailTwoLeftSeenZKept *= thisInverseW;
                        if (ReserveSpritePrimitives(1, torpedoList)) {
                            thisBandTwoFrontRight = torpedoList->currentVertices;
                            *(int *)&thisBandTwoFrontRight->x = *(int *)&theTrailOneRightSeenX;
                            *(int *)&thisBandTwoFrontRight->y = *(int *)&trailOneRightSeenYHeld;
                            thisBandTwoFrontRight->z = *(int *)&firstRightClipZNow;
                            thisBandTwoFrontRight->rhw = *(int *)&ownTrailOneRightSeenW;
                            thisBandTwoFrontRight->colour = shadesHere->firstShade;
                            pieceTwoFrontLeft = torpedoList->currentVertices + 1;
                            *(int *)&pieceTwoFrontLeft->x = *(int *)&theFirstLeftClipX;
                            *(int *)&pieceTwoFrontLeft->y = *(int *)&thisFirstLeftClipY;
                            pieceTwoFrontLeft->z = *(int *)&myTrailOneLeftSeenZ;
                            pieceTwoFrontLeft->rhw = *(int *)&first_left_clip_w_now;
                            pieceTwoFrontLeft->colour = shadesHere->firstShade;
                            myBandTwoBackRight = torpedoList->currentVertices + 2;
                            *(int *)&myBandTwoBackRight->x = *(int *)&theTrailTwoRightSeenX;
                            *(int *)&myBandTwoBackRight->y = *(int *)&secondRightClipYHere;
                            myBandTwoBackRight->z = *(int *)&trailTwoRightSeenZWord;
                            myBandTwoBackRight->rhw = *(int *)&ownTrailTwoRightSeenW;
                            myBandTwoBackRight->colour = shadesHere->secondShade;
                            ownBandTwoBackLeft = torpedoList->currentVertices + 3;
                            *(int *)&ownBandTwoBackLeft->x = *(int *)&secondLeftClipX;
                            *(int *)&ownBandTwoBackLeft->y = *(int *)&trailTwoLeftSeenY;
                            ownBandTwoBackLeft->z = *(int *)&trailTwoLeftSeenZKept;
                            ownBandTwoBackLeft->rhw = *(int *)&secondLeftClipW;
                            ownBandTwoBackLeft->colour = shadesHere->secondShade;
                        }
                    }
                }
            }
            TransformPointToClip((int)screenMatrixSpace, (int)&theTrailThreeRightX, (int)&thisThirdRightClipX);
            if (third_right_clip_w_here > 0.0) {
                oneThirdRightSeen = 1;
                TransformPointToClip((int)screenMatrixSpace, (int)&thirdLeftX, (int)&trailThreeLeftSeenXUsed);
                if (trailThreeLeftSeenW > 0.0) {
                    leftThreeSeen = 1;
                    if (mySecondRightSeen && secondLeftSeenValue) {
                        thisInverseW = 1.0f / third_right_clip_w_here;
                        thisThirdRightClipX *= thisInverseW;
                        curThirdRightClipY *= thisInverseW;
                        thirdRightClipZ *= thisInverseW;
                        thisInverseW = 1.0f / trailThreeLeftSeenW;
                        trailThreeLeftSeenXUsed *= thisInverseW;
                        third_left_clip_y_used *= thisInverseW;
                        theTrailThreeLeftSeenZ *= thisInverseW;
                        if (ReserveSpritePrimitives(1, torpedoList)) {
                            bandThreeFrontRightNow = torpedoList->currentVertices;
                            *(int *)&bandThreeFrontRightNow->x = *(int *)&theTrailTwoRightSeenX;
                            *(int *)&bandThreeFrontRightNow->y = *(int *)&secondRightClipYHere;
                            bandThreeFrontRightNow->z = *(int *)&trailTwoRightSeenZWord;
                            bandThreeFrontRightNow->rhw = *(int *)&ownTrailTwoRightSeenW;
                            bandThreeFrontRightNow->colour = shadesHere->secondShade;
                            pieceThreeFrontLeft = torpedoList->currentVertices + 1;
                            *(int *)&pieceThreeFrontLeft->x = *(int *)&secondLeftClipX;
                            *(int *)&pieceThreeFrontLeft->y = *(int *)&trailTwoLeftSeenY;
                            pieceThreeFrontLeft->z = *(int *)&trailTwoLeftSeenZKept;
                            pieceThreeFrontLeft->rhw = *(int *)&secondLeftClipW;
                            pieceThreeFrontLeft->colour = shadesHere->secondShade;
                            myPieceThreeBackRight = torpedoList->currentVertices + 2;
                            *(int *)&myPieceThreeBackRight->x = *(int *)&thisThirdRightClipX;
                            *(int *)&myPieceThreeBackRight->y = *(int *)&curThirdRightClipY;
                            myPieceThreeBackRight->z = *(int *)&thirdRightClipZ;
                            myPieceThreeBackRight->rhw = *(int *)&third_right_clip_w_here;
                            myPieceThreeBackRight->colour = shadesHere->thirdShade;
                            pieceThreeBackLeft = torpedoList->currentVertices + 3;
                            *(int *)&pieceThreeBackLeft->x = *(int *)&trailThreeLeftSeenXUsed;
                            *(int *)&pieceThreeBackLeft->y = *(int *)&third_left_clip_y_used;
                            pieceThreeBackLeft->z = *(int *)&theTrailThreeLeftSeenZ;
                            pieceThreeBackLeft->rhw = *(int *)&trailThreeLeftSeenW;
                            pieceThreeBackLeft->colour = shadesHere->thirdShade;
                        }
                    }
                }
            }
            TransformPointToClip((int)screenMatrixSpace, (int)&fourthRightX, (int)&fourth_right_clip_x_held);
            if (ownFourthRightClipW > 0.0) {
                fourthRightSeenUsed = 1;
                TransformPointToClip((int)screenMatrixSpace, (int)&trailFourLeftXUsed, (int)&ownFourthLeftClipX);
                if (fourthLeftClipWKept > 0.0) {
                    fourthLeftSeenWord = 1;
                    if (oneThirdRightSeen && leftThreeSeen) {
                        thisInverseW = 1.0f / ownFourthRightClipW;
                        fourth_right_clip_x_held *= thisInverseW;
                        trailFourRightSeenY *= thisInverseW;
                        fourthRightClipZ *= thisInverseW;
                        thisInverseW = 1.0f / fourthLeftClipWKept;
                        ownFourthLeftClipX *= thisInverseW;
                        curFourthLeftClipY *= thisInverseW;
                        oneFourthLeftClipZ *= thisInverseW;
                        if (ReserveSpritePrimitives(1, torpedoList)) {
                            ownBandFourFrontRight = torpedoList->currentVertices;
                            *(int *)&ownBandFourFrontRight->x = *(int *)&thisThirdRightClipX;
                            *(int *)&ownBandFourFrontRight->y = *(int *)&curThirdRightClipY;
                            ownBandFourFrontRight->z = *(int *)&thirdRightClipZ;
                            ownBandFourFrontRight->rhw = *(int *)&third_right_clip_w_here;
                            ownBandFourFrontRight->colour = shadesHere->thirdShade;
                            pieceFourFrontLeft = torpedoList->currentVertices + 1;
                            *(int *)&pieceFourFrontLeft->x = *(int *)&trailThreeLeftSeenXUsed;
                            *(int *)&pieceFourFrontLeft->y = *(int *)&third_left_clip_y_used;
                            pieceFourFrontLeft->z = *(int *)&theTrailThreeLeftSeenZ;
                            pieceFourFrontLeft->rhw = *(int *)&trailThreeLeftSeenW;
                            pieceFourFrontLeft->colour = shadesHere->thirdShade;
                            theBandFourBackRight = torpedoList->currentVertices + 2;
                            *(int *)&theBandFourBackRight->x = *(int *)&fourth_right_clip_x_held;
                            *(int *)&theBandFourBackRight->y = *(int *)&trailFourRightSeenY;
                            theBandFourBackRight->z = *(int *)&fourthRightClipZ;
                            theBandFourBackRight->rhw = *(int *)&ownFourthRightClipW;
                            theBandFourBackRight->colour = shadesHere->fourthShade;
                            pieceFourBackLeft = torpedoList->currentVertices + 3;
                            *(int *)&pieceFourBackLeft->x = *(int *)&ownFourthLeftClipX;
                            *(int *)&pieceFourBackLeft->y = *(int *)&curFourthLeftClipY;
                            pieceFourBackLeft->z = *(int *)&oneFourthLeftClipZ;
                            pieceFourBackLeft->rhw = *(int *)&fourthLeftClipWKept;
                            pieceFourBackLeft->colour = shadesHere->fourthShade;
                        }
                    }
                }
            }
            TransformPointToClip((int)screenMatrixSpace, (int)&curFifthRightX, (int)&ownFifthRightClipX);
            if (myFifthRightClipW > 0.0) {
                TransformPointToClip((int)screenMatrixSpace, (int)&curFifthLeftX, (int)&theTrailFiveLeftSeenX);
                if (fifthLeftClipWWord > 0.0 && (fourthRightSeenUsed && fourthLeftSeenWord)) {
                    thisInverseW = 1.0f / myFifthRightClipW;
                    ownFifthRightClipX *= thisInverseW;
                    cur_trail_five_right_seen_y *= thisInverseW;
                    curTrailFiveRightSeenZ *= thisInverseW;
                    thisInverseW = 1.0f / fifthLeftClipWWord;
                    theTrailFiveLeftSeenX *= thisInverseW;
                    fifthLeftClipYHere *= thisInverseW;
                    theFifthLeftClipZ *= thisInverseW;
                    if (ReserveSpritePrimitives(1, torpedoList)) {
                        pieceFiveFrontRightHere = torpedoList->currentVertices;
                        *(int *)&pieceFiveFrontRightHere->x = *(int *)&fourth_right_clip_x_held;
                        *(int *)&pieceFiveFrontRightHere->y = *(int *)&trailFourRightSeenY;
                        pieceFiveFrontRightHere->z = *(int *)&fourthRightClipZ;
                        pieceFiveFrontRightHere->rhw = *(int *)&ownFourthRightClipW;
                        pieceFiveFrontRightHere->colour = shadesHere->fourthShade;
                        pieceFiveFrontLeft = torpedoList->currentVertices + 1;
                        *(int *)&pieceFiveFrontLeft->x = *(int *)&ownFourthLeftClipX;
                        *(int *)&pieceFiveFrontLeft->y = *(int *)&curFourthLeftClipY;
                        pieceFiveFrontLeft->z = *(int *)&oneFourthLeftClipZ;
                        pieceFiveFrontLeft->rhw = *(int *)&fourthLeftClipWKept;
                        pieceFiveFrontLeft->colour = shadesHere->fourthShade;
                        thisBandFiveBackRight = torpedoList->currentVertices + 2;
                        *(int *)&thisBandFiveBackRight->x = *(int *)&ownFifthRightClipX;
                        *(int *)&thisBandFiveBackRight->y = *(int *)&cur_trail_five_right_seen_y;
                        thisBandFiveBackRight->z = *(int *)&curTrailFiveRightSeenZ;
                        thisBandFiveBackRight->rhw = *(int *)&myFifthRightClipW;
                        thisBandFiveBackRight->colour = shadesHere->fifthShade;
                        theBandFiveBackLeft = torpedoList->currentVertices + 3;
                        *(int *)&theBandFiveBackLeft->x = *(int *)&theTrailFiveLeftSeenX;
                        *(int *)&theBandFiveBackLeft->y = *(int *)&fifthLeftClipYHere;
                        theBandFiveBackLeft->z = *(int *)&theFifthLeftClipZ;
                        theBandFiveBackLeft->rhw = *(int *)&fifthLeftClipWWord;
                        theBandFiveBackLeft->colour = shadesHere->fifthShade;
                    }
                }
            }
        }
    } while ((++indexKept) < 32);
}

/* WHAT IT DOES: Empties the 32 places for torpedoes.
 * HOW: Clears the values, points each torpedo straight ahead and gives it 48 frames of time and
 *      a hit distance of 32. The first half gets the top speed of the player's torpedoes, the
 *      second half that of the enemies'.
 * Entry: nothing.
 * Exit: nothing; all places are free and no torpedo counts as missed. */
/* @implements 0x00795051 ff7 ResetTorpedoes */
void ResetTorpedoes(void)
{
    u32 index;

    for (index = 0; index < 32; index++) {
        torpedoes[index].x = 0;
        torpedoes[index].y = 0;
        torpedoes[index].z = 0;
        torpedoes[index].targetX = 0;
        torpedoes[index].targetY = 0;
        torpedoes[index].targetZ = 0;
        torpedoes[index].pitch = 0;
        torpedoes[index].yaw = 0;
        torpedoes[index].roll = 0;
        torpedoes[index].aheadX = 0;
        torpedoes[index].aheadY = 0;
        torpedoes[index].aheadZ = 0x1000;
        torpedoes[index].wantedPitch = 0;
        torpedoes[index].wantedYaw = 0;
        torpedoes[index].wantedRoll = 0;
        torpedoes[index].wantedAheadX = 0;
        torpedoes[index].wantedAheadY = 0;
        torpedoes[index].wantedAheadZ = 0x1000;
        torpedoes[index].targetDistance = 0;
        torpedoes[index].targetAheadShare = 0x1000;
        torpedoes[index].speed = 0;
        torpedoes[index].timeLeft = 48;
        torpedoes[index].hitDistance = 32;
        torpedoes[index].state = 1;
        torpedoes[index].cell = 0;
        torpedoes[index].target = 0;
    }
    for (index = 0; index < 16; index++) {
        torpedoes[index].topSpeed = playerTorpedoMoveSpeed;
    }
    for (index = 16; index < 32; index++) {
        torpedoes[index].topSpeed = enemyTorpedoMoveSpeed;
    }
    torpedoesMissed = 0;
}

/* WHAT IT DOES: Fires one of the player's torpedoes at the enemy he has locked.
 * HOW: Needs a loaded tube of the four and a free record of the first 16, and takes the first
 *      enemy whose alert level is the highest. The torpedo starts beside the player's
 *      submarine, on the other side for odd tubes, with the player's angles and speed, or half
 *      the stage's torpedo speed where that is more. The tube is then empty, and the sound is
 *      played.
 * Entry: nothing.
 * Exit: nothing; one record of the torpedoes is filled. */
/* @implements 0x007952C4 ff7 FirePlayerTorpedo */
void FirePlayerTorpedo(void)
{
    int trailEnd;
    int myTrailStart;
    int speedValue;
    int startY;
    int startX;
    int theStartZ;
    EnemySub *foe;
    int tube;
    int slot;

    slot = 0;
    do {
        if (playerTubes[slot] == 0x20000) {
            break;
        }
        slot++;
    } while (slot < 4);
    if (slot >= 4) {
        return;
    }
    tube = slot;
    slot = 0;
    do {
        if (torpedoes[slot].state == 1) {
            break;
        }
        slot++;
    } while (slot < 16);
    if (slot >= 16) {
        return;
    }
    foe = (EnemySub *)enemySubs;
    do {
        if (!(foe->alert & 0x800)) {
        } else {
            startX = playerSubSideX * torpedoStartSide;
            startY = playerSubSideY * torpedoStartSide;
            theStartZ = playerSubSideZ * torpedoStartSide;
            if (tube & 1) {
                startX = -startX;
                startY = -startY;
                theStartZ = -theStartZ;
            }
            startX += playerSubDownX * torpedoStartDown;
            startY += playerSubDownY * torpedoStartDown;
            theStartZ += playerSubDownZ * torpedoStartDown;
            startX += playerSubX;
            startY += playerSubY;
            theStartZ += playerSubZ;
            torpedoes[slot].x = startX;
            torpedoes[slot].y = startY;
            torpedoes[slot].z = theStartZ;
            *(s16 *)((char *)torpedoes + slot * 200 + 160) = startX >> 12;
            *(s16 *)((char *)torpedoes + slot * 200 + 162) = startY >> 12;
            *(s16 *)((char *)torpedoes + slot * 200 + 164) = theStartZ >> 12;
            torpedoes[slot].targetX = foe->x;
            torpedoes[slot].targetY = foe->y;
            torpedoes[slot].targetZ = foe->z;
            torpedoes[slot].pitch = playerSubPitch;
            torpedoes[slot].yaw = playerSubYaw;
            torpedoes[slot].roll = playerSubRoll;
            speedValue = playerSubSpeed;
            if (speedValue <= playerTorpedoMoveSpeed / 2) {
                speedValue = playerTorpedoMoveSpeed / 2;
            }
            torpedoes[slot].speed = speedValue;
            torpedoes[slot].timeLeft = 48;
            torpedoes[slot].state = 2;
            torpedoes[slot].target = foe;
            playerTubes[tube] = 0;
            torpedoes[slot].trailTimer = torpedoTrailTime;
            torpedoes[slot].trailFirst = (PsxShortVector *)(slot * 200 + (int)&torpedoes[0].placeOneStart);
            torpedoes[slot].trailSecond = (PsxShortVector *)(slot * 200 + (int)&torpedoes[0].placeTwoStart);
            torpedoes[slot].trailThird = (PsxShortVector *)(slot * 200 + (int)&torpedoes[0].placeThreeStart);
            torpedoes[slot].trailFourth = (PsxShortVector *)(slot * 200 + (int)&torpedoes[0].placeFourStart);
            torpedoes[slot].trailFifth = (PsxShortVector *)(slot * 200 + (int)&torpedoes[0].placeFiveStart);
            myTrailStart = torpedoes[slot].placeOneStart;
            trailEnd = torpedoes[slot].placeOneEnd;
            torpedoes[slot].placeTwoStart = myTrailStart;
            torpedoes[slot].placeTwoEnd = trailEnd;
            torpedoes[slot].placeThreeStart = myTrailStart;
            torpedoes[slot].placeThreeEnd = trailEnd;
            torpedoes[slot].placeFourStart = myTrailStart;
            torpedoes[slot].placeFourEnd = trailEnd;
            torpedoes[slot].placeFiveStart = myTrailStart;
            torpedoes[slot].placeFiveEnd = trailEnd;
            RunSoundCommand(43, 64, 466, 0, 0, 0, 0, 0, 0);
            break;
        }
    } while ((u32)(*(int *)&foe += 112) < (u32)seaMapFive);
}

/* WHAT IT DOES: Sends the torpedoes and their trails to the screen.
 * HOW: They belong to the blended pass. Setting 14 of the renderer is on while they are drawn,
 *      and the solid pass is chosen again at the end.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0079571B ff7 FlushTorpedoes */
void FlushTorpedoes(GraphicsState *graphics)
{
    StartDrawPass(1, graphics);
    SetRenderFeature(14, 1, graphics);
    DrawSpriteBlocks(torpedoList, graphics);
    SetRenderFeature(14, 0, graphics);
    StartDrawPass(0, graphics);
}
