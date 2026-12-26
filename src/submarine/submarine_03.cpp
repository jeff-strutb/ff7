#include "game.h"

/* WHAT IT DOES: Reads the buttons for the player's submarine: speed, depth, direction,
 *      torpedoes and view.
 * HOW: Two buttons move the setting of the engine through the 19 speeds, of which 9 is a
 *      standstill; the outermost setting on each side only holds while its button is down. Two
 *      others raise or lower the submarine without a turn, not above the least depth and not
 *      into the ground. The arrows tilt it by 4 and turn it by 8 each frame, tilting up to
 *      1008. While it turns the camera stays behind until the gap is 128 in tilt or 256 in
 *      turn, and comes back when the arrows are let go; in the third, the fourth and the extra
 *      view it goes along at once. The steering also makes the submarine lean, in steps from
 *      -16 to 16, by tables. One button goes through four views, another one switches the extra
 *      view on and off. Nothing is read when the stage is over, but a change of the view still
 *      goes on.
 * Entry: nothing.
 * Exit: nothing; the state of the player's submarine and of the camera is changed. */
/* @implements 0x0078E730 ff7 SteerPlayerSub */
void SteerPlayerSub(void)
{
    int extraViewNow;
    int viewWord;
    int rollLean;
    int yawLean;
    int onePitchLean;
    int headingRollWord;
    int headingYaw;
    int thisLevelPitch;
    int yawGapHere;
    int pitchGapHeld;
    int viewRoll;
    int theCameraYaw;
    int turningValue;
    int curCameraPitch;
    int tiltHeld;
    int rollHeld;
    int yaw;
    int newPitch;
    int depthHeld;
    int engineEdge;
    int throttle;
    int buttons;

    if (!subOutcome) {
        buttons = buttonsPressed;
        throttle = playerSubThrottle;
        if (AreButtonsHeld(16)) {
            throttle++;
        }
        if (AreButtonsHeld(64)) {
            throttle--;
        }
        if (throttle > 17) {
            throttle = 17;
        }
        if (throttle < 1) {
            throttle = 1;
        }
        playerSubThrottle = throttle;
        playerSubSpeed = subSpeeds[throttle];
        if (AreButtonsPressed(128)) {
            FirePlayerTorpedo();
        }
        engineEdge = playerSubThrottle;
        if (AreButtonsHeld(16) && engineEdge == 17) {
            engineEdge++;
        }
        if (AreButtonsHeld(64) && engineEdge == 1) {
            engineEdge--;
        }
        playerSubThrottle = engineEdge;
        playerSubSpeed = subSpeeds[engineEdge];
        depthHeld = playerSubY;
        if (AreButtonsHeld(4)) {
            depthHeld -= 0x1000;
        }
        if (AreButtonsHeld(1)) {
            depthHeld += 0x1000;
        }
        if (depthHeld < seaLeastDepth) {
            depthHeld = seaLeastDepth;
        }
        if (depthHeld > 0x400000) {
            depthHeld = 0x400000;
        }
        if (depthHeld < seaCells[playerSubCell].groundDepth << 12) {
            playerSubY = depthHeld;
        }
        newPitch = playerSubPitch;
        yaw = playerSubYaw;
        rollHeld = playerSubRoll;
        if (AreButtonsHeld(0x1000)) {
            newPitch -= 4;
        }
        if (AreButtonsHeld(0x4000)) {
            newPitch += 4;
        }
        if (AreButtonsHeld(0x2000)) {
            yaw += 8;
        }
        if (AreButtonsHeld(0x8000)) {
            yaw -= 8;
        }
        if (newPitch > 0x3f0) {
            newPitch = 0x3f0;
        }
        if (newPitch < -0x3f0) {
            newPitch = -0x3f0;
        }
        if (yaw > 0x800) {
            yaw -= 0x1000;
        }
        if (yaw < -0x800) {
            yaw += 0x1000;
        }
        playerSubPitch = newPitch;
        playerSubYaw = yaw;
        playerSubRoll = rollHeld;
        curCameraPitch = subCameraPitch;
        theCameraYaw = subCameraYaw;
        viewRoll = subCameraRoll;
        turningValue = 0;
        tiltHeld = 0;
        if (AreButtonsHeld(0x1000)) {
            tiltHeld = 1;
            curCameraPitch -= 4;
        }
        if (AreButtonsHeld(0x4000)) {
            tiltHeld = 1;
            curCameraPitch += 4;
        }
        if (AreButtonsHeld(0x2000)) {
            turningValue = 1;
            theCameraYaw += 8;
        }
        if (AreButtonsHeld(0x8000)) {
            turningValue = 1;
            theCameraYaw -= 8;
        }
        if (curCameraPitch > 0x3f0) {
            curCameraPitch = 0x3f0;
        }
        if (curCameraPitch < -0x3f0) {
            curCameraPitch = -0x3f0;
        }
        if (theCameraYaw > 0x800) {
            theCameraYaw -= 0x1000;
        }
        if (theCameraYaw < -0x800) {
            theCameraYaw += 0x1000;
        }
        if (subViewNumber != 3 && (subViewNumber != 2 && !subExtraView)) {
            pitchGapHeld = subCameraPitch - playerSubPitch;
            if (tiltHeld) {
                if (pitchGapHeld <= -128) {
                    pitchGapHeld = -128;
                    subCameraPitch = curCameraPitch;
                } else if (pitchGapHeld >= 128) {
                    pitchGapHeld = 128;
                    subCameraPitch = curCameraPitch;
                }
            } else if (pitchGapHeld < 0) {
                subCameraPitch += 4;
            } else if (pitchGapHeld > 0) {
                subCameraPitch -= 4;
            }
            yawGapHere = subCameraYaw - playerSubYaw;
            if (yawGapHere >= 512) {
                yawGapHere -= 0x1000;
            }
            if (yawGapHere <= -512) {
                yawGapHere += 0x1000;
            }
            if (turningValue) {
                if (yawGapHere <= -256) {
                    yawGapHere = -256;
                    subCameraYaw = theCameraYaw;
                } else if (yawGapHere >= 256) {
                    yawGapHere = 256;
                    subCameraYaw = theCameraYaw;
                }
            } else if (yawGapHere < 0) {
                subCameraYaw += 8;
            } else if (yawGapHere > 0) {
                subCameraYaw -= 8;
            }
        } else {
            subCameraPitch = curCameraPitch;
            subCameraYaw = theCameraYaw;
        }
        subCameraRoll = viewRoll;
        thisLevelPitch = playerCoursePitch;
        headingYaw = playerCourseYaw;
        headingRollWord = playerCourseRoll;
        if (AreButtonsHeld(0x2000)) {
            headingYaw += 8;
        }
        if (AreButtonsHeld(0x8000)) {
            headingYaw -= 8;
        }
        if (headingYaw > 0x800) {
            headingYaw -= 0x1000;
        }
        if (headingYaw < -0x800) {
            headingYaw += 0x1000;
        }
        playerCoursePitch = thisLevelPitch;
        playerCourseYaw = headingYaw;
        playerCourseRoll = headingRollWord;
        onePitchLean = steeringPitchStep;
        yawLean = steeringYawStep;
        rollLean = steeringRollStep;
        if (!viewLeans || playerSubThrottle == 9) {
            buttons &= ~0xf000;
        }
        if (buttons & 0x1000) {
            onePitchLean++;
        } else if (buttons & 0x4000) {
            onePitchLean--;
        } else {
            if (onePitchLean > 0) {
                onePitchLean--;
            }
            if (onePitchLean < 0) {
                onePitchLean++;
            }
        }
        if (buttons & 0x2000) {
            yawLean--;
            rollLean++;
        } else if (buttons & 0x8000) {
            yawLean++;
            rollLean--;
        } else {
            if (yawLean > 0) {
                yawLean--;
            }
            if (yawLean < 0) {
                yawLean++;
            }
            if (rollLean > 0) {
                rollLean--;
            }
            if (rollLean < 0) {
                rollLean++;
            }
        }
        if (onePitchLean < -16) {
            onePitchLean = -16;
        }
        if (yawLean < -16) {
            yawLean = -16;
        }
        if (rollLean < -16) {
            rollLean = -16;
        }
        if (onePitchLean > 16) {
            onePitchLean = 16;
        }
        if (yawLean > 16) {
            yawLean = 16;
        }
        if (rollLean > 16) {
            rollLean = 16;
        }
        steeringPitchStep = onePitchLean;
        steeringYawStep = yawLean;
        steeringRollStep = rollLean;
        cameraLeanPitch = cameraPitchLeans[onePitchLean];
        cameraLeanYaw = cameraYawLeans[yawLean];
        cameraLeanRoll = cameraRollLeans[rollLean];
        playerSubRoll = playerSubLeans[rollLean];
        viewWord = subViewNumber;
        if (AreButtonsPressed(2)) {
            viewWord++;
            if (viewWord > 3) {
                viewWord = 0;
            }
            StartSubViewChange(viewWord);
            viewIsChanging = 1;
            subExtraView = 0;
            subViewNumber = viewWord;
        } else {
            if (AreButtonsPressed(8)) {
                extraViewNow = subExtraView ^ 1;
                subExtraView = extraViewNow;
                if (extraViewNow == 1) {
                    viewWord = 4;
                }
                StartSubViewChange(viewWord);
                viewIsChanging = 1;
            }
        }
    }
    if (viewIsChanging) {
        MoveSubView();
    }
}

