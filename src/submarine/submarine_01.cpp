#include "game.h"

/* WHAT IT DOES: Works out where every live enemy submarine has to point to reach the waypoint
 *      it is heading for.
 * HOW: Takes the unit vector from the enemy to its waypoint and its cross product with the up
 *      vector, or with another axis where the two are parallel. The wanted pitch and yaw come
 *      from these two; the wanted roll is always zero.
 * Entry: nothing.
 * Exit: nothing; the wanted angles of the 12 enemies are set. */
/* @implements 0x00782D80 ff7 AimEnemySubs */
void AimEnemySubs(void)
{
    int leadBitsUsed;
    int curHalfShift;
    DrawingList *squareZ;
    int flatLength;
    DrawingList *crossX;
    int productY;
    DrawingList *productZ;
    int unused;
    int levelZ;
    EffectScratchWork *work;
    int myAxisX;
    int helpY;
    int theAxisZ;
    int unusedNow;
    int curFlatY;
    DrawingList *directionXUsed;
    DrawingList *directionYAt;
    DrawingList *directionZUsed;
    int unusedKept;
    int flatXValue;
    EnemySub *enemyAt;
    PsxTurnMatrix *theMatrix;

    theMatrix = PsxGetMatrix();
    work = (EffectScratchWork *)GetScratchpad(0);
    enemyAt = (EnemySub *)enemySubs;
    do {
        if (!(enemyAt->flags & 3)) {
        } else {
            work->x = enemyAt->routePoint->x - enemyAt->x >> 12;
            work->y = enemyAt->routePoint->y - enemyAt->y >> 12;
            work->z = enemyAt->routePoint->z - enemyAt->z >> 12;
            MakeEnemySubUnitVector(work);
            directionXUsed = (DrawingList *)work->x;
            directionYAt = (DrawingList *)work->y;
            directionZUsed = (DrawingList *)work->z;
            myAxisX = subDownAxisX;
            helpY = subDownAxisY;
            theAxisZ = subDownAxisZ;
            PsxOuterProduct12((ScaleWork *)&directionXUsed, (ScaleWork *)&myAxisX, (EffectScratchWork *)&crossX);
            work->secondX = (int)crossX;
            work->secondY = productY;
            work->secondZ = (int)productZ;
            if (!MakeEnemySubUnitVector((EffectScratchWork *)((int)work + 16))) {
                myAxisX = subBackAxis;
                helpY = subBackAxisY;
                theAxisZ = subBackAxisZ;
                PsxOuterProduct12((ScaleWork *)&directionXUsed, (ScaleWork *)&myAxisX, (EffectScratchWork *)&crossX);
                work->secondX = (int)crossX;
                work->secondY = productY;
                work->secondZ = (int)productZ;
                if (!MakeEnemySubUnitVector((EffectScratchWork *)((int)work + 16))) {
                    myAxisX = subLeftAxis;
                    helpY = subLeftAxisY;
                    theAxisZ = subLeftAxisZ;
                    PsxOuterProduct12((ScaleWork *)&directionXUsed, (ScaleWork *)&myAxisX, (EffectScratchWork *)&crossX);
                    work->secondX = (int)crossX;
                    work->secondY = productY;
                    work->secondZ = (int)productZ;
                    MakeEnemySubUnitVector((EffectScratchWork *)((int)work + 16));
                }
            }
            flatXValue = work->x;
            curFlatY = 0;
            levelZ = work->z;
            crossX = (DrawingList *)(flatXValue * flatXValue);
            productZ = (DrawingList *)(levelZ * levelZ);
            flatLength = (int)crossX;
            squareZ = productZ;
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
            enemyAt->wantedPitch = -GetEnemySubAngle((DrawingList *)work->y, (DrawingList *)flatLength);
            enemyAt->wantedYaw = -GetEnemySubAngle((DrawingList *)work->secondZ, (DrawingList *)work->secondX);
            enemyAt->wantedRoll = 0;
        }
    } while ((u32)(*(int *)&enemyAt += 112) < (u32)seaMapFive);
}

/* WHAT IT DOES: Gives the angle of a direction, for the enemy submarines.
 * HOW: Divides the smaller part by the larger one, so that the table of arc tangents covers an
 *      eighth of the circle, and puts the angle back into its quarter by the signs of the two
 *      parts. A full turn is 4096. No direction at all gives 0.
 * Entry: the part across and the part along.
 * Exit: the angle, from -2048 to 2048. */
/* @implements 0x00783046 ff7 GetEnemySubAngle */
int GetEnemySubAngle(DrawingList *across, DrawingList *along)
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

/* WHAT IT DOES: Makes a vector of whole numbers one long, 4096 standing for one.
 * HOW: The sum of the squares is moved up or down by an even number of bits until it fits eight
 *      bits, which choose an entry in a table of one divided by the root. The three parts are
 *      multiplied by it and moved back. The length is worked out as well but not used.
 * Entry: the vector.
 * Exit: the entry of the table; the callers take 0 as a sign that the vector has no length. The
 *        vector is changed. */
/* @implements 0x0078310E ff7 MakeEnemySubUnitVector */
int MakeEnemySubUnitVector(EffectScratchWork *vector)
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
    return ownScale;
}

