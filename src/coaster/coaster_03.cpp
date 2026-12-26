/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Clears the 100 places for targets and effects and sets the beam and the sight
 *      to their start.
 * HOW: All places are free and form a chain. The beam has its full power of 128 and the sight
 *      stands in the middle of the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EAAE0 ff7 SetUpCoasterTargets */
void SetUpCoasterTargets(void)
{
    int slot;

    for (slot = 0; slot < 100; slot++) {
        coasterTargetTails[slot].slot = 0xffff;
        coasterTargetTails[slot].isUsed = 0;
    }
    firstFreeTarget = 0;
    for (slot = 0; slot < 100; slot++) {
        nextFreeTarget[slot] = slot + 1;
    }
    beamPower = 128;
    shotFired = 0;
    shotDelay = 0;
    sightX = 160;
    sightY = 120;
    targetsAddedStep = 0;
    nextTargetRecord = 0;
    coasterTargetCount = 0;
}

/* WHAT IT DOES: Finds the points and the length of a path a target moves on.
 * HOW: Either one of the paths of the targets, in the blocks 11 to 13 of the data, or one of
 *      the track, in the blocks 4 to 6.
 * Entry: the number of the path, and 0 for a path of the targets or 1 for one of the track.
 * Exit: nothing; the address of the points and their number are set. */
/* @implements 0x005EABA0 ff7 SelectTargetPath */
void SelectTargetPath(u8 path, int pathKind)
{
    int trackPointsBlockHeld;
    int oneTrackStartsBlock;
    int theTrackLengthsBlock;
    int pathPoints;
    int thisPointsBlock;
    int oneStartsBlock;
    int lengthsOffset;
    int *lengths;
    int *starts;
    int pathStart;

    if (!pathKind) {
        lengthsOffset = CoasterBlockOffset(13);
        if (lengthsOffset >= coasterDataSize) {
            lengths = 0;
        } else {
            lengths = (int *)(coasterBlocks + lengthsOffset);
        }
        oneStartsBlock = CoasterBlockOffset(12);
        if (oneStartsBlock >= coasterDataSize) {
            starts = 0;
        } else {
            starts = (int *)(coasterBlocks + oneStartsBlock);
        }
        targetPathLength = lengths[path];
        pathStart = starts[path];
        thisPointsBlock = CoasterBlockOffset(11);
        if (thisPointsBlock >= coasterDataSize) {
            pathPoints = 0;
        } else {
            pathPoints = coasterBlocks + thisPointsBlock;
        }
        targetPathPoints = (void *)(pathPoints + pathStart);
    }
    if (pathKind == 1) {
        theTrackLengthsBlock = CoasterBlockOffset(6);
        if (theTrackLengthsBlock >= coasterDataSize) {
            lengths = 0;
        } else {
            lengths = (int *)(coasterBlocks + theTrackLengthsBlock);
        }
        oneTrackStartsBlock = CoasterBlockOffset(5);
        if (oneTrackStartsBlock >= coasterDataSize) {
            starts = 0;
        } else {
            starts = (int *)(coasterBlocks + oneTrackStartsBlock);
        }
        targetPathLength = lengths[path];
        pathStart = starts[path];
        trackPointsBlockHeld = CoasterBlockOffset(4);
        targetPathPoints = (void *)((trackPointsBlockHeld >= coasterDataSize ? 0 : coasterBlocks + trackPointsBlockHeld) + pathStart);
    }
}

/* WHAT IT DOES: Sets a target to a place on its path.
 * HOW: The upper half of the position is a point of the path, the lower half the share of the
 *      way to the next point. Unless told otherwise, y and z change their signs.
 * Entry: the position, the points of the path, the target, and nonzero to keep the signs of y
 *        and z.
 * Exit: nothing; the place of the target is set. */
/* @implements 0x005EAD56 ff7 GetTargetPathPlace */
void GetTargetPathPlace(int position, void *pathPoints, CoasterTarget *target, s8 keepsSigns)
{
    s16 thisNextPoint[2];
    s16 zNext;
    int myShare;
    s16 myHerePoint[2];
    s16 zHere;
    int theStepX;
    int differenceY;
    int stepZ;
    int notUsed;
    int pathPoint;

    pathPoint = (u32)(position & ~0xffff) >> 16;
    myShare = position & 0xffff;
    myHerePoint[0] = *(s16 *)((char *)pathPoints + pathPoint * 8);
    myHerePoint[1] = *(s16 *)((char *)pathPoints + pathPoint * 8 + 2);
    zHere = *(s16 *)((char *)pathPoints + pathPoint * 8 + 4);
    thisNextPoint[0] = *(s16 *)((char *)pathPoints + pathPoint * 8 + 8);
    thisNextPoint[1] = *(s16 *)((char *)pathPoints + pathPoint * 8 + 10);
    zNext = *(s16 *)((char *)pathPoints + pathPoint * 8 + 12);
    theStepX = thisNextPoint[0] - myHerePoint[0];
    differenceY = thisNextPoint[1] - myHerePoint[1];
    stepZ = zNext - zHere;
    theStepX *= myShare;
    differenceY *= myShare;
    stepZ *= myShare;
    theStepX >>= 16;
    differenceY >>= 16;
    stepZ >>= 16;
    if (!keepsSigns) {
        target->x = *(s16 *)((char *)pathPoints + pathPoint * 8) + theStepX;
        target->y = -*(s16 *)((char *)pathPoints + pathPoint * 8 + 2) - differenceY;
        target->z = -*(s16 *)((char *)pathPoints + pathPoint * 8 + 4) - stepZ;
    } else {
        target->x = *(s16 *)((char *)pathPoints + pathPoint * 8) + theStepX;
        target->y = *(s16 *)((char *)pathPoints + pathPoint * 8 + 2) + differenceY;
        target->z = *(s16 *)((char *)pathPoints + pathPoint * 8 + 4) + stepZ;
    }
}