/* WHAT IT DOES: Begins the change to another view of the player's submarine.
 * HOW: For tilt, turn, roll, distance and length of the projection the start is the present
 *      value and the end that of the new view; the angles take the shorter way round. Where
 *      only one of the two views keeps level, the camera's own tilt is put into the start value
 *      so that nothing jumps. The change takes 16 frames. The settings for steering, torpedoes
 *      and sonar are those of the new view at once.
 * Entry: the number of the view, 0 to 4.
 * Exit: nothing; the change of the view is prepared, the caller sets it going. */
/* @implements 0x0078EF0A ff7 StartSubViewChange */
void StartSubViewChange(int view)
{
    int target;
    int start;
    int gap;

    start = subViewPitch;
    if (!viewKeepsLevel && subViews[view].keepsLevel) {
        start += subCameraPitch;
    } else if (viewKeepsLevel && !subViews[view].keepsLevel) {
        start -= subCameraPitch;
    }
    viewStartPitch = start;
    target = subViews[view].rotation;
    viewEndPitch = target;
    gap = (target + 0x1000 & 0xfff) - (start + 0x1000 & 0xfff);
    if (gap > 0x800) {
        gap -= 0x1000;
    }
    if (gap < -0x800) {
        gap += 0x1000;
    }
    viewChangePitch = gap;
    start = subViewYaw;
    viewStartYaw = start;
    target = subViews[view].yaw;
    viewEndYaw = target;
    gap = (target + 0x1000 & 0xfff) - (start + 0x1000 & 0xfff);
    if (gap > 0x800) {
        gap -= 0x1000;
    }
    if (gap < -0x800) {
        gap += 0x1000;
    }
    viewChangeYaw = gap;
    start = subViewRoll;
    viewStartRoll = start;
    target = subViews[view].roll;
    viewEndRoll = target;
    gap = (target + 0x1000 & 0xfff) - (start + 0x1000 & 0xfff);
    if (gap > 0x800) {
        gap -= 0x1000;
    }
    if (gap < -0x800) {
        gap += 0x1000;
    }
    viewChangeRoll = gap;
    start = subCameraOffset;
    viewStartOffset = *(s16 *)&start;
    target = subViews[view].cameraDistance;
    viewEndOffset = *(s16 *)&target;
    viewChangeOffset = (s16)(target - start);
    start = subViewLength;
    viewStartLength = *(s16 *)&start;
    target = subViews[view].viewLength;
    viewEndLength = *(s16 *)&target;
    viewChangeLength = (s16)(target - start);
    viewProgress = 0;
    viewProgressStep = 256;
    viewLeans = subViews[view].leans;
    viewKeepsLevel = subViews[view].keepsLevel;
    torpedoStartSide = subViews[view].torpedoSide;
    torpedoStartDown = subViews[view].torpedoDown;
    sonarRange = subViews[view].sonarRange;
    sonarRingWidth = subViews[view].ringWidth;
    sonarRingStep = subViews[view].ringStep;
}

