#include "game.h"

/* WHAT IT DOES: Does what the chosen line of the menu of orders says.
 * HOW: Order 0 lets the worker lay a mine, unless its last one still lies there; then only a
 *      sound is played. 2 removes the unit. 3 asks for a target, which begins at the cursor. 5
 *      turns a unit that shoots: its angle is kept and the state 16 runs the aiming. All others
 *      only close the menu.
 * Entry: nothing.
 * Exit: nothing; the unit, the state or the cursor mode is changed. */
/* @implements 0x006031A0 ff7 ChooseFortOrder */
void ChooseFortOrder(void)
{
    u8 order;
    FortUnit *unit;

    if (!fortOrderCount) {
        fortOrderFirst = 7;
    }
    order = fortOrderFirst;
    if (fortOrderCursor == 1) {
        order = fortOrderSecond;
    }
    if (fortOrderCursor == 2) {
        order = fortOrderThird;
    }
    unit = &fortUnits[chosenFortUnit];
    switch (order) {
    case 0:
        if (!(unit->routeStep & 0x80)) {
            unit->task = 10;
            unit->facing = 0;
            unit->targetY = 0;
            unit->targetX = 0;
            unit->stepY = 0;
            unit->stepX = 0;
            CloseFortOrders();
        } else {
            PlayFortSound(3, 4);
        }
        break;
    case 1:
        CloseFortOrders();
        break;
    case 2:
        DismissFortUnit();
        CloseFortOrders();
        break;
    case 3:
        fortCursorMode = 3;
        fortTargetX = fortCursorX;
        fortTargetY = fortCursorY;
        fortOrder = 3;
        break;
    case 4:
        CloseFortOrders();
        break;
    case 5:
        keptFortFacing = fortUnits[chosenFortUnit].drawnFacing;
        hireFrontPlace = 0;
        hireWheelAngle = keptFortFacing + 512 & 0xfff;
        fortAimRange = unit->range;
        fortState = 16;
        break;
    default:
        CloseFortOrders();
    }
}

/* WHAT IT DOES: Gives the chosen unit its order once the target is chosen.
 * HOW: Only order 3, which moves the unit, needs a target; order 0 does nothing here.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060333D ff7 GiveFortOrder */
void GiveFortOrder(void)
{
    u8 order;

    if (!fortOrderCount) {
        fortOrderFirst = 7;
    }
    order = fortOrderFirst;
    if (fortOrderCursor == 1) {
        order = fortOrderSecond;
    }
    if (fortOrderCursor == 2) {
        order = fortOrderThird;
    }
    switch (order) {
    case 0:
        break;
    case 3:
        CarryOutFortOrder(chosenFortUnit);
    }
}

/* WHAT IT DOES: Lets a unit head for the target cursor.
 * HOW: Sets the goal, works out the step to it and turns the unit that way.
 * Entry: the unit.
 * Exit: nothing; goal, step and angle of the unit are set. */
/* @implements 0x006033B1 ff7 SendFortUnitToTarget */
void SendFortUnitToTarget(FortUnit *unit)
{
    unit->stepX = 0;
    unit->stepY = 0;
    unit->stepZ = 0;
    unit->targetX = fortTargetX;
    unit->targetY = fortTargetY;
    SetFortStep(unit->x, unit->y, unit->targetX, unit->targetY);
    unit->stepX = fortStepX;
    unit->stepY = fortStepY;
    unit->facing = GetFortStepAngle((FortStep *)((int)unit + 88));
    unit->sway = 0;
}

/* WHAT IT DOES: Sets the task of a unit from the order that was given.
 * HOW: 0 and 1 go after an enemy, 2 goes to a unit to heal it, 3 walks to a place, 4 stands
 *      still. 5 and 6 set tasks nothing else uses. With two or more units at the target the
 *      list of units is opened first; when the player leaves that, nothing changes. Walking to
 *      a place also drops a fight.
 * Entry: the slot of the unit; the order is in fortOrder.
 * Exit: nothing. */