/* WHAT IT DOES: Puts a new target or effect into the ride.
 * HOW: At most 99 at a time. Copies the whole start record of 316 bytes into a free place, puts
 *      its model into the scene, on its own or hung on the model of another target, and works
 *      out the middle points of the six sides of the model's box. When all places are taken,
 *      the answer is not set.
 * Entry: the start record, and the place of a target to hang it on, or 0.
 * Exit: the place it got. */
/* @implements 0x005EAEB5 ff7 AddCoasterTarget */
s16 AddCoasterTarget(CoasterTargetStart *start, s16 parentSlot)
{
    s16 firstX;
    s16 secondY;
    s16 secondX;
    s16 firstZWord;
    s16 slot;
    s16 firstYKept;
    s16 secondZValue;
    s16 model;

    if (coasterTargetCount < 99) {
        coasterTargetCount++;
        slot = TakeTargetSlot();
        *(Block316 *)((char *)coasterTargets + slot * 316) = *(Block316 *)start;
        model = start->modelNumber;
        coasterTargetTails[slot].slot = slot;
        coasterTargetTails[slot].isUsed = 1;
        if (!parentSlot) {
            coasterTargetTails[slot].instance = (int)CreateCoasterInstance(model, (CoasterInstance *)coasterScene, start->x, start->y, start->z, start->angleX, start->angleY, start->angleZ);
        } else {
            coasterTargetTails[slot].instance = (int)CreateCoasterInstance(model, (CoasterInstance *)coasterTargetTails[parentSlot].instance, start->x, start->y, start->z, start->angleX, start->angleY, start->angleZ);
        }
        firstX = coasterModelList[model].firstX;
        secondX = coasterModelList[model].secondX;
        firstYKept = coasterModelList[model].firstY;
        secondY = coasterModelList[model].secondY;
        firstZWord = coasterModelList[model].firstZ;
        secondZValue = coasterModelList[model].secondZ;
        coasterTargetTails[slot].secondZSideX = secondX + firstX >> 1;
        coasterTargetTails[slot].secondZSideY = secondY + firstYKept >> 1;
        coasterTargetTails[slot].secondZSideZ = secondZValue;
        coasterTargetTails[slot].firstZSideX = secondX + firstX >> 1;
        coasterTargetTails[slot].firstZSideY = secondY + firstYKept >> 1;
        coasterTargetTails[slot].firstZSideZ = firstZWord;
        coasterTargetTails[slot].secondYSideX = secondX + firstX >> 1;
        coasterTargetTails[slot].secondYSideY = secondY;
        coasterTargetTails[slot].secondYSideZ = secondZValue + firstZWord >> 1;
        coasterTargetTails[slot].firstYSideX = secondX + firstX >> 1;
        coasterTargetTails[slot].firstYSideY = firstYKept;
        coasterTargetTails[slot].firstYSideZ = secondZValue + firstZWord >> 1;
        coasterTargetTails[slot].secondXSideX = secondX;
        coasterTargetTails[slot].secondXSideY = secondY + firstYKept >> 1;
        coasterTargetTails[slot].secondXSideZ = secondZValue + firstZWord >> 1;
        coasterTargetTails[slot].firstXSideX = firstX;
        coasterTargetTails[slot].firstXSideY = secondY + firstYKept >> 1;
        coasterTargetTails[slot].firstXSideZ = secondZValue + firstZWord >> 1;
    }
    return slot;
}

/* WHAT IT DOES: Takes a target or an effect out of the ride.
 * HOW: Takes its model out of the scene and gives its place back. Does nothing when it is
 *      already gone.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005EB24F ff7 RemoveCoasterTarget */
void RemoveCoasterTarget(CoasterTarget *target)
{
    if (target->slot != -1) {
        coasterTargetCount--;
        FreeCoasterInstance(target->instance);
        ReturnTargetSlot(target->slot);
        target->slot = 0xffff;
        target->isUsed = 0;
    }
}

/* WHAT IT DOES: Gives a free place for a target.
 * HOW: Takes the first of the chain of free places.
 * Entry: nothing.
 * Exit: the number of the place. */
/* @implements 0x005EB2B2 ff7 TakeTargetSlot */
s16 TakeTargetSlot(void)
{
    s16 slot;

    slot = firstFreeTarget;
    firstFreeTarget = nextFreeTarget[firstFreeTarget];
    return slot;
}

/* WHAT IT DOES: Gives the place of a target back.
 * HOW: Puts it at the start of the chain of free places.
 * Entry: the number of the place.
 * Exit: nothing. */
/* @implements 0x005EB2DE ff7 ReturnTargetSlot */
void ReturnTargetSlot(s16 slot)
{
    nextFreeTarget[slot] = firstFreeTarget;
    firstFreeTarget = slot;
}

/* WHAT IT DOES: Puts the targets into the ride that belong to the part of the track just
 *      reached.
 * HOW: For each step of the ride since the last time, block 15 of the data says how many
 *      targets come, and block 14 holds them one after the other, 96 bytes each: kind, model,
 *      path, speed and twenty settings.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EB301 ff7 AddTargetsOfRide */
void AddTargetsOfRide(void)
{
    int recordsBlock;
    int counts;
    int countsBlock;
    s8 *count;
    int thisIndex;
    CoasterTargetRecord *theRecords;
    int added;
    int stepValue;

    for (stepValue = targetsAddedStep; stepValue < rideStep; stepValue++) {
        countsBlock = CoasterBlockOffset(15);
        if (countsBlock >= coasterDataSize) {
            counts = 0;
        } else {
            counts = coasterBlocks + countsBlock;
        }
        count = (s8 *)(counts + stepValue);
        for (added = 0; added < *count; added++) {
            recordsBlock = CoasterBlockOffset(14);
            if (recordsBlock >= coasterDataSize) {
                theRecords = 0;
            } else {
                theRecords = (CoasterTargetRecord *)(coasterBlocks + recordsBlock);
            }
            for (thisIndex = 0; thisIndex < 20; thisIndex++) {
                newTargetSettings[thisIndex] = *(int *)((char *)theRecords + nextTargetRecord * 96 + thisIndex * 4 + 16);
            }
            newTargetPath = theRecords[nextTargetRecord].path;
            newTargetPathSpeed = theRecords[nextTargetRecord].pathSpeed;
            AddListedTarget(0, 0, 0, theRecords[nextTargetRecord].behaviour, theRecords[nextTargetRecord].modelNumber);
            nextTargetRecord++;
        }
    }
    targetsAddedStep = rideStep;
}