/* WHAT IT DOES: Moves a change of the view on by one frame.
 * HOW: Each value is its start plus the part of its difference that has been reached, 4096
 *      being the whole. At the end the values are set to those of the new view and the change
 *      is over. When the stage is over the farthest depth that is seen comes nearer by a
 *      fiftieth with each frame, so the sea fades from sight.
 * Entry: nothing.
 * Exit: nothing; the view is changed. */
/* @implements 0x0078F1F3 ff7 MoveSubView */
void MoveSubView(void)
{
    int rollPart;
    int turnPart;
    int tiltPart;
    int progress;
    GraphicsState *oneGraphics;

    if (subOutcome) {
        oneGraphics = GetGraphicsState();
        oneGraphics->farPlane -= oneGraphics->farPlane / 50.0f;
    }
    if (viewProgress < 0x1000) {
        progress = viewProgress;
        tiltPart = viewChangePitch;
        turnPart = viewChangeYaw;
        rollPart = viewChangeRoll;
        tiltPart *= progress;
        turnPart *= progress;
        rollPart *= progress;
        subViewPitch = viewStartPitch + (tiltPart >> 12);
        subViewYaw = viewStartYaw + (turnPart >> 12);
        subViewRoll = viewStartRoll + (rollPart >> 12);
        tiltPart = viewChangeOffset;
        turnPart = viewChangeLength;
        tiltPart *= progress;
        turnPart *= progress;
        subCameraOffset = viewStartOffset + (tiltPart >> 12);
        subViewLength = viewStartLength + (turnPart >> 12);
        viewProgress += viewProgressStep;
    } else {
        subViewPitch = viewEndPitch;
        subViewYaw = viewEndYaw;
        subViewRoll = viewEndRoll;
        subCameraOffset = viewEndOffset;
        subViewLength = viewEndLength;
        viewProgress = 0;
        viewIsChanging = 0;
    }
}

