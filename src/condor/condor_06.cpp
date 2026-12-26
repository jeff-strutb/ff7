#include "game.h"

/* WHAT IT DOES: Shows the units that stand at one place side by side and lets the player choose
 *      one.
 * HOW: Rows hold seven units, 32 apart. The list lies at the cursor, or at the target cursor
 *      when an order is given, and is moved to stay in the picture. For each unit the present
 *      place is kept and a step to its place in the row is worked out. Then it runs frames of
 *      its own until the list is closed; while units are chosen the main loop does not run.
 * Entry: none; reads the units that were found at the place.
 * Exit: nothing; fortListAnswer tells whether a unit was chosen. */
/* @implements 0x005FD310 ff7 RunFortUnitList */
void RunFortUnitList(void)
{
    s16 ownListY;
    s16 oneListX;
    s16 index;
    s16 theFirstRowY;
    s16 firstColumnXKept;
    FortListEntry *entry;
    int *foundUnit;
    s16 theTargetY;
    s16 columnX;
    GraphicsState *graphics;
    s16 halfWidth;
    FortListUnit *unitHere;

    entry = (FortListEntry *)fortUnitList;
    foundUnit = (int *)&foundFortUnits[0].unit;
    fortListCount = foundFortUnitCount;
    fortListClosed = 0;
    fortListAnswer = fortListClosed;
    fortListChoice = fortListAnswer;
    if (fortListCount > 7) {
        halfWidth = 96;
        fortListWidth = 256;
        fortListHeight = (fortListCount / 7 + 1) * 32 + 16;
    } else {
        halfWidth = fortListCount / 2 * 32;
        fortListWidth = fortListCount * 32 + 32;
        if (!(fortListCount & 1)) {
            halfWidth -= 16;
            fortListWidth -= 16;
        }
        fortListHeight = 48;
    }
    if (fortCursorMode != 3) {
        oneListX = fortCursorX;
        ownListY = fortCursorY;
    } else {
        oneListX = fortTargetX;
        ownListY = fortTargetY;
    }
    if (oneListX - fortViewX - halfWidth <= 64) {
        oneListX = fortViewX + halfWidth + 64;
    } else if (oneListX + fortListWidth - fortViewX - halfWidth >= 272) {
        oneListX = fortViewX + 320 - fortListWidth + halfWidth + (-8);
    }
    columnX = oneListX - 256 - halfWidth;
    firstColumnXKept = columnX;
    theTargetY = ownListY - 496;
    theFirstRowY = theTargetY;
    fortListX = oneListX - halfWidth - 16;
    fortListY = ownListY - 16;
    for (index = 0; index < fortListCount; index++) {
        unitHere = (FortListUnit *)*foundUnit;
        if (((int)unitHere - (int)&fortUnits[0].flags) / 120 == chosenFortUnit) {
            fortListChoice = index;
        }
        entry->homeX = unitHere->viewX;
        entry->viewX = entry->homeX;
        entry->homeY = unitHere->viewY;
        entry->viewY = entry->homeY;
        entry->homeZ = unitHere->viewZ;
        entry->viewZ = entry->homeZ;
        entry->unit = *foundUnit;
        entry->slot = ((int)unitHere - (int)&fortUnits[0].flags) / 120;
        entry->keptYaw = unitHere->yaw;
        entry->keptFacing = unitHere->facing;
        SetFortStep(unitHere->x, unitHere->y, columnX + 256, theTargetY + 512);
        entry->stepX = fortStepX;
        entry->stepY = fortStepY;
        entry->fractionY = 0;
        entry->fractionX = 0;
        entry->targetX = columnX;
        entry->targetY = theTargetY;
        unitHere->viewZ = fortCameraDistance - 80;
        unitHere->yaw = 0;
        columnX += 32;
        if (index == 6 || index == 13) {
            columnX = firstColumnXKept;
            theTargetY += 32;
        }
        entry++;
        foundUnit += 2;
    }
    fortState = 15;
    fortPaused = 1;
    DimFort();
    fortKeptUnit = chosenFortUnit;
    entry = (FortListEntry *)(fortListChoice * 44 + (int)fortUnitList);
    chosenFortUnit = (entry->unit - (int)&fortUnits[0].flags) / 120;
    SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
    UpdateFortUnitHealth();
    while (!fortListClosed) {
        ReadClockCounter((int)condorFrameStart);
        ControlFortBattle((PsxTurnMatrix *)&fortMapMatrix[0].turn, (int)fortCameraMatrix);
        BeginFortFrame();
        UpdateFortUnitList();
        AnimateFortUnits();
        DrawFortPanels();
        graphics = GetGraphicsState();
        graphics->roundsCounted += 1.0;
        graphics->framesCounted += 1.0;
        ClearScreen(graphics);
        ShowFortListFrame(graphics);
    }
}

