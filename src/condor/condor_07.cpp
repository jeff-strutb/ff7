#include "game.h"

/* WHAT IT DOES: Tells whether a unit is one that fights man against man.
 * HOW: That is so for the roles 1, 2, 5, 6 and 7: fighters, archers, the healer, the worker and
 *      the enemies. Units that stand and those that shoot from their place do not.
 * Entry: the unit.
 * Exit: 1 when it fights, else 0. */
/* @implements 0x005FF250 ff7 CanFortUnitFight */
s16 CanFortUnitFight(FortUnit *unit)
{
    s16 canFight;

    canFight = 0;
    switch (unit->role) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        canFight = 1;
    }
    return canFight;
}

/* WHAT IT DOES: Is called for a unit that fades and does nothing.
 * HOW: The body is empty.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x005FF2A9 ff7 DoNothingForFadingUnit */
void DoNothingForFadingUnit(int unit)
{
}

/* WHAT IT DOES: Moves on the animation of all units.
 * HOW: Goes through the 40 places of both sides.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FF2AE ff7 AnimateFortUnits */
void AnimateFortUnits(void)
{
    int slot;
    FortUnit *unit;

    unit = (FortUnit *)&fortUnits[0].flags;
    for (slot = 0; slot < 40; slot++) {
        if (unit->flags) {
            AnimateFortUnit(unit);
        }
        *(int *)&unit += 120;
    }
}

/* WHAT IT DOES: Moves all units on, lets the fallen fade and works out how far the enemy has
 *      come.
 * HOW: Only one fallen unit fades at a time, in 40 frames; the others wait with a fade time of
 *      255. When the commander, kind 16, has faded the battle is won. A unit moves each time
 *      its waiting time is over; the speed of the battle is taken off that time. A unit in
 *      contact with an enemy fights instead. The enemy that is highest up the map gives the
 *      gauge from 0 to 96. The player's unit that is lowest, with its sight added, gives the
 *      line behind which units can be placed, at 928 at most.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FF2FA ff7 UpdateFortUnits */
void UpdateFortUnits(void)
{
    int highestEnemyY;
    int index;
    s16 thisUnitLimit;
    s16 oldAdvance;
    FortUnit *place;
    int lowestAllyY;

    highestEnemyY = 0x400;
    lowestAllyY = 480;
    place = (FortUnit *)&fortUnits[0].flags;
    for (index = 0; index < 40; index++) {
        if (place->flags) {
            if (!place->fadeTime && place->flags & 0x10) {
                CountFortUnitStun(place);
            }
            if (place->fadeTime) {
                if (!fortUnitFading) {
                    if (place->fadeTime == 255) {
                        place->fadeTime = 80;
                        PlayFortSoundAt(22, 3, place->x);
                        DoNothingForFortMarker((int)place, 0);
                        fortUnitFading = 1;
                        fadingUnitSlot = index;
                    }
                } else if (fadingUnitSlot == index) {
                    if (place->fadeTime != 255) {
                        place->fadeTime -= 2;
                        if (!place->fadeTime) {
                            place->fadeTime = 0;
                            place->flags = 0;
                            fortUnitFading = 0;
                            fadingUnitSlot = 0xffff;
                            if (place->kind == 16 && !fortOutcome) {
                                fortOutcome = 1;
                            }
                        } else {
                            DoNothingForFadingUnit((int)place);
                        }
                    } else {
                        place->fadeTime = 60;
                    }
                }
            } else {
                if (place->kind >= 16) {
                    if (highestEnemyY >= place->y) {
                        highestEnemyY = place->y;
                    }
                } else {
                    thisUnitLimit = place->y + place->sight * 16;
                    if (lowestAllyY <= thisUnitLimit) {
                        lowestAllyY = thisUnitLimit;
                    }
                }
                if (!(place->flags & 4)) {
                    if (fortCursorMode <= 1 && !fortPaused) {
                        place->waitTime -= fortSpeed;
                        if (!place->waitTime || place->waitTime >= 0xff00) {
                            place->waitTime = place->moveDelay;
                            MoveFortUnitOn(place, index);
                        }
                    }
                } else {
                    if (fortCursorMode <= 1 && (!fortNotice && CanFortUnitFight(place))) {
                        FightFortOpponent(place, index);
                    }
                }
                AnimateFortUnit(place);
            }
        }
        *(int *)&place += 120;
    }
    oldAdvance = fortEnemyAdvance;
    if (highestEnemyY <= 448) {
        fortEnemyAdvance = 96;
    } else {
        fortEnemyAdvance = 96 - (highestEnemyY - 448) / 6;
    }
    if (fortEnemyAdvance < 88 && oldAdvance >= 88) {
        PlayFortSound(0, 1);
    }
    fortPlaceLimit = lowestAllyY;
    if (fortPlaceLimit >= 928) {
        fortPlaceLimit = 928;
    }
}

/* WHAT IT DOES: Counts down the time a unit stands still after it was hit by a shot.
 * HOW: At the end the bit for being hit goes and the unit walks again, unless it is striking.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x005FF600 ff7 CountFortUnitStun */
void CountFortUnitStun(FortUnit *unit)
{
    s16 firstPose;

    if (unit->stunTime) {
        unit->stunTime--;
        if (!unit->stunTime) {
            unit->flags = unit->flags & 0xef;
            if (unit->action != 2) {
                unit->action = 1;
                firstPose = StartFortAnimation(unit);
            }
        }
    }
}

/* WHAT IT DOES: Lets a unit take its turn.
 * HOW: Heals it first when it is being healed. A unit that is being healed or was hit does
 *      nothing else.
 * Entry: the unit and its slot.
 * Exit: nothing. */
/* @implements 0x005FF66C ff7 MoveFortUnitOn */
void MoveFortUnitOn(FortUnit *unit, int slot)
{
    s16 unitFlags;

    unitFlags = unit->flags;
    if (unitFlags & 0x40) {
        HealFortUnit(unit);
    }
    if (!(unitFlags & 0x50)) {
        RunFortUnitRole(unit, slot);
    }
}

/* WHAT IT DOES: Gives health back to a unit that is being healed.
 * HOW: The amount stands in the loaded data at 28. Shows it as a number and holds the health at
 *      its highest value. The bit for being healed goes.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x005FF6B0 ff7 HealFortUnit */
void HealFortUnit(FortUnit *unit)
{
    s16 thisAmount;
    s16 newHealth;
    s16 numberSlot;
    s16 *dataAmount;

    unit->flags = unit->flags & 0xbf;
    thisAmount = *(s8 *)((char *)fortData + 14);
    dataAmount = (s16 *)((int)fortData + 28);
    thisAmount = *dataAmount;
    numberSlot = FindFreeDamageNumber();
    if (numberSlot != 255) {
        damageNumbers[numberSlot].frame = 0x8001;
        damageNumbers[numberSlot].amount = thisAmount;
        damageNumbers[numberSlot].x = unit->x;
        damageNumbers[numberSlot].y = unit->y;
        SetDamageNumber(numberSlot, thisAmount);
    }
    PlayFortSound(1, 4);
    newHealth = unit->health;
    newHealth += thisAmount;
    if (newHealth >= unit->fullHealth) {
        newHealth = unit->fullHealth;
        unit->flags = unit->flags & 0xbf;
    }
    unit->health = newHealth;
    if (chosenFortUnit != -1) {
        UpdateFortUnitHealth();
    }
}

/* WHAT IT DOES: Lets a unit fight with the one it has met.
 * HOW: As long as both touch, it begins a blow when the other is not in one, and does the next
 *      step of the blow. When they do not touch any more the fight is dropped; an enemy then
 *      takes up its route again.
 * Entry: the unit and its slot.
 * Exit: nothing. */
/* @implements 0x005FF7D3 ff7 FightFortOpponent */
void FightFortOpponent(FortUnit *unit, int slot)
{
    s16 fallenCount;
    s16 answer;
    int myAttackerSlot;
    int victimSlot;

    answer = TouchesFortUnit(unit, unit->opponent);
    if (answer != -1) {
        if (!unit->hitStep) {
            if (!fortUnits[fortUnits[slot].opponent].hitStep) {
                unit->hitStep = 1;
            }
        } else if (!fortState) {
            myAttackerSlot = slot;
            victimSlot = fortUnits[slot].opponent;
            answer = RunFortHit(myAttackerSlot, victimSlot);
            if (answer == 1) {
                unit->hitStep = 0;
                unit->hitValue = 120;
            }
            if (answer == 2) {
                fallenCount++;
            }
        }
    } else {
        unit->flags = 1;
        unit->opponent = 255;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->unusedCounter = 0;
        if (unit->kind < 16) {
            unit->facing = 0;
        } else {
            if (unit->routeStep & 0xff) {
                unit->routeStep--;
            }
            TakeNextFortRoutePoint(unit);
        }
    }
}

/* WHAT IT DOES: Moves on the animation of one unit.
 * HOW: Counts the frames of the pose and takes the next step of the animation when they are
 *      over. A pose with its bit 7 set also moves a swaying value up and down between 0 and 511
 *      by 16; nothing draws it. The turn that is drawn follows the angle at once; both sides of
 *      the test do the same.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x005FF905 ff7 AnimateFortUnit */
void AnimateFortUnit(FortUnit *unit)
{
    u16 thisSway;
    u16 poseStep;

    thisSway = unit->sway & 0x1ff;
    if (unit->poseTime != 255) {
        if (!unit->poseTime) {
            poseStep = NextFortAnimationStep(unit);
            if (poseStep & 0x80) {
                if (!(unit->sway & 0x200)) {
                    thisSway += 16;
                    unit->sway = thisSway;
                    if (thisSway >= 511) {
                        unit->sway = 0x3ff;
                    }
                } else {
                    thisSway -= 16;
                    unit->sway = thisSway | 0x200;
                    if (thisSway >= 0xff00) {
                        unit->sway = 0;
                    }
                }
            }
        } else {
            unit->poseTime--;
        }
    }
    if (unit->kind < 16) {
        unit->drawnFacing = unit->facing;
    } else {
        unit->drawnFacing = unit->facing;
    }
}