/* WHAT IT DOES: Moves the 12 enemy submarines on by one frame and lets them notice the player
 *      and fire.
 * HOW: A live one turns to its wanted angles by a small fixed step, moves along its heading and
 *      nears its wanted speed; one that would leave the sea is stopped. One without hull left
 *      sinks until it lies on the ground. The distance and the direction to the player give the
 *      two flags for the player in front of it and for it in front of the player. A waypoint
 *      that is near enough is changed for the next one. A near and alerted enemy with a loaded
 *      tube puts a torpedo in a free record of the upper 16. The sonar ring raises the alert
 *      level, and a timer lowers it again. Last, the four tubes load.
 * Entry: nothing.
 * Exit: nothing; the enemies, the torpedoes and the counts of sinking and sunk enemies are
 *        changed. */
/* @implements 0x00783242 ff7 UpdateEnemySubs */
void UpdateEnemySubs(void)
{
    u32 myTubeState;
    int tubeIndex;
    int myRingGap;
    int trailEnd;
    int myTrailStart;
    int my_shot;
    int oneTube;
    int myShare;
    int myUnitZ;
    int oneUnitY;
    int unitXHeld;
    int playerLeadBits;
    int myPlayerShift;
    int myPlayerSquareZ;
    int thisPlayerTermY;
    int player_off_z_now;
    int thisPlayerOffY;
    int toPlayerX;
    int ownPlayerLength;
    int routeLeadBits;
    int routeShiftUsed;
    int routeTermZHeld;
    int curRouteSquareY;
    int routeSquares;
    int routeZ;
    int theRouteY;
    int routeXHere;
    int myCell;
    int bottomKept;
    int speedStep;
    int newZKept;
    int nextY;
    int nextX;
    int thisSpeed;
    s16 sineYaw;
    s16 ownSinePitch;
    s16 yawCosine;
    s16 cosinePitchNow;
    int thisAngleValue;
    int goalNow;
    int turnHeld;
    int myAheadX;
    int theAheadY;
    int aheadZ;
    int unusedWord;
    int thisLiveCount;
    s16 ownDirectionStart[2];
    s16 directionMiddleKept[2];
    s16 theUnitEnd[2];
    s16 ownUnitRest[2];
    s16 unitLast;
    int spareUsed[3];
    int vector_z_here;
    int oneVectorY;
    int curVectorX;
    EnemySub *foe;
    int scaleNow;
    int curEnemyAheadX;
    int foeAheadY;
    int oneEnemyAheadZ;
    int notUsed;
    int curSideX;
    int sideYNow;
    int sideZ;
    int theUnused;
    int sumX;
    int productY;
    int productZ;
    int unused;

    thisLiveCount = 0;
    foe = (EnemySub *)enemySubs;
    do {
        if (foe->flags & 3) {
            goalNow = foe->wantedPitch + 0x1000 & 0xfff;
            thisAngleValue = foe->pitch + 0x1000 & 0xfff;
            turnHeld = goalNow - thisAngleValue;
            if (turnHeld > 0x800) {
                turnHeld -= 0x1000;
            }
            if (turnHeld < -0x800) {
                turnHeld += 0x1000;
            }
            if (turnHeld > 0) {
                turnHeld = 4;
            } else if (turnHeld < 0) {
                turnHeld = -4;
            }
            thisAngleValue += turnHeld;
            if (thisAngleValue > 0x800) {
                thisAngleValue -= 0x1000;
            }
            if (thisAngleValue < -0x800) {
                thisAngleValue += 0x1000;
            }
            foe->pitch = thisAngleValue;
            goalNow = foe->wantedYaw + 0x1000 & 0xfff;
            thisAngleValue = foe->yaw + 0x1000 & 0xfff;
            turnHeld = goalNow - thisAngleValue;
            if (turnHeld > 0x800) {
                turnHeld -= 0x1000;
            }
            if (turnHeld < -0x800) {
                turnHeld += 0x1000;
            }
            if (turnHeld > 0) {
                turnHeld = 8;
            } else if (turnHeld < 0) {
                turnHeld = -8;
            }
            thisAngleValue += turnHeld;
            if (thisAngleValue > 0x800) {
                thisAngleValue -= 0x1000;
            }
            if (thisAngleValue < -0x800) {
                thisAngleValue += 0x1000;
            }
            foe->yaw = thisAngleValue;
            ownSinePitch = PsxSin(foe->pitch + 0x1000 & 0xfff);
            cosinePitchNow = PsxCos(foe->pitch + 0x1000 & 0xfff);
            sineYaw = PsxSin(foe->yaw + 0x1000 & 0xfff);
            yawCosine = PsxCos(foe->yaw + 0x1000 & 0xfff);
            foe->aheadX = cosinePitchNow * sineYaw >> 12;
            foe->aheadY = -ownSinePitch;
            foe->aheadZ = cosinePitchNow * yawCosine >> 12;
        }
        if (foe->flags & 1) {
            thisSpeed = foe->speed;
            nextX = foe->x + (foe->aheadX * thisSpeed >> 12);
            nextY = foe->y + (foe->aheadY * thisSpeed >> 12);
            newZKept = foe->z + (foe->aheadZ * thisSpeed >> 12);
            if (nextX < -0x800000 || (nextX > 0x800000 || (nextY < 0 || (nextY > 0x400000 || (newZKept < -0x800000 || newZKept > 0x800000))))) {
                foe->flags = foe->flags & ~0x1 | 2;
                continue;
            }
            foe->x = nextX;
            foe->y = nextY;
            foe->z = newZKept;
            speedStep = foe->wantedSpeed - thisSpeed;
            if (speedStep < -8 || speedStep > 8) {
                speedStep /= 8;
            } else if (speedStep > 0) {
                speedStep = 1;
            } else if (speedStep < 0) {
                speedStep = -1;
            }
            thisSpeed += speedStep;
            foe->speed = thisSpeed;
        } else if (foe->flags & 0x20) {
            myCell = (0x800 - (foe->z >> 12)) / 64 * 64 + ((foe->x >> 12) + 0x800) / 64;
            bottomKept = seaCells[myCell].groundDepth << 12;
            if (foe->y < bottomKept) {
                foe->y += 0x800;
                if (foe->pitch > -768) {
                    foe->pitch -= 4;
                }
                if (foe->roll > -768) {
                    foe->roll -= 4;
                    foe->x += foe->aheadX / 4;
                    foe->z += foe->aheadZ / 4;
                }
            } else {
                foe->flags = 0;
                enemySubsSunk++;
                enemySubsSinking--;
            }
        }
        if (foe->flags & 1) {
            routeXHere = foe->routePoint->x - foe->x >> 12;
            theRouteY = foe->routePoint->y - foe->y >> 12;
            routeZ = foe->routePoint->z - foe->z >> 12;
            curVectorX = routeXHere;
            oneVectorY = theRouteY;
            vector_z_here = routeZ;
            sumX = curVectorX * curVectorX;
            productY = oneVectorY * oneVectorY;
            productZ = vector_z_here * vector_z_here;
            routeSquares = sumX;
            curRouteSquareY = productY;
            routeTermZHeld = productZ;
            routeSquares += curRouteSquareY;
            routeSquares += routeTermZHeld;
            routeLeadBits = CountLeadingSignBits(routeSquares);
            routeLeadBits = (routeLeadBits >> 1) * 2;
            routeShiftUsed = (31 - routeLeadBits) / 2;
            if (routeLeadBits == 32) {
                routeSquares = 0;
            }
            if (routeLeadBits < 24) {
                routeSquares >>= 24 - routeLeadBits;
            } else {
                routeSquares <<= routeLeadBits - 24;
            }
            routeSquares = seaRootTable[routeSquares] << routeShiftUsed >> 12;
            foe->routeDistance = routeSquares;
        }
        if (foe->flags & 3) {
            toPlayerX = foe->x - playerSubX >> 12;
            thisPlayerOffY = foe->y - playerSubY >> 12;
            player_off_z_now = foe->z - playerSubZ >> 12;
            curVectorX = toPlayerX;
            oneVectorY = thisPlayerOffY;
            vector_z_here = player_off_z_now;
            sumX = curVectorX * curVectorX;
            productY = oneVectorY * oneVectorY;
            productZ = vector_z_here * vector_z_here;
            foe->playerOffsetX = toPlayerX;
            foe->playerOffsetY = thisPlayerOffY;
            foe->playerOffsetZ = player_off_z_now;
            ownPlayerLength = sumX;
            thisPlayerTermY = productY;
            myPlayerSquareZ = productZ;
            ownPlayerLength += thisPlayerTermY;
            ownPlayerLength += myPlayerSquareZ;
            curVectorX = toPlayerX;
            oneVectorY = thisPlayerOffY;
            vector_z_here = player_off_z_now;
            playerLeadBits = CountLeadingSignBits(ownPlayerLength);
            playerLeadBits = (playerLeadBits >> 1) * 2;
            myPlayerShift = (31 - playerLeadBits) / 2;
            if (playerLeadBits == 32) {
                ownPlayerLength = 0;
            }
            if (playerLeadBits < 24) {
                ownPlayerLength >>= 24 - playerLeadBits;
            } else {
                ownPlayerLength <<= playerLeadBits - 24;
            }
            scaleNow = seaInverseRootTable[ownPlayerLength];
            ownPlayerLength = seaRootTable[ownPlayerLength];
            sumX = curVectorX * scaleNow;
            productY = oneVectorY * scaleNow;
            productZ = vector_z_here * scaleNow;
            foe->distance = ownPlayerLength << myPlayerShift >> 12;
            unitXHeld = sumX;
            oneUnitY = productY;
            myUnitZ = productZ;
            unitXHeld >>= myPlayerShift;
            oneUnitY >>= myPlayerShift;
            myUnitZ >>= myPlayerShift;
            ownDirectionStart[0] = unitXHeld & 0xffff;
            ownDirectionStart[1] = oneUnitY & 0xffff;
            directionMiddleKept[0] = myUnitZ & 0xffff;
            directionMiddleKept[1] = -unitXHeld & 0xffff;
            theUnitEnd[0] = -oneUnitY & 0xffff;
            theUnitEnd[1] = -myUnitZ & 0xffff;
            ownUnitRest[0] = 0;
            ownUnitRest[1] = 0;
            unitLast = 0;
            myAheadX = playerSubAheadX;
            theAheadY = playerSubAheadY;
            aheadZ = playerSubAheadZ;
            sumX = ownDirectionStart[0] * myAheadX + ownDirectionStart[1] * theAheadY + directionMiddleKept[0] * aheadZ >> 12;
            curSideX = playerSubSideX;
            sideYNow = playerSubSideY;
            sideZ = playerSubSideZ;
            curEnemyAheadX = foe->aheadX;
            foeAheadY = foe->aheadY;
            oneEnemyAheadZ = foe->aheadZ;
            myShare = sumX;
            sumX = ownDirectionStart[0] * curSideX + ownDirectionStart[1] * sideYNow + directionMiddleKept[0] * sideZ >> 12;
            if (myShare < playerSightLimit) {
                foe->flags &= ~0x4;
            } else {
                foe->flags |= 4;
            }
            foe->aheadShare = myShare;
            myShare = sumX;
            productY = directionMiddleKept[1] * curEnemyAheadX + theUnitEnd[0] * foeAheadY + theUnitEnd[1] * oneEnemyAheadZ >> 12;
            foe->sideShare = myShare;
            myShare = productY;
            if (myShare < enemySightLimit) {
                foe->flags &= ~0x8;
            } else {
                foe->flags |= 8;
            }
        }
        if (!(foe->flags & 3)) {
        } else if (foe->hull <= 0) {
            foe->flags = 32;
            foe->alert = 0;
            foe->alertTime = 0;
            foe->hull = 0;
            enemySubsSinking++;
        } else {
            if (foe->routeDistance < foe->routePoint->radius) {
                foe->routePoint = foe->routePoint->next;
                foe->wantedSpeed = foe->routePoint->speed;
            }
            if (foe->flags & 8 && (enemiesMayShoot && foe->alert)) {
                oneTube = 0;
                do {
                    if (*(int *)((char *)foe + oneTube * 4 + 96) == 0x20000) {
                        my_shot = 16;
                        do {
                            if (torpedoes[my_shot].state == 1) {
                                if (foe->distance < 512) {
                                    torpedoes[my_shot].x = foe->x;
                                    torpedoes[my_shot].y = foe->y;
                                    torpedoes[my_shot].z = foe->z;
                                    *(s16 *)((char *)torpedoes + my_shot * 200 + 160) = foe->x >> 12;
                                    *(s16 *)((char *)torpedoes + my_shot * 200 + 162) = foe->y >> 12;
                                    *(s16 *)((char *)torpedoes + my_shot * 200 + 164) = foe->z >> 12;
                                    torpedoes[my_shot].targetX = playerSubX;
                                    torpedoes[my_shot].targetY = playerSubY;
                                    torpedoes[my_shot].targetZ = playerSubZ;
                                    torpedoes[my_shot].pitch = foe->pitch;
                                    torpedoes[my_shot].yaw = foe->yaw;
                                    torpedoes[my_shot].roll = foe->roll;
                                    torpedoes[my_shot].speed = enemyTorpedoMoveSpeed / 2;
                                    torpedoes[my_shot].timeLeft = 48;
                                    torpedoes[my_shot].state = 2;
                                    torpedoes[my_shot].target = (EnemySub *)&playerSubX;
                                    torpedoes[my_shot].trailTimer = torpedoTrailTime;
                                    torpedoes[my_shot].trailFirst = (PsxShortVector *)(my_shot * 200 + (int)&torpedoes[0].placeOneStart);
                                    torpedoes[my_shot].trailSecond = (PsxShortVector *)(my_shot * 200 + (int)&torpedoes[0].placeTwoStart);
                                    torpedoes[my_shot].trailThird = (PsxShortVector *)(my_shot * 200 + (int)&torpedoes[0].placeThreeStart);
                                    torpedoes[my_shot].trailFourth = (PsxShortVector *)(my_shot * 200 + (int)&torpedoes[0].placeFourStart);
                                    torpedoes[my_shot].trailFifth = (PsxShortVector *)(my_shot * 200 + (int)&torpedoes[0].placeFiveStart);
                                    myTrailStart = torpedoes[my_shot].placeOneStart;
                                    trailEnd = torpedoes[my_shot].placeOneEnd;
                                    torpedoes[my_shot].placeTwoStart = myTrailStart;
                                    torpedoes[my_shot].placeTwoEnd = trailEnd;
                                    torpedoes[my_shot].placeThreeStart = myTrailStart;
                                    torpedoes[my_shot].placeThreeEnd = trailEnd;
                                    torpedoes[my_shot].placeFourStart = myTrailStart;
                                    torpedoes[my_shot].placeFourEnd = trailEnd;
                                    torpedoes[my_shot].placeFiveStart = myTrailStart;
                                    torpedoes[my_shot].placeFiveEnd = trailEnd;
                                    *(int *)((char *)foe + oneTube * 4 + 96) = 0;
                                }
                                break;
                            } else {
                                my_shot++;
                            }
                        } while (my_shot < 32);
                        break;
                    } else {
                        oneTube++;
                    }
                } while (oneTube < 4);
            }
            if (foe->distance <= sonarRange) {
                foe->flags |= 0x10;
                if (sonarRingActive) {
                    myRingGap = sonarRingRadius - foe->distance;
                    if (myRingGap >= 0 && myRingGap <= sonarRingWidth) {
                        switch ((u32)foe->alert) {
                        case 0:
                            foe->alert = 256;
                            foe->alertTime = 60;
                            break;
                        case 512:
                            foe->alert = 0x400;
                            foe->alertTime = 45;
                            break;
                        case 0x400:
                            foe->alert = 0x400;
                            foe->alertTime = 45;
                            break;
                        case 0x800:
                            foe->alertTime = 45;
                        }
                    } else {
                        switch (foe->alert) {
                        case 256:
                            foe->alert = 512;
                            foe->alertTime = 45;
                        case 0:
                            ;
                        }
                    }
                }
            } else {
                foe->flags &= ~0x10;
                foe->alert = 0;
                foe->alertTime = 0;
            }
            foe->alertTime--;
            if (foe->alertTime < 0) {
                switch ((u32)foe->alert) {
                case 0x800:
                    foe->alert = 0x400;
                    foe->alertTime = 45;
                    break;
                case 0x400:
                    foe->alert = 512;
                    foe->alertTime = 45;
                    break;
                case 256:
                case 512:
                    foe->alert = 0;
                default:
                    foe->alertTime = 0;
                }
            }
            tubeIndex = 0;
            do {
                myTubeState = *(int *)((char *)foe + tubeIndex * 4 + 96);
                if (myTubeState & 0x10000) {
                    myTubeState = myTubeState & 0xffff;
                    myTubeState--;
                    if (myTubeState <= 0) {
                        myTubeState = 0x20000;
                    } else {
                        myTubeState = myTubeState & 0xffff | 0x10000;
                    }
                } else if (!(myTubeState & 0x20000)) {
                    myTubeState = 0x10060;
                }
            } while (*(int *)((char *)foe + tubeIndex * 4 + 96) = myTubeState, (++tubeIndex) < 4);
            thisLiveCount++;
        }
    } while ((u32)(*(int *)&foe += 112) < (u32)seaMapFive);
}