/* WHAT IT DOES: Opens the menu of orders for the chosen unit.
 * HOW: Does nothing while units are placed or when none is chosen. Puts the hand to the first
 *      line, dims the map and works out which orders the unit takes.
 * Entry: nothing.
 * Exit: 1 while units are placed, else 0. */
/* @implements 0x005FD7A2 ff7 OpenFortOrders */
s16 OpenFortOrders(void)
{
    if (fortPhase == 1) {
        return 1;
    }
    if (chosenFortUnit != -1) {
        UpdateFortUnitHealth();
        fortCursorMode = 2;
        fortOrderCursor = 0;
        fortMenuHandX = 0xfff8;
        fortHandOffsetX = fortMenuHandX;
        fortMenuHandY = 1;
        fortHandOffsetY = fortMenuHandY;
        DimFort();
        ListFortOrders();
    }
    return 0;
}

/* WHAT IT DOES: Drops the choice of a unit.
 * HOW: Sets the chosen unit to -1 and two values that nothing reads.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD815 ff7 DropFortChoice */
void DropFortChoice(void)
{
    chosenFortUnit = 0xffff;
    fortChoiceScale = 256;
    fortChoiceValue = 0;
}

/* WHAT IT DOES: Ends the menu of orders and lets the player choose a unit again.
 * HOW: Brightens the map, drops the choice and has the unit below the cursor looked for.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD837 ff7 CloseFortOrders */
void CloseFortOrders(void)
{
    fortCursorMode = 1;
    BrightenFort();
    chosenFortUnit = 0xffff;
    fortCursorMoved = 1;
}

/* WHAT IT DOES: Shows the help picture.
 * HOW: Silences the channels, keeps the place of the view and sets it to the upper left corner
 *      for as long as the help is shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD85D ff7 OpenFortHelp */
void OpenFortHelp(void)
{
    PlayFortSound(1, 4);
    PlayFortSound(0, 1);
    PlayFortSound(0, 2);
    PlayFortSound(0, 3);
    fortKeptViewX = fortViewX;
    fortKeptViewY = fortViewY;
    fortState = 14;
    fortViewX = 0;
    fortViewY = 6;
}

/* WHAT IT DOES: Reads the buttons and does with them what the present state of the fort battle
 *      asks for.
 * HOW: Works out newly pressed buttons and those that repeat, after 10 frames and then every 4.
 *      Start, select and the four shoulder buttons held at once ask for a new start. When a
 *      state is set, only that is run. With a notice open, confirm and the square button go to
 *      its unit, cancel and triangle close it. Else confirm chooses a unit, an order or its
 *      target, or asks to place a unit where none stands; cancel goes back or, while units are
 *      placed, opens the question that starts the battle. The cursor snaps to a unit it rests
 *      on. Start opens the pause, select the help, and the shoulder buttons change the speed
 *      from 1 to 4.
 * Entry: the matrix of the map, which is set as the present one at the end, and the matrix of
 *        the camera, which is not used.
 * Exit: the request for this frame: 0 to go on, 1 for a new start, or the request that was
 *        noted. */