/* WHAT IT DOES: Moves the player's submarine on by one frame, tests it against the ground, the
 *      edge and the mines, and loads the tubes.
 * HOW: Works out its three vectors and the new place. The edge of the map stops it. Ground in
 *      the way stops it too and brings a tilt downwards back to level by 16 a frame; the least
 *      depth holds it and does the same with a tilt upwards. A mine in its own cell that it
 *      touches costs 2048 of the hull, shakes the picture by six hits and blows up. Then twelve
 *      points around the hull are tested; the four points at the slanted corners count for
 *      mines only. The result gives the bits for the warnings. An empty tube starts to load and
 *      a loading one gets nearer to being ready. The place straight below the player at the
 *      bottom is worked out as well, but nothing reads it.
 * Entry: nothing.
 * Exit: nothing; the state of the player's submarine is changed. */
/* @implements 0x0078F376 ff7 MovePlayerSub */
void MovePlayerSub(void)
{
    int theTimeLeft;
    u32 myTubeState;
    int tubeIndex;
    int myRightY;
    int thisSideX;
    int rightZ;
    int thisDownY;
    int curDownX;
    int keelZ;
    int aheadZ;
    int theAheadY;
    int myAheadX;
    int touched;
    int damage;
    int shake;
    int curMineGap;
    int cellRow;
    int column;
    int cellKept;
    int belowZ;
    int oneSlope;
    int belowY;
    int thisBelowX;
    int thisNewCell;
    int groundDepth;
    int topDepthKept;
    int newZ;
    int newYKept;
    int oneNewX;
    int speedHere;

    GetSubAheadVector((PsxShortVector *)&playerSubPitch, (PsxShortVector *)&playerSubAheadX);
    GetPlayerSubAxes((PsxShortVector *)&playerSubPitch, (PlayerSubAxes *)&playerSubSideX);
    GetSubAheadVector((PsxShortVector *)&playerCoursePitch, (PsxShortVector *)&courseAheadX);
    subWarnings = 0;
    oneNewX = playerSubAheadX;
    newYKept = playerSubAheadY;
    newZ = playerSubAheadZ;
    speedHere = playerSubSpeed;
    oneNewX = (oneNewX * speedHere >> 12) + playerSubX;
    newYKept = (newYKept * speedHere >> 12) + playerSubY;
    newZ = (newZ * speedHere >> 12) + playerSubZ;
    thisNewCell = (0x800 - (newZ >> 12)) / 64 * 64 + ((oneNewX >> 12) + 0x800) / 64;
    groundDepth = seaCells[thisNewCell].groundDepth << 12;
    topDepthKept = seaLeastDepth;
    if (oneNewX < -0x800000 || (oneNewX > 0x800000 || (newZ < -0x800000 || newZ > 0x800000))) {
        subWarnings |= 2;
    } else if (newYKept >= groundDepth) {
        if (playerSubPitch < 0) {
            if (playerSubPitch <= -16) {
                playerSubPitch += 16;
                subCameraPitch += 16;
            } else {
                playerSubPitch = 0;
                subCameraPitch = playerSubPitch;
            }
        }
        subWarnings |= 2;
    } else if (newYKept < topDepthKept) {
        if (playerSubPitch > 0) {
            if (playerSubPitch >= 16) {
                playerSubPitch -= 16;
                subCameraPitch -= 16;
            } else {
                playerSubPitch = 0;
                subCameraPitch = playerSubPitch;
            }
        }
        playerSubX = oneNewX;
        playerSubY = topDepthKept;
        playerSubZ = newZ;
    } else {
        playerSubX = oneNewX;
        playerSubY = newYKept;
        playerSubZ = newZ;
    }
    thisBelowX = courseAheadX;
    belowY = courseAheadY;
    belowZ = courseAheadZ;
    belowZ = 0;
    thisBelowX = belowZ;
    belowY = 0x410000 - playerSubY >> 12;
    oneSlope = -playerCoursePitch % 0x1000;
    if (oneSlope > 0 && oneSlope < 0x400) {
        oneSlope = PsxSin(oneSlope);
        if (oneSlope) {
            oneSlope = (0x410000 - playerSubY) / oneSlope;
            if (oneSlope < 0x7fff) {
                thisBelowX *= oneSlope;
                belowY *= oneSlope;
                belowZ *= oneSlope;
            }
        }
    }
    thisBelowX = (playerSubX >> 12) + thisBelowX;
    belowY = (playerSubY >> 12) + belowY;
    belowZ = (playerSubZ >> 12) + belowZ;
    belowPlayerX = thisBelowX;
    belowPlayerY = belowY;
    belowPlayerZ = belowZ;
    column = playerSubX >> 12;
    cellRow = playerSubZ >> 12;
    column = (column + 0x800) / 64;
    if (column < 0) {
        column = 0;
    }
    if (column >= 64) {
        column = 63;
    }
    cellRow = (0x800 - cellRow) / 64;
    if (cellRow < 0) {
        cellRow = 0;
    }
    if (cellRow >= 64) {
        cellRow = 63;
    }
    cellKept = cellRow * 64 + column;
    playerSubCell = cellKept;
    if (seaCells[cellKept].flags & 0x2000 && !(seaCells[cellKept].flags & 0x8000)) {
        damage = 0;
        shake = 0;
        curMineGap = (playerSubY >> 12) - seaCells[cellKept].mineDepth;
        if (curMineGap > -64 && curMineGap < 0) {
            seaCells[cellKept].flags |= 0x8080;
            damage = 0x800;
            shake = subShakeStep * 6;
            playerSubHull -= damage;
            subShake += shake;
            RunSoundCommand(43, 64, 553, 0, 0, 0, 0, 0, 0);
        }
    }
    touched = 0;
    myAheadX = playerSubAheadX;
    theAheadY = playerSubAheadY;
    aheadZ = playerSubAheadZ;
    curDownX = playerSubDownX;
    thisDownY = playerSubDownY;
    keelZ = playerSubDownZ;
    touched |= TestPlayerSubPoint(myAheadX + curDownX, theAheadY + thisDownY, aheadZ + keelZ);
    touched |= TestPlayerSubPoint(myAheadX - curDownX, theAheadY - thisDownY, aheadZ - keelZ);
    touched |= TestPlayerSubPoint(-myAheadX + curDownX, -theAheadY + thisDownY, -aheadZ + keelZ);
    touched |= TestPlayerSubPoint(-myAheadX - curDownX, -theAheadY - thisDownY, -aheadZ - keelZ);
    touched &= ~0x1;
    touched |= TestPlayerSubPoint(myAheadX, theAheadY, aheadZ);
    touched |= TestPlayerSubPoint(myAheadX * 2, theAheadY * 2, aheadZ * 2);
    touched |= TestPlayerSubPoint(-myAheadX, -theAheadY, -aheadZ);
    touched |= TestPlayerSubPoint(-myAheadX * 2, -theAheadY * 2, -aheadZ * 2);
    thisSideX = playerSubSideX;
    myRightY = playerSubSideY;
    rightZ = playerSubSideZ;
    touched |= TestPlayerSubPoint((myAheadX + thisSideX) / 2, (theAheadY + myRightY) / 2, (aheadZ + rightZ) / 2);
    touched |= TestPlayerSubPoint((myAheadX - thisSideX) / 2, (theAheadY - myRightY) / 2, (aheadZ - rightZ) / 2);
    touched |= TestPlayerSubPoint((-myAheadX + thisSideX) / 2, (-theAheadY + myRightY) / 2, (-aheadZ + rightZ) / 2);
    touched |= TestPlayerSubPoint((-myAheadX - thisSideX) / 2, (-theAheadY - myRightY) / 2, (-aheadZ - rightZ) / 2);
    subWarnings |= touched;
    tubeIndex = 0;
    do {
        myTubeState = playerTubes[tubeIndex];
        switch (myTubeState >> 16 << 16) {
        case 0:
            myTubeState = tubeLoadTime | 0x10000;
            break;
        case 0x10000:
            theTimeLeft = myTubeState & 0xffff;
            theTimeLeft--;
            if (theTimeLeft <= 0) {
                myTubeState = 0x20000;
            } else {
                myTubeState = theTimeLeft & 0xffff | 0x10000;
            }
        }
    } while (playerTubes[tubeIndex] = myTubeState, (++tubeIndex) < 4);
}