/* WHAT IT DOES: Lets a unit do what belongs to its role.
 * HOW: Keeps the place of the unit first, so that a step can be taken back. A unit that has an
 *      opponent only loses the bit for fighting here.
 * Entry: the unit and its slot.
 * Exit: nothing. */
/* @implements 0x005FFA20 ff7 RunFortUnitRole */
void RunFortUnitRole(FortUnit *unit, int slot)
{
    keptFractionX = unit->fractionX;
    keptFractionY = unit->fractionY;
    keptUnitX = unit->x;
    keptUnitY = unit->y;
    keptUnitDepth = unit->depth;
    keptViewX = unit->viewX;
    keptViewY = unit->viewY;
    keptViewZ = unit->viewZ;
    if (unit->opponent == 255) {
        switch (unit->role) {
        case 0:
            break;
        case 1:
            RunFortFighter(unit);
            break;
        case 2:
            RunFortArcher(unit);
            break;
        case 3:
        case 4:
            RunFortShooter(unit);
            break;
        case 5:
            RunFortHealer(unit);
            break;
        case 6:
            RunFortWorker(unit);
            break;
        case 7:
            RunFortEnemy(unit);
        }
    } else {
        unit->actionFlags = unit->actionFlags & 0xfd;
    }
}

/* WHAT IT DOES: Moves a unit by one step.
 * HOW: The step is in 1/256; the fractions are kept, and whole places are added to the place on
 *      the map and to that of the model.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x005FFB46 ff7 StepFortUnit */
void StepFortUnit(FortUnit *unit)
{
    u16 sum;

    sum = unit->fractionX & 0xff;
    sum += unit->stepX;
    unit->fractionX = sum;
    sum = sum >> 8;
    if (sum) {
        if (sum >= 128) {
            sum |= 0xff00;
        }
        unit->x += sum;
        unit->viewX += sum;
    }
    sum = unit->fractionY & 0xff;
    sum += unit->stepY;
    unit->fractionY = sum;
    sum = sum >> 8;
    if (sum) {
        if (sum >= 128) {
            sum |= 0xff00;
        }
        unit->y += sum;
        unit->viewY += sum;
    }
}

/* WHAT IT DOES: Begins a fight when a unit touches one of the other side.
 * HOW: Looks for the nearest unit of the other side that it touches. Both get the bit for
 *      fighting, turn to each other and take the other as the opponent, as far as they are
 *      units that fight. When the fight is new, a notice tells of it.
 * Entry: the unit and its slot.
 * Exit: nothing. */
/* @implements 0x005FFC59 ff7 MeetFortOpponent */
void MeetFortOpponent(FortUnit *unit, int slot)
{
    s16 wasFighting;
    s16 slotFound;
    FortUnit *theOpponent;

    slotFound = 0xffff;
    if (unit->kind < 16) {
        if (CanFortUnitFight(unit)) {
            slotFound = FindFortUnitsNear(unit, 20, 40);
        }
    } else {
        slotFound = FindFortUnitsNear(unit, 0, 20);
    }
    if (slotFound != -1) {
        theOpponent = &fortUnits[slotFound];
        wasFighting = (unit->flags | theOpponent->flags) & 4;
        if (CanFortUnitFight(unit)) {
            unit->flags = unit->flags | 4;
            SetFortStep(unit->x, unit->y, theOpponent->x, theOpponent->y);
            unit->stepX = fortStepX;
            unit->stepY = fortStepY;
            unit->facing = GetFortStepAngle((FortStep *)((int)unit + 88));
            if (unit->opponent == 255) {
                unit->opponent = slotFound;
            }
        }
        if (CanFortUnitFight(theOpponent)) {
            theOpponent->flags = theOpponent->flags | 4;
            SetFortStep(theOpponent->x, theOpponent->y, unit->x, unit->y);
            theOpponent->stepX = fortStepX;
            theOpponent->stepY = fortStepY;
            theOpponent->facing = GetFortStepAngle((FortStep *)((int)theOpponent + 88));
            if (theOpponent->opponent == 255) {
                theOpponent->opponent = slot;
            }
        }
        if (unit->kind < 16) {
            fortTargetX = unit->x;
            fortTargetY = unit->y;
            fortFightUnit = slot;
            slotFound = ((int)unit - (int)&fortUnits[0].flags) / 120;
        } else {
            fortTargetX = theOpponent->x;
            fortTargetY = theOpponent->y;
            fortFightUnit = slotFound;
            slotFound = ((int)theOpponent - (int)&fortUnits[0].flags) / 120;
        }
        if (!wasFighting) {
            ShowFortNotice(0, slotFound);
        }
    }
}

/* WHAT IT DOES: Runs one turn of an enemy.
 * HOW: Kind 19 shoots first when it can. Else the enemy walks along its route and looks for a
 *      unit to go after, with a pause between two searches; it follows that unit until it is
 *      gone or the way is blocked. The battle is lost when an enemy reaches the pieces of
 *      ground 204 to 207 or the place in front of the entrance.
 * Entry: the unit.
 * Exit: always 0. */
/* @implements 0x005FFEB5 ff7 RunFortEnemy */
s16 RunFortEnemy(FortUnit *unit)
{
    s16 followed;
    s16 isNewAction;
    s16 oneFoundSlot;
    s16 animation;

    if (unit->kind == 19 && TryFortArrow(unit) == 1) {
        return 0;
    }
    isNewAction = 0;
    switch (unit->task) {
    case 0:
        unit->task = 1;
        unit->actionFlags = 1;
        if (unit->action) {
            unit->action = 0;
            unit->actionFlags = 0;
            isNewAction++;
        }
        break;
    case 1:
        if (!unit->searchPause) {
            oneFoundSlot = FindFortEnemyTarget(unit);
        } else {
            unit->searchPause--;
            oneFoundSlot = 0xffff;
        }
        if (oneFoundSlot == -1) {
            if (unit->action != 1) {
                unit->action = 1;
                unit->actionFlags = unit->actionFlags | 1;
                isNewAction++;
            }
        } else {
            unit->targetSlot = oneFoundSlot;
            unit->actionFlags = unit->actionFlags | 2;
            unit->task = 3;
            fortTargetX = fortUnits[oneFoundSlot].x;
            fortTargetY = fortUnits[oneFoundSlot].y;
            SendFortUnitToTarget(unit);
        }
        break;
    case 2:
        unit->actionFlags = 2;
        break;
    case 3:
        if (unit->flags & 0x20) {
            if (unit->targetSlot != 255) {
                unit->targetSlot = 255;
                unit->searchPause = unit->moveDelay;
                unit->task = 1;
                ResumeFortRoute(unit);
            }
        } else {
            followed = FollowFortTarget(unit);
            if (followed == -2) {
                ResumeFortRoute(unit);
            }
        }
    }
    if (isNewAction) {
        animation = StartFortAnimation(unit);
    }
    WalkFortUnit(unit);
    if (unit->groundPiece >= 204 && (unit->groundPiece <= 207 && !fortOutcome)) {
        fortOutcome = 2;
    }
    if (unit->viewX == 48 && (unit->viewY == -96 && !fortOutcome)) {
        fortOutcome = 2;
    }
    return 0;
}

/* WHAT IT DOES: Lets a unit walk to its goal and look for an opponent.
 * HOW: Walks only when it has a goal. Units that fight look for contact with the other side
 *      after each step.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600122 ff7 WalkFortUnit */
void WalkFortUnit(FortUnit *unit)
{
    int slot;
    int unused;

    slot = ((int)unit - (int)&fortUnits[0].flags) / 120;
    if (unit->targetX | unit->targetY) {
        StepWalkingFortUnit(unit);
    }
    if (CanFortUnitFight(unit)) {
        MeetFortOpponent(unit, slot);
    }
}

/* WHAT IT DOES: Moves a walking unit by one step and checks the ground.
 * HOW: Does nothing when the step is 0 in both directions.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600186 ff7 StepWalkingFortUnit */
void StepWalkingFortUnit(FortUnit *unit)
{
    if (unit->stepX | unit->stepY) {
        StepFortUnit(unit);
        CheckFortUnitGround(unit);
    }
}

/* WHAT IT DOES: Finds the ground a unit has walked on to and what to do at the end of the way.
 * HOW: On a new piece of ground the unit takes its slope. Where no ground is it goes along the
 *      edge or looks for a way around. A unit that went around tries to go straight to its goal
 *      again as soon as it can. When the goal is reached, an enemy takes the next point of its
 *      route; a unit of the player stops and a notice tells of it.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x006001B7 ff7 CheckFortUnitGround */