/* WHAT IT DOES: Puts a target from the data into the ride.
 * HOW: Fills the start record, whose settings are there already, and adds it.
 * Entry: the place, the kind of behaviour and the number of the model.
 * Exit: nothing. */
/* @implements 0x005EB477 ff7 AddListedTarget */
void AddListedTarget(s16 placeX, s16 placeY, s16 placeZ, s16 behaviour, s16 modelNumber)
{
    s16 slot;

    newTargetX = placeX;
    newTargetY = placeY;
    newTargetZ = placeZ;
    newTargetKind = behaviour;
    newTargetIsNew = 1;
    newTargetModel = modelNumber;
    newTargetIsHit = 0;
    slot = AddCoasterTarget((CoasterTargetStart *)&newTargetX, 0);
}

/* WHAT IT DOES: Puts an effect, such as a splinter or a fade, into the ride.
 * HOW: The same as for a target from the data, but the setting at +0x80 of the behaviour is
 *      cleared; nothing reads that one. The other settings are those that the last target from
 *      the data left.
 * Entry: the place, the kind of behaviour and the number of the model.
 * Exit: nothing. */
/* @implements 0x005EB4D6 ff7 AddTargetEffect */
void AddTargetEffect(s16 placeX, s16 placeY, s16 placeZ, s16 behaviour, s16 modelNumber)
{
    s16 slot;

    newTargetX = placeX;
    newTargetY = placeY;
    newTargetZ = placeZ;
    newTargetKind = behaviour;
    newTargetIsNew = 1;
    newTargetModel = modelNumber;
    newTargetIsHit = 0;
    newTargetSpareSetting = 0;
    slot = AddCoasterTarget((CoasterTargetStart *)&newTargetX, 0);
}

/* WHAT IT DOES: Moves all targets and effects of the ride, looks whether they are hit, and
 *      draws them.
 * HOW: Adds the new targets first, then draws the sight and the beams. Each target moves by its
 *      kind. Kinds 0, 1 and 5 follow a path: 0 turns by its own settings, 1 looks where it
 *      goes, 5 turns at a steady rate. Kind 17 follows a path once its step of the ride is
 *      reached. Kind 10 is the player's car, four points of the track ahead of the camera. Kind
 *      4 falls from its step on. Kind 2 swings and spins on its path. Kind 230 stands still.
 *      Kinds 7 and 13 tip over from their step on. Kind 100 flies at the camera in 128 steps
 *      and takes 5 points off. Kind 8 rises, slows down and bursts into twenty splinters of
 *      kind 9. Kind 11 bursts at a fixed place into pieces of kind 12. Kind 14 jumps up and
 *      throws pieces of kind 15 and one of kind 16. Kind 3 stays 2500 above the ride. Kind 201
 *      throws sparks of kind 202; 202 and 203 are splinters. Kinds from 250 on steer the ride:
 *      250 lets it end when there are too few points, 252 fades in, 253 fades out and ends the
 *      ride, 254 holds it for a time and lets it go on, 255 brakes it, and at a standstill
 *      starts the fade out. A target of kind 5 with hit kind 5 shows another model for one step
 *      when it is hit, and can be hit only while the ride is slow. When a piece of kind 11 is
 *      done, the routine goes on with kind 12 in the same step.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EB53F ff7 RunCoasterTargets */