/* WHAT IT DOES: Works out the vector ahead that belongs to a tilt and a turn.
 * HOW: Sines and cosines of the two angles; the depth grows downwards, so a tilt upwards makes
 *      the second part negative. The roll does not matter.
 * Entry: the angles; the place for the vector, whose parts are numbers of 1/4096.
 * Exit: nothing. */
/* @implements 0x0078FB19 ff7 GetSubAheadVector */
void GetSubAheadVector(PsxShortVector *angles, PsxShortVector *ahead)
{
    s16 yawSine;
    s16 yawCosine;
    s16 pitchSine;
    s16 cosTilt;

    pitchSine = PsxSin(angles->x);
    cosTilt = PsxCos(angles->x);
    yawSine = PsxSin(angles->y);
    yawCosine = PsxCos(angles->y);
    ahead->x = cosTilt * yawSine >> 12;
    ahead->y = -pitchSine;
    ahead->z = cosTilt * yawCosine >> 12;
}

/* WHAT IT DOES: Tells whether one point around the player's submarine touches the ground or a
 *      mine.
 * HOW: The point is the player's place plus 64 times the given vector. Its cell is held inside
 *      the map. A mine counts when it has not blown up and the point is less than 64 above its
 *      lower edge. The player's own cell is worked out too, but not used.
 * Entry: the vector from the player to the point, in numbers of 1/4096.
 * Exit: bit 0 for the ground, bit 2 for a mine. */