/* WHAT IT DOES: Locks on to the nearest enemy that was seen by the sonar and lies ahead.
 * HOW: An enemy that is locked already stays so while he lies ahead and in range. Out of range
 *      he is forgotten; to the side he falls back to the level 512. When nobody is locked, the
 *      nearest enemy ahead, in range and at level 1024 gets the level 2048 for 45 frames.
 * Entry: nothing.
 * Exit: nothing; the alert levels are changed. */
/* @implements 0x007844A8 ff7 LockEnemySub */
void LockEnemySub(void)
{
    EnemySub *nearest;
    int nearestDistance;
    EnemySub *foe;

    foe = (EnemySub *)enemySubs;
    do {
        if (foe->alert & 0x800) {
            if (!(foe->flags & 0x10)) {
                foe->alert = 0;
                foe->alertTime = 0;
                break;
            }
            if (!(foe->flags & 4)) {
                foe->alert = 512;
                foe->alertTime = 45;
                break;
            }
            return;
        }
        *(int *)&foe += 112;
    } while ((u32)foe < (int)seaMapFive);
    nearestDistance = 0x7fffffff;
    nearest = 0;
    foe = (EnemySub *)enemySubs;
    do {
        if (foe->flags & 4 && (foe->flags & 0x10 && (foe->alert & 0x400 && nearestDistance > foe->distance))) {
            nearestDistance = foe->distance;
            nearest = foe;
        }
        *(int *)&foe += 112;
    } while ((u32)foe < (int)seaMapFive);
    if (nearest) {
        nearest->alert = 0x800;
        nearest->alertTime = 45;
    }
}

