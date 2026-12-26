#include "game.h"

/* WHAT IT DOES: Works out which actors can be aimed at with the chosen command.
 * HOW: Takes the actors that are not covered for menu kind 7, else all living ones.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DBB40 ff7 RefreshSelectableTargets */
void RefreshSelectableTargets(void)
{
    switch (ignoresCover) {
    case 0:
        selectableTargets = uncoveredTargets;
        break;
    case 1:
        selectableTargets = livingEnemies;
    }
}

/* WHAT IT DOES: Moves the target to the next actor that can be aimed at.
 * HOW: Kind 0 goes round the party's side when the target is there, else round the enemies, and
 *      changes sides when nobody is left. Kind 1 stays on the party's side, 2 on the enemies'.
 *      Tries at most twenty steps. Actors 0 to 3 are the party's side, 4 to 11 the enemies'.
 * Entry: how the target is chosen; the lower two bits count.
 * Exit: nothing; the target and the actor under the pointer are set. */
/* @implements 0x006DBB7C ff7 MoveToNextTarget */
void MoveToNextTarget(int targetModeArg)
{
    int tries;

    if (!selectableTargets) {
    } else {
        switch (targetModeArg & 3) {
        case 0:
            if (chosenTarget < 4 && selectableTargets & 0xf) {
nextMember:
                for (tries = 0; tries < 20; tries++) {
                    chosenTarget++;
                    chosenTarget = chosenTarget % 4;
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
            } else {
                for (tries = 0; tries < 20; tries++) {
                    chosenTarget++;
                    if (chosenTarget >= 12) {
                        chosenTarget = 4;
                    }
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
                if (!(selectableTargets & 1 << chosenTarget)) {
                    goto nextMember;
                }
            }
            break;
        case 1:
            if (!(selectableTargets & 0xf)) {
                break;
            }
            for (tries = 0; tries < 20; tries++) {
                chosenTarget++;
                chosenTarget = chosenTarget % 4;
                if (selectableTargets & 1 << chosenTarget) {
                    break;
                }
            }
            break;
        case 2:
            if (!(selectableTargets & ~0xf)) {
            } else {
                for (tries = 0; tries < 20; tries++) {
                    chosenTarget++;
                    if (chosenTarget >= 12) {
                        chosenTarget = 4;
                    }
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
            }
        }
        cyclingTarget = chosenTarget;
        pointedActor = cyclingTarget;
    }
}

/* WHAT IT DOES: Gives the target group the chosen actor is in.
 * HOW: Looks through the three groups.
 * Entry: nothing.
 * Exit: the number of the group, 0 when it is in none. */
/* @implements 0x006DBDBD ff7 FindTargetGroup */
int FindTargetGroup(void)
{
    int group;

    for (group = 0; group < 3; group++) {
        if (1 << chosenTarget & selectableTargets & targetGroups[group]) {
            return group;
        }
    }
    return 0;
}

/* WHAT IT DOES: Begins the choice of a target for the chosen action.
 * HOW: Reads the targeting flags: 2 starts on the other side, 4 aims at a whole side or, with
 *      64, at everybody, 16 keeps the target on its side. For a manipulated enemy, whose
 *      command window is not that of a member, the sides change places. When the first target
 *      cannot be aimed at, moves to the next.
 * Entry: none; reads the chosen action.
 * Exit: nothing; the way of aiming, the target and its group are set. */
/* @implements 0x006DBE12 ff7 StartTargetChoice */
void StartTargetChoice(void)
{
    int notUsed;
    int state;

    state = GetBattleWindowState(1);
    RefreshSelectableTargets();
    if (chosenTargetFlags & 4) {
        if (!(chosenTargetFlags & 0x40)) {
            if (state == 2) {
                if (chosenTargetFlags & 2) {
                    targetMode = 2;
                    chosenTarget = 4;
                } else {
                    targetMode = 1;
                    chosenTarget = commandMember;
                }
            } else if (chosenTargetFlags & 2) {
                targetMode = 1;
                chosenTarget = 0;
            } else {
                targetMode = 2;
                chosenTarget = 4;
            }
            chosenTargetGroup = FindTargetGroup();
            targetMode |= 4;
        } else {
            targetMode = 4;
        }
    } else if (chosenTargetFlags & 2) {
        if (state == 2) {
            if (chosenTargetFlags & 0x10) {
                targetMode = 2;
            } else {
                targetMode = 0;
            }
            chosenTarget = 4;
        } else {
            if (chosenTargetFlags & 0x10) {
                targetMode = 1;
            } else {
                targetMode = 0;
            }
            chosenTarget = 0;
        }
    } else if (state == 2) {
        if (chosenTargetFlags & 0x10) {
            targetMode = 1;
        } else {
            targetMode = 0;
        }
        chosenTarget = commandMember;
    } else {
        if (chosenTargetFlags & 0x10) {
            targetMode = 2;
        } else {
            targetMode = 0;
        }
        chosenTarget = manipulatedEnemy;
    }
    if (!(selectableTargets & 1 << chosenTarget)) {
        MoveToNextTarget(targetMode);
        chosenTargetGroup = FindTargetGroup();
    }
    cyclingTarget = chosenTarget;
    pointedActor = cyclingTarget;
}

/* WHAT IT DOES: Finds the nearest actor in a direction on the screen.
 * HOW: Collects the actors that can be aimed at and lie in the direction: for up, down, left
 *      and right within 45 degrees, for the slanted ones in the quarter. Takes the one whose
 *      distances across and down have the smallest sum.
 * Entry: the actor to start from, how the target is chosen (1 only the party, 2 only the
 *        enemies), the direction: 0 up, then clockwise in eighths to 7.
 * Exit: the actor, or the one to start from when there is none. */
/* @implements 0x006DBFFB ff7 FindTargetInDirection */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 FindTargetInDirection(s16 start, s16 targetModeArg, s16 direction)
{
    s16 curFound[10];
    s16 foundXs[10];
    s16 nearest;
    s16 fits;
    s16 actorY;
    s16 actorX;
    s16 bestDistanceHere;
    s16 i;
    s16 foundCountWord;
    s16 distanceVar;
    s16 y;
    s16 x;
    s16 foundYs[10];

    foundCountWord = 0;
    x = actorScreenPlaces[start].screenX;
    y = actorScreenPlaces[start].screenY;
    for (i = 0; i < 12; i++) {
        if (i == start) {
            continue;
        }
        if (targetModeArg == 1 && i > 2) {
            continue;
        }
        if (targetModeArg == 2 && i < 3) {
            continue;
        }
        if (!(selectableTargets & 1 << i)) {
            continue;
        }
        actorX = actorScreenPlaces[i].screenX;
        actorY = actorScreenPlaces[i].screenY;
        switch (direction) {
        case 0:
            fits = abs(x - actorX) <= abs(y - actorY) && y >= actorY;
            break;
        case 4:
            fits = abs(x - actorX) <= abs(y - actorY) && y <= actorY;
            break;
        case 2:
            fits = abs(x - actorX) >= abs(y - actorY) && x <= actorX;
            break;
        case 6:
            fits = abs(x - actorX) >= abs(y - actorY) && x >= actorX;
            break;
        case 1:
            fits = y >= actorY && x <= actorX;
            break;
        case 7:
            fits = y >= actorY && x >= actorX;
            break;
        case 3:
            fits = y <= actorY && x <= actorX;
            break;
        case 5:
            fits = y <= actorY && x >= actorX;
        }
        if (fits) {
            curFound[foundCountWord] = i;
            foundXs[foundCountWord] = actorX;
            foundYs[foundCountWord] = actorY;
            foundCountWord++;
        }
    }
    if (!foundCountWord) {
        return start;
    }
    bestDistanceHere = 0x7d00;
    for (i = 0; i < foundCountWord; i++) {
        distanceVar = abs(x - foundXs[i]) + abs(y - foundYs[i]) >> 1;
        if (distanceVar < bestDistanceHere) {
            bestDistanceHere = distanceVar;
            nearest = curFound[i];
        }
    }
    return nearest;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the direction buttons for moving the target pointer.
 * HOW: Asks for each of the four with its repeat times.
 * Entry: nothing.
 * Exit: the buttons that count now: 0x1000 up, 0x2000 right, 0x4000 down, 0x8000 left. */
/* @implements 0x006DC3D7 ff7 ReadTargetDirections */
int ReadTargetDirections(void)
{
    int buttons;

    buttons = 0;
    if (AreButtonsRepeating(0x1000)) {
        buttons |= 0x1000;
    }
    if (AreButtonsRepeating(0x4000)) {
        buttons |= 0x4000;
    }
    if (AreButtonsRepeating(0x8000)) {
        buttons |= 0x8000;
    }
    if (AreButtonsRepeating(0x2000)) {
        buttons |= 0x2000;
    }
    return buttons;
}

/* WHAT IT DOES: Lets the player move the target pointer for one frame.
 * HOW: While a whole side is aimed at, left and right change the side, or the group when one
 *      side stands on both ends of the field. With one target, the directions, also slanted, go
 *      to the nearest actor there. While several are aimed at, the pointer runs from one to the
 *      next each step. The buttons 4 and 8 change between one target and the whole side when
 *      the action allows both.
 * Entry: none; reads the way of aiming and the targeting flags.
 * Exit: nothing; the target, its group and the actor under the pointer are set. */
/* @implements 0x006DC451 ff7 UpdateTargetChoice */
void UpdateTargetChoice(void)
{
    s16 direction;
    int buttons;
    int theTries;
    u16 groupTargets;

    buttons = ReadTargetDirections();
    switch (targetMode) {
    case 5:
        if (IsMenuButtonRepeated(0x2000) || IsMenuButtonRepeated(0x8000)) {
            PlaySoundEffect(1);
            switch ((u32)battleFormation) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    if (IsMenuButtonRepeated(0x2000)) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & targetGroupLast) {
                                chosenTargetGroup = 2;
                            }
                        } else if (selectableTargets & targetGroupMiddle) {
                            targetMode = 6;
                            chosenTargetGroup = 1;
                        }
                    } else {
                        if (IsMenuButtonRepeated(0x8000)) {
                            if (!chosenTargetGroup) {
                                if (selectableTargets & targetGroupMiddle) {
                                    chosenTargetGroup = 1;
                                    targetMode = 6;
                                }
                            } else if (selectableTargets & targetGroups[0]) {
                                chosenTargetGroup = 0;
                            }
                        }
                    }
                } else if (chosenTargetFlags & 1) {
                    if (!chosenTargetGroup) {
                        if (selectableTargets & targetGroupLast) {
                            chosenTargetGroup = 2;
                        }
                    } else if (selectableTargets & targetGroups[0]) {
                        chosenTargetGroup = 0;
                    }
                }
                break;
            case 4:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    if (IsMenuButtonRepeated(0x8000)) {
                        if (selectableTargets & targetGroups[0]) {
                            targetMode = 6;
                            chosenTargetGroup = 0;
                        }
                    } else {
                        if (IsMenuButtonRepeated(0x2000) && selectableTargets & targetGroupLast) {
                            targetMode = 6;
                            chosenTargetGroup = 2;
                        }
                    }
                }
                break;
            default:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    targetMode = 6;
                }
            }
        }
        break;
    case 6:
        if (IsMenuButtonRepeated(0x2000) || IsMenuButtonRepeated(0x8000)) {
            PlaySoundEffect(1);
            switch ((u32)battleFormation) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    if (IsMenuButtonRepeated(0x2000)) {
                        if (selectableTargets & targetGroups[0]) {
                            targetMode = 5;
                            chosenTargetGroup = 0;
                        }
                    } else {
                        if (IsMenuButtonRepeated(0x8000) && selectableTargets & targetGroupLast) {
                            targetMode = 5;
                            chosenTargetGroup = 2;
                        }
                    }
                }
                break;
            case 4:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    if (IsMenuButtonRepeated(0x8000)) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & targetGroupLast) {
                                chosenTargetGroup = 2;
                            }
                        } else if (selectableTargets & targetGroupMiddle) {
                            chosenTargetGroup = 1;
                            targetMode = 5;
                        }
                    } else {
                        if (IsMenuButtonRepeated(0x2000)) {
                            if (!chosenTargetGroup) {
                                if (selectableTargets & targetGroupMiddle) {
                                    chosenTargetGroup = 1;
                                    targetMode = 5;
                                }
                            } else if (selectableTargets & targetGroups[0]) {
                                chosenTargetGroup = 0;
                            }
                        }
                    }
                } else if (chosenTargetFlags & 1) {
                    if (!chosenTargetGroup) {
                        if (selectableTargets & targetGroupLast) {
                            chosenTargetGroup = 2;
                        }
                    } else if (selectableTargets & targetGroups[0]) {
                        chosenTargetGroup = 0;
                    }
                }
                break;
            default:
                if (!(chosenTargetFlags & 0x10) && chosenTargetFlags & 1) {
                    targetMode = 5;
                }
            }
        }
    }
    switch ((u32)targetMode) {
    case 0:
    case 1:
    case 2:
        if (!(selectableTargets & 1 << chosenTarget)) {
            MoveToNextTarget(targetMode);
        } else if (buttons) {
            PlaySoundEffect(1);
            switch ((u32)buttons) {
            case 0x1000:
                direction = 0;
                break;
            case 0x4000:
                direction = 4;
                break;
            case 0x2000:
                direction = 2;
                break;
            case 0x8000:
                direction = 6;
                break;
            case 0x3000:
                direction = 1;
                break;
            case 0x9000:
                direction = 7;
                break;
            case 0x6000:
                direction = 3;
                break;
            case 0xc000:
                direction = 5;
            }
            if (chosenTargetFlags & 1) {
                chosenTarget = FindTargetInDirection(chosenTarget, targetMode, direction);
            }
        }
        pointedActor = chosenTarget;
        break;
    case 4:
        if (!IsMenuDrawing()) {
            break;
        }
        if (!selectableTargets) {
            break;
        }
        for (theTries = 0; theTries < 20; theTries++) {
            cyclingTarget++;
            cyclingTarget = cyclingTarget % 12;
            if (selectableTargets & 1 << cyclingTarget) {
                break;
            }
        }
        pointedActor = cyclingTarget;
        FindTargetGroup();
        break;
    case 5:
        groupTargets = selectableTargets;
        switch (battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            groupTargets &= targetGroups[chosenTargetGroup];
        }
        if (!IsMenuDrawing()) {
            break;
        }
        if (!(groupTargets & 0xf)) {
            break;
        }
        for (theTries = 0; theTries < 20; theTries++) {
            cyclingTarget++;
            cyclingTarget = cyclingTarget % 4;
            if (groupTargets & 1 << cyclingTarget) {
                break;
            }
        }
        pointedActor = cyclingTarget;
        FindTargetGroup();
        break;
    case 6:
        groupTargets = selectableTargets;
        switch (battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            groupTargets &= targetGroups[chosenTargetGroup];
        }
        if (!IsMenuDrawing()) {
        } else if (!(groupTargets & ~0xf)) {
        } else {
            for (theTries = 0; theTries < 20; theTries++) {
                cyclingTarget++;
                if (cyclingTarget >= 12) {
                    cyclingTarget = 4;
                }
                if (groupTargets & 1 << cyclingTarget) {
                    break;
                }
            }
            pointedActor = cyclingTarget;
            FindTargetGroup();
        }
    }
    if ((IsMenuButtonRepeated(4) || IsMenuButtonRepeated(8)) && (chosenTargetFlags & 8 && (chosenTargetFlags & 1 && !(chosenTargetFlags & 0x40)))) {
        PlaySoundEffect(1);
        if (targetMode & 4) {
            targetMode &= 0xfb;
            if (!(chosenTargetFlags & 0x10)) {
                targetMode = 0;
            }
        } else {
            targetMode |= 4;
            if (targetMode == 4) {
                if (pointedActor < 4) {
                    targetMode = 5;
                } else {
                    targetMode = 6;
                }
            }
            chosenTargetGroup = FindTargetGroup();
        }
    }
}