/* @implements 0x0078FBA7 ff7 TestPlayerSubPoint */
int TestPlayerSubPoint(int pointX, int pointY, int pointZ)
{
    int theMineGap;
    int playerColumn;
    int ownCellAgain;
    int playerCell;
    int ownRow;
    int ownCell;
    int contacts;

    pointX *= 64;
    pointY *= 64;
    pointZ *= 64;
    pointX += playerSubX;
    pointY += playerSubY;
    pointZ += playerSubZ;
    pointX >>= 12;
    pointY >>= 12;
    pointZ >>= 12;
    pointX = (pointX + 0x800) / 64;
    if (pointX < 0) {
        pointX = 0;
    }
    if (pointX >= 64) {
        pointX = 63;
    }
    pointZ = (0x800 - pointZ) / 64;
    if (pointZ < 0) {
        pointZ = 0;
    }
    if (pointZ >= 64) {
        pointZ = 63;
    }
    ownCell = pointZ * 64 + pointX;
    playerCell = playerSubCell;
    playerColumn = ((playerSubX >> 12) + 0x800) / 64;
    if (playerColumn < 0) {
        playerColumn = 0;
    }
    if (playerColumn >= 64) {
        playerColumn = 63;
    }
    ownRow = (0x800 - (playerSubZ >> 12)) / 64;
    if (ownRow < 0) {
        ownRow = 0;
    }
    if (ownRow >= 64) {
        ownRow = 63;
    }
    ownCellAgain = ownRow * 64 + playerColumn;
    contacts = 0;
    if (seaCells[ownCell].flags & 0x2000 && !(seaCells[ownCell].flags & 0x8000)) {
        theMineGap = pointY - seaCells[ownCell].mineDepth;
        if (theMineGap > -64 && theMineGap < 0) {
            contacts |= 4;
        }
    }
    if (seaCells[ownCell].groundDepth < pointY) {
        contacts |= 1;
    }
    return contacts;
}