/* WHAT IT DOES: Draws the enemy submarines that can be seen.
 * HOW: An enemy is drawn while it sinks, or while it is live, in range and alerted. Its place
 *      and angles go to the globals the model routine reads. The camera's matrix is set again
 *      at the end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007845AB ff7 DrawEnemySubs */
void DrawEnemySubs(void)
{
    int drawMemory;
    EnemySub *foe;

    drawMemory = subDrawBuffer * 0x10680 + (int)subModelDrawMemory;
    foe = (EnemySub *)enemySubs;
    do {
        if (foe->flags & 0x20) {
            goto aimAtFoe;
        }
        if (!(foe->flags & 3)) {
        } else if (!(foe->flags & 0x10)) {
        } else if (!(foe->alert & 0xf00)) {
        } else {
aimAtFoe:
            subModelX = foe->x >> 12;
            subModelY = foe->y >> 12;
            subModelZ = foe->z >> 12;
            subModelPitch = foe->pitch;
            subModelYaw = foe->yaw;
            subModelRoll = foe->roll;
            DrawSubModel(foe->model);
        }
    } while ((u32)(*(int *)&foe += 112) < (u32)seaMapFive);
    PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
}

/* WHAT IT DOES: Takes over the points of the enemies' routes for one stage.
 * HOW: The places are turned from cells of 64 into fine units, and the number of the next point
 *      into its address; a number outside 0 to 128 becomes 0. The radius and the speed of a
 *      point are not taken over. The six stages have the same loop each, which ends where the
 *      next table begins.
 * Entry: the points to fill; the number of the stage.
 * Exit: nothing. */
