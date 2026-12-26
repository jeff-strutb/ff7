#include "game.h"

/* WHAT IT DOES: Gives a new unit the number that is shown after its name.
 * HOW: Each kind counts for itself from 1 to 99 and then begins at 1 again.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x006069C0 ff7 NumberFortUnit */
void NumberFortUnit(FortUnit *unit)
{
    u8 unitNumber;

    unitNumber = nextFortUnitNumbers[unit->kind];
    unit->titleNumber = unitNumber;
    unitNumber++;
    if (unitNumber >= 100) {
        unitNumber = 1;
    }
    nextFortUnitNumbers[unit->kind] = unitNumber;
}

/* WHAT IT DOES: Is called for the markers of a unit and does nothing.
 * HOW: The body is empty.
 * Entry: the marker and a number, 1 or 2; what it stood for is not known.
 * Exit: nothing. */
/* @implements 0x00606A0F ff7 DoNothingForFortMarker */
void DoNothingForFortMarker(int marker, int unusedNumber)
{
}

/* WHAT IT DOES: Counts how often a unit has changed its pose.
 * HOW: Adds 1 to a counter; the unit is not used.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00606A14 ff7 CountFortPoseChange */
void CountFortPoseChange(int unit)
{
    fortPoseChanges++;
}

/* WHAT IT DOES: Sets a unit to its common size and depth.
 * HOW: The size is the distance of the camera divided by the divisor for models, the same in
 *      all three directions.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00606A26 ff7 SetFortUnitScale */
void SetFortUnitScale(FortUnit *unit)
{
    int scale;

    scale = fortCameraDistance / fortModelDivisor;
    unit->scaleX = scale;
    unit->scaleY = scale;
    unit->scaleZ = scale;
    unit->viewZ = fortCameraDistance;
}

/* WHAT IT DOES: Tilts a unit like the piece of ground it stands on.
 * HOW: Takes both angles from the record of the piece, 76 bytes each.
 * Entry: the unit.
 * Exit: nothing; tilt, lean and depth of the unit are set. */
/* @implements 0x00606A6B ff7 TiltFortUnit */
void TiltFortUnit(FortUnit *unit)
{
    FortGroundTilt *groundPiece;

    groundPiece = (FortGroundTilt *)(unit->groundPiece * 76 + (int)fortGround);
    unit->pitch = groundPiece->pitch;
    unit->roll = groundPiece->roll;
    unit->viewZ = fortCameraDistance;
}

/* WHAT IT DOES: Sends an enemy to the next point of its route.
 * HOW: A route in the loaded data is a list of points with a byte each for x and y in steps of
 *      16; y counts from the lower edge of the map. A point with 255 ends it: the enemy then
 *      stands and looks up the map. A unit of the player has no route; it stands and looks down
 *      the map.
 * Entry: the unit.
 * Exit: nothing; goal, step, angle and the place in the route are set. */
/* @implements 0x00606AB1 ff7 TakeNextFortRoutePoint */
void TakeNextFortRoutePoint(FortUnit *unit)
{
    u16 *reader;
    u16 myRoutePoint;
    s16 theGoal[2];
    int unused;

    unit->fractionX = 0;
    unit->fractionY = 0;
    unit->stepX = 0;
    unit->stepY = 0;
    unit->stepZ = 0;
    if (unit->kind <= 15) {
        unit->stepY = 256;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->routeStep = 0;
        unit->facing = GetFortStepAngle((FortStep *)((int)unit + 88));
    } else {
        reader = (u16 *)((int)fortData + 4);
        reader = (u16 *)((int)fortData + (*reader & 0xffff));
        reader = (u16 *)((unit->routeStep >> 8) * 2 + (int)reader);
        reader = (u16 *)((int)fortData + (*reader & 0xffff));
        reader = (u16 *)((unit->routeStep & 0xff) * 2 + (int)reader);
        myRoutePoint = *reader & 0xffff;
        if ((myRoutePoint & 0xff) != 255) {
            unit->routeStep++;
            unit->targetX = (myRoutePoint & 0xff) * 16;
            theGoal[0] = unit->targetX;
            unit->targetY = 0x400 - (myRoutePoint >> 8 & 0xff) * 16;
            theGoal[1] = unit->targetY;
            SetFortStep(unit->x, unit->y, theGoal[0], theGoal[1]);
            unit->stepX = fortStepX;
            unit->stepY = fortStepY;
            unit->facing = GetFortStepAngle((FortStep *)((int)unit + 88));
        } else {
            unit->actionFlags = unit->actionFlags & 0xfe;
            unit->facing = 0x800;
        }
    }
    unit->sway = 0;
    unit->drawnFacing = 0;
}