/* WHAT IT DOES: Puts the player's submarine to the place it starts a stage from and begins the
 *      first move of the camera.
 * HOW: Places are turned from cells of 64 into fine units. The view that the stage asks for
 *      gives the angles, the distance and the settings for torpedoes and sonar. The camera
 *      begins far away and higher up, its tilt off by 512, and comes in during 128 frames with
 *      one full turn. The table of speeds is multiplied by the factor of the stage and divided
 *      by 16, which works because the table is made anew for each game.
 * Entry: the start of the player.
 * Exit: nothing; the state of the player, the view and the speeds are set. */
/* @implements 0x0078FD76 ff7 PlacePlayerSub */
void PlacePlayerSub(PlayerSubStart *start)
{
    int index;
    int factorHeld;
    int targetWord;
    int from;
    int cellRow;
    int column;
    SubViewAtStart *view;

    playerSubX = start->cellX * 64 << 12;
    playerSubY = start->cellY * 64 << 12;
    playerSubZ = start->cellZ * 64 << 12;
    playerSubHull = start->hull;
    playerSubPitch = start->pitch;
    subCameraPitch = playerSubPitch;
    playerSubYaw = start->yaw;
    subCameraYaw = playerSubYaw;
    playerSubRoll = start->roll;
    subCameraRoll = playerSubRoll;
    playerCourseYaw = start->yaw;
    subViewNumber = start->viewNumber;
    subExtraView = 0;
    view = (SubViewAtStart *)&subViews[start->viewNumber];
    subViewPitch = view->pitch;
    subViewYaw = view->yaw;
    subViewRoll = view->roll;
    subCameraOffset = view->cameraDistance;
    viewLeans = view->leans;
    subViewLength = view->viewLength;
    torpedoStartSide = view->torpedoSide;
    torpedoStartDown = view->torpedoDown;
    sonarRange = view->sonarRange;
    sonarRingWidth = view->ringWidth;
    sonarRingStep = view->ringStep;
    column = playerSubX >> 12;
    cellRow = playerSubZ >> 12;
    column = (column + 0x800) / 64;
    cellRow = (0x800 - cellRow) / 64;
    playerSubCell = cellRow * 64 + column;
    playerSubSpeed = subSpeeds[playerSubThrottle];
    playerSubModel = (SubModelShape *)(start->modelNumber * 16 + (int)subModelShapes);
    from = subViewPitch - 512;
    viewStartPitch = from;
    targetWord = subViewPitch;
    viewEndPitch = targetWord;
    viewChangePitch = 512;
    from = subViewYaw;
    viewStartYaw = from;
    targetWord = subViewYaw;
    viewEndYaw = targetWord;
    viewChangeYaw = 0x1000;
    from = subViewRoll;
    viewStartRoll = from;
    targetWord = subViewRoll;
    viewEndRoll = targetWord;
    viewChangeRoll = 0;
    from = 0x800;
    viewStartOffset = *(s16 *)&from;
    targetWord = subCameraOffset;
    viewEndOffset = *(s16 *)&targetWord;
    viewChangeOffset = (s16)(targetWord - from);
    from = 0x800;
    viewStartLength = *(s16 *)&from;
    targetWord = subViewLength;
    viewEndLength = *(s16 *)&targetWord;
    viewChangeLength = (s16)(targetWord - from);
    viewProgress = 0;
    viewProgressStep = 32;
    viewIsChanging = 1;
    factorHeld = start->speedFactor;
    for (index = 0; index < 19; index++) {
        subSpeeds[index] = factorHeld * subSpeeds[index] / 16;
    }
}

/* WHAT IT DOES: Works out the three vectors of the player's submarine: to its side, downwards
 *      and ahead.
 * HOW: Rolls the three axes, sends them through the matrix for the tilt and then through the
 *      one for the turn. One matrix serves for both.
 * Entry: the angles; the place for the three vectors, whose parts are numbers of 1/4096.
 * Exit: nothing. */
/* @implements 0x007900A1 ff7 GetPlayerSubAxes */
void GetPlayerSubAxes(PsxShortVector *angles, PlayerSubAxes *axes)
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