/* @implements 0x007846B3 ff7 LoadEnemyRoutes */
void LoadEnemyRoutes(EnemyRoutePoint *points, int stage)
{
    SeaRoutePointFive *pointFive;
    SeaRoutePointFour *pointFour;
    SeaRoutePointThree *sourceThree;
    SeaRoutePointTwo *pointTwo;
    SeaRoutePointOne *pointOne;
    SeaRoutePointZero *ownPointZero;
    int oneNext;

    switch (stage) {
    case 0:
        ownPointZero = (SeaRoutePointZero *)seaRoutesZero;
        do {
            points->x = ownPointZero->cellX * 64 << 12;
            points->y = ownPointZero->cellY * 64 << 12;
            points->z = ownPointZero->cellZ * 64 << 12;
            oneNext = ownPointZero->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&ownPointZero += 32;
        } while ((u32)ownPointZero < (int)seaRoutesZeroEnd);
        break;
    case 1:
        pointOne = (SeaRoutePointOne *)seaRoutesOne;
        do {
            points->x = pointOne->cellX * 64 << 12;
            points->y = pointOne->cellY * 64 << 12;
            points->z = pointOne->cellZ * 64 << 12;
            oneNext = pointOne->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&pointOne += 32;
        } while ((u32)pointOne < (int)seaMapZero);
        break;
    case 2:
        pointTwo = (SeaRoutePointTwo *)seaRoutesTwo;
        do {
            points->x = pointTwo->cellX * 64 << 12;
            points->y = pointTwo->cellY * 64 << 12;
            points->z = pointTwo->cellZ * 64 << 12;
            oneNext = pointTwo->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&pointTwo += 32;
        } while ((u32)pointTwo < (int)seaMapOne);
        break;
    case 3:
        sourceThree = (SeaRoutePointThree *)seaRoutesThree;
        do {
            points->x = sourceThree->cellX * 64 << 12;
            points->y = sourceThree->cellY * 64 << 12;
            points->z = sourceThree->cellZ * 64 << 12;
            oneNext = sourceThree->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&sourceThree += 32;
        } while ((u32)sourceThree < (int)seaMapTwo);
        break;
    case 4:
        pointFour = (SeaRoutePointFour *)seaRoutesFour;
        do {
            points->x = pointFour->cellX * 64 << 12;
            points->y = pointFour->cellY * 64 << 12;
            points->z = pointFour->cellZ * 64 << 12;
            oneNext = pointFour->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&pointFour += 32;
        } while ((u32)pointFour < (int)seaMapThree);
        break;
    case 5:
        pointFive = (SeaRoutePointFive *)seaRoutesFive;
        do {
            points->x = pointFive->cellX * 64 << 12;
            points->y = pointFive->cellY * 64 << 12;
            points->z = pointFive->cellZ * 64 << 12;
            oneNext = pointFive->nextNumber;
            if (oneNext < 0 || oneNext > 128) {
                oneNext = 0;
            }
            points->next = oneNext * 32 + (int)enemyRoutePoints;
            *(int *)&points += 32;
            *(int *)&pointFive += 32;
        } while ((u32)pointFive < (int)seaMapFour);
    }
}