/* WHAT IT DOES: Takes the next step of the animation of a unit.
 * HOW: Each step is one word: the upper byte is the time and the lower one the pose. 0xFFFF
 *      ends the animation, which sets the time to 255; 0xFFFE starts it anew. With bit 7 set
 *      the pose is always 0.
 * Entry: the unit.
 * Exit: the word of the step, or 0 at the end. */
/* @implements 0x00606CAC ff7 NextFortAnimationStep */
u16 NextFortAnimationStep(FortUnit *unit)
{
    s16 *stepPlace;
    s16 poseNumber;
    u16 stepWord;

    stepWord = unit->animationStart + unit->animationOffset;
    stepPlace = (s16 *)(stepWord + (int)fortData);
    stepWord = *stepPlace;
    if (stepWord == 0xffff) {
        unit->poseTime = 255;
        CountFortPoseChange((int)unit);
        return 0;
    }
    if (stepWord == 0xfffe) {
        unit->animationOffset = 0;
        stepWord = unit->animationStart;
        stepPlace = (s16 *)(stepWord + (int)fortData);
        stepWord = *stepPlace;
    }
    poseNumber = stepWord & 0xff;
    if (stepWord & 0x80) {
        poseNumber &= 0x7f;
        poseNumber = 0;
    }
    unit->pose = poseNumber;
    unit->poseTime = stepWord >> 8;
    if (!(stepWord & 0x80)) {
        CountFortPoseChange((int)unit);
    }
    unit->animationOffset += 2;
    return stepWord;
}

/* WHAT IT DOES: Starts an animation of a unit from its beginning.
 * HOW: Clears the animation counters, takes the place of the animation from the loaded data, 8
 *      to a unit kind, and runs the first step unless its lower byte is 255.
 * Entry: the unit, with the number of the animation in it.
 * Exit: the result of the first step, or 0 when there is no animation. */
/* @implements 0x00606DDB ff7 StartFortAnimation */
u16 StartFortAnimation(FortUnit *unit)
{
    u16 *tablePlace;
    u16 animationStart;

    unit->pose = 0;
    unit->animationOffset = 0;
    unit->poseTime = 0;
    unit->hitStep = 0;
    unit->hitValue = 0;
    unit->unusedCounter = 0;
    tablePlace = (u16 *)((int)fortData + 6);
    tablePlace = (u16 *)((*tablePlace & 0xffff) + unit->kind * 16 + unit->action * 2 + (int)fortData);
    animationStart = *tablePlace;
    unit->animationStart = animationStart;
    if ((animationStart & 0xff) == 255) {
        return 0;
    }
    animationStart = NextFortAnimationStep(unit);
    return animationStart;
}

/* WHAT IT DOES: Tells whether a unit cannot be put to a place.
 * HOW: Builds a unit of that kind for the test and looks for units that stand in the way and
 *      for ground below it. The slots 0 to 38 are looked at, so an enemy in the last slot is
 *      not seen.
 * Entry: the kind and the place, with its height counted from the lower edge of the map.
 * Exit: 1 when it cannot stand there, else 0. */