/* @implements 0x005FD8C8 ff7 ControlFortBattle */
int ControlFortBattle(PsxTurnMatrix *mapMatrix, int cameraMatrix)
{
    s16 place;
    int request;
    int moves;
    FortUnit *noticeUnit;

    request = 0;
    ReadFortButtons();
    fortButtonsHeld = fortLeftHeld << 15 | fortDownHeld << 14 | fortRightHeld << 13 | fortUpHeld << 12 | fortStartPressed * 0x800 | fortHelpPressed * 256 | fortFastPressed * 128 | fortCancelHeld * 64 | fortOkPressed * 32 | fortTrianglePressed * 16 | fortR1Held * 8 | fortR2Pressed * 2 | fortL1Held * 4 | fortL2Pressed;
    fortButtonsPressed = fortButtonsHeld ^ fortLastButtons;
    fortButtonsPressed &= fortButtonsHeld;
    fortLastButtons = fortButtonsHeld;
    if ((fortButtonsHeld & 0x90f) == 0x90f) {
        request = 1;
    }
    if (fortRequest) {
        request = fortRequest;
    }
    fortButtonsRepeated = 0;
    if (fortButtonsHeld & 0xf00f) {
        if (fortButtonsPressed & 0xf00f) {
            fortRepeatTime = 10;
            fortButtonsRepeated = fortButtonsPressed;
        }
        fortRepeatTime--;
        if (fortRepeatTime < 0) {
            fortRepeatTime = 3;
            fortButtonsRepeated = fortButtonsHeld & 0xf00f;
        }
    } else {
        fortRepeatTime = 10;
    }
    if (fortState) {
        RunFortState();
    } else if (fortNotice) {
        if (fortButtonsPressed & 0xa0) {
            if (fortButtonsPressed & 0x20) {
                fortSkipFight = 0;
            } else {
                fortSkipFight = 1;
            }
            noticeUnit = &fortUnits[fortNoticeUnit];
            SetFortStep(fortCursorX, fortCursorY, noticeUnit->x, noticeUnit->y);
            glideStepX = fortStepX;
            glideStepY = fortStepY;
            fortState = 2;
            StartFortCursorGlide();
        }
        if (fortButtonsPressed & 0x50) {
            fortPaused = 0;
            fortNotice = 0;
            BrightenFort();
            SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
        }
    } else {
        if (fortButtonsPressed & 0x20) {
            switch (fortCursorMode) {
            case 3:
                if (fortPlaceAllowed) {
                    fortPlaceAllowed = 0;
                    PlayFortSound(1, 4);
                    fortListAnswer = 0;
                    GiveFortOrder();
                    if (fortListAnswer != 2) {
                        DropFortChoice();
                        fortPaused = 1;
                        fortOrderMarkTime = 30;
                        fortOrderMarkX = 0xfff8;
                        fortOrderMarkY = -24 - fortOrderMarkTime / 4 % 3;
                        fortState = 3;
                        fortCursorMode = 1;
                        SetFortStep(fortTargetX, fortTargetY, fortCursorX, fortCursorY);
                        glideStepX = fortStepX;
                        glideStepY = fortStepY;
                        StartFortCursorGlide();
                    }
                } else {
                    PlayFortSound(3, 4);
                }
                break;
            case 2:
                PlayFortSound(1, 4);
                PlayFortSound(0, 1);
                PlayFortSound(0, 2);
                PlayFortSound(0, 3);
                ChooseFortOrder();
                break;
            case 1:
                if (chosenFortUnit != -1) {
                    PlayFortSound(1, 4);
                    place = FindFortUnitsAt((FortCursor *)&fortCursorX);
                    if (foundFortUnitCount) {
                        if (foundFortUnitCount == 1) {
                            if (fortUnits[chosenFortUnit].kind < 16) {
                                OpenFortOrders();
                            }
                        } else {
                            RunFortUnitList();
                        }
                    }
                } else {
                    fortLimitGlow = 192;
                    if (fortPlaceAllowed) {
                        fortHireRequest++;
                    } else {
                        PlayFortSound(3, 4);
                    }
                }
            }
        }
        if (fortButtonsPressed & 0x40) {
            if (fortPhase == 1) {
                PlayFortSound(1, 4);
                fortState = 10;
                fortPaused = 1;
                chosenFortUnit = 0xffff;
                DimFort();
                fortHandOffsetY = 16;
                fortHandX = fortViewX + 48;
                fortHandY = fortViewY + fortHandOffsetY + 76;
                fortMessage = 13;
                SetFortUnitTitle(-1, 0);
            } else {
                switch (fortCursorMode) {
                case 2:
                    PlayFortSound(4, 4);
                    fortCursorMode = 1;
                    BrightenFort();
                    break;
                case 3:
                    PlayFortSound(4, 4);
                    fortState = 2;
                    SetFortStep(fortTargetX, fortTargetY, fortCursorX, fortCursorY);
                    glideStepX = fortStepX;
                    glideStepY = fortStepY;
                    StartFortCursorGlide();
                }
            }
        }
        if (fortCursorMode <= 1) {
            fortPlaceAllowed = 0;
            if (fortButtonsHeld & 0xf000) {
                MoveFortCursorByButtons();
                if (fortButtonsHeld & 0x80) {
                    MoveFortCursorByButtons();
                }
                CheckFortPlaceToHire();
                DropFortChoice();
                fortCursorMoved = 1;
            } else {
                fortCursorHoldTime = 0;
                if (fortCursorMoved == 1) {
                    fortCursorMoved = 0;
                    chosenFortUnit = FindFortUnitsAt((FortCursor *)&fortCursorX);
                    UpdateFortUnitHealth();
                    fortSnapX = fortCursorX;
                    fortSnapY = fortCursorY;
                    if (chosenFortUnit != -1 && !fortUnits[chosenFortUnit].flags) {
                        chosenFortUnit = 0xffff;
                    }
                    if (chosenFortUnit != -1) {
                        if (chosenFortUnit >= 20) {
                            fortChosenSide = 1;
                        } else {
                            fortChosenSide = 0;
                        }
                        moves = 0;
                        place = fortUnits[chosenFortUnit].x;
                        if (place < fortSnapX) {
                            moves |= 0x8000;
                        }
                        if (place > fortSnapX) {
                            moves |= 0x2000;
                        }
                        place = fortUnits[chosenFortUnit].y;
                        if (place < fortSnapY) {
                            moves |= 0x1000;
                        }
                        if (place > fortSnapY) {
                            moves |= 0x4000;
                        }
                        fortSnapX = fortCursorX;
                        fortSnapY = fortCursorY;
                        if (moves) {
                            MoveFortCursor(moves);
                        }
                        fortCursorX = fortUnits[chosenFortUnit].x;
                        fortCursorY = fortUnits[chosenFortUnit].y;
                    }
                }
                CheckFortPlaceToHire();
                if (chosenFortUnit != -1) {
                    fortSnapX = fortCursorX;
                    fortSnapY = fortCursorY;
                    moves = 0;
                    place = fortUnits[chosenFortUnit].x;
                    if (place < fortSnapX) {
                        moves |= 0x8000;
                    }
                    if (place > fortSnapX) {
                        moves |= 0x2000;
                    }
                    place = fortUnits[chosenFortUnit].y;
                    if (place < fortSnapY) {
                        moves |= 0x1000;
                    }
                    if (place > fortSnapY) {
                        moves |= 0x4000;
                    }
                    fortSnapX = fortCursorX;
                    fortSnapY = fortCursorY;
                    if (moves) {
                        MoveFortCursor(moves);
                    }
                    fortCursorX = fortUnits[chosenFortUnit].x;
                    fortCursorY = fortUnits[chosenFortUnit].y;
                }
            }
        } else if (fortCursorMode == 2) {
            if (fortButtonsRepeated & 0x1000) {
                PlayFortSound(1, 4);
                if (!fortOrderCursor) {
                    fortOrderCursor = fortOrderCount;
                    fortHandOffsetY = fortMenuHandY + fortOrderCount * 16;
                }
                fortOrderCursor--;
                fortHandOffsetY -= 16;
            }
            if (fortButtonsRepeated & 0x4000) {
                PlayFortSound(1, 4);
                if (fortOrderCursor == fortOrderCount - 1) {
                    fortOrderCursor = 0xffff;
                    fortHandOffsetY = fortMenuHandY - 16;
                }
                fortOrderCursor++;
                fortHandOffsetY += 16;
            }
        } else {
            fortPlaceAllowed = 0;
            if (fortButtonsHeld & 0xf000) {
                MoveFortCursorByButtons();
                if (fortButtonsHeld & 0x80) {
                    MoveFortCursorByButtons();
                }
                fortOrder = 3;
            } else {
                fortCursorHoldTime = 0;
                fortTargetUnit = FindFortUnitsAt((FortCursor *)&fortTargetX);
                if (fortTargetUnit != -1) {
                    fortTargetX = fortUnits[fortTargetUnit].x;
                    fortTargetY = fortUnits[fortTargetUnit].y;
                    if (chosenFortUnit == fortTargetUnit) {
                        fortOrder = 4;
                    } else if (fortUnits[fortTargetUnit].kind <= 15) {
                        if (fortUnits[chosenFortUnit].kind == 12) {
                            fortOrder = 2;
                        } else {
                            fortOrder = 3;
                        }
                    } else {
                        fortOrder = 0;
                    }
                } else {
                    fortOrder = 3;
                }
            }
            if (!fortState) {
                CheckFortPlaceToGo();
            }
        }
        if (fortButtonsPressed & 0x800 && (!fortState && fortPhase != 1)) {
            PlayFortSound(1, 4);
            fortState = 9;
            fortKeptFade = lastFortFade;
            if (fortPauseFlag) {
                fortPauseFlag = 0;
            } else {
                fortPauseFlag = 1;
            }
            DarkenFort();
            fortKeptBattleNumber = fortBattleNumber;
            UpdateFortUnitCounts();
            PlayFortSound(0, 1);
            PlayFortSound(0, 2);
            PlayFortSound(0, 3);
            fortKeptCursorX = fortCursorX - fortViewX;
            fortKeptCursorY = fortCursorY - fortViewY;
            fortCursorX = fortViewX + 160;
            fortCursorY = fortViewY + 104;
        }
        if (fortButtonsPressed & 0x100 && (fortCursorMode <= 1 && (!fortState && fortPhase != 1))) {
            OpenFortHelp();
        }
        if (fortButtonsPressed & 1) {
            PlayFortSound(1, 4);
            if (fortSpeed > 1) {
                fortSpeed--;
            }
        }
        if (fortButtonsPressed & 2) {
            PlayFortSound(1, 4);
            if (fortSpeed < 4) {
                fortSpeed++;
            }
        }
        if (fortButtonsPressed & 4) {
            PlayFortSound(1, 4);
            if (fortSpeed > 1) {
                fortSpeed--;
            }
        }
        if (fortButtonsPressed & 8) {
            PlayFortSound(1, 4);
            if (fortSpeed < 4) {
                fortSpeed++;
            }
        }
    }
    PsxSetRotMatrix(mapMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)mapMatrix);
    return request;
}