/* WHAT IT DOES: Draws an upright white line from the ground to the player's submarine, with a
 *      tick at each step, to show how far below the ground lies.
 * HOW: Begins at the depth of the ground in the player's cell. The first step is as long as the
 *      odd part over a multiple of 64, which can be nothing; the others are 64 at most. Each
 *      step projects its two ends and adds the line between them and a short one to the side at
 *      the upper end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079032E ff7 DrawPlayerDepthLine */
void DrawPlayerDepthLine(void)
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
    float tickZHere;
    int fullMatrixLocal[16];
    int stepLength;
    int theDepth;
    int endDepthUsed;
    int thisViewMatrix[16];
    float theLowerClipX;
    float lowerClipY;
    float lowerClipZUsed;
    float lowerClipWVar;
    int upperClipX;
    int toClipY;
    int myToClipZ;
    float upperClipW;
    float theTickClipX;
    int tickClipY;
    int tickClipZ;
    float tickClipW;
    int lineColour;

    lineColour = -1;
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)thisViewMatrix);
    MakePointToScreenMatrix((int)thisViewMatrix, (int)fullMatrixLocal);
    tickXHere = (float)(playerSubX >> 12);
    upperX = *(int *)&tickXHere;
    lowerX = upperX;
    tickZHere = (float)(playerSubZ >> 12);
    ownToZ = *(int *)&tickZHere;
    oneFromZ = ownToZ;
    theDepth = seaCells[playerSubCell].depth;
    endDepthUsed = playerSubY >> 12;
    stepLength = theDepth % 64;
    if (theDepth - stepLength < endDepthUsed) {
        stepLength = theDepth - endDepthUsed;
    }
    while (theDepth > endDepthUsed) {
        fromYNow = (float)theDepth;
        theDepth -= stepLength;
        stepLength = theDepth - endDepthUsed;
        if (stepLength > 64) {
            stepLength = 64;
        }
        if (theDepth <= endDepthUsed) {
            theDepth = endDepthUsed;
        }
        theTickY = (float)theDepth;
        curUpperY = *(int *)&theTickY;
        TransformPointToClip((int)fullMatrixLocal, (int)&lowerX, (int)&theLowerClipX);
        if (lowerClipWVar > 0.0f) {
            TransformPointToClip((int)fullMatrixLocal, (int)&upperX, (int)&upperClipX);
            if (upperClipW > 0.0f) {
                TransformPointToClip((int)fullMatrixLocal, (int)&tickXHere, (int)&theTickClipX);
                if (tickClipW > 0.0f) {
                    theTickClipX = 2.0f * tickClipW + theTickClipX;
                    for (point = 0; point < 3; point++) {
                        ownPerDepth = 1.0f / *(float *)((char *)&lowerClipWVar + point * 16);
                        *(float *)((char *)&theLowerClipX + point * 16) *= ownPerDepth;
                        *(float *)((char *)&lowerClipY + point * 16) *= ownPerDepth;
                        *(float *)((char *)&lowerClipZUsed + point * 16) *= ownPerDepth;
                    }
                    if (ReserveSpriteLines(2, subLineList)) {
                        myLineStart = subLineList->currentVertices;
                        *(int *)&myLineStart->x = *(int *)&theLowerClipX;
                        *(int *)&myLineStart->y = *(int *)&lowerClipY;
                        myLineStart->z = *(int *)&lowerClipZUsed;
                        myLineStart->rhw = *(int *)&lowerClipWVar;
                        myLineStart->colour = lineColour;
                        lineEnd = subLineList->currentVertices + 1;
                        *(int *)&lineEnd->x = upperClipX;
                        *(int *)&lineEnd->y = toClipY;
                        lineEnd->z = myToClipZ;
                        lineEnd->rhw = *(int *)&upperClipW;
                        lineEnd->colour = lineColour;
                        tickStartKept = subLineList->currentVertices + 2;
                        *(int *)&tickStartKept->x = upperClipX;
                        *(int *)&tickStartKept->y = toClipY;
                        tickStartKept->z = myToClipZ;
                        tickStartKept->rhw = *(int *)&upperClipW;
                        tickStartKept->colour = lineColour;
                        theTickEnd = subLineList->currentVertices + 3;
                        *(int *)&theTickEnd->x = *(int *)&theTickClipX;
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