/* @implements 0x00603452 ff7 CarryOutFortOrder */
void CarryOutFortOrder(int slot)
{
    FortUnit *unit;

    unit = &fortUnits[slot];
    unit->lastOrder = fortOrder;
    fortListAnswer = 0;
    switch ((u32)fortOrder) {
    case 0:
    case 1:
        FindFortUnitsAt((FortCursor *)&fortTargetX);
        if (foundFortUnitCount >= 2) {
            RunFortUnitList();
        }
        if (fortListAnswer != 2) {
            unit->task = 3;
            unit->actionFlags = 3;
            unit->targetSlot = fortTargetUnit;
            SendFortUnitToTarget(unit);
        }
        break;
    case 2:
        FindFortUnitsAt((FortCursor *)&fortTargetX);
        if (foundFortUnitCount >= 2) {
            RunFortUnitList();
        }
        if (fortListAnswer != 2) {
            unit->task = 5;
            unit->actionFlags = 5;
            unit->targetSlot = fortTargetUnit;
            SendFortUnitToTarget(unit);
        }
        break;
    case 3:
        unit->task = 1;
        unit->actionFlags = 1;
        unit->targetSlot = fortTargetUnit;
        SendFortUnitToTarget(unit);
        unit->flags = unit->flags & 0xd3;
        unit->opponent = 255;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->unusedCounter = 0;
        unit->targetSlot = 255;
        break;
    case 4:
        unit->task = 0;
        unit->actionFlags = 0;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->targetSlot = 255;
        break;
    case 5:
        unit->task = 6;
        unit->actionFlags = 9;
        SendFortUnitToTarget(unit);
        unit->targetSlot = 255;
        break;
    case 6:
        unit->task = 7;
        unit->actionFlags = 17;
        SendFortUnitToTarget(unit);
        unit->targetSlot = 255;
    }
}

/* WHAT IT DOES: Tells whether the player has too little gil for a kind of unit.
 * HOW: Looks the price up in the loaded data, 32 bytes to a kind.
 * Entry: the kind.
 * Exit: 1 when the price is higher than the gil, else 0. */