/* WHAT IT DOES: Finds out whether a unit could be placed at the cursor.
 * HOW: That is not so while something else goes on, when a unit is chosen, when the player has
 *      20 units, when the cursor lies behind the line, at 672 while units are placed, or when
 *      the place is taken or has no ground. The size for the test is that of kind 0.
 * Entry: nothing.
 * Exit: 1 when it cannot be placed, 0 when it can; then fortPlaceAllowed is set. */
/* @implements 0x005FE5AC ff7 CheckFortPlaceToHire */
s16 CheckFortPlaceToHire(void)
{
    s16 place[2];
    s16 unusedDepth;
    s16 curIsBlocked;

    if (fortState) {
        return 1;
    }
    if (fortNotice) {
        return 1;
    }
    if (chosenFortUnit != -1) {
        return 1;
    }
    if (fortAllyCount >= 20) {
        return 1;
    }
    if (fortPhase == 1) {
        if (fortCursorY >= 672) {
            return 1;
        }
    } else if (fortCursorY >= fortPlaceLimit) {
        return 1;
    }
    place[0] = fortCursorX;
    place[1] = 0x400 - fortCursorY;
    unusedDepth = 0xffd8;
    curIsBlocked = IsFortPlaceBlocked(0, (FortPlace *)place);
    if (curIsBlocked == 1) {
        return 1;
    }
    fortPlaceAllowed = 1;
    return 0;
}