void CheckFortUnitGround(FortUnit *unit)
{
    int unused;
    s16 piece;

    piece = TestFortGround(unit, unit->groundPiece);
    if (unit->flags & 0x20) {
        if (piece != unit->groundPiece) {
            piece = FindFortGroundNearby(unit);
            if (piece != -1) {
                unit->groundPiece = piece;
                TiltFortUnit(unit);
            } else {
                PassFortGroundEdge(unit);
            }
        } else {
            TurnFortUnitToGoal(unit);
            StepFortUnit(unit);
            piece = FindFortGroundNearby(unit);
            if (piece != -1) {
                unit->groundPiece = piece;
                TiltFortUnit(unit);
                unit->flags = unit->flags & 0xdf;
            } else {
                PassFortGroundEdge(unit);
            }
        }
    } else if (piece != unit->groundPiece) {
        piece = FindFortGroundNearby(unit);
        if (piece != -1) {
            unit->groundPiece = piece;
            TiltFortUnit(unit);
        } else {
            PassFortGroundEdge(unit);
        }
    }
    if (unit->targetX == unit->x) {
        unit->stepX = 0;
    }
    if (unit->targetY == unit->y) {
        unit->stepY = 0;
    }
    if (!(unit->stepX | unit->stepY)) {
        unit->targetY = 0;
        unit->targetX = 0;
        if (unit->kind >= 16) {
            TakeNextFortRoutePoint(unit);
        } else {
            unit->task = 0;
            unit->actionFlags = unit->actionFlags & 0xfe;
            unit->stepX = 0;
            unit->stepY = 0;
            unit->stepZ = 0;
            if (chosenFortUnit == -1) {
                chosenFortUnit = ((int)unit - (int)&fortUnits[0].flags) / 120;
                UpdateFortUnitHealth();
                chosenFortUnit = 0xffff;
            }
            ShowFortNotice(3, ((int)unit - (int)&fortUnits[0].flags) / 120);
        }
    }
}

/* WHAT IT DOES: Turns a unit to its goal again.
 * HOW: An enemy goes back to the point of its route it was heading for. For a unit of the
 *      player the step to the goal is worked out anew.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x006003FC ff7 TurnFortUnitToGoal */
void TurnFortUnitToGoal(FortUnit *unit)
{
    if (unit->kind >= 16) {
        if (unit->routeStep & 0xff) {
            unit->routeStep--;
        }
        TakeNextFortRoutePoint(unit);
    } else {
        unit->stepX = 0;
        unit->stepY = 0;
        unit->stepZ = 0;
        if (unit->targetX | unit->targetY) {
            SetFortStep(unit->x, unit->y, unit->targetX, unit->targetY);
            unit->stepX = fortStepX;
            unit->stepY = fortStepY;
        }
        unit->facing = GetFortStepAngle((FortStep *)((int)unit + 88));
    }
    unit->flags = unit->flags & 0xf7;
}

/* WHAT IT DOES: Brings a unit across a gap in the ground or lets it go around.
 * HOW: Takes two more steps. When ground is there, the unit takes its slope, goes back and does
 *      one step. Else it is marked as going around: it goes along the edge of its piece of
 *      ground, or tries other angles. When nothing helps it goes back to where it was.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x006004E7 ff7 PassFortGroundEdge */
void PassFortGroundEdge(FortUnit *unit)
{
    s16 piece;

    StepFortUnit(unit);
    StepFortUnit(unit);
    piece = FindFortGroundNearby(unit);
    if (piece != -1) {
        unit->groundPiece = piece;
        TiltFortUnit(unit);
        RestoreFortUnitPlace(unit);
        StepFortUnit(unit);
    } else {
        unit->flags = unit->flags | 0x20;
        RestoreFortUnitPlace(unit);
        piece = WalkAlongGroundEdge(unit);
        if (!piece) {
            piece = FindFortWayAround(unit);
        }
        if (!piece) {
            RestoreFortUnitPlace(unit);
        } else {
            StepFortUnit(unit);
        }
    }
}

/* WHAT IT DOES: Puts a unit back to the place it had before its turn.
 * HOW: Copies the kept place and fractions back.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x006005B8 ff7 RestoreFortUnitPlace */
void RestoreFortUnitPlace(FortUnit *unit)
{
    unit->fractionX = keptFractionX;
    unit->fractionY = keptFractionY;
    unit->x = keptUnitX;
    unit->y = keptUnitY;
    unit->depth = keptUnitDepth;
    unit->viewX = keptViewX;
    unit->viewY = keptViewY;
    unit->viewZ = keptViewZ;
}

/* WHAT IT DOES: Tries six angles for a unit that cannot go straight on.
 * HOW: The angles lie 128, 1056 and 1824 to both sides of the one it is turned to; a full turn
 *      is 4096. The first one that leads to ground counts. As the number of the piece is the
 *      answer, piece 0 looks like a failure.
 * Entry: the unit.
 * Exit: the piece of ground, or 0 when no angle helps. */
/* @implements 0x00600626 ff7 FindFortWayAround */
s16 FindFortWayAround(FortUnit *unit)
{
    s16 piece;

    piece = TryFortUnitAngle(unit, -128);
    if (piece != -1) {
        return piece;
    }
    piece = TryFortUnitAngle(unit, 128);
    if (piece != -1) {
        return piece;
    }
    piece = TryFortUnitAngle(unit, -0x420);
    if (piece != -1) {
        return piece;
    }
    piece = TryFortUnitAngle(unit, 0x420);
    if (piece != -1) {
        return piece;
    }
    piece = TryFortUnitAngle(unit, -0x720);
    if (piece != -1) {
        return piece;
    }
    piece = TryFortUnitAngle(unit, 0x720);
    if (piece != -1) {
        return piece;
    }
    return 0;
}

/* WHAT IT DOES: Tries whether a unit finds ground in another angle.
 * HOW: Puts it back, turns its step by the angle and moves it two steps.
 * Entry: the unit and the angle to add.
 * Exit: the piece of ground it stands on, or -1. */
/* @implements 0x0060070C ff7 TryFortUnitAngle */
int TryFortUnitAngle(FortUnit *unit, s16 angleOffset)
{
    RestoreFortUnitPlace(unit);
    SetFortStepFromAngle(unit->facing + angleOffset & 0xfff);
    unit->stepX = fortStepX;
    unit->stepY = fortStepY;
    StepFortUnit(unit);
    StepFortUnit(unit);
    return ((int (*)(int))FindFortGroundNearby)((int)unit);
}

/* WHAT IT DOES: Lets a unit go after the one it was sent to.
 * HOW: Heads for the present place of the target. When the target is gone the unit drops
 *      everything and stands.
 * Entry: the unit.
 * Exit: the slot of the target, -1 when it does not follow one, -2 when the target is gone. */
/* @implements 0x0060077B ff7 FollowFortTarget */
s16 FollowFortTarget(FortUnit *unit)
{
    s16 targetSlot;

    targetSlot = unit->targetSlot;
    if (targetSlot != -1 && (unit->task == 3 || unit->task == 5)) {
        if (fortUnits[targetSlot].flags) {
            fortTargetX = fortUnits[targetSlot].x;
            fortTargetY = fortUnits[targetSlot].y;
            SendFortUnitToTarget(unit);
            return targetSlot;
        }
        unit->flags = 1;
        unit->task = 0;
        unit->actionFlags = 0;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->pauseTime = 0;
        unit->opponent = 255;
        unit->targetSlot = 255;
        return 0xfffe;
    }
    return -1;
}

/* WHAT IT DOES: Finds the unit of the player an enemy goes after.
 * HOW: The way of searching belongs to the enemy. 1 takes the nearest in sight. 2 prefers the
 *      one that has lost most health. 3 prefers those of the kind it looks for, and of these
 *      the one that has lost most. 4 waits until it is the last enemy and then changes to route
 *      2 or 10 and stops searching; until then it fights those that touch it and takes the
 *      nearest. Any other finds none.
 * Entry: the unit.
 * Exit: the slot, or -1. */
/* @implements 0x00600860 ff7 FindFortEnemyTarget */
s16 FindFortEnemyTarget(FortUnit *unitArg)
{
    s16 preferred;
    s16 foundSlot;

    switch (unitArg->searchMode) {
    case 1:
        foundSlot = LookForFortUnit(unitArg);
        break;
    case 2:
        foundSlot = LookForFortUnit(unitArg);
        if (foundSlot != -1) {
            preferred = FindMostHurtFortUnit((FoundFortUnit *)&foundFortUnits[0].unit, foundFortUnitCount);
            if (preferred != -1) {
                foundSlot = preferred;
            }
        }
        break;
    case 3:
        foundSlot = LookForFortUnit(unitArg);
        if (foundSlot != -1) {
            preferred = CollectFavouredFortUnits(unitArg, (int *)&foundFortUnits[0].unit, foundFortUnitCount);
            if (preferred != -1) {
                preferred = FindMostHurtFortUnit((FoundFortUnit *)&favouredFortUnits[0].unit, favouredFortUnitCount);
                if (preferred != -1) {
                    foundSlot = preferred;
                }
            } else {
                preferred = FindMostHurtFortUnit((FoundFortUnit *)&foundFortUnits[0].unit, foundFortUnitCount);
                if (preferred != -1) {
                    foundSlot = preferred;
                }
            }
        }
        break;
    case 4:
        if (fortEnemyCount == 1) {
            unitArg->searchMode = 0;
            unitArg->actionFlags = 1;
            unitArg->task = 1;
            preferred = unitArg->routeStep >> 8 & 0xf;
            unitArg->targetSlot = 255;
            unitArg->opponent = 255;
            if (preferred == 6) {
                preferred = 514;
            } else {
                preferred = 0xa02;
            }
            unitArg->routeStep = preferred;
            TakeNextFortRoutePoint(unitArg);
            foundSlot = 0xffff;
        } else {
            MeetFortOpponent(unitArg, ((int)unitArg - (int)&fortUnits[0].flags) / 120);
            foundSlot = LookForFortUnit(unitArg);
        }
        break;
    default:
        foundSlot = 0xffff;
    }
    return foundSlot;
}

/* WHAT IT DOES: Lists those of the found units that have the kind an enemy looks for.
 * HOW: Kind 17 looks for kind 3, 18 for 4 and 19 for 2.
 * Entry: the enemy, the found units and their number.
 * Exit: the number of units in the list, or -1 when there is none. */