/* WHAT IT DOES: Puts the twelve enemies to the places they start a stage from and counts them.
 * HOW: Places are turned from cells of 64 into fine units. An enemy whose first flag is set
 *      gets his route and his model and counts for the total number and the total strength.
 * Entry: the starts of the twelve enemies.
 * Exit: nothing; the enemies and the counts are set. */
/* @implements 0x00784A32 ff7 PlaceEnemySubs */
void PlaceEnemySubs(EnemySubStart *start)
{
    int index;
    EnemySub *foe;

    enemySubTotal = 0;
    enemySubsSunk = 0;
    enemySubsSinking = 0;
    enemyHullTotal = 0;
    index = 0;
    foe = (EnemySub *)enemySubs;
    do {
        foe->x = start->cellX * 64 << 12;
        foe->y = start->cellY * 64 << 12;
        foe->z = start->cellZ * 64 << 12;
        foe->hull = start->hull;
        foe->pitch = start->pitch;
        foe->yaw = start->yaw;
        foe->roll = start->roll;
        foe->speed = start->speed;
        foe->wantedSpeed = start->wantedSpeed;
        foe->flags = start->flags;
        if (start->flags & 1) {
            foe->routePoint = (EnemyRouteGoal *)(start->routeNumber * 32 + (int)enemyRoutePoints);
            foe->model = (SubModelShape *)(start->modelNumber * 16 + (int)subModelShapes);
            enemySubTotal++;
            enemyHullTotal += start->hull;
        }
        start++;
        index++;
        *(int *)&foe += 112;
    } while ((u32)foe < (int)seaMapFive);
}