/* WHAT IT DOES: Finds out whether a unit could be sent to the target cursor.
 * HOW: The place needs ground; units on it do not matter.
 * Entry: nothing.
 * Exit: 1 when it cannot, 0 when it can; then fortPlaceAllowed is set. */
/* @implements 0x005FE688 ff7 CheckFortPlaceToGo */
s16 CheckFortPlaceToGo(void)
{
    s16 place[2];
    s16 unusedDepth;
    s16 theIsMissing;

    place[0] = fortTargetX;
    place[1] = 0x400 - fortTargetY;
    unusedDepth = 0xffd8;
    theIsMissing = IsFortGroundMissing(0, (FortTargetPlace *)place);
    if (theIsMissing == 1) {
        return 1;
    }
    fortPlaceAllowed = 1;
    return 0;
}

/* WHAT IT DOES: Moves the cursor while a direction is held, faster the longer it is held.
 * HOW: One step in the first two frames, two in the third and four from then on.
 * Entry: nothing.
 * Exit: always 0. */
/* @implements 0x005FE6E1 ff7 MoveFortCursorByButtons */
s16 MoveFortCursorByButtons(void)
{
    fortCursorHoldTime++;
    if (fortCursorHoldTime > 16) {
        fortCursorHoldTime = 16;
    }
    MoveFortCursor(fortButtonsHeld);
    if (fortCursorHoldTime <= 2) {
        return 0;
    }
    MoveFortCursor(fortButtonsHeld);
    if (fortCursorHoldTime <= 3) {
        return 0;
    }
    MoveFortCursor(fortButtonsHeld);
    MoveFortCursor(fortButtonsHeld);
    return 0;
}