/* @implements 0x00600A44 ff7 CollectFavouredFortUnits */
s16 CollectFavouredFortUnits(FortUnit *unitArg, int *foundList, s16 foundCount)
{
    s16 myWantedKind;
    s16 index;
    s16 unusedBest;
    int *foundUnit;
    s16 listed;
    FortUnit *thisUnit;

    if (!foundCount) {
        return -1;
    }
    favouredFortUnitCount = 0;
    listed = 0xffff;
    unusedBest = 0;
    foundUnit = foundList;
    switch (unitArg->kind) {
    case 17:
        myWantedKind = 3;
        break;
    case 18:
        myWantedKind = 4;
        break;
    case 19:
        myWantedKind = 2;
        break;
    default:
        myWantedKind = 0;
    }
    for (index = 0; index < foundCount; index++) {
        thisUnit = (FortUnit *)*foundUnit;
        if (thisUnit->kind == myWantedKind) {
            favouredFortUnits[favouredFortUnitCount].unit = thisUnit;
            favouredFortUnits[favouredFortUnitCount].slot = myWantedKind;
            favouredFortUnitCount++;
            listed = favouredFortUnitCount;
        }
        foundUnit += 2;
    }
    return listed;
}

/* WHAT IT DOES: Finds the unit in a list that has lost most health.
 * HOW: Keeps all units that are hurt in a list of its own as well, which nothing reads. Of
 *      equals the last one counts.
 * Entry: the list and its length.
 * Exit: the slot, or -1 when none is hurt. */
/* @implements 0x00600B41 ff7 FindMostHurtFortUnit */
s16 FindMostHurtFortUnit(FoundFortUnit *foundList, s16 foundCount)
{
    s16 lostHealth;
    s16 entry;
    s16 mostLostHeld;
    FoundFortUnit *foundUnit;
    s16 bestSlot;
    FortUnit *thisUnit;

    if (!foundCount) {
        return -1;
    }
    hurtFortUnitCount = 0;
    bestSlot = 0xffff;
    mostLostHeld = 0;
    foundUnit = foundList;
    for (entry = 0; entry < foundCount; entry++) {
        thisUnit = foundUnit->unit;
        lostHealth = thisUnit->fullHealth - thisUnit->health;
        if (lostHealth) {
            hurtFortUnits[hurtFortUnitCount].unit = thisUnit;
            hurtFortUnits[hurtFortUnitCount].slot = foundUnit->slot;
            hurtFortUnitCount++;
            if (mostLostHeld <= lostHealth) {
                mostLostHeld = lostHealth;
                bestSlot = foundUnit->slot;
            }
        }
        foundUnit++;
    }
    return bestSlot;
}

/* WHAT IT DOES: Looks for units of the player in the sight of an enemy.
 * HOW: Looks only now and then: after each search a time of 0 to 7 turns, by the slot, goes by.
 *      The area lies a bit up the map from the enemy and reaches 16 times its sight. An enemy
 *      with an opponent does not look.
 * Entry: the unit.
 * Exit: the slot of the nearest one, or -1. */
/* @implements 0x00600C2B ff7 LookForFortUnit */
s16 LookForFortUnit(FortUnit *unit)
{
    s16 foundSlot;
    int areaStore[30];
    FortSearchArea *searchArea;

    if (!unit->pauseTime) {
        unit->pauseTime = ((int)unit - (int)&fortUnits[0].flags) / 120 + 20 & 7;
        if (unit->opponent == 255 && (searchArea = (FortSearchArea *)areaStore, searchArea->x = unit->x, searchArea->y = unit->y - unit->sight * 4, searchArea->depth = unit->depth, searchArea->reach = unit->sight * 16, searchArea->width = searchArea->reach, (foundSlot = FindFortUnitsInArea(searchArea, 0, 20)) != -1)) {
            return foundSlot;
        }
    } else {
        unit->pauseTime--;
    }
    return -1;
}

/* WHAT IT DOES: Sends an enemy back to its route.
 * HOW: Heads for the point it was going to before. When that lies down the map from it, which
 *      would be a way back, it takes the next one.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600D0B ff7 ResumeFortRoute */
void ResumeFortRoute(FortUnit *unit)
{
    if (unit->routeStep & 0xff) {
        unit->routeStep--;
    }
    TakeNextFortRoutePoint(unit);
    if (unit->targetY >= unit->y) {
        TakeNextFortRoutePoint(unit);
    }
}

/* WHAT IT DOES: Runs one turn of a unit that throws stones or fire from its place.
 * HOW: Waits, plays the animation of throwing, lets the shot go at its end and waits until the
 *      shot is gone. Then it plays the animation for getting ready and waits again. The two
 *      waiting times belong to the kind.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600D61 ff7 RunFortShooter */
void RunFortShooter(FortUnit *unit)
{
    s16 shotSlot;
    u16 isNewAction;
    s16 animation;

    isNewAction = 0;
    switch (unit->task) {
    case 0:
        if (unit->pauseTime) {
            unit->pauseTime--;
        } else {
            unit->task = 2;
            unit->action = 2;
            unit->actionFlags = unit->actionFlags | 2;
            isNewAction++;
        }
        break;
    case 2:
        if (unit->poseTime == 255) {
            if (!unit->hitValue) {
                shotSlot = CreateFortShot((FortShotUnit *)unit, 24);
                if (shotSlot != -1) {
                    unit->hitValue = shotSlot;
                }
            } else if (!fortUnits[unit->hitValue].flags) {
                unit->task = 4;
                unit->action = 5;
                unit->hitValue = 0;
                unit->pauseTime = unit->pauseAfter;
                unit->actionFlags = unit->actionFlags & 0xfd;
                isNewAction++;
            }
        }
        break;
    case 4:
        if (unit->pauseTime) {
            unit->pauseTime--;
        } else {
            unit->pauseTime = unit->pauseBefore;
            unit->task = 0;
            unit->action = 0;
            unit->hitValue = 0;
            isNewAction++;
        }
    }
    if (isNewAction) {
        animation = StartFortAnimation(unit);
    }
}

/* WHAT IT DOES: Runs one turn of a unit that fights man against man.
 * HOW: Brings its animation in line with its task and then lets it walk.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600EF8 ff7 RunFortFighter */
void RunFortFighter(FortUnit *unit)
{
    UpdateFortTask(unit);
    WalkFortUnit(unit);
}

/* WHAT IT DOES: Brings the animation of a unit of the player in line with its task.
 * HOW: Task 0 stands still and drops the goal, 1 walks, 3 and 5 walk after a target, 4 heals.
 *      The animation starts only when it changes.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00600F15 ff7 UpdateFortTask */
void UpdateFortTask(FortUnit *unit)
{
    s16 followed;
    s16 isNewAction;
    s16 animation;

    isNewAction = 0;
    switch (unit->task) {
    case 0:
        if (unit->action) {
            unit->action = 0;
            unit->actionFlags = 0;
            isNewAction++;
            unit->opponent = 255;
            unit->stepY = 0;
            unit->stepX = 0;
            unit->targetY = 0;
            unit->targetX = 0;
        }
        break;
    case 1:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags = unit->actionFlags | 1;
            isNewAction++;
        }
        break;
    case 3:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags = unit->actionFlags | 1;
            isNewAction++;
        }
        followed = FollowFortTarget(unit);
        break;
    case 4:
        if (unit->action != 6) {
            unit->action = 6;
            unit->actionFlags = unit->actionFlags | 4;
            isNewAction++;
        }
        break;
    case 5:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags = unit->actionFlags | 1;
            isNewAction++;
        }
        followed = FollowFortTarget(unit);
    }
    if (isNewAction) {
        animation = StartFortAnimation(unit);
    }
}

/* WHAT IT DOES: Lets a unit shoot when an enemy is in range.
 * HOW: After a shot it stands still for a while and then turns to its goal again. A unit with a
 *      target shoots only at that; else it walks on towards the target. Without a target it
 *      shoots at any it can reach; a unit of the player does so only while it stands.
 * Entry: the unit.
 * Exit: 1 when it shoots or stands still for it, else 0. */
/* @implements 0x006010B5 ff7 TryFortArrow */
s16 TryFortArrow(FortUnit *unit)
{
    s16 isShooting;

    isShooting = 0;
    if (unit->actionFlags & 0x80) {
        if (unit->pauseTime) {
            unit->pauseTime--;
        } else {
            unit->actionFlags = unit->actionFlags & 0x7f;
            TurnFortUnitToGoal(unit);
        }
        isShooting++;
    } else if (unit->targetSlot != 255) {
        if (unit->pauseTime) {
            unit->pauseTime--;
        } else {
            if (!ShootFortTarget(unit)) {
                unit->targetX = fortUnits[unit->targetSlot].x;
                unit->targetY = fortUnits[unit->targetSlot].y;
                TurnFortUnitToGoal(unit);
            } else {
                isShooting++;
            }
        }
    } else if (unit->pauseTime) {
        unit->pauseTime--;
    } else if (((int)unit - (int)&fortUnits[0].flags) / 120 < 20) {
        if (!unit->task && ShootAnyFortUnit(unit) == 1) {
            isShooting++;
        }
    } else {
        if (ShootAnyFortUnit(unit) == 1) {
            isShooting++;
        }
    }
    return isShooting;
}

/* WHAT IT DOES: Shoots at the target of a unit when it is in range.
 * HOW: Looks for all units of the other side in range and shoots only when the target is among
 *      them. Sets the time until the next try.
 * Entry: the unit.
 * Exit: 1 when it shoots, else 0. */