void RunCoasterTargets(void)
{
    CoasterTarget *target;
    int differenceYKept;
    int thisNewX;
    int differenceX;
    int ageHere;
    s8 angleOrder;
    s8 isCar;
    int index;
    int aheadX;
    int aheadY;
    int nextPlaceZ;
    int unused;
    s16 oneUnusedReach;
    int theAngles[2];
    u8 fadeDarkness;
    int piece;
    CoasterBehaviour *behaviour_cur;
    int distance;
    int ownTrackX;
    int trackY;
    int curTrackZ;
    int unusedKept;
    int newZ;
    int toZUsed;
    int newYKept;

    AddTargetsOfRide();
    ShowCoasterSight();
    ShowCoasterBeams();
    for (index = 0; index < 100; index++) {
        target = (CoasterTarget *)(index * 316 + (int)coasterTargets);
        behaviour_cur = (CoasterBehaviour *)((int)target + 40);
        oneUnusedReach = 0;
        if (target->isUsed) {
            angleOrder = 0;
            isCar = 0;
            switch (behaviour_cur->kind) {
            case 100:
                if (behaviour_cur->isNew == 1) {
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->hitKind = 1;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->x;
                    behaviour_cur->thirdWork = target->y;
                    behaviour_cur->fourthWork = target->z;
                    behaviour_cur->points = 0;
                } else {
                    behaviour_cur->age++;
                    behaviour_cur->progress++;
                }
                if (behaviour_cur->stepsLeft) {
                    ageHere = behaviour_cur->progress;
                    GetTrackPlace(ridePosition + 0x2fffd, -100, (CoasterTarget *)&ownTrackX, (PsxShortVector *)theAngles);
                    thisNewX = behaviour_cur->pathEnd + (ageHere * (-behaviour_cur->pathEnd + ownTrackX) >> 7);
                    newYKept = behaviour_cur->thirdWork + (ageHere * (-behaviour_cur->thirdWork + trackY) >> 7);
                    newZ = behaviour_cur->fourthWork + (ageHere * (-behaviour_cur->fourthWork + curTrackZ) >> 7);
                    target->x = thisNewX;
                    target->y = newYKept;
                    target->z = newZ;
                    GetTrackPlace(ridePosition + 0x3fffc, -100, (CoasterTarget *)&ownTrackX, (PsxShortVector *)theAngles);
                    differenceX = target->x - ownTrackX;
                    differenceYKept = target->y - trackY;
                    toZUsed = target->z - curTrackZ;
                    distance = PsxSquareRoot0(differenceX * differenceX + differenceYKept * differenceYKept + toZUsed * toZUsed);
                    if (behaviour_cur->age > 128) {
                        if (coasterPoints > 5) {
                            coasterPoints -= 5;
                        } else {
                            coasterPoints = 0;
                        }
                        behaviour_cur->stepsLeft = 0;
                    }
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 17:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->pathLength - 2 << 16;
                } else {
                    behaviour_cur->age++;
                }
                if (behaviour_cur->ownSetting < rideStep) {
                    behaviour_cur->progress += behaviour_cur->pathSpeed;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                    if (behaviour_cur->progress < behaviour_cur->pathEnd) {
                        GetTargetPathPlace(behaviour_cur->progress, (void *)target->pathPoints, target, 0);
                        target->angleX = 0;
                        target->angleY = 0;
                        target->angleZ = 0;
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 0:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->pathLength - 1 << 16;
                } else {
                    behaviour_cur->age++;
                }
                behaviour_cur->progress += behaviour_cur->pathSpeed;
                if (behaviour_cur->repeats == 1) {
                    behaviour_cur->progress %= behaviour_cur->pathEnd;
                }
                if (behaviour_cur->progress > behaviour_cur->pathEnd) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    GetTargetPathPlace(behaviour_cur->progress, (void *)target->pathPoints, target, 0);
                    target->angleX += behaviour_cur->ownSetting;
                    target->angleY += behaviour_cur->turnY;
                    target->angleZ += behaviour_cur->turnZ;
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 1:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->pathLength - 1 << 16;
                } else {
                    behaviour_cur->age++;
                }
                behaviour_cur->progress += behaviour_cur->pathSpeed;
                if (behaviour_cur->repeats == 1) {
                    behaviour_cur->progress %= behaviour_cur->pathEnd;
                }
                if (behaviour_cur->progress > behaviour_cur->pathEnd) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    GetTargetPathPlace(behaviour_cur->progress, (void *)target->pathPoints, target, 0);
                    GetTargetPathPlace((behaviour_cur->progress + 0x10000) % (target->pathLength - 1 << 16), (void *)target->pathPoints, (CoasterTarget *)&aheadX, 0);
                    differenceX = aheadX - target->x;
                    differenceYKept = aheadY - target->y;
                    toZUsed = nextPlaceZ - target->z;
                    target->angleX = PsxArcTan(differenceYKept, PsxSquareRoot0(differenceX * differenceX + toZUsed * toZUsed));
                    target->angleY = -PsxArcTan(toZUsed, differenceX) - 0x400;
                    target->angleZ = 0;
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 10:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(0, 1);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->pathLength - 1 << 16;
                } else {
                    behaviour_cur->age++;
                }
                behaviour_cur->progress += behaviour_cur->pathSpeed;
                if (behaviour_cur->repeats == 1) {
                    behaviour_cur->progress %= behaviour_cur->pathEnd;
                }
                if (behaviour_cur->progress > behaviour_cur->pathEnd) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    isCar = 1;
                    GetTrackPlace(ridePosition + 0x3fffc, 10, target, (PsxShortVector *)((int)target + 24));
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 4:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    GetTargetPathPlace(0, (void *)target->pathPoints, target, 0);
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->ownSetting < rideStep) {
                    behaviour_cur->pathEnd += 4;
                }
                if (behaviour_cur->stepsLeft) {
                    target->y += behaviour_cur->pathEnd;
                    if (target->y > 0) {
                        behaviour_cur->stepsLeft = 0;
                    }
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 5:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = target->pathLength - 1 << 16;
                    target->angleX = behaviour_cur->ownSetting;
                    target->angleY = behaviour_cur->turnY;
                    target->angleZ = behaviour_cur->turnZ;
                }
                behaviour_cur->progress += behaviour_cur->pathSpeed;
                if (behaviour_cur->repeats == 1) {
                    behaviour_cur->progress %= behaviour_cur->pathEnd;
                }
                if (behaviour_cur->progress > behaviour_cur->pathEnd) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                target->angleX += behaviour_cur->stepX;
                target->angleY += behaviour_cur->stepY;
                target->angleZ += behaviour_cur->stepZ;
                if (behaviour_cur->hitKind == 5) {
                    target->instance->model = (CoasterModel *)slowTargetModels[behaviour_cur->showsHit];
                }
                if (behaviour_cur->showsHit == 1) {
                    behaviour_cur->showsHit = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    GetTargetPathPlace(behaviour_cur->progress, (void *)target->pathPoints, target, 0);
                    if (behaviour_cur->isHit) {
                        if (behaviour_cur->hitKind != 5) {
                            HitCoasterTarget((HitCoasterTargetRecord *)target);
                        } else if (rideSpeed < 0x4015) {
                            HitCoasterTarget((HitCoasterTargetRecord *)target);
                        }
                        if (behaviour_cur->hitKind == 5) {
                            behaviour_cur->showsHit = 1;
                        }
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 2:
                if (behaviour_cur->isNew == 1) {
                    if (behaviour_cur->startSound) {
                        PlayCoasterSound(behaviour_cur->startSound);
                    }
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = rand() % behaviour_cur->ownSetting * 2 - behaviour_cur->ownSetting - 1;
                    behaviour_cur->pathEnd = 0;
                    behaviour_cur->thirdWork = 0;
                    behaviour_cur->fourthWork = target->pathLength - 1 << 16;
                    target->angleX = 0;
                    target->angleY = 0;
                    target->angleZ = 0;
                    GetTargetPathPlace(0, (void *)target->pathPoints, target, 0);
                }
                behaviour_cur->thirdWork += behaviour_cur->pathSpeed;
                if (behaviour_cur->thirdWork > behaviour_cur->fourthWork) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->pathEnd > behaviour_cur->progress) {
                    behaviour_cur->pathEnd -= 5;
                }
                if (behaviour_cur->pathEnd < behaviour_cur->progress) {
                    behaviour_cur->pathEnd += 5;
                }
                target->angleX = behaviour_cur->pathEnd;
                target->angleY += behaviour_cur->turnY;
                if (behaviour_cur->stepsLeft) {
                    GetTargetPathPlace(behaviour_cur->thirdWork, (void *)target->pathPoints, target, 0);
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 230:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 7:
            case 13:
                if (behaviour_cur->isNew == 1) {
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    target->angleX = behaviour_cur->ownSetting;
                    target->angleY = behaviour_cur->turnY;
                    target->angleZ = 0;
                    GetTargetPathPlace(0, (void *)target->pathPoints, target, 0);
                    behaviour_cur->progress = 0;
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (*(int *)((char *)behaviour_cur + 100) < rideStep && behaviour_cur->progress++ < behaviour_cur->stepY) {
                    target->angleX += behaviour_cur->stepX;
                }
                if (behaviour_cur->stepsLeft) {
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 11:
                PlayCoasterSound(142);
                for (piece = 0; piece < behaviour_cur->ownSetting; piece++) {
                    AddTargetEffect(0x3446, -0x2710, 0x20cb, 12, 42);
                }
                RemoveCoasterTarget(target);
            case 12:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 100;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = rand() % 60 - 30;
                    behaviour_cur->pathEnd = -rand() % 200;
                    behaviour_cur->thirdWork = rand() % 60 - 30;
                } else {
                    behaviour_cur->age++;
                }
                behaviour_cur->pathEnd++;
                target->x += behaviour_cur->progress;
                target->y += behaviour_cur->pathEnd;
                target->z += behaviour_cur->thirdWork;
                target->angleX += 10;
                target->angleY += 400;
                target->angleZ += 200;
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 8:
                if (behaviour_cur->isNew == 1) {
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->progress = 0;
                    GetTargetPathPlace(0, (void *)target->pathPoints, target, 0);
                }
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    target->y -= behaviour_cur->ownSetting;
                    behaviour_cur->ownSetting -= *(int *)((char *)behaviour_cur + 96);
                    if (behaviour_cur->ownSetting < 0) {
                        PlayCoasterSound(152);
                        for (piece = 0; piece < 20; piece++) {
                            AddTargetEffect(target->x, target->y, target->z, 9, rand() % 3 + 68);
                        }
                        behaviour_cur->stepsLeft = 0;
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 9:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 100;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = rand() % 60 - 30;
                    behaviour_cur->pathEnd = rand() % 60 - 30;
                    behaviour_cur->thirdWork = rand() % 60 - 30;
                } else {
                    behaviour_cur->age++;
                }
                target->x += behaviour_cur->progress;
                target->y += behaviour_cur->pathEnd;
                target->z += behaviour_cur->thirdWork;
                target->angleX += 10;
                target->angleY += 400;
                target->angleZ += 200;
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 14:
                if (behaviour_cur->isNew == 1) {
                    PlayCoasterSound(10);
                    SelectTargetPath(behaviour_cur->path, 0);
                    target->pathPoints = (int)targetPathPoints;
                    target->pathLength = targetPathLength;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->stepsLeft = 1;
                    behaviour_cur->isHit = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = -70;
                    GetTargetPathPlace(0, (void *)target->pathPoints, target, 0);
                }
                behaviour_cur->progress++;
                behaviour_cur->age++;
                if (behaviour_cur->age == 5) {
                    for (piece = 0; piece < behaviour_cur->ownSetting; piece++) {
                        AddTargetEffect(target->x + rand() % 100 + (-50), target->y + 500, target->z + rand() % 100 + (-50), 15, 42);
                    }
                    AddTargetEffect(target->x, target->y, target->z, 16, 41);
                }
                if (behaviour_cur->progress < 0) {
                    target->angleY += 20;
                }
                if (behaviour_cur->progress == 80) {
                    behaviour_cur->stepsLeft = 0;
                }
                target->y += behaviour_cur->progress;
                if (behaviour_cur->lastStep < rideStep) {
                    behaviour_cur->stepsLeft = 0;
                }
                if (behaviour_cur->stepsLeft) {
                    if (behaviour_cur->isHit) {
                        HitCoasterTarget((HitCoasterTargetRecord *)target);
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 15:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 200;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = rand() % 80 - 40;
                    behaviour_cur->pathEnd = rand() % 80 - 40;
                    behaviour_cur->thirdWork = -(rand() % 40 + 40);
                } else {
                    behaviour_cur->age++;
                }
                behaviour_cur->thirdWork++;
                target->angleX += 480;
                target->angleY += 40;
                target->angleZ += 610;
                target->x += behaviour_cur->progress;
                target->y += behaviour_cur->thirdWork;
                target->z += behaviour_cur->pathEnd;
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 16:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 200;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = -60;
                } else {
                    behaviour_cur->age++;
                }
                if (behaviour_cur->age > 20) {
                    target->y += behaviour_cur->progress;
                    behaviour_cur->progress++;
                }
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 3:
                target->x = ridePlaceX;
                target->y = ridePlaceY - 0x9c4;
                target->z = ridePlaceZ;
                target->angleX = 0;
                target->angleY = 0;
                target->angleZ = 0;
                oneUnusedReach = 1000;
                break;
            case 201:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->stepsLeft = 20;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->isHit = 0;
                } else {
                    behaviour_cur->age++;
                }
                AddTargetEffect(target->x, target->y, target->z, 202, 42);
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 202:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 50;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = rand() % 20 - 10;
                    behaviour_cur->pathEnd = rand() % 40 - 20;
                    behaviour_cur->thirdWork = rand() % 20 - 10;
                } else {
                    behaviour_cur->age++;
                }
                target->x += behaviour_cur->progress;
                target->y += behaviour_cur->pathEnd;
                target->z += behaviour_cur->thirdWork;
                target->angleX += 10;
                target->angleY += 100;
                target->angleZ += 20;
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 203:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isHit = 0;
                    behaviour_cur->stepsLeft = 50;
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = rand() % 200 - 100;
                    behaviour_cur->pathEnd = rand() % 200 - 100;
                    behaviour_cur->thirdWork = rand() % 200 - 100;
                } else {
                    behaviour_cur->age++;
                }
                target->x += behaviour_cur->progress;
                target->y += behaviour_cur->pathEnd;
                target->z += behaviour_cur->thirdWork;
                target->angleX = target->angleX;
                target->angleY += 300;
                target->angleZ = target->angleZ;
                behaviour_cur->stepsLeft--;
                if (!behaviour_cur->stepsLeft) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 255:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                } else {
                    behaviour_cur->age++;
                }
                if (rideSpeed > behaviour_cur->lastStep) {
                    rideSpeed -= behaviour_cur->points;
                }
                if (rideSpeed < 0) {
                    rideSpeed = 0;
                    AddTargetEffect(0, 0, 0, 253, 29);
                }
                if (behaviour_cur->age > behaviour_cur->repeats) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 254:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    behaviour_cur->progress = 0;
                    behaviour_cur->pathEnd = clock();
                    behaviour_cur->thirdWork = 0;
                } else {
                    behaviour_cur->age++;
                }
                if (!behaviour_cur->progress) {
                    rideSpeed = 0;
                }
                if (behaviour_cur->progress == 1) {
                    rideSpeed += behaviour_cur->repeats;
                    behaviour_cur->thirdWork++;
                }
                if ((clock() - behaviour_cur->pathEnd) / 1000 > behaviour_cur->points / 60) {
                    behaviour_cur->progress = 1;
                }
                if (behaviour_cur->thirdWork > behaviour_cur->lastStep) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 252:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    rideSpeed = 0;
                    coasterIsShown = 1;
                    AddTargetEffect(0, 0, 0, 3, 59);
                } else {
                    behaviour_cur->age++;
                }
                fadeDarkness = 255 - behaviour_cur->age * 2;
                ShowCoasterFade(fadeDarkness);
                if (behaviour_cur->age > 125) {
                    RemoveCoasterTarget(target);
                    rideSpeed = 0x4000;
                }
                break;
            case 253:
                if (behaviour_cur->isNew == 1) {
                    behaviour_cur->isNew = 0;
                    behaviour_cur->age = 0;
                    rideSpeed = 0;
                    FadeCoasterSounds();
                } else {
                    UpdateSound();
                    behaviour_cur->age++;
                }
                fadeDarkness = behaviour_cur->age * 2;
                ShowCoasterFade(fadeDarkness);
                if (behaviour_cur->age > 127) {
                    RemoveCoasterTarget(target);
                    rideSpeed = 0x4000;
                    coasterIsShown = 0;
                    coasterIsOver = 1;
                }
                break;
            case 250:
                if (coasterPoints < behaviour_cur->points) {
                    newTargetSettings[0] = 300;
                    newTargetSecondSetting = 400;
                    newTargetThirdSetting = 0;
                    AddTargetEffect(target->x, target->y, target->z, 255, 30);
                }
                RemoveCoasterTarget(target);
            }
            PsxSetIdentityMatrix((PsxTurnMatrix *)((int)target->instance + 4));
            if (target->angleX || (target->angleY || target->angleZ)) {
                if (!angleOrder) {
                    BuildCoasterTurn((PsxShortVector *)((int)target + 24), (PsxMatrixNode *)((int)target->instance + 4));
                } else if (angleOrder == 1) {
                    PsxRotMatrix((EffectScratchVector *)((int)target + 24), (PsxTurnMatrix *)((int)target->instance + 4));
                } else if (angleOrder == 2) {
                    PsxRotMatrixZYX((ShownEffectTask *)((int)target + 24), (PsxMatrixNode *)((int)target->instance + 4));
                }
            }
            target->instance->placeX = target->x - coasterCameraX;
            target->instance->placeY = target->y - coasterCameraY;
            target->instance->placeZ = target->z - coasterCameraZ;
            if (!isCar) {
                DrawCoasterTarget(target->instance, target);
            } else if (isCar == 1) {
                DrawCoasterCar(target->instance);
            }
        }
    }
}