/* WHAT IT DOES: Works out which orders the chosen unit takes.
 * HOW: Units that shoot take the orders to turn (5) and to be removed (2). Fighters and the
 *      healer take the order to move (3), the worker that and the laying of a mine (0). A unit
 *      that only stands can only be removed. Enemies take none.
 * Entry: nothing.
 * Exit: nothing; the lines of the menu and their number are set. */
/* @implements 0x005FE770 ff7 ListFortOrders */
void ListFortOrders(void)
{
    switch (fortUnits[chosenFortUnit].role) {
    case 0:
        fortOrderCount = 1;
        fortOrderFirst = 2;
        break;
    case 1:
        fortOrderCount = 1;
        fortOrderFirst = 3;
        break;
    case 2:
        fortOrderCount = 1;
        fortOrderFirst = 3;
        break;
    case 3:
    case 4:
        fortOrderCount = 2;
        fortOrderFirst = 5;
        fortOrderSecond = 2;
        break;
    case 5:
        fortOrderCount = 1;
        fortOrderFirst = 3;
        break;
    case 6:
        fortOrderCount = 2;
        fortOrderFirst = 3;
        fortOrderSecond = 0;
        break;
    case 7:
        fortOrderCount = 0;
        break;
    default:
        fortOrderCount = 0;
    }
}

/* WHAT IT DOES: Moves the cursor that is in use by one step.
 * HOW: That is the target cursor while a target is chosen or the state glides it, and the first
 *      cursor in all other cases and while a notice is open.
 * Entry: the directions as bits of the buttons.
 * Exit: nothing. */
/* @implements 0x005FE83F ff7 MoveFortCursor */
void MoveFortCursor(int directions)
{
    FortCursor *cursor;

    if (!fortNotice) {
        cursor = (FortCursor *)&fortTargetX;
    } else {
        cursor = (FortCursor *)&fortCursorX;
    }
    if (fortCursorMode != 3 && !fortState) {
        cursor = (FortCursor *)&fortCursorX;
    }
    MoveFortCursorPlace(directions, cursor);
}

/* WHAT IT DOES: Moves a cursor and scrolls the map when it is at the middle of the screen.
 * HOW: The cursor moves on the screen as long as it is on the far side of the middle or the map
 *      is at its end; else the map moves below it. The view goes from 0 to 192 across and from
 *      0 to 804 down. By buttons it moves one place, by mouse as many as the speed of the
 *      mouse. By mouse, the rest at the lower edge of the map is added to the camera with the
 *      wrong sign, and the rest at the right edge to its height.
 * Entry: the directions as bits of the buttons, and the cursor.
 * Exit: nothing; the cursor, the view and the camera are changed. */