/* @implements 0x00601245 ff7 ShootFortTarget */
s16 ShootFortTarget(FortUnit *unitArg)
{
    int areaStore[30];
    s16 nearestSlot;
    s16 myIndex;
    FortSearchArea *searchArea;
    FortUnit *thisCandidate;

    searchArea = (FortSearchArea *)areaStore;
    searchArea->x = unitArg->x;
    searchArea->y = unitArg->y;
    searchArea->depth = unitArg->depth;
    searchArea->reach = unitArg->range;
    searchArea->width = searchArea->reach;
    if (((int)unitArg - (int)&fortUnits[0].flags) / 120 < 20) {
        nearestSlot = FindFortUnitsInArea(searchArea, 20, 40);
    } else {
        nearestSlot = FindFortUnitsInArea(searchArea, 0, 20);
    }
    if (foundFortUnitCount) {
        for (myIndex = 0; myIndex < foundFortUnitCount; myIndex++) {
            thisCandidate = foundFortUnits[myIndex].unit;
            if ((int)thisCandidate == unitArg->targetSlot * 120 + (int)&fortUnits[0].flags && ShootFortArrow((FortShotUnit *)unitArg, unitArg->targetSlot) == 1) {
                unitArg->actionFlags = unitArg->actionFlags | 0x80;
                unitArg->pauseTime = unitArg->pauseAfter;
                unitArg->action = 2;
                StartFortAnimation(unitArg);
                return 1;
            }
        }
    }
    unitArg->pauseTime = unitArg->pauseBefore;
    return 0;
}

/* WHAT IT DOES: Makes a shot that flies from one unit to another.
 * HOW: Turns the unit to the other, gives the shot the same step and angle, and stops the unit.
 * Entry: the unit that shoots and the slot of the other.
 * Exit: 1, or 0 when there is no free place for a shot. */
/* @implements 0x0060139F ff7 ShootFortArrow */
s16 ShootFortArrow(FortShotUnit *shooter, int victimSlot)
{
    s16 shotSlot;
    FortUnit *victim;

    shotSlot = CreateFortShot(shooter, 24);
    if (shotSlot != -1) {
        shooter->shotSlot = shotSlot;
        victim = &fortUnits[victimSlot];
        SetFortStep(shooter->x, shooter->y, victim->x, victim->y);
        shooter->stepX = fortStepX;
        shooter->stepY = fortStepY;
        shooter->facing = GetFortStepAngle((FortStep *)((int)shooter + 88));
        fortUnits[shotSlot].stepX = fortStepX;
        fortUnits[shotSlot].stepY = fortStepY;
        fortUnits[shotSlot].pitch = 0x400;
        fortUnits[shotSlot].yaw = shooter->facing;
        shooter->stepY = 0;
        shooter->stepX = 0;
        shooter->targetY = 0;
        shooter->targetX = 0;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Shoots at a unit of the other side in range.
 * HOW: Takes the first one of those in range. Sets the time until the next try.
 * Entry: the unit.
 * Exit: 1 when it shoots, else 0. */
/* @implements 0x006014B5 ff7 ShootAnyFortUnit */
s16 ShootAnyFortUnit(FortUnit *unitArg)
{
    int areaStore[30];
    s16 nearestSlot;
    s16 myIndex;
    FortSearchArea *searchArea;
    FortUnit *thisCandidate;

    searchArea = (FortSearchArea *)areaStore;
    searchArea->x = unitArg->x;
    searchArea->y = unitArg->y;
    searchArea->depth = unitArg->depth;
    searchArea->reach = unitArg->range;
    searchArea->width = searchArea->reach;
    if (((int)unitArg - (int)&fortUnits[0].flags) / 120 < 20) {
        nearestSlot = FindFortUnitsInArea(searchArea, 20, 40);
    } else {
        nearestSlot = FindFortUnitsInArea(searchArea, 0, 20);
    }
    if (foundFortUnitCount) {
        for (myIndex = 0; myIndex < foundFortUnitCount; myIndex++) {
            thisCandidate = foundFortUnits[myIndex].unit;
            if (ShootFortArrow((FortShotUnit *)unitArg, ((int)thisCandidate - (int)&fortUnits[0].flags) / 120) == 1) {
                unitArg->actionFlags = unitArg->actionFlags | 0x80;
                unitArg->pauseTime = unitArg->pauseAfter;
                unitArg->action = 2;
                StartFortAnimation(unitArg);
                return 1;
            }
        }
    }
    unitArg->pauseTime = unitArg->pauseBefore;
    return 0;
}

/* WHAT IT DOES: Runs one turn of a unit that shoots and walks.
 * HOW: Walks only when it does not shoot.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00601601 ff7 RunFortArcher */
void RunFortArcher(FortUnit *unit)
{
    if (!TryFortArrow(unit)) {
        UpdateFortTask(unit);
        WalkFortUnit(unit);
    }
}

/* WHAT IT DOES: Runs one turn of the unit that heals others.
 * HOW: Heals first, then does what its task asks for and walks.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00601631 ff7 RunFortHealer */
void RunFortHealer(FortUnit *unit)
{
    HealFortTarget(unit);
    UpdateFortTask(unit);
    WalkFortUnit(unit);
}

/* WHAT IT DOES: Lets the healer heal the unit it was sent to once it touches it.
 * HOW: Marks the target as being healed and waits longer than usual until the next turn. Stops
 *      when the target is gone or has all its health. Only the slots 0 to 18 are looked at, so
 *      a unit in the last slot is not healed.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x0060165A ff7 HealFortTarget */
void HealFortTarget(FortUnit *unitArg)
{
    s16 isHealing;
    s16 index;
    FortUnit *patient;

    if (unitArg->actionFlags & 4) {
        if (!fortUnits[unitArg->targetSlot].flags) {
            unitArg->actionFlags = 0;
            unitArg->stepY = 0;
            unitArg->stepX = 0;
            unitArg->targetY = 0;
            unitArg->targetX = 0;
            foundFortUnitCount = 0;
        }
        FindFortUnitsNear(unitArg, 0, 19);
        isHealing = 0;
        if (foundFortUnitCount) {
            for (index = 0; index < foundFortUnitCount; index++) {
                patient = foundFortUnits[index].unit;
                if ((int)patient == unitArg->targetSlot * 120 + (int)&fortUnits[0].flags) {
                    unitArg->actionFlags = unitArg->actionFlags & 0xfe;
                    unitArg->task = 4;
                    unitArg->stepY = 0;
                    unitArg->stepX = 0;
                    unitArg->targetY = 0;
                    unitArg->targetX = 0;
                    if (patient->health < patient->fullHealth) {
                        patient->flags = patient->flags | 0x40;
                        unitArg->waitTime = unitArg->moveDelay * unitArg->pauseAfter;
                        isHealing++;
                    } else {
                        unitArg->actionFlags = 0;
                    }
                }
            }
        }
        if (!isHealing && !(unitArg->actionFlags & 1)) {
            unitArg->actionFlags = 0;
            unitArg->task = 0;
            StartFortAnimation(unitArg);
        }
    }
}

/* WHAT IT DOES: Runs one turn of the unit that lays mines.
 * HOW: With the task 10 it plays its animation and lays a mine at the end, which has the kind
 *      11. Its bit 0x80 then says that the mine lies there, and it cannot lay another. Else it
 *      walks and fights.
 * Entry: the unit.
 * Exit: nothing. */
/* @implements 0x00601800 ff7 RunFortWorker */
void RunFortWorker(FortUnit *unit)
{
    s16 mineSlot;

    if (unit->task == 10) {
        if (unit->action != 6) {
            unit->action = 6;
            StartFortAnimation(unit);
        } else if (unit->poseTime == 255) {
            unit->action = 0;
            StartFortAnimation(unit);
            unit->task = 0;
            mineSlot = CreateFortShot((FortShotUnit *)unit, 11);
            if (mineSlot != -1) {
                unit->routeStep = 128;
                fortUnits[mineSlot].pitch = 384;
                fortUnits[mineSlot].opponent = ((int)unit - (int)&fortUnits[0].flags) / 120;
            }
        }
    } else {
        UpdateFortTask(unit);
        WalkFortUnit(unit);
    }
}

/* WHAT IT DOES: Gives the damage a unit does to another by the table of kinds.
 * HOW: Looks up a percentage in the loaded data, in the table whose offset is at 24, by the
 *      kinds of both units, 20 to a row, and takes that part of the first unit's attack.
 * Entry: the unit whose attack is taken, and the other unit.
 * Exit: the damage, cut to a byte. */
/* @implements 0x006018D0 ff7 GetFortDamage */
s16 GetFortDamage(FortUnit *attacker, FortUnit *victim)
{
    u16 *offsetPlace;
    u8 *tableEntry;
    u8 percent;

    offsetPlace = (u16 *)((int)fortData + 24);
    tableEntry = (u8 *)((int)fortData + (*offsetPlace & 0xffff));
    tableEntry += attacker->attackKind * 20 + victim->attackKind;
    percent = *tableEntry;
    if (percent) {
        percent = attacker->attack * percent / 100;
    } else {
        percent = 0;
    }
    return percent;
}

/* WHAT IT DOES: Draws the units, their shots and the markers of the chosen unit.
 * HOW: Sets the camera to 0 first; the map scrolls by the place of the models. Units outside
 *      the part of the map that is shown are left out. Each model is tilted by the slope of the
 *      ground, turned by its own angle and scaled. The unit that fades is blended and red. The
 *      markers in the slots 67 and 68 are blended too, the arrow in 69 is not. While the list
 *      of units is open, its shade is drawn at the end.
 * Entry: the graphics record and the number of the drawing buffer.
 * Exit: nothing. */
/* @implements 0x00601957 ff7 DrawFortUnits */
void DrawFortUnits(GraphicsState *graphics, int drawBuffer)
{
    int ownUnused;
    int thisTransformFlag[3];
    int thisTiltStore[8];
    s16 index;
    PsxTurnMatrix *facingMatrix;
    int cameraStore[13];
    s16 tiltAngles[2];
    s16 oneAngleZ;
    int unused;
    PsxTurnMatrix *cameraMatrixKept;
    int facingStore[8];
    s16 thisFacingAngles[2];
    s16 turnZ;
    PsxTurnMatrix *tiltMatrixRef;
    s16 origin[2];
    s16 theOriginZ;
    FortUnit *unit;

    cameraMatrixKept = (PsxTurnMatrix *)cameraStore;
    PsxPushMatrix();
    fortCameraPitch = 0;
    fortCameraYaw = 0;
    fortCameraRoll = 0;
    fortUnusedX = 0;
    fortUnusedY = 0;
    fortUnusedZ = 0;
    fortCameraX = 0;
    fortCameraY = 0;
    fortCameraZ = 0;
    thisFacingAngles[0] = 0;
    thisFacingAngles[1] = 0;
    turnZ = 0;
    origin[0] = 0;
    origin[1] = 0;
    theOriginZ = 0;
    tiltMatrixRef = (PsxTurnMatrix *)thisTiltStore;
    facingMatrix = (PsxTurnMatrix *)facingStore;
    PsxRotMatrix((EffectScratchVector *)&fortCameraPitch, cameraMatrixKept);
    PsxTransMatrix((PsxMatrixNode *)cameraMatrixKept, (EffectScratchWork *)&fortCameraX);
    PsxSetRotMatrix(cameraMatrixKept);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrixKept);
    unit = (FortUnit *)&fortUnits[0].flags;
    for (index = 0; index < 40; index++, *(int *)&unit += 120) {
        if (!unit->flags) {
            continue;
        }
        if (unit->y > drawnFortViewY + 240 || unit->y < drawnFortViewY) {
            continue;
        }
        if (unit->x > drawnFortViewX + 320 || unit->x < fortViewX) {
            continue;
        }
        PsxPushMatrix();
        thisFacingAngles[1] = -*(u16 *)&unit->drawnFacing;
        if (index < 20) {
            tiltAngles[0] = -unit->pitch;
        } else {
            tiltAngles[0] = unit->pitch;
        }
        tiltAngles[1] = -unit->yaw;
        oneAngleZ = unit->roll;
        PsxRotMatrix((EffectScratchVector *)tiltAngles, tiltMatrixRef);
        tiltAngles[0] = unit->viewX + 256 - drawnFortViewX - 160;
        tiltAngles[1] = unit->viewY + 512 - drawnFortViewY - 104;
        oneAngleZ = unit->viewZ;
        PsxRotTrans((EffectScratchVector *)tiltAngles, (EffectScratchWork *)((int)tiltMatrixRef + 18), thisTransformFlag);
        PsxSetRotMatrix(tiltMatrixRef);
        PsxSetTransMatrix((PsxMatrixNode *)tiltMatrixRef);
        PsxRotMatrix((EffectScratchVector *)thisFacingAngles, facingMatrix);
        PsxMulRotMatrix((PsxMatrix *)facingMatrix);
        PsxScaleMatrix((PsxMatrix *)facingMatrix, (ScaleWork *)((int)unit + 104));
        PsxRotTrans((EffectScratchVector *)origin, (EffectScratchWork *)((int)facingMatrix + 18), thisTransformFlag);
        PsxSetRotMatrix(facingMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
        if (unit->fadeTime && fadingUnitSlot == index) {
            DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 1, 2);
        } else {
            DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 0, 0);
        }
        PsxPopMatrix();
    }
    for (index = 40; index < 52; index++) {
        unit = &fortUnits[index];
        if (!unit->flags) {
            continue;
        }
        PsxPushMatrix();
        thisFacingAngles[1] = -*(u16 *)&unit->drawnFacing;
        tiltAngles[0] = -unit->pitch;
        if (unit->kind == 24) {
            if (unit->yaw > 0x400 && unit->yaw < 0xc00) {
                tiltAngles[1] = unit->yaw;
            } else {
                tiltAngles[1] = -unit->yaw;
            }
        } else {
            tiltAngles[1] = unit->yaw;
        }
        oneAngleZ = unit->roll;
        PsxRotMatrix((EffectScratchVector *)tiltAngles, tiltMatrixRef);
        tiltAngles[0] = unit->viewX + 256 - drawnFortViewX - 160;
        tiltAngles[1] = unit->viewY + 512 - drawnFortViewY - 104;
        oneAngleZ = unit->viewZ;
        PsxRotTrans((EffectScratchVector *)tiltAngles, (EffectScratchWork *)((int)tiltMatrixRef + 18), thisTransformFlag);
        PsxSetRotMatrix(tiltMatrixRef);
        PsxSetTransMatrix((PsxMatrixNode *)tiltMatrixRef);
        PsxRotMatrix((EffectScratchVector *)thisFacingAngles, facingMatrix);
        PsxMulRotMatrix((PsxMatrix *)facingMatrix);
        PsxScaleMatrix((PsxMatrix *)facingMatrix, (ScaleWork *)((int)unit + 104));
        PsxRotTrans((EffectScratchVector *)origin, (EffectScratchWork *)((int)facingMatrix + 18), thisTransformFlag);
        PsxSetRotMatrix(facingMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
        DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 0, 0);
        PsxPopMatrix();
    }
    for (index = 67; index < 70; index++) {
        unit = &fortUnits[index];
        if (!unit->flags) {
            continue;
        }
        PsxPushMatrix();
        thisFacingAngles[1] = *(u16 *)&unit->drawnFacing;
        tiltAngles[0] = -unit->pitch;
        tiltAngles[1] = unit->yaw;
        oneAngleZ = -unit->roll;
        if (index == 68) {
            tiltAngles[1] = -unit->roll;
            oneAngleZ = -unit->yaw;
        }
        PsxRotMatrix((EffectScratchVector *)tiltAngles, tiltMatrixRef);
        tiltAngles[0] = unit->viewX + 256 - drawnFortViewX - 160;
        tiltAngles[1] = unit->viewY + 512 - drawnFortViewY - 104;
        oneAngleZ = unit->viewZ;
        PsxRotTrans((EffectScratchVector *)tiltAngles, (EffectScratchWork *)((int)tiltMatrixRef + 18), thisTransformFlag);
        PsxSetRotMatrix(tiltMatrixRef);
        PsxSetTransMatrix((PsxMatrixNode *)tiltMatrixRef);
        PsxRotMatrix((EffectScratchVector *)thisFacingAngles, facingMatrix);
        PsxMulRotMatrix((PsxMatrix *)facingMatrix);
        PsxScaleMatrix((PsxMatrix *)facingMatrix, (ScaleWork *)((int)unit + 104));
        PsxRotTrans((EffectScratchVector *)origin, (EffectScratchWork *)((int)facingMatrix + 18), thisTransformFlag);
        PsxSetRotMatrix(facingMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
        if (index == 69) {
            DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 0, 0);
        } else {
            DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 1, 1);
        }
        PsxPopMatrix();
    }
    if (fortState == 15) {
        DrawFortListShade(drawBuffer);
    }
    PsxPopMatrix();
}