/* WHAT IT DOES: Takes hit points off a target that was hit by the beam.
 * HOW: The damage is the power of the beam divided by 32, at least 1. When the hit points fall
 *      below 0 the target is destroyed, else it throws a spark.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005ED498 ff7 HitCoasterTarget */
void HitCoasterTarget(HitCoasterTargetRecord *target)
{
    s8 damage;
    CoasterHitPoints *behaviour;

    behaviour = (CoasterHitPoints *)((int)target + 40);
    damage = beamPower >> 5;
    if (!damage) {
        damage = 1;
    }
    behaviour->hitPoints -= damage;
    if (behaviour->hitPoints < 0) {
        DestroyCoasterTarget(target);
    } else {
        AddTargetEffect(target->x, target->y, target->z, 202, 63);
    }
}

/* WHAT IT DOES: Gives the points for a target and lets it break.
 * HOW: The hit kind says how: 1 breaks into three pieces, 2 into three pieces that fly faster,
 *      4 just goes, 5 breaks into a hundred pieces. These also play a sound and show the small
 *      model with the points. Kind 3 stays and gives points for every hit, and each hit turns
 *      it a little.
 * Entry: the target.
 * Exit: nothing; the points are added. */
/* @implements 0x005ED51C ff7 DestroyCoasterTarget */
void DestroyCoasterTarget(HitCoasterTargetRecord *target)
{
    CoasterHitBehaviour *behaviour;
    int piece;

    behaviour = (CoasterHitBehaviour *)((int)target + 40);
    if (behaviour->hitKind == 1) {
        coasterPoints += behaviour->points;
        PlayCoasterSound(behaviour->hitSound);
        behaviour->stepsLeft = 0;
        for (piece = 0; piece < 3; piece++) {
            AddTargetEffect(target->x, target->y, target->z, 202, rand() % 3 + 63);
        }
        shownHitModel = target->instance->modelNumber;
        shownHitPoints = behaviour->points;
        hitShowTime = 100;
        hitIsVisible = 1;
        hitModelAngleX = 0;
        hitModelAngleY = 0;
        hitModelAngleZ = 0;
    }
    if (behaviour->hitKind == 2) {
        coasterPoints += behaviour->points;
        PlayCoasterSound(behaviour->hitSound);
        behaviour->stepsLeft = 0;
        for (piece = 0; piece < 3; piece++) {
            AddTargetEffect(target->x, target->y, target->z, 203, rand() % 3 + 60);
        }
        shownHitModel = target->instance->modelNumber;
        shownHitPoints = behaviour->points;
        hitShowTime = 100;
        hitIsVisible = 1;
        hitModelAngleX = 0;
        hitModelAngleY = 0;
        hitModelAngleZ = 0;
    }
    if (behaviour->hitKind == 3) {
        coasterPoints += behaviour->points;
        target->angleX += behaviour->hitTurn;
    }
    if (behaviour->hitKind == 4) {
        coasterPoints += behaviour->points;
        PlayCoasterSound(behaviour->hitSound);
        behaviour->stepsLeft = 0;
        shownHitModel = target->instance->modelNumber;
        shownHitPoints = behaviour->points;
        hitShowTime = 100;
        hitIsVisible = 1;
        hitModelAngleX = 0;
        hitModelAngleY = 0;
        hitModelAngleZ = 0;
    }
    if (behaviour->hitKind == 5) {
        coasterPoints += behaviour->points;
        PlayCoasterSound(behaviour->hitSound);
        behaviour->stepsLeft = 0;
        for (piece = 0; piece < 100; piece++) {
            AddTargetEffect(target->x, target->y, target->z, 203, rand() % 3 + 63);
        }
        shownHitModel = target->instance->modelNumber;
        shownHitPoints = behaviour->points;
        hitShowTime = 100;
        hitIsVisible = 1;
        hitModelAngleX = 0;
        hitModelAngleY = 0;
        hitModelAngleZ = 0;
    }
}