/* @implements 0x005FE88B ff7 MoveFortCursorPlace */
void MoveFortCursorPlace(int directions, FortCursor *cursor)
{
    s16 onScreen[2];
    int notUsed;
    int mouseStep;
    int movesCursor;
    s16 myNewViewY;
    s16 myNewViewX;

    if (!fortMouseOn) {
        onScreen[0] = cursor->x - fortViewX;
        onScreen[1] = cursor->y - fortViewY;
        if (directions & 0x1000) {
            movesCursor = 0;
            if (onScreen[1] > 104) {
                movesCursor++;
            } else {
                fortViewY--;
                if (fortViewY > 0x8000) {
                    fortViewY = 0;
                    movesCursor++;
                } else {
                    fortCameraY++;
                }
            }
            if (movesCursor) {
                onScreen[1]--;
                if (onScreen[1] < 0) {
                    onScreen[1] = 0;
                }
            }
        }
        if (directions & 0x4000) {
            movesCursor = 0;
            if (onScreen[1] < 104) {
                movesCursor++;
            } else {
                fortViewY++;
                if (fortViewY > 804) {
                    fortViewY = 804;
                    movesCursor++;
                } else {
                    fortCameraY--;
                }
            }
            if (movesCursor) {
                onScreen[1]++;
                if (onScreen[1] >= 204) {
                    onScreen[1] = 204;
                }
            }
        }
        if (directions & 0x8000) {
            movesCursor = 0;
            if (onScreen[0] > 160) {
                movesCursor++;
            } else {
                fortViewX--;
                if (fortViewX > 0x8000) {
                    fortViewX = 0;
                    fortCameraX &= ~0x7;
                    movesCursor++;
                } else {
                    fortCameraX++;
                }
            }
            if (movesCursor) {
                onScreen[0]--;
                if (onScreen[0] < 0) {
                    onScreen[0] = 0;
                }
            }
        }
        if (directions & 0x2000) {
            movesCursor = 0;
            if (onScreen[0] < 160) {
                movesCursor++;
            } else {
                fortViewX++;
                if (fortViewX > 192) {
                    fortViewX = 192;
                    fortCameraX &= ~0x7;
                    movesCursor++;
                } else {
                    fortCameraX--;
                }
            }
            if (movesCursor) {
                onScreen[0]++;
                if (onScreen[0] >= 320) {
                    onScreen[0] = 320;
                }
            }
        }
        cursor->x = onScreen[0] + fortViewX;
        cursor->y = onScreen[1] + fortViewY;
    } else {
        onScreen[0] = cursor->x - fortViewX;
        onScreen[1] = cursor->y - fortViewY;
        myNewViewX = fortViewX;
        myNewViewY = fortViewY;
        if (directions & 0x1000) {
            movesCursor = 0;
            mouseStep = fortMouseSpeedY;
            if (onScreen[1] > 104) {
                movesCursor++;
            } else {
                myNewViewY -= fortMouseSpeedY;
                if (myNewViewY < 0) {
                    mouseStep = 0 - myNewViewY;
                    fortCameraY += mouseStep;
                    myNewViewY = 0;
                    movesCursor++;
                } else {
                    fortCameraY += fortMouseSpeedY;
                }
            }
            if (movesCursor) {
                onScreen[1] -= mouseStep;
                if (onScreen[1] < 0) {
                    onScreen[1] = 0;
                }
            }
            fortViewY = myNewViewY;
        }
        if (directions & 0x4000) {
            movesCursor = 0;
            mouseStep = fortMouseSpeedY;
            if (onScreen[1] < 104) {
                movesCursor++;
            } else {
                fortViewY += fortMouseSpeedY;
                if (fortViewY > 804) {
                    mouseStep = fortViewY - 804;
                    fortCameraY += mouseStep;
                    fortViewY = 804;
                    movesCursor++;
                } else {
                    fortCameraY -= fortMouseSpeedY;
                }
            }
            if (movesCursor) {
                onScreen[1] += mouseStep;
                if (onScreen[1] >= 204) {
                    onScreen[1] = 204;
                }
            }
        }
        if (directions & 0x8000) {
            movesCursor = 0;
            mouseStep = fortMouseSpeedX;
            if (onScreen[0] > 160) {
                movesCursor++;
            } else {
                myNewViewX -= fortMouseSpeedX;
                if (myNewViewX < 0) {
                    mouseStep = 0 - myNewViewX;
                    myNewViewX = 0;
                    fortCameraX &= ~0x7;
                    fortCameraX += mouseStep;
                    movesCursor++;
                } else {
                    fortCameraX += fortMouseSpeedX;
                }
            }
            if (movesCursor) {
                onScreen[0] -= mouseStep;
                if (onScreen[0] < 0) {
                    onScreen[0] = 0;
                }
            }
            fortViewX = myNewViewX;
        }
        if (directions & 0x2000) {
            movesCursor = 0;
            mouseStep = fortMouseSpeedX;
            if (onScreen[0] < 160) {
                movesCursor++;
            } else {
                fortViewX += fortMouseSpeedX;
                if (fortViewX > 192) {
                    mouseStep = fortViewX - 192;
                    fortCameraY += mouseStep;
                    fortViewX = 192;
                    fortCameraX &= ~0x7;
                    movesCursor++;
                } else {
                    fortCameraX -= fortMouseSpeedX;
                }
            }
            if (movesCursor) {
                onScreen[0] += mouseStep;
                if (onScreen[0] >= 320) {
                    onScreen[0] = 320;
                }
            }
        }
        cursor->x = onScreen[0] + fortViewX;
        cursor->y = onScreen[1] + fortViewY;
    }
}