/* WHAT IT DOES: Draws the dark area behind the list of units.
 * HOW: Adds a half transparent black rectangle, a little larger than the list.
 * Entry: the number of the drawing buffer, which is not used.
 * Exit: nothing. */
/* @implements 0x00602049 ff7 DrawFortListShade */
void DrawFortListShade(int drawBuffer)
{
    void *shade;
    int top;
    int screenXUsed;
    int screenHeight;
    int screenWidth;

    screenXUsed = condorOriginX + (fortListX - drawnFortViewX - 20) * condorScale;
    top = condorOriginY + (fortListY - drawnFortViewY) * condorScale;
    screenWidth = (fortListWidth + 30) * condorScale;
    screenHeight = (fortListHeight + 15) * condorScale;
    shade = AddPlainRect(screenXUsed, top, screenWidth, screenHeight, -0x60000000, 0, 0x3f73b646, (DrawingList *)fortListShade);
    fortListShadeUsed = 1;
}

/* WHAT IT DOES: Draws the ring of units that can be hired.
 * HOW: Does so only while the ring is open. The ring is tilted by its own three angles and set
 *      to its depth; each unit stands at its place on it and turns about itself. For kinds 2, 3
 *      and 4 up to three small figures of enemies are drawn beside it. Whether each is shown
 *      and where stands in a table of three rows, each with three times a flag, x and y. A
 *      depth that was never worked out is compared to the largest one.
 * Entry: the graphics record and the number of the drawing buffer, which is not used.
 * Exit: nothing. */