/* WHAT IT DOES: Prepares the lists that say which scenery and which track is shown during the
 *      ride.
 * HOW: Block 8 of the data lists the triangles that come into view step by step and block 9
 *      those that go; block 2 lists the pieces of track that come and block 3 those that go.
 *      The chains of the shown ones, 12000 triangles and 9000 pieces, start empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005ED860 ff7 SetUpCoasterScenery */
void SetUpCoasterScenery(void)
{
    int trackGoneBlockHeld;
    s16 *theTrackAdded;
    int trackAddedBlock;
    s16 *trianglesGone;
    int myTrianglesGoneBlock;
    s16 *trianglesAdded;
    int trianglesAddedBlock;
    CoasterChainLink *link;
    int number;

    sceneryPosition = 0xfffe;
    sceneryOldPosition = 0;
    trianglesAddedBlock = CoasterBlockOffset(8);
    if (trianglesAddedBlock >= coasterDataSize) {
        trianglesAdded = 0;
    } else {
        trianglesAdded = (s16 *)(coasterBlocks + trianglesAddedBlock);
    }
    trianglesAddedList = trianglesAdded;
    myTrianglesGoneBlock = CoasterBlockOffset(9);
    if (myTrianglesGoneBlock >= coasterDataSize) {
        trianglesGone = 0;
    } else {
        trianglesGone = (s16 *)(coasterBlocks + myTrianglesGoneBlock);
    }
    trianglesGoneList = trianglesGone;
    trackAddedBlock = CoasterBlockOffset(2);
    if (trackAddedBlock >= coasterDataSize) {
        theTrackAdded = 0;
    } else {
        theTrackAdded = (s16 *)(coasterBlocks + trackAddedBlock);
    }
    trackAddedList = theTrackAdded;
    trackGoneBlockHeld = CoasterBlockOffset(3);
    trackGoneList = trackGoneBlockHeld >= coasterDataSize ? 0 : (s16 *)(coasterBlocks + trackGoneBlockHeld);
    for (number = 0; number < 0x2ee0; number++) {
        link = &sceneryChain[number];
        link->previous = 0xffff;
        link->next = 0xffff;
    }
    shownTriangleCount = 0;
    for (number = 0; number < 0x2328; number++) {
        link = &trackChain[number];
        link->previous = 0xffff;
        link->next = 0xffff;
    }
    shownTrackCount = 0;
    sceneryIsFirst = 1;
}