/* WHAT IT DOES: Scrolls the map without moving the cursor.
 * HOW: Used in the pause. By buttons it moves one place, by mouse as many as the speed of the
 *      mouse. The view goes from 0 to 192 across and from 0 to 804 down. It counts how often it
 *      meets an edge, from a value that was never set, and nobody reads that.
 * Entry: the directions as bits of the buttons.
 * Exit: nothing; the view and the camera are changed. */
/* @implements 0x005FEED0 ff7 ScrollFortView */
void ScrollFortView(int directions)
{
    int overshoot;
    int theEdgeCount;
    s16 newViewY;
    s16 newViewX;

    if (!fortMouseOn) {
        if (directions & 0x1000) {
            fortViewY--;
            if (fortViewY > 0x8000) {
                fortViewY = 0;
                theEdgeCount++;
            } else {
                fortCameraY++;
            }
        }
        if (directions & 0x4000) {
            fortViewY++;
            if (fortViewY > 804) {
                fortViewY = 804;
                theEdgeCount++;
            } else {
                fortCameraY--;
            }
        }
        if (directions & 0x8000) {
            fortViewX--;
            if (fortViewX > 0x8000) {
                fortViewX = 0;
                fortCameraX &= ~0x7;
                theEdgeCount++;
            } else {
                fortCameraX++;
            }
        }
        if (directions & 0x2000) {
            fortViewX++;
            if (fortViewX > 192) {
                fortViewX = 192;
                fortCameraX &= ~0x7;
                theEdgeCount++;
            } else {
                fortCameraX--;
            }
        }
    } else {
        newViewY = fortViewY;
        newViewX = fortViewX;
        if (directions & 0x1000) {
            overshoot = fortMouseSpeedY;
            newViewY -= fortMouseSpeedY;
            if (newViewY < 0) {
                overshoot = 0 - newViewY;
                newViewY = 0;
                fortCameraY += overshoot;
                theEdgeCount++;
            } else {
                fortCameraY += fortMouseSpeedY;
            }
            fortViewY = newViewY;
        }
        if (directions & 0x4000) {
            fortViewY += fortMouseSpeedY;
            if (fortViewY > 804) {
                overshoot = fortViewY - 804;
                fortViewY = 804;
                fortCameraY -= overshoot;
                theEdgeCount++;
            } else {
                fortCameraY -= fortMouseSpeedY;
            }
        }
        if (directions & 0x8000) {
            newViewX -= fortMouseSpeedX;
            if (newViewX < 0) {
                overshoot = 0 - newViewX;
                newViewX = 0;
                fortCameraX &= ~0x7;
                fortCameraX += overshoot;
                theEdgeCount++;
            } else {
                fortCameraX += fortMouseSpeedX;
            }
            fortViewX = newViewX;
        }
        if (directions & 0x2000) {
            fortViewX += fortMouseSpeedX;
            if (fortViewX > 192) {
                fortViewX = 192;
                overshoot = fortViewX - 192;
                fortCameraX &= ~0x7;
                fortCameraX -= overshoot;
                theEdgeCount++;
            } else {
                fortCameraX -= fortMouseSpeedX;
            }
        }
    }
}