/* @implements 0x006020FE ff7 DrawHireWheel */
void DrawHireWheel(GraphicsState *graphics, int drawBuffer)
{
    int thisTransformFlag;
    s16 thisRingPlace[2];
    s16 ringDepth;
    int curUnused;
    int tiltMemory[8];
    s16 thisSlot;
    PsxTurnMatrix *facingMatrix;
    int tablePlace;
    int spareMatrix;
    int column;
    int thisUnused[2];
    s16 tiltAngles[2];
    s16 oneAngleZ;
    s16 tableStart[2];
    s16 tableBHeld[2];
    s16 tableCLocal[2];
    s16 tableDHeld[2];
    s16 myTableE[2];
    s16 tableFCur[2];
    s16 pairGNow[2];
    s16 thisTableH[2];
    s16 ownTableJ[2];
    s16 theTableK[2];
    s16 tableL[2];
    s16 pairMRoom[2];
    s16 tableNHere[2];
    s16 curTableEnd;
    u32 theModelDepth;
    int unused;
    PsxTurnMatrix *cameraMatrixKept;
    int facingStore[8];
    int extraStore[8];
    s16 thisFacingAngles[2];
    s16 turnZ;
    PsxTurnMatrix *tiltMatrixRef;
    int cameraMemory[8];
    s16 origin[2];
    s16 theOriginZ;
    FortUnit *unit;

    tableStart[0] = 2;
    tableStart[1] = 34;
    tableBHeld[0] = 21;
    tableBHeld[1] = 1;
    tableCLocal[0] = 12;
    tableCLocal[1] = 21;
    tableDHeld[0] = 0;
    tableDHeld[1] = 0;
    myTableE[0] = 0;
    myTableE[1] = 1;
    tableFCur[0] = 12;
    tableFCur[1] = 21;
    pairGNow[0] = 0;
    pairGNow[1] = 0;
    thisTableH[0] = 0;
    thisTableH[1] = 2;
    ownTableJ[0] = 34;
    ownTableJ[1] = 24;
    theTableK[0] = 0;
    theTableK[1] = 0;
    tableL[0] = 0;
    tableL[1] = 2;
    pairMRoom[0] = 34;
    pairMRoom[1] = 21;
    tableNHere[0] = 1;
    tableNHere[1] = 12;
    curTableEnd = 24;
    if (fortState == 7) {
        PsxPushMatrix();
        fortCameraPitch = 0;
        fortCameraYaw = 0;
        fortCameraRoll = 0;
        fortUnusedX = 0;
        fortUnusedY = 0;
        fortUnusedZ = 0;
        fortCameraX = 0;
        fortCameraY = 0;
        fortCameraZ = 0;
        thisFacingAngles[0] = 0;
        thisFacingAngles[1] = 0;
        turnZ = 0;
        origin[0] = 0;
        origin[1] = 0;
        theOriginZ = 0;
        tiltMatrixRef = (PsxTurnMatrix *)tiltMemory;
        facingMatrix = (PsxTurnMatrix *)facingStore;
        cameraMatrixKept = (PsxTurnMatrix *)cameraMemory;
        spareMatrix = (int)extraStore;
        PsxRotMatrix((EffectScratchVector *)&fortCameraPitch, cameraMatrixKept);
        PsxTransMatrix((PsxMatrixNode *)cameraMatrixKept, (EffectScratchWork *)&fortCameraX);
        PsxSetRotMatrix(cameraMatrixKept);
        PsxSetTransMatrix((PsxMatrixNode *)cameraMatrixKept);
        thisRingPlace[0] = 0;
        thisRingPlace[1] = 0;
        ringDepth = hireRingDepth;
        PsxPushMatrix();
        PsxRotMatrix((EffectScratchVector *)&hireRingPitch, hireRingMatrix);
        PsxScaleMatrix((PsxMatrix *)hireRingMatrix, (ScaleWork *)&hireRingScaleX);
        PsxRotTrans((EffectScratchVector *)thisRingPlace, (EffectScratchWork *)((int)hireRingMatrix + 18), &thisTransformFlag);
        PsxSetRotMatrix(hireRingMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)hireRingMatrix);
        for (thisSlot = 52; thisSlot < 63; thisSlot++) {
            unit = &fortUnits[thisSlot];
            if (!unit->flags) {
                continue;
            }
            PsxPushMatrix();
            thisFacingAngles[1] = -*(u16 *)&unit->drawnFacing;
            tiltAngles[0] = -unit->pitch;
            tiltAngles[1] = -unit->yaw;
            oneAngleZ = unit->roll;
            PsxRotMatrix((EffectScratchVector *)tiltAngles, tiltMatrixRef);
            PsxRotTrans((EffectScratchVector *)((int)unit + 80), (EffectScratchWork *)((int)tiltMatrixRef + 18), &thisTransformFlag);
            PsxSetRotMatrix(tiltMatrixRef);
            PsxSetTransMatrix((PsxMatrixNode *)tiltMatrixRef);
            PsxRotMatrix((EffectScratchVector *)thisFacingAngles, facingMatrix);
            PsxMulRotMatrix((PsxMatrix *)facingMatrix);
            PsxScaleMatrix((PsxMatrix *)facingMatrix, (ScaleWork *)((int)unit + 104));
            PsxRotTrans((EffectScratchVector *)origin, (EffectScratchWork *)((int)facingMatrix + 18), &thisTransformFlag);
            PsxSetRotMatrix(facingMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
            DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 0, 0);
            if (theModelDepth > fortDrawDepth) {
                fortDrawDepth = theModelDepth;
            }
            PsxPopMatrix();
        }
        PsxPopMatrix();
        column = 0;
        if (hireStrengthRow) {
            for (thisSlot = 64; thisSlot < 67; thisSlot++) {
                unit = &fortUnits[thisSlot];
                tablePlace = (hireStrengthRow - 1) * 9 + column * 3;
                column++;
                if (!unit->flags) {
                    continue;
                }
                if (!tableStart[tablePlace]) {
                    continue;
                }
                unit->viewX = tableStart[tablePlace + 1];
                unit->viewY = tableBHeld[tablePlace];
                PsxPushMatrix();
                turnZ = *(u16 *)&unit->drawnFacing;
                tiltAngles[0] = unit->pitch;
                tiltAngles[1] = -unit->yaw;
                oneAngleZ = unit->roll;
                PsxRotMatrix((EffectScratchVector *)tiltAngles, tiltMatrixRef);
                tiltAngles[0] = unit->viewX * 2;
                tiltAngles[1] = unit->viewY * 2 + 10;
                oneAngleZ = unit->viewZ + 0x7da;
                PsxRotTrans((EffectScratchVector *)tiltAngles, (EffectScratchWork *)((int)tiltMatrixRef + 18), &thisTransformFlag);
                PsxSetRotMatrix(tiltMatrixRef);
                PsxSetTransMatrix((PsxMatrixNode *)tiltMatrixRef);
                PsxRotMatrix((EffectScratchVector *)thisFacingAngles, facingMatrix);
                PsxMulRotMatrix((PsxMatrix *)facingMatrix);
                PsxScaleMatrix((PsxMatrix *)facingMatrix, (ScaleWork *)((int)unit + 104));
                PsxRotTrans((EffectScratchVector *)origin, (EffectScratchWork *)((int)facingMatrix + 18), &thisTransformFlag);
                PsxSetRotMatrix(facingMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
                DrawFortUnit(graphics, unit, (PsxMatrix *)facingMatrix, 0, 0);
                PsxPopMatrix();
            }
        }
        PsxPopMatrix();
    }
}

/* WHAT IT DOES: Sets the line of text to show next.
 * HOW: Stores its number; the next frame takes it over.
 * Entry: the number of the line.
 * Exit: nothing. */
/* @implements 0x00602723 ff7 SetFortMessage */
void SetFortMessage(s16 messageNumber)
{
    nextFortMessage = messageNumber;
}

/* WHAT IT DOES: Shows what has happened to a unit and holds the battle meanwhile.
 * HOW: Sets the text and the name of the unit, plays a sound, silences the other channels, dims
 *      the map and lets the window slide in from above.
 * Entry: the number of the notice, 0 for a fight, and the slot of the unit.
 * Exit: nothing. */
/* @implements 0x00602732 ff7 ShowFortNotice */
void ShowFortNotice(s16 noticeNumber, s16 unitSlot)
{
    fortNotice = noticeNumber + 1;
    fortStateTime = 0;
    fortNoticeUnit = unitSlot;
    SetFortMessage(noticeNumber);
    SetFortUnitTitle(fortUnits[unitSlot].kind, unitSlot);
    PlayFortSound(2, 1);
    PlayFortSound(0, 2);
    PlayFortSound(0, 3);
    PlayFortSound(0, 4);
    fortPaused = 1;
    fortStateTime = 0;
    fortMessageY = 0xffe0;
    DimFort();
    fortState = 17;
}

/* WHAT IT DOES: Draws the red line behind which units can be placed while it fades.
 * HOW: The brightness goes down by 2 in each frame. The line lies at 672 while units are placed
 *      and at the limit of the battle later. It is as wide as the drawing area and one point
 *      high; all four corners get the red.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006027DB ff7 DrawFortLimitLine */