/* WHAT IT DOES: Moves the ride on and changes the shown scenery and track in one go; nothing
 *      calls it.
 * HOW: One step of the ride is four points of the track. For each step it takes one group from
 *      each list; 0xFFFF ends a group. At the first call one group more of the triangles is
 *      taken.
 * Entry: the way to go on.
 * Exit: nothing. */
/* @implements 0x005EDA01 ff7 MoveCoasterScenery */
void MoveCoasterScenery(int speed)
{
    u16 trackPiece;
    int stepAfter;
    u16 triangle;
    int stepBefore;
    u32 steps;
    u32 curStep;

    sceneryOldPosition = sceneryPosition;
    sceneryPosition += speed;
    stepBefore = sceneryOldPosition >> 18;
    stepAfter = sceneryPosition >> 18;
    steps = stepAfter - stepBefore;
    rideStep += steps;
    for (curStep = 0; curStep < steps + sceneryIsFirst; curStep++) {
        while (1) {
            triangle = *trianglesAddedList;
            trianglesAddedList++;
            if (triangle == 0xffff) {
                break;
            }
            ShowSceneryTriangle(triangle);
        }
        while (1) {
            triangle = *trianglesGoneList;
            trianglesGoneList++;
            if (triangle == 0xffff) {
                break;
            }
            HideSceneryTriangle(triangle);
        }
    }
    for (curStep = 0; curStep < steps; curStep++) {
        while (1) {
            trackPiece = *trackAddedList;
            trackAddedList++;
            if (trackPiece == 0xffff) {
                break;
            }
            ShowTrackPiece(trackPiece);
        }
        while (1) {
            trackPiece = *trackGoneList;
            trackGoneList++;
            if (trackPiece == 0xffff) {
                break;
            }
            HideTrackPiece(trackPiece);
        }
    }
    if (sceneryIsFirst == 1) {
        sceneryIsFirst = 0;
    }
}