/* WHAT IT DOES: Draws the square marker around every enemy submarine that has an alert level.
 * HOW: Projects the enemy's place, makes four corners around it whose distance from the middle
 *      shrinks with the range, and adds four lines to the line list. The colour is meant to
 *      follow the alert level. A bug: the case of the lowest level runs on into the default, so
 *      that level gets the default's colour.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00784B7E ff7 DrawEnemyFrames */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawEnemyFrames(void)
{
    ScreenVertex *thisLeftEnd;
    ScreenVertex *leftStart;
    ScreenVertex *theBottomEnd;
    ScreenVertex *thisBottomStart;
    ScreenVertex *thisRightTo;
    ScreenVertex *rightFrom;
    ScreenVertex *topEnd;
    ScreenVertex *curTopStart;
    float perDepth;
    int rangeStep;
    int frameSizeHere;
    float myGapY;
    float worldX;
    float thisPlaceY;
    float worldZ;
    float gapXHere;
    int theScreenMatrix[16];
    float upperLeftX;
    float theUpperLeftY;
    int upperLeftZUsed;
    int upperLeftW;
    float upper_right_x;
    float upperRightYHere;
    int curUpperRightZ;
    int upperRightWNow;
    float ownLowerRightX;
    float theLowerRightY;
    int lowerRightZ;
    int ownLowerRightW;
    float lower_left_x_held;
    float thisLowerLeftY;
    int theLowerLeftZ;
    int lowerLeftW;
    float distanceNow;
    int ownViewMatrix[16];
    EnemySub *enemyAt;
    float curMiddleX;
    float middleYUsed;
    float middleZHere;
    float middleWValue;
    int lineColour;
    float gapZHeld;

    lineColour = -1;
    enemyAt = (EnemySub *)enemySubs;
    do {
        if (!enemyAt->alert) {
        } else {
            switch ((u32)enemyAt->alert) {
            case 0x800:
                lineColour = -0x10000;
                break;
            case 0x400:
                lineColour = -0x3f4000;
                break;
            case 512:
                lineColour = -0xbfc000;
                break;
            case 256:
                lineColour = -0xff0100;
            default:
                lineColour = -1;
            }
            worldX = (float)(s16)(enemyAt->x >> 12);
            thisPlaceY = (float)(s16)(enemyAt->y >> 12);
            worldZ = (float)(s16)(enemyAt->z >> 12);
            gapXHere = worldX - (float)(playerSubX >> 12);
            myGapY = thisPlaceY - (float)(playerSubY >> 12);
            gapZHeld = worldZ - (float)(playerSubZ >> 12);
            gapXHere *= gapXHere;
            myGapY *= myGapY;
            gapZHeld *= gapZHeld;
            distanceNow = sqrt(gapXHere + myGapY + gapZHeld);
            PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)ownViewMatrix);
            MakePointToScreenMatrix((int)ownViewMatrix, (int)theScreenMatrix);
            TransformPointToClip((int)theScreenMatrix, (int)&worldX, (int)&curMiddleX);
            if (middleWValue > 0.0) {
                perDepth = 1.0f / middleWValue;
                curMiddleX *= perDepth;
                middleYUsed *= perDepth;
                middleZHere *= perDepth;
                rangeStep = (int)(distanceNow / 100.0f);
                if (rangeStep < 1) {
                    rangeStep = 1;
                }
                if (rangeStep > 5) {
                    rangeStep = 8;
                }
                frameSizeHere = 1 - rangeStep + 8;
                lower_left_x_held = curMiddleX;
                thisLowerLeftY = middleYUsed;
                theLowerLeftZ = *(int *)&middleZHere;
                lowerLeftW = *(int *)&middleWValue;
                ownLowerRightX = lower_left_x_held;
                theLowerRightY = thisLowerLeftY;
                lowerRightZ = theLowerLeftZ;
                ownLowerRightW = lowerLeftW;
                upper_right_x = ownLowerRightX;
                upperRightYHere = theLowerRightY;
                curUpperRightZ = lowerRightZ;
                upperRightWNow = ownLowerRightW;
                upperLeftX = upper_right_x;
                theUpperLeftY = upperRightYHere;
                upperLeftZUsed = curUpperRightZ;
                upperLeftW = upperRightWNow;
                upperLeftX -= (float)frameSizeHere;
                theUpperLeftY -= (float)frameSizeHere;
                upper_right_x = (float)frameSizeHere + upper_right_x;
                upperRightYHere -= (float)frameSizeHere;
                ownLowerRightX = (float)frameSizeHere + ownLowerRightX;
                theLowerRightY = (float)frameSizeHere + theLowerRightY;
                lower_left_x_held -= (float)frameSizeHere;
                thisLowerLeftY = (float)frameSizeHere + thisLowerLeftY;
                if (ReserveSpriteLines(4, subLineList)) {
                    curTopStart = subLineList->currentVertices;
                    *(int *)&curTopStart->x = *(int *)&upperLeftX;
                    *(int *)&curTopStart->y = *(int *)&theUpperLeftY;
                    curTopStart->z = upperLeftZUsed;
                    curTopStart->rhw = upperLeftW;
                    curTopStart->colour = lineColour;
                    topEnd = subLineList->currentVertices + 1;
                    *(int *)&topEnd->x = *(int *)&upper_right_x;
                    *(int *)&topEnd->y = *(int *)&upperRightYHere;
                    topEnd->z = curUpperRightZ;
                    topEnd->rhw = upperRightWNow;
                    topEnd->colour = lineColour;
                    rightFrom = subLineList->currentVertices + 2;
                    *(int *)&rightFrom->x = *(int *)&upper_right_x;
                    *(int *)&rightFrom->y = *(int *)&upperRightYHere;
                    rightFrom->z = curUpperRightZ;
                    rightFrom->rhw = upperRightWNow;
                    rightFrom->colour = lineColour;
                    thisRightTo = subLineList->currentVertices + 3;
                    *(int *)&thisRightTo->x = *(int *)&ownLowerRightX;
                    *(int *)&thisRightTo->y = *(int *)&theLowerRightY;
                    thisRightTo->z = lowerRightZ;
                    thisRightTo->rhw = ownLowerRightW;
                    thisRightTo->colour = lineColour;
                    thisBottomStart = subLineList->currentVertices + 4;
                    *(int *)&thisBottomStart->x = *(int *)&ownLowerRightX;
                    *(int *)&thisBottomStart->y = *(int *)&theLowerRightY;
                    thisBottomStart->z = lowerRightZ;
                    thisBottomStart->rhw = ownLowerRightW;
                    thisBottomStart->colour = lineColour;
                    theBottomEnd = subLineList->currentVertices + 5;
                    *(int *)&theBottomEnd->x = *(int *)&lower_left_x_held;
                    *(int *)&theBottomEnd->y = *(int *)&thisLowerLeftY;
                    theBottomEnd->z = theLowerLeftZ;
                    theBottomEnd->rhw = lowerLeftW;
                    theBottomEnd->colour = lineColour;
                    leftStart = subLineList->currentVertices + 6;
                    *(int *)&leftStart->x = *(int *)&lower_left_x_held;
                    *(int *)&leftStart->y = *(int *)&thisLowerLeftY;
                    leftStart->z = theLowerLeftZ;
                    leftStart->rhw = lowerLeftW;
                    leftStart->colour = lineColour;
                    thisLeftEnd = subLineList->currentVertices + 7;
                    *(int *)&thisLeftEnd->x = *(int *)&upperLeftX;
                    *(int *)&thisLeftEnd->y = *(int *)&theUpperLeftY;
                    thisLeftEnd->z = upperLeftZUsed;
                    thisLeftEnd->rhw = upperLeftW;
                    thisLeftEnd->colour = lineColour;
                }
            }
        }
    } while ((u32)(*(int *)&enemyAt += 112) < (u32)seaMapFive);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws an upright line from the bottom of the sea to every live enemy that is in
 *      range and alerted, with a tick at each step, to show its depth.
 * HOW: Begins at the depth 1024, the bottom, and rises in steps of 64 until the enemy's depth.
 *      Each step projects its two ends and adds the line between them and a short one to the
 *      side at the upper end. The colour follows the alert level; the lowest level falls
 *      through to the default's colour.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007851B0 ff7 DrawEnemyDepthLines */