void DrawFortLimitLine(void)
{
    u8 redPart;
    void *line;
    int corner;
    int theScreenY;

    if (fortLimitGlow) {
        fortLimitGlow -= 2;
        fortLimitLeft = 0xffa0;
        fortLimitRight = 512;
        if (fortPhase == 1) {
            fortLimitRightY = 672;
            fortLimitLeftY = fortLimitRightY;
        } else {
            fortLimitRightY = fortPlaceLimit;
            fortLimitLeftY = fortLimitRightY;
        }
        fortLimitRed = fortLimitGlow;
        fortLimitGreen = 0;
        fortLimitBlue = 0;
        theScreenY = condorScale * (fortLimitLeftY - fortViewY);
        redPart = fortLimitRed > 255 ? 255 : fortLimitRed;
        if (theScreenY > 0 && theScreenY < condorScale * 240) {
            line = AddPlainRect(condorOriginX, condorOriginY + theScreenY, condorViewWidth, condorScale, -0x5f010000, 0, 0x3e4ccccd, (DrawingList *)fortLimitLine);
            fortLimitLineUsed = 1;
            if (!line) {
            } else {
                for (corner = 0; corner < 4; corner++) {
                    *(u8 *)((char *)line + corner * 4 + 94) = redPart;
                    *(u8 *)((char *)line + corner * 4 + 93) = 0;
                    *(u8 *)((char *)line + corner * 4 + 92) = 0;
                    *(u8 *)((char *)line + corner * 4 + 95) = 255;
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00602968 ff7 DoNothingForFortLimit */
void DoNothingForFortLimit(void)
{
}

/* WHAT IT DOES: Lists the units at a place and gives the nearest, or -1.
 * HOW: A unit counts when it is less than 13 away to the sides, less than 10 above and less
 *      than 14 below. Units that fade are left out. The smaller one of both distances is
 *      compared, not the real distance.
 * Entry: the place.
 * Exit: the slot of the nearest unit or -1; the list and its length are set. */
/* @implements 0x0060296D ff7 FindFortUnitsAt */
s16 FindFortUnitsAt(FortCursor *cursor)
{
    s16 foundX;
    s16 nearestDistance;
    s16 nearestSlot;
    s16 slot;
    s16 thisDistanceY;
    s16 distance;
    s16 unitY;
    s16 placeY;
    s16 placeX;
    FortUnit *candidateUsed;

    foundFortUnitCount = 0;
    placeX = cursor->x;
    placeY = cursor->y;
    candidateUsed = (FortUnit *)&fortUnits[0].flags;
    nearestSlot = 0xffff;
    nearestDistance = 0x4000;
    for (slot = 0; slot < 40; slot++) {
        if (candidateUsed->flags && !candidateUsed->fadeTime) {
            foundX = candidateUsed->x;
            if (foundX > placeX - 13 && foundX < placeX + 13) {
                unitY = candidateUsed->y;
                if (unitY > placeY - 10 && unitY < placeY + 14) {
                    foundFortUnits[foundFortUnitCount].unit = candidateUsed;
                    foundFortUnits[foundFortUnitCount].slot = 1;
                    foundFortUnitCount++;
                    distance = foundX - placeX;
                    if (distance < 0) {
                        distance = -distance;
                    }
                    thisDistanceY = unitY - placeY;
                    if (thisDistanceY < 0) {
                        thisDistanceY = -thisDistanceY;
                    }
                    if (distance > thisDistanceY) {
                        distance = thisDistanceY;
                    }
                    if (distance < nearestDistance) {
                        nearestDistance = distance;
                        nearestSlot = slot;
                    }
                }
            }
        }
        *(int *)&candidateUsed += 120;
    }
    return nearestSlot;
}

/* WHAT IT DOES: Lists the units that touch a unit and gives the nearest, or -1.
 * HOW: To the sides, half the sum of both widths counts; up and down it is the height of the
 *      one that stands lower. Units that fade are left out. The smaller one of both distances
 *      is compared, not the real distance.
 * Entry: the unit and the slots to look at: the first one and the one behind the last.
 * Exit: the slot of the nearest unit or -1; the list and its length are set. */
/* @implements 0x00602B01 ff7 FindFortUnitsNear */
s16 FindFortUnitsNear(FortUnit *unitArg, s16 firstSlot, s16 endSlot)
{
    s16 reachXNow;
    s16 nearestDistanceKept;
    s16 nearest;
    s16 index;
    s16 distanceY;
    s16 distanceX;
    FortUnit *other;

    foundFortUnitCount = 0;
    nearestDistanceKept = 0x4000;
    nearest = 0xffff;
    other = &fortUnits[firstSlot];
    for (index = firstSlot; index < endSlot; index++, *(int *)&other += 120) {
        if (!other->flags) {
            continue;
        }
        if (other->y < unitArg->y) {
            if (other->y < unitArg->y - unitArg->height) {
                continue;
            }
        } else if (unitArg->y < other->y - other->height) {
            continue;
        }
        reachXNow = other->width + unitArg->width >> 1;
        if (other->x < unitArg->x) {
            if (other->x < unitArg->x - reachXNow) {
                continue;
            }
        } else if (unitArg->x < other->x - reachXNow) {
            continue;
        }
        if (other == unitArg) {
            continue;
        }
        if (other->fadeTime) {
            continue;
        }
        foundFortUnits[foundFortUnitCount].unit = other;
        foundFortUnits[foundFortUnitCount].slot = index;
        foundFortUnitCount++;
        distanceX = other->x - unitArg->x;
        if (distanceX < 0) {
            distanceX = -distanceX;
        }
        distanceY = other->y - unitArg->y;
        if (distanceY < 0) {
            distanceY = -distanceY;
        }
        if (distanceX > distanceY) {
            distanceX = distanceY;
        }
        if (distanceX < nearestDistanceKept) {
            nearestDistanceKept = distanceX;
            nearest = index;
        }
    }
    return nearest;
}

/* WHAT IT DOES: Lists the units in an area and gives the nearest, or -1.
 * HOW: Works like the search for units that touch, but with the reach of the area up and down
 *      and the sum of both widths to the sides. The smaller one of both distances is compared,
 *      not the real distance.
 * Entry: the area and the slots to look at: the first one and the one behind the last.
 * Exit: the slot of the nearest unit or -1; the list and its length are set. */
/* @implements 0x00602CFE ff7 FindFortUnitsInArea */
s16 FindFortUnitsInArea(FortSearchArea *searchArea, s16 firstSlot, s16 endSlot)
{
    s16 reachXNow;
    s16 nearestDistanceKept;
    s16 nearest;
    s16 index;
    s16 distanceY;
    s16 distanceX;
    s16 reachY;
    FortUnit *thisCandidate;

    foundFortUnitCount = 0;
    nearestDistanceKept = 0x4000;
    nearest = 0xffff;
    thisCandidate = &fortUnits[firstSlot];
    reachY = searchArea->reach;
    for (index = firstSlot; index < endSlot; index++, *(int *)&thisCandidate += 120) {
        if (!thisCandidate->flags) {
            continue;
        }
        if (thisCandidate->y < searchArea->y) {
            if (thisCandidate->y < searchArea->y - reachY) {
                continue;
            }
        } else if (searchArea->y < thisCandidate->y - reachY) {
            continue;
        }
        reachXNow = thisCandidate->width + searchArea->width;
        if (thisCandidate->x < searchArea->x) {
            if (thisCandidate->x < searchArea->x - reachXNow) {
                continue;
            }
        } else if (searchArea->x < thisCandidate->x - reachXNow) {
            continue;
        }
        if (thisCandidate->fadeTime) {
            continue;
        }
        foundFortUnits[foundFortUnitCount].unit = thisCandidate;
        foundFortUnits[foundFortUnitCount].slot = index;
        foundFortUnitCount++;
        distanceX = thisCandidate->x - searchArea->x;
        if (distanceX < 0) {
            distanceX = -distanceX;
        }
        distanceY = thisCandidate->y - searchArea->y;
        if (distanceY < 0) {
            distanceY = -distanceY;
        }
        if (distanceX > distanceY) {
            distanceX = distanceY;
        }
        if (distanceX < nearestDistanceKept) {
            nearestDistanceKept = distanceX;
            nearest = index;
        }
    }
    return nearest;
}

/* WHAT IT DOES: Counts the units that stand in the way of a new one.
 * HOW: Takes 28 as the width of the new unit and 22 as its height. The unit itself does not
 *      count.
 * Entry: the unit and the slots to look at: the first one and the one behind the last.
 * Exit: nothing; the number of units found is set. */
/* @implements 0x00602EED ff7 CountFortUnitsTouching */
void CountFortUnitsTouching(FortUnit *unit, s16 firstSlot, s16 endSlot)
{
    s16 isNear;
    s16 reachX;
    s16 slot;
    FortUnit *candidateUsed;

    foundFortUnitCount = 0;
    candidateUsed = &fortUnits[firstSlot];
    for (slot = firstSlot; slot < endSlot; slot++) {
        if (candidateUsed->flags) {
            isNear = 0;
            reachX = candidateUsed->width + 28 >> 1;
            if (candidateUsed->x < unit->x) {
                if (candidateUsed->x >= unit->x - reachX) {
                    isNear++;
                }
            } else if (unit->x >= candidateUsed->x - reachX) {
                isNear++;
            }
            if (isNear) {
                isNear = 0;
                if (candidateUsed->y < unit->y) {
                    if (candidateUsed->y >= unit->y - 22) {
                        isNear++;
                    }
                } else if (unit->y >= candidateUsed->y - candidateUsed->height) {
                    isNear++;
                }
                if (isNear && candidateUsed != unit) {
                    foundFortUnitCount++;
                }
            }
        }
        *(int *)&candidateUsed += 120;
    }
}

/* WHAT IT DOES: Tells whether a unit still touches another.
 * HOW: To the sides, half the sum of both widths counts; up and down it is the height of the
 *      one that stands lower.
 * Entry: the unit and the slot of the other.
 * Exit: the slot of the other, or -1 when they do not touch or it is gone. */
/* @implements 0x00603059 ff7 TouchesFortUnit */
s16 TouchesFortUnit(FortUnit *unit, s16 otherSlot)
{
    s16 isNear;
    s16 thisReachX;
    s16 touched;
    FortUnit *other;

    touched = 0xffff;
    other = &fortUnits[otherSlot];
    if (other->flags) {
        isNear = 0;
        thisReachX = other->width + unit->width >> 1;
        if (other->x < unit->x) {
            if (other->x >= unit->x - thisReachX) {
                isNear++;
            }
        } else if (unit->x >= other->x - thisReachX) {
            isNear++;
        }
        if (isNear) {
            isNear = 0;
            if (other->y < unit->y) {
                if (other->y >= unit->y - unit->height) {
                    isNear++;
                }
            } else if (unit->y >= other->y - other->height) {
                isNear++;
            }
            if (isNear && other != unit) {
                touched = otherSlot;
            }
        }
    }
    return touched;
}