/* WHAT IT DOES: Moves the ride on and puts the scenery and track that come into view into their
 *      chains.
 * HOW: One step of the ride is four points of the track. For each step it takes one group from
 *      each list; 0xFFFF ends a group. At the first call one group more of the triangles is
 *      taken.
 * Entry: the way to go on.
 * Exit: nothing; the steps made are kept for the other half of the work. */
/* @implements 0x005EDBC9 ff7 AddCoasterScenery */
void AddCoasterScenery(int speed)
{
    u16 trackPiece;
    int stepAfter;
    u16 triangle;
    int stepBefore;
    u32 theStep;

    sceneryOldPosition = sceneryPosition;
    sceneryPosition += speed;
    stepBefore = sceneryOldPosition >> 18;
    stepAfter = sceneryPosition >> 18;
    rideStepsMade = stepAfter - stepBefore;
    rideStep += rideStepsMade;
    for (theStep = 0; theStep < rideStepsMade + sceneryIsFirst; theStep++) {
        while (1) {
            triangle = *trianglesAddedList;
            trianglesAddedList++;
            if (triangle == 0xffff) {
                break;
            }
            ShowSceneryTriangle(triangle);
        }
    }
    for (theStep = 0; theStep < rideStepsMade; theStep++) {
        while (1) {
            trackPiece = *trackAddedList;
            trackAddedList++;
            if (trackPiece == 0xffff) {
                break;
            }
            ShowTrackPiece(trackPiece);
        }
    }
}

/* WHAT IT DOES: Takes the scenery and track that go out of view out of their chains.
 * HOW: Works like the adding, for the steps that were made there, after both were drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EDCF2 ff7 RemoveCoasterScenery */
void RemoveCoasterScenery(void)
{
    u16 trackPiece;
    u16 triangle;
    u32 theStep;

    for (theStep = 0; theStep < rideStepsMade + sceneryIsFirst; theStep++) {
        while (1) {
            triangle = *trianglesGoneList;
            trianglesGoneList++;
            if (triangle == 0xffff) {
                break;
            }
            HideSceneryTriangle(triangle);
        }
    }
    for (theStep = 0; theStep < rideStepsMade; theStep++) {
        while (1) {
            trackPiece = *trackGoneList;
            trackGoneList++;
            if (trackPiece == 0xffff) {
                break;
            }
            HideTrackPiece(trackPiece);
        }
    }
    if (sceneryIsFirst == 1) {
        sceneryIsFirst = 0;
    }
}

/* WHAT IT DOES: Puts a triangle of the scenery at the end of the chain of shown ones.
 * HOW: Starts the chain when it is empty.
 * Entry: the number of the triangle.
 * Exit: nothing. */
/* @implements 0x005EDDE1 ff7 ShowSceneryTriangle */
void ShowSceneryTriangle(u16 triangle)
{
    s16 oldNext;
    s16 oldPrevious;

    oldPrevious = sceneryChain[triangle].previous;
    oldNext = sceneryChain[triangle].next;
    if (!shownTriangleCount) {
        firstSceneryTriangle = triangle;
        lastSceneryTriangle = triangle;
        shownTriangleCount = 1;
    } else {
        sceneryChain[triangle].previous = lastSceneryTriangle;
        sceneryChain[lastSceneryTriangle].next = triangle;
        lastSceneryTriangle = triangle;
        shownTriangleCount++;
    }
}

/* WHAT IT DOES: Takes a triangle of the scenery out of the chain of shown ones.
 * HOW: Ties its neighbours together and moves the start or the end of the chain when needed.
 * Entry: the number of the triangle.
 * Exit: nothing. */
/* @implements 0x005EDE88 ff7 HideSceneryTriangle */
void HideSceneryTriangle(u16 triangle)
{
    u16 next;
    u16 previous;

    previous = sceneryChain[triangle].previous;
    next = sceneryChain[triangle].next;
    if (previous != 0xffff) {
        sceneryChain[previous].next = next;
    } else {
        firstSceneryTriangle = next;
    }
    if (next != 0xffff) {
        sceneryChain[next].previous = previous;
    } else {
        lastSceneryTriangle = previous;
    }
    sceneryChain[triangle].previous = 0xffff;
    sceneryChain[triangle].next = 0xffff;
    shownTriangleCount--;
}

/* WHAT IT DOES: Puts a piece of the track at the end of the chain of shown ones.
 * HOW: Starts the chain when it is empty.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x005EDF57 ff7 ShowTrackPiece */
void ShowTrackPiece(u16 piece)
{
    if (!shownTrackCount) {
        firstTrackPiece = piece;
        trackChain[piece].previous = 0xffff;
        trackChain[piece].next = 0xffff;
        lastTrackPiece = piece;
        shownTrackCount = 1;
    } else {
        trackChain[piece].previous = lastTrackPiece;
        trackChain[piece].next = 0xffff;
        trackChain[lastTrackPiece].next = piece;
        lastTrackPiece = piece;
        shownTrackCount++;
    }
}

/* WHAT IT DOES: Takes a piece of the track out of the chain of shown ones.
 * HOW: Ties its neighbours together and moves the start or the end of the chain when needed.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x005EE00A ff7 HideTrackPiece */
void HideTrackPiece(u16 piece)
{
    u16 next;
    u16 previous;

    previous = trackChain[piece].previous;
    next = trackChain[piece].next;
    if (previous != 0xffff) {
        trackChain[previous].next = next;
    } else {
        firstTrackPiece = next;
    }
    if (next != 0xffff) {
        trackChain[next].previous = previous;
    } else {
        lastTrackPiece = previous;
    }
    shownTrackCount--;
}