void DrawEnemyDepthLines(void)
{
    ScreenVertex *theTickEnd;
    ScreenVertex *tickStartKept;
    ScreenVertex *lineEnd;
    ScreenVertex *myLineStart;
    float ownPerDepth;
    int point;
    int lowerX;
    float fromYNow;
    int oneFromZ;
    int upperX;
    int curUpperY;
    int ownToZ;
    float tickXHere;
    float theTickY;
    float theTickZ;
    int thisScreenMatrix[16];
    u32 enemyDepth;
    int viewMatrix[16];
    u32 curDepth;
    EnemySub *foe;
    float lowerClipXHere;
    float fromClipY;
    float fromClipZ;
    float lowerClipWHeld;
    int upperClipXWord;
    int ownUpperClipY;
    int upperClipZWord;
    float upperClipWHere;
    float curTickClipX;
    int tickClipY;
    int tickClipZ;
    float tickClipW;
    int lineColour;

    lineColour = -1;
    foe = (EnemySub *)enemySubs;
    do {
        if (!(foe->flags & 3)) {
        } else if (!(foe->flags & 0x10)) {
        } else if (!(foe->alert & 0xf00)) {
        } else {
            PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)viewMatrix);
            MakePointToScreenMatrix((int)viewMatrix, (int)thisScreenMatrix);
            curDepth = 0x400;
            enemyDepth = foe->y >> 12;
            tickXHere = (float)(foe->x >> 12);
            upperX = *(int *)&tickXHere;
            lowerX = upperX;
            theTickZ = (float)(foe->z >> 12);
            ownToZ = *(int *)&theTickZ;
            oneFromZ = ownToZ;
            switch ((u32)foe->alert) {
            case 0x800:
                lineColour = -0x10000;
                break;
            case 0x400:
                lineColour = -0x3f4000;
                break;
            case 512:
                lineColour = -0xbfc000;
                break;
            case 256:
                lineColour = -0xff0100;
            default:
                lineColour = -1;
            }
            while (curDepth > enemyDepth) {
                fromYNow = (float)curDepth;
                curDepth -= 64;
                if (curDepth <= enemyDepth) {
                    curDepth = enemyDepth;
                }
                theTickY = (float)curDepth;
                curUpperY = *(int *)&theTickY;
                TransformPointToClip((int)thisScreenMatrix, (int)&lowerX, (int)&lowerClipXHere);
                if (lowerClipWHeld > 0.0f) {
                    TransformPointToClip((int)thisScreenMatrix, (int)&upperX, (int)&upperClipXWord);
                    if (upperClipWHere > 0.0f) {
                        TransformPointToClip((int)thisScreenMatrix, (int)&tickXHere, (int)&curTickClipX);
                        if (tickClipW > 0.0f) {
                            curTickClipX = 2.0f * tickClipW + curTickClipX;
                            for (point = 0; point < 3; point++) {
                                ownPerDepth = 1.0f / *(float *)((char *)&lowerClipWHeld + point * 16);
                                *(float *)((char *)&lowerClipXHere + point * 16) *= ownPerDepth;
                                *(float *)((char *)&fromClipY + point * 16) *= ownPerDepth;
                                *(float *)((char *)&fromClipZ + point * 16) *= ownPerDepth;
                            }
                            if (ReserveSpriteLines(2, subLineList)) {
                                myLineStart = subLineList->currentVertices;
                                *(int *)&myLineStart->x = *(int *)&lowerClipXHere;
                                *(int *)&myLineStart->y = *(int *)&fromClipY;
                                myLineStart->z = *(int *)&fromClipZ;
                                myLineStart->rhw = *(int *)&lowerClipWHeld;
                                myLineStart->colour = lineColour;
                                lineEnd = subLineList->currentVertices + 1;
                                *(int *)&lineEnd->x = upperClipXWord;
                                *(int *)&lineEnd->y = ownUpperClipY;
                                lineEnd->z = upperClipZWord;
                                lineEnd->rhw = *(int *)&upperClipWHere;
                                lineEnd->colour = lineColour;
                                tickStartKept = subLineList->currentVertices + 2;
                                *(int *)&tickStartKept->x = upperClipXWord;
                                *(int *)&tickStartKept->y = ownUpperClipY;
                                tickStartKept->z = upperClipZWord;
                                tickStartKept->rhw = *(int *)&upperClipWHere;
                                tickStartKept->colour = lineColour;
                                theTickEnd = subLineList->currentVertices + 3;
                                *(int *)&theTickEnd->x = *(int *)&curTickClipX;
                                *(int *)&theTickEnd->y = tickClipY;
                                theTickEnd->z = tickClipZ;
                                theTickEnd->rhw = *(int *)&tickClipW;
                                theTickEnd->colour = lineColour;
                            }
                        }
                    }
                }
            }
        }
    } while ((u32)(*(int *)&foe += 112) < (u32)seaMapFive);
}

/* WHAT IT DOES: Sends the lines of the submarine game to the screen.
 * HOW: Starts the solid pass and draws the one list all lines were put into.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00785622 ff7 FlushSubLines */
void FlushSubLines(GraphicsState *graphics)
{
    StartDrawPass(0, graphics);
    DrawSpriteBlocks(subLineList, graphics);
}