/* @implements 0x00606E90 ff7 IsFortPlaceBlocked */
s16 IsFortPlaceBlocked(s16 kind, FortPlace *place)
{
    u16 *offsetPlace;
    s16 groundPieceKept;
    int testStore[30];
    FortBlockedSize *kindEntry;
    FortUnit *unit;

    offsetPlace = (u16 *)fortData;
    kindEntry = (FortBlockedSize *)((int)fortData + (*offsetPlace & 0xffff));
    *(int *)&kindEntry += kind * 32;
    unit = (FortUnit *)testStore;
    unit->x = place->x;
    unit->y = 0x400 - place->y;
    unit->depth = fortCameraDistance;
    unit->viewX = place->x - 256;
    unit->viewY = 0x400 - place->y - 512;
    unit->viewZ = fortCameraDistance;
    unit->width = kindEntry->width;
    unit->height = kindEntry->height;
    CountFortUnitsTouching(unit, 0, 39);
    if (foundFortUnitCount) {
        return 1;
    }
    groundPieceKept = FindFortGround(unit);
    if (groundPieceKept == -1) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a place has no ground a unit could walk to.
 * HOW: Builds a unit of that kind for the test and looks for the ground below it. Units that
 *      stand there do not matter.
 * Entry: the kind and the place, with its height counted from the lower edge of the map.
 * Exit: 1 when there is no ground, else 0. */
/* @implements 0x00606FA2 ff7 IsFortGroundMissing */
s16 IsFortGroundMissing(s16 kind, FortTargetPlace *place)
{
    u16 *offsetPlace;
    s16 groundPieceKept;
    int testStore[30];
    FortGroundSize *kindEntry;
    FortUnit *unit;

    offsetPlace = (u16 *)fortData;
    kindEntry = (FortGroundSize *)((int)fortData + (*offsetPlace & 0xffff));
    *(int *)&kindEntry += kind * 32;
    unit = (FortUnit *)testStore;
    unit->x = place->x;
    unit->y = 0x400 - place->y;
    unit->depth = fortCameraDistance;
    unit->viewX = place->x - 256;
    unit->viewY = 0x400 - place->y - 512;
    unit->viewZ = fortCameraDistance;
    unit->width = kindEntry->width;
    unit->height = kindEntry->height;
    groundPieceKept = FindFortGround(unit);
    if (groundPieceKept == -1) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Makes a unit in a slot from its kind and its place.
 * HOW: Takes health, strength, role, range, sight, speed, size and waiting times from the table
 *      of kinds in the loaded data. Units of both sides need a free place with ground; others
 *      do not. Starts the animation for standing, a little shifted by the slot so that not all
 *      units move alike, and takes the first point of the route, or the second when the unit
 *      stands on the first. Only units of the player keep their price.
 * Entry: the unit, the record that describes it, its slot with 0x80 added when the place has to
 *        be tested in any case, and the place, with its height counted from the lower edge of
 *        the map.
 * Exit: 0, or 1 when it cannot stand there. */
/* @implements 0x00607093 ff7 CreateFortUnit */
s16 CreateFortUnit(FortUnit *unit, NewFortUnit *description, int slotAndFlag, FortStartPlace *place)
{
    u16 *dataOffset;
    s16 piece;
    s16 slotNumber;
    FortKindValues *kindValues;

    dataOffset = (u16 *)fortData;
    kindValues = (FortKindValues *)((int)fortData + (*dataOffset & 0xffff));
    *(int *)&kindValues += description->kind * 32;
    slotNumber = slotAndFlag & 0x7f;
    unit->x = place->x;
    unit->y = 0x400 - place->y;
    unit->depth = fortCameraDistance;
    unit->viewX = place->x - 256;
    unit->viewY = 0x400 - place->y - 512;
    unit->viewZ = fortCameraDistance;
    unit->width = kindValues->width;
    unit->height = kindValues->height;
    unit->pitch = 0;
    unit->yaw = 0;
    unit->roll = 0;
    if (slotNumber < 40 || slotAndFlag & 0x80) {
        CountFortUnitsTouching(unit, 0, 39);
        if (foundFortUnitCount) {
            return 1;
        }
        piece = FindFortGround(unit);
        unit->groundPiece = piece;
        if (piece == -1) {
            return 1;
        }
        TiltFortUnit(unit);
    }
    SetFortUnitScale(unit);
    unit->flags = 1;
    unit->task = 0;
    unit->lastOrder = 0;
    unit->actionFlags = 0;
    unit->fadeTime = 0;
    unit->slot = slotNumber;
    unit->kind = description->kind;
    unit->arrivalTime = description->arrivalTime;
    unit->priceOrFallSpeed = kindValues->price;
    unit->health = kindValues->health;
    unit->fullHealth = kindValues->health;
    unit->attack = kindValues->attack;
    unit->role = kindValues->role;
    unit->range = kindValues->range * 16;
    unit->sight = kindValues->sight;
    unit->unusedStat = kindValues->unusedStat;
    unit->waitTime = kindValues->moveDelay + slotNumber + 1;
    unit->searchMode = description->searchMode;
    unit->searchPause = 0;
    unit->titleNumber = nextFortUnitNumbers[unit->kind];
    unit->stunTime = 0;
    unit->moveDelay = kindValues->moveDelay;
    unit->routeStep = description->route * 256;
    unit->sway = rand() & 0x3ff;
    unit->action = 0;
    StartFortAnimation(unit);
    unit->poseTime += slotNumber & 7;
    unit->pauseAfter = kindValues->pauseAfter;
    unit->pauseBefore = kindValues->pauseBefore;
    unit->pauseTime = kindValues->pauseBefore;
    unit->targetSlot = 255;
    unit->opponent = 255;
    unit->attackKind = unit->kind;
    TakeNextFortRoutePoint(unit);
    if (unit->targetX == unit->x && unit->targetY == unit->y) {
        TakeNextFortRoutePoint(unit);
    }
    if (((int)unit - (int)&fortUnits[0].flags) / 120 >= 20) {
        unit->priceOrFallSpeed = 0;
    }
    return 0;
}

/* WHAT IT DOES: Makes a unit from an entry of a list in the loaded data.
 * HOW: Copies the entry to the common record and multiplies its place by 16.
 * Entry: the unit, the entry and the slot.
 * Exit: 0, or 1 when it cannot stand there. */
/* @implements 0x006073EC ff7 CreateFortUnitFromList */
s16 CreateFortUnitFromList(FortUnit *unit, FortListedUnit *entry, int slot)
{
    s16 place[4];

    newFortUnit->kind = entry->kind;
    newFortUnit->cellX = entry->cellX;
    newFortUnit->cellY = entry->cellY;
    newFortUnit->route = entry->route;
    newFortUnit->arrivalTime = entry->arrivalTime;
    newFortUnit->searchMode = entry->searchMode;
    place[0] = newFortUnit->cellX * 16;
    place[1] = newFortUnit->cellY * 16;
    return CreateFortUnit(unit, newFortUnit, slot, (FortStartPlace *)place);
}

/* WHAT IT DOES: Finds a free slot for a unit.
 * HOW: Looks for the first one without any bits set.
 * Entry: the first slot and the one behind the last.
 * Exit: the slot, or -1. */
/* @implements 0x00607487 ff7 FindFreeFortSlot */
s16 FindFreeFortSlot(int firstSlot, int endSlot)
{
    int index;
    int notFound;
    u16 *unitFlags;

    unitFlags = (u16 *)(firstSlot * 120 + (int)&fortUnits[0].flags);
    for (index = firstSlot; index < endSlot; index++) {
        if (!*unitFlags) {
            return index;
        }
        unitFlags += 60;
    }
    notFound = 0xffff;
    return notFound;
}

/* WHAT IT DOES: Puts the player's first units on the field.
 * HOW: In phase 0 they come from a list in the loaded data, in phase 2 from the places that
 *      were kept when the placing was confirmed. A unit that cannot stand at its place is left
 *      out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006074E0 ff7 PlaceFirstFortUnits */
void PlaceFirstFortUnits(void)
{
    u16 *dataOffset;
    FortListedUnit *entry;
    FortPlacedUnit *saved;
    FortUnit *unit;

    if (!fortPhase) {
        dataOffset = (u16 *)((int)fortData + 8);
        entry = (FortListedUnit *)((int)fortData + (*dataOffset & 0xffff));
        unit = (FortUnit *)&fortUnits[0].flags;
        while (entry->kind != 255) {
            if (!CreateFortUnitFromList(unit, entry, fortAllyCount)) {
                NumberFortUnit(unit);
                fortAllyCount++;
                *(int *)&unit += 120;
            }
            entry++;
        }
    }
    if (fortPhase == 2) {
        unit = (FortUnit *)&fortUnits[0].flags;
        saved = (FortPlacedUnit *)fortSavedUnits;
        while (saved->x != -1) {
            if (!CreateSavedFortUnit(unit, saved, fortAllyCount)) {
                NumberFortUnit(unit);
                fortAllyCount++;
                *(int *)&unit += 120;
            }
            saved++;
        }
    }
    UpdateFortUnitCounts();
}

/* WHAT IT DOES: Makes a unit of the player from its kept place.
 * HOW: Gives it its kind, its place and the angle it was turned to.
 * Entry: the unit, the kept place and the slot.
 * Exit: 0, or 1 when it cannot stand there. */
/* @implements 0x006075EE ff7 CreateSavedFortUnit */
s16 CreateSavedFortUnit(FortUnit *unit, FortPlacedUnit *savedUnit, int slot)
{
    s16 isBlocked;
    s16 place[4];

    newFortUnit->kind = savedUnit->kind;
    newFortUnit->cellX = 0;
    newFortUnit->cellY = 0;
    newFortUnit->route = 0;
    newFortUnit->arrivalTime = 0;
    newFortUnit->searchMode = 0;
    place[0] = savedUnit->x;
    place[1] = savedUnit->y;
    isBlocked = CreateFortUnit(unit, newFortUnit, slot, (FortStartPlace *)place);
    if (unit->flags) {
        unit->facing = savedUnit->facing;
        unit->drawnFacing = unit->facing;
    }
    return isBlocked;
}

/* WHAT IT DOES: Lets the next enemy come when its time has come.
 * HOW: Each battle has its list of enemies in the loaded data with 8 bytes each. The time of
 *      the battle grows by its speed in each frame, 60 to a second. Not more than 20 enemies
 *      are on the field at once. When the place of an enemy is taken it tries again in the next
 *      frame. No enemy comes while units are placed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00607697 ff7 SendFortEnemies */
void SendFortEnemies(void)
{
    u16 *dataOffset;
    u16 slot;
    int seconds;
    FortListedUnit *curEntry;
    FortUnit *unit;

    if (fortPhase != 1) {
        dataOffset = (u16 *)((int)fortData + fortBattleNumber * 2 + 10);
        curEntry = (FortListedUnit *)((int)fortData + (*dataOffset & 0xffff));
        *(int *)&curEntry += fortEnemiesSent * 8;
        if (curEntry->kind != 255 && fortEnemyCount < 20) {
            fortWaveTime += fortSpeed;
            seconds = fortWaveTime;
            if (seconds) {
                seconds /= 60;
            }
            fortWaveSeconds = seconds;
            nextEnemyTime = curEntry->arrivalTime;
            if (curEntry->arrivalTime <= seconds) {
                slot = FindFreeFortSlot(20, 40);
                if (slot != 0xffff) {
                    unit = &fortUnits[slot];
                    if (!CreateFortUnitFromList(unit, curEntry, slot)) {
                        fortEnemyCount++;
                        UpdateFortUnitCounts();
                        NumberFortUnit(unit);
                        fortEnemiesSent++;
                    }
                }
            }
        }
    }
}