/* @implements 0x0060362F ff7 IsFortUnitTooDear */
s16 IsFortUnitTooDear(s16 kind)
{
    u16 *dataOffset;
    u16 *price;

    dataOffset = (u16 *)fortData;
    price = (u16 *)((int)fortData + (*dataOffset & 0xffff));
    *(int *)&price += kind * 32;
    if (*price > fortMoney) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Opens the ring of units that can be hired when the player has asked for it.
 * HOW: Does so only while no state is set and no notice is open. With more than 20 units only a
 *      sound is played, so the ring still opens with exactly 20, when no place is free. When
 *      the ring cannot be opened, the battle goes on.
 * Entry: nothing.
 * Exit: 1 when something else is going on, else 0. */
/* @implements 0x00603681 ff7 UpdateFortHiring */
s16 UpdateFortHiring(void)
{
    if (fortHireRequest) {
        fortHireRequest = 0;
        if (fortState) {
            return 1;
        }
        if (fortNotice) {
            return 1;
        }
        if (fortAllyCount <= 20) {
            PlayFortSound(0, 2);
            if (OpenHireWheel() == 1) {
                BrightenFort();
                fortPaused = 0;
            }
        } else {
            PlayFortSound(3, 4);
        }
    }
    return 0;
}

/* WHAT IT DOES: Opens the ring of units that can be hired.
 * HOW: Two bits of fortHireChoice choose one of four lists of unit kinds, their number and the
 *      angle between two of them, which is a full turn of 4096 divided by the number. Dims the
 *      map, sets the ring to its start and puts the unit that was hired last in slot 52, and
 *      then the others in the slots after it. The first one tests whether a unit can stand at
 *      the cursor. Slots 66, 65 and 64 get kinds 17, 18 and 19 at fixed places; these are the
 *      small enemies beside the ring. Their size is set twice.
 * Entry: nothing.
 * Exit: 0, or 1 when no unit can stand at the cursor; then the state is not changed. */
/* @implements 0x006036FB ff7 OpenHireWheel */
s16 OpenHireWheel(void)
{
    u8 kinds0[11] = {1, 2, 3, 4, 12, 13, 5, 7};
    u8 kindsSecond[11] = {1, 2, 3, 4, 12, 13, 5, 7, 8};
    u8 kindsThird[11] = {1, 2, 3, 4, 12, 13, 5, 6, 7};
    u8 thisKindsFourth[11] = {1, 2, 3, 4, 12, 13, 5, 6, 7, 8};
    s16 thePlace[2];
    s16 oneUnusedDepth;
    s16 kindIndex;
    u16 theSlot;
    s16 wheelPlaceKept;
    s16 index;
    u8 *thisKindSource;
    FortUnit *wheelUnitRef;

    switch (fortHireChoice & 3) {
    case 0:
        thisKindSource = kinds0;
        hireKindCount = 8;
        hirePlaceAngle = 512;
        break;
    case 1:
        thisKindSource = kindsSecond;
        hireKindCount = 9;
        hirePlaceAngle = 455;
        break;
    case 2:
        thisKindSource = kindsThird;
        hireKindCount = 9;
        hirePlaceAngle = 455;
        break;
    default:
        thisKindSource = thisKindsFourth;
        hireKindCount = 10;
        hirePlaceAngle = 409;
    }
    for (index = 0; index < 11; index++) {
        hireKinds[index] = *thisKindSource;
        thisKindSource++;
    }
    fortPaused = 1;
    DimFort();
    hireFrontPlace = 0;
    hireWheelAngle = 0;
    hireWheelSpeed = 0;
    hireEnemySpin = 0;
    hireUnitSpin = hireEnemySpin;
    hireStrengthRow = 0;
    hireUnusedX = 0;
    hireUnusedY = 0;
    hireUnusedZ = 0;
    hireViewX = 0;
    hireViewY = 0;
    hireViewDepth = fortCameraDistance * 2;
    hireRingPitch = 184;
    hireRingYaw = 0;
    hireRingRoll = 0;
    hireRingScaleX = fortCameraDistance;
    hireRingScaleY = fortCameraDistance;
    hireRingScaleZ = fortCameraDistance;
    wheelPlaceKept = 0;
    theSlot = 52;
    wheelUnitRef = &fortUnits[theSlot];
    newFortUnit->kind = hireKinds[hireWheelFirst];
    newFortUnit->route = 0;
    newFortUnit->arrivalTime = 0;
    thePlace[0] = fortCursorX;
    thePlace[1] = 0x400 - fortCursorY;
    oneUnusedDepth = 0xffd8;
    index = CreateFortUnit(wheelUnitRef, newFortUnit, theSlot | 0x80, (FortStartPlace *)thePlace);
    if (index == 1) {
        PlayFortSound(3, 4);
        wheelUnitRef->flags = 0;
        return 1;
    }
    PlayFortSound(1, 4);
    wheelUnitRef->stepY = 0;
    wheelUnitRef->stepX = 0;
    wheelUnitRef->roll = 0;
    wheelUnitRef->pitch = 0;
    wheelUnitRef->pose = 0;
    fortHireTurn = IsFortUnitTooDear(newFortUnit->kind);
    CountFortPoseChange((int)wheelUnitRef);
    fortHireTurn = 0;
    hireRingX = wheelUnitRef->viewX;
    hireRingY = wheelUnitRef->viewY;
    hireRingDepth = wheelUnitRef->viewZ - 280;
    PlaceUnitOnHireWheel(wheelUnitRef, wheelPlaceKept);
    wheelPlaceKept++;
    *(int *)&wheelUnitRef += 120;
    theSlot++;
    fortState = 7;
    SetFortUnitTitle(newFortUnit->kind, lastHiredSlot + 1);
    SetHireNumbers(newFortUnit->kind);
    for (index = 1; index < hireKindCount; index++) {
        kindIndex = index + hireWheelFirst;
        if (kindIndex >= hireKindCount) {
            kindIndex -= hireKindCount;
        }
        newFortUnit->kind = hireKinds[kindIndex];
        CreateFortUnit(wheelUnitRef, newFortUnit, theSlot, (FortStartPlace *)thePlace);
        wheelUnitRef->stepY = 0;
        wheelUnitRef->stepX = 0;
        wheelUnitRef->roll = 0;
        wheelUnitRef->pitch = 0;
        wheelUnitRef->pose = 0;
        fortHireTurn = IsFortUnitTooDear(newFortUnit->kind);
        CountFortPoseChange((int)wheelUnitRef);
        fortHireTurn = 0;
        PlaceUnitOnHireWheel(wheelUnitRef, wheelPlaceKept);
        wheelPlaceKept++;
        *(int *)&wheelUnitRef += 120;
        theSlot++;
    }
    theSlot = 66;
    wheelUnitRef = &fortUnits[theSlot];
    newFortUnit->kind = 17;
    CreateFortUnit(wheelUnitRef, newFortUnit, theSlot, (FortStartPlace *)thePlace);
    wheelUnitRef->viewX = 12;
    wheelUnitRef->viewY = 24;
    wheelUnitRef->viewZ = 0xffc0;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor / 2;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->stepY = 0;
    wheelUnitRef->stepX = 0;
    wheelUnitRef->roll = 0;
    wheelUnitRef->pitch = 0;
    wheelUnitRef->pose = 0;
    theSlot = 65;
    wheelUnitRef = &fortUnits[theSlot];
    newFortUnit->kind = 18;
    CreateFortUnit(wheelUnitRef, newFortUnit, theSlot, (FortStartPlace *)thePlace);
    wheelUnitRef->viewX = 34;
    wheelUnitRef->viewY = 24;
    wheelUnitRef->viewZ = 0xffc0;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor / 2;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->stepY = 0;
    wheelUnitRef->stepX = 0;
    wheelUnitRef->roll = 0;
    wheelUnitRef->pitch = 0;
    wheelUnitRef->pose = 0;
    theSlot = 64;
    wheelUnitRef = &fortUnits[theSlot];
    newFortUnit->kind = 19;
    CreateFortUnit(wheelUnitRef, newFortUnit, theSlot, (FortStartPlace *)thePlace);
    wheelUnitRef->viewX = 56;
    wheelUnitRef->viewY = 24;
    wheelUnitRef->viewZ = 0xffc0;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor / 2;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->scaleZ = fortCameraDistance / fortModelDivisor;
    wheelUnitRef->scaleY = wheelUnitRef->scaleZ;
    wheelUnitRef->scaleX = wheelUnitRef->scaleY;
    wheelUnitRef->stepY = 0;
    wheelUnitRef->stepX = 0;
    wheelUnitRef->roll = 0;
    wheelUnitRef->pitch = 0;
    wheelUnitRef->pose = 0;
    fortState = 7;
    return 0;
}

/* WHAT IT DOES: Puts a unit to its place on the ring.
 * HOW: The ring has a radius of 140 and lies flat. The angle is the number of the place times
 *      the angle between two places, backwards.
 * Entry: the unit and the number of its place, 0 for the front.
 * Exit: nothing. */
/* @implements 0x00603ED7 ff7 PlaceUnitOnHireWheel */
void PlaceUnitOnHireWheel(FortUnit *unit, s16 wheelPlace)
{
    SetFortWayFromAngle(-(hirePlaceAngle * wheelPlace) & 0xfff, 140);
    unit->viewX = fortStepX;
    unit->viewY = 0;
    unit->viewZ = -fortStepY;
}

/* WHAT IT DOES: Takes the units off the ring.
 * HOW: Frees their slots. While units are placed, the message for that is shown again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00603F24 ff7 CloseHireWheel */
void CloseHireWheel(void)
{
    int index;
    s16 *unitFlags;

    unitFlags = (s16 *)hireWheelUnits;
    for (index = 0; index < hireKindCount; index++) {
        *unitFlags = 0;
        unitFlags += 60;
    }
    if (fortPhase == 1) {
        SetFortMessage(12);
    }
}

/* WHAT IT DOES: Hires a unit and puts it at the cursor.
 * HOW: Takes a free slot of the player, makes the unit, pays its price and chooses it. Units
 *      that throw stones or fire are aimed next, which is state 8. With no free slot nothing is
 *      made, but the role is still read through a pointer that was never set.
 * Entry: the kind.
 * Exit: 1 when it cannot stand there, else 0. */
/* @implements 0x00603F79 ff7 HireFortUnit */
s16 HireFortUnit(s16 kind)
{
    s16 place[2];
    s16 unusedDepth;
    u16 freeSlot;
    s16 answer;
    FortUnit *oneNewUnit;

    freeSlot = FindFreeFortSlot(0, 20);
    if (freeSlot != 0xffff) {
        fortState = 8;
        lastHiredSlot = freeSlot;
        oneNewUnit = &fortUnits[freeSlot];
        newFortUnit->kind = kind;
        newFortUnit->route = 0;
        newFortUnit->arrivalTime = 0;
        place[0] = fortCursorX;
        place[1] = 0x400 - fortCursorY;
        unusedDepth = 40;
        answer = CreateFortUnit(oneNewUnit, newFortUnit, freeSlot, (FortStartPlace *)place);
        if (answer == 1) {
            PlayFortSound(3, 4);
            oneNewUnit->flags = 0;
            fortState = 0;
            return 1;
        }
        PlayFortSound(1, 4);
        fortMoney -= hirePrice;
        oneNewUnit->stepY = 0;
        oneNewUnit->stepX = 0;
        fortAllyCount++;
        NumberFortUnit(oneNewUnit);
        chosenFortUnit = freeSlot;
        UpdateFortUnitHealth();
    }
    if (oneNewUnit->role == 3 || oneNewUnit->role == 4) {
        fortState = 8;
        fortAimRange = oneNewUnit->range;
        hireWheelAngle = 512;
        hireFrontPlace = 0;
    } else {
        BrightenFort();
        fortPaused = 0;
        CloseHireWheel();
        fortState = 0;
    }
    return 0;
}

/* WHAT IT DOES: Gives the place of the ring that belongs to an angle.
 * HOW: Divides the angle by the angle between two places. The test for one place too many
 *      compares the angle instead of the result, so it helps only by chance.
 * Entry: the angle.
 * Exit: the number of the place. */
/* @implements 0x00604126 ff7 GetHireWheelPlace */
s16 GetHireWheelPlace(s16 angle)
{
    s16 wheelPlace;
    s16 oneAngle;

    oneAngle = angle & 0xfff;
    if (!oneAngle) {
        wheelPlace = 0;
    } else {
        wheelPlace = oneAngle / hirePlaceAngle;
    }
    if (oneAngle == hireKindCount) {
        wheelPlace = 0;
    }
    return wheelPlace;
}

/* WHAT IT DOES: Runs the ring on which the player chooses a unit to hire.
 * HOW: Left and right turn the ring by 48 in a frame. When they are let go it turns on to the
 *      next place. With a new unit at the front its name and its values are shown; for kinds 2,
 *      3 and 4 the small enemies that suit it appear as well. All units turn about themselves,
 *      and the one at the front is held still while no direction is held. Confirm hires the
 *      unit when there is enough gil; kind 9 is refused, though it is in no list. Cancel closes
 *      the ring.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00604178 ff7 RunHireWheel */
void RunHireWheel(void)
{
    s16 firstSlot;
    s16 frontPlace;
    s16 oldPlace;
    s16 index;
    FortUnit *unit;

    firstSlot = 52;
    unit = &fortUnits[firstSlot];
    hireUnitSpin += 32;
    hireEnemySpin += 16;
    for (index = 0; index < hireKindCount; index++) {
        unit->yaw = hireUnitSpin;
        *(int *)&unit += 120;
    }
    hireEnemyYaw3 = -hireEnemySpin;
    hireEnemyYaw2 = -hireEnemySpin;
    hireEnemyYaw1 = -hireEnemySpin;
    if (fortButtonsHeld & 0x8000) {
        hireWheelSpeed = 0xffd0;
    }
    if (fortButtonsHeld & 0x2000) {
        hireWheelSpeed = 48;
    }
    if (hireWheelSpeed) {
        if (!(fortButtonsHeld & 0xa000)) {
            if (hireWheelSpeed > 0) {
                index = hireWheelAngle & 0xfff;
                oldPlace = GetHireWheelPlace(index);
                if (oldPlace == GetHireWheelPlace(index + hireWheelSpeed)) {
                    hireWheelAngle += hireWheelSpeed;
                    hireRingYaw += hireWheelSpeed;
                } else {
                    hireWheelSpeed = (oldPlace + 1) * hirePlaceAngle - index;
                    hireWheelAngle += hireWheelSpeed;
                    hireRingYaw += hireWheelSpeed;
                    hireWheelSpeed = 0;
                }
            } else {
                index = hireWheelAngle & 0xfff;
                oldPlace = GetHireWheelPlace(index);
                if (oldPlace == GetHireWheelPlace(index + hireWheelSpeed)) {
                    hireWheelAngle += hireWheelSpeed;
                    hireRingYaw += hireWheelSpeed;
                } else {
                    if (oldPlace) {
                        index = -(index % hirePlaceAngle);
                        hireWheelSpeed = index;
                        hireWheelAngle += hireWheelSpeed;
                        hireRingYaw += hireWheelSpeed;
                    } else {
                        index = -index;
                        hireWheelAngle = 0;
                        hireRingYaw = 0;
                    }
                    hireWheelSpeed = 0;
                }
            }
        } else {
            hireWheelAngle += hireWheelSpeed;
            hireRingYaw += hireWheelSpeed;
        }
    }
    frontPlace = (hireWheelAngle & 0xfff) / hirePlaceAngle;
    if (frontPlace == hireKindCount) {
        frontPlace = 0;
    }
    if (frontPlace != hireFrontPlace) {
        hireFrontPlace = frontPlace;
        PlayFortSound(1, 1);
        frontPlace += hireWheelFirst;
        if (frontPlace >= hireKindCount) {
            frontPlace -= hireKindCount;
        }
        SetFortUnitTitle(hireKinds[frontPlace], lastHiredSlot + 1);
        SetHireNumbers(hireKinds[frontPlace]);
    }
    if (!(fortButtonsHeld & 0xa000)) {
        fortUnits[frontPlace + firstSlot].yaw = 0;
        switch (hireKinds[frontPlace]) {
        case 2:
        case 3:
        case 4:
            hireStrengthRow = hireKinds[frontPlace] - 1;
            break;
        default:
            hireStrengthRow = 0;
        }
    } else {
        hireStrengthRow = 0;
    }
    if (fortButtonsPressed & 0x20) {
        if (hireKinds[frontPlace] != 9) {
            if (fortMoney >= hirePrice) {
                CloseHireWheel();
                HireFortUnit(hireKinds[frontPlace]);
                UpdateFortUnitCounts();
            } else {
                PlayFortSound(3, 4);
            }
        } else {
            PlayFortSound(3, 4);
        }
    }
    if (fortButtonsPressed & 0x40) {
        PlayFortSound(4, 4);
        CloseHireWheel();
        BrightenFort();
        fortPaused = 0;
        fortState = 0;
    }
}

/* WHAT IT DOES: Lets the player turn a unit that was just hired.
 * HOW: Confirm leaves it as it is. Cancel removes the unit, gives the gil back and takes back
 *      its number.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00604617 ff7 AimNewFortUnit */
void AimNewFortUnit(void)
{
    s16 unitNumber;
    FortUnit *unit;

    unit = &fortUnits[chosenFortUnit];
    TurnFortAim(unit);
    if (fortButtonsPressed & 0x20) {
        PlayFortSound(1, 4);
        BrightenFort();
        fortState = 0;
        fortPaused = 0;
    }
    if (fortButtonsPressed & 0x40) {
        PlayFortSound(4, 4);
        BrightenFort();
        fortState = 0;
        fortPaused = 0;
        fortMoney += hirePrice;
        fortUnits[chosenFortUnit].flags = 0;
        fortAllyCount--;
        unitNumber = nextFortUnitNumbers[unit->kind];
        unitNumber--;
        if (!unitNumber) {
            unitNumber = 99;
        }
        nextFortUnitNumbers[unit->kind] = unitNumber;
        UpdateFortUnitCounts();
    }
}

/* WHAT IT DOES: Turns the unit that is aimed.
 * HOW: Left and right change the angle by 32 in a frame, from an eighth of a turn to one side
 *      of straight down to an eighth to the other.
 * Entry: the unit.
 * Exit: nothing; the angle of the unit and fortAimAngle are set. */
/* @implements 0x0060471C ff7 TurnFortAim */
void TurnFortAim(FortUnit *unit)
{
    if (fortButtonsHeld & 0x8000) {
        hireWheelAngle += 32;
        if (hireWheelAngle > 0x400) {
            hireWheelAngle = 0x400;
        }
    }
    if (fortButtonsHeld & 0x2000) {
        hireWheelAngle -= 32;
        if (hireWheelAngle < 0) {
            hireWheelAngle = 0;
        }
    }
    unit->facing = hireWheelAngle - 512;
    unit->drawnFacing = *(s16 *)&unit->facing;
    fortAimAngle = unit->drawnFacing;
}

/* WHAT IT DOES: Lets the player turn a unit that is on the field already.
 * HOW: Confirm keeps the new angle and the range, cancel puts the old angle back. Both close
 *      the menu of orders.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006047BB ff7 AimFortUnit */
void AimFortUnit(void)
{
    int unused;
    FortUnit *unit;

    unit = &fortUnits[chosenFortUnit];
    TurnFortAim(unit);
    if (fortButtonsPressed & 0x20) {
        PlayFortSound(1, 4);
        BrightenFort();
        fortState = 0;
        fortPaused = 0;
        unit->range = fortAimRange;
        CloseFortOrders();
    }
    if (fortButtonsPressed & 0x40) {
        PlayFortSound(4, 4);
        BrightenFort();
        fortState = 0;
        fortPaused = 0;
        unit->facing = keptFortFacing;
        unit->drawnFacing = keptFortFacing;
        CloseFortOrders();
    }
}

/* WHAT IT DOES: Removes the chosen unit from the field.
 * HOW: Lets it fade like one that has fallen and counts one unit less. No gil is given back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00604876 ff7 DismissFortUnit */
void DismissFortUnit(void)
{
    fortUnits[chosenFortUnit].fadeTime = 255;
    fortAllyCount--;
    UpdateFortUnitCounts();
}

/* WHAT IT DOES: Keeps the places of the player's units so that the battle can start with them.
 * HOW: Writes place, kind and angle of each unit to a list that ends with -1. The height is
 *      counted from the lower edge of the map.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006048A0 ff7 SaveFortPlacement */
void SaveFortPlacement(void)
{
    s16 index;
    FortSavedUnit *savedUnit;
    FortUnit *unit;

    unit = (FortUnit *)&fortUnits[0].flags;
    savedUnit = (FortSavedUnit *)fortSavedUnits;
    for (index = 0; index < 20; index++) {
        if (unit->flags) {
            savedUnit->x = unit->x;
            savedUnit->y = 0x400 - unit->y;
            savedUnit->kind = *(s16 *)&unit->kind;
            savedUnit->facing = *(s16 *)&unit->facing;
            savedUnit++;
        }
        *(int *)&unit += 120;
    }
    savedUnit->x = 0xffff;
}
