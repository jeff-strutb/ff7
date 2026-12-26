/* The pointer that chooses a target: where it starts, what it can point at and how the buttons move it. */
#include "ff7.h"
#include "battle_records.h"

#define TARGETS 12
#define TRIES 20
#define MOST_DISTANCE 32000
#define PARTY_SIDE 0xF

/* What a command can be aimed at. */
#define CAN_MOVE 1
#define STARTS_AT_ENEMY 2
#define AIMS_AT_GROUP 4
#define CAN_CHANGE_GROUP 8
#define ONE_SIDE 0x10
#define AIMS_AT_ALL 0x40

/* How the pointer stands: the side it keeps to in the lower two bits, 4 for a whole group. */
#define ANYONE 0
#define PARTY_ONLY 1
#define ENEMIES_ONLY 2
#define WHOLE_GROUP 4
#define PARTY_GROUP 5
#define ENEMY_GROUP 6

/* The buttons of the menus. */
#define L1_R1 0xC
#define RIGHT 0x2000
#define LEFT 0x8000

typedef struct {
    s16 screenX, screenY;               /* 0x0 */
    s16 markX, markY;                   /* 0x4 */
} ScreenPlace;

extern u8 commandMember;
extern u16 chosenTargetFlags;
extern u8 ignoresCover;
extern u8 targetMode;
extern u8 chosenTarget;
extern u8 chosenGroupTarget;
extern u8 pointedActor;
extern u8 chosenTargetGroup;
extern u16 selectableTargets;
extern ScreenPlace actorScreenPlaces[];
extern u8 manipulatedEnemy;
extern u16 menu_pad_pressed[];               /* the buttons just pressed, and the same again while they are held */
extern u16 menu_pad_repeated;

extern s32 abs(s32 value);
extern void SoundPlayBothSides(s32 sound);
extern s16 GetBattleWindowState(s32 window);

/*
 * @routine battle 800E68B4 RefreshSelectableTargets
 * WHAT IT DOES: Renews the list of units the pointer can stand on.
 * HOW: Either all that nobody covers, or the living enemies.
 * Entry: ignoresCover says which. Exit: selectableTargets.
 */
void RefreshSelectableTargets(void)
{
    switch (ignoresCover) {
    case 0:
        selectableTargets = battleSetup.uncoveredTargets;
        break;
    case 1:
        selectableTargets = battleSetup.livingEnemies;
        break;
    }
}

/*
 * @routine battle 800E6904 MoveToNextTarget
 * WHAT IT DOES: Moves the pointer on to the next unit it can stand on.
 * HOW: Goes round the four places of the party or the eight of the enemies, twenty steps at most. When it
 *      may point at anyone it starts on its own side and changes sides when nobody is there.
 * Entry: how the pointer stands. Exit: chosenTarget to pointedActor.
 */
void MoveToNextTarget(s32 mode)
{
    s32 i;

    if (selectableTargets) {
        switch (mode & 3) {
        case ANYONE:
            if (chosenTarget < FIRST_ENEMY && selectableTargets & PARTY_SIDE) {
            party:
                for (i = 0; i < TRIES; i++) {
                    chosenTarget++;
                    chosenTarget = chosenTarget % FIRST_ENEMY;
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
            } else {
                for (i = 0; i < TRIES; i++) {
                    chosenTarget++;
                    if (chosenTarget >= TARGETS) {
                        chosenTarget = FIRST_ENEMY;
                    }
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
                if (!(selectableTargets & 1 << chosenTarget)) {
                    goto party;
                }
            }
            break;
        case PARTY_ONLY:
            if (selectableTargets & PARTY_SIDE) {
                for (i = 0; i < TRIES; i++) {
                    chosenTarget++;
                    chosenTarget = chosenTarget % FIRST_ENEMY;
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
            }
            break;
        case ENEMIES_ONLY:
            if (selectableTargets & ~PARTY_SIDE) {
                for (i = 0; i < TRIES; i++) {
                    chosenTarget++;
                    if (chosenTarget >= TARGETS) {
                        chosenTarget = FIRST_ENEMY;
                    }
                    if (selectableTargets & 1 << chosenTarget) {
                        break;
                    }
                }
            }
            break;
        }
        chosenGroupTarget = chosenTarget;
        pointedActor = chosenGroupTarget;
    }
}

/*
 * @routine battle 800E6B40 FindTargetGroup
 * WHAT IT DOES: Finds the group in which the unit under the pointer stands.
 * HOW: Looks through the three groups. When it is in none the last comparison leaves 0.
 * Entry: nothing. Exit: the group.
 */
s32 FindTargetGroup(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (1 << chosenTarget & selectableTargets & battleSetup.targetGroups[i]) {
            return i;
        }
    }
}

/*
 * @routine battle 800E6B94 StartTargetChoice
 * WHAT IT DOES: Starts the choice of a target for the command that was picked.
 * HOW: The command's flags say which side is meant, whether one or a group, and whether the pointer keeps to
 *      its side. For a unit that fights for the other side, window 1 in state 2, the sides are changed over.
 *      When the unit it would start on cannot be aimed at it moves on to the next.
 * Entry: chosenTargetFlags holds the flags. Exit: the pointer's globals.
 */
void StartTargetChoice(void)
{
    s32 state;

    state = GetBattleWindowState(1);
    RefreshSelectableTargets();
    if (chosenTargetFlags & AIMS_AT_GROUP) {
        if (!(chosenTargetFlags & AIMS_AT_ALL)) {
            if (state == 2) {
                if (chosenTargetFlags & STARTS_AT_ENEMY) {
                    targetMode = ENEMIES_ONLY;
                    chosenTarget = FIRST_ENEMY;
                } else {
                    targetMode = PARTY_ONLY;
                    chosenTarget = commandMember;
                }
            } else if (chosenTargetFlags & STARTS_AT_ENEMY) {
                targetMode = PARTY_ONLY;
                chosenTarget = 0;
            } else {
                targetMode = ENEMIES_ONLY;
                chosenTarget = FIRST_ENEMY;
            }
            chosenTargetGroup = FindTargetGroup();
            targetMode |= WHOLE_GROUP;
        } else {
            targetMode = WHOLE_GROUP;
        }
    } else if (chosenTargetFlags & STARTS_AT_ENEMY) {
        if (state == 2) {
            if (chosenTargetFlags & ONE_SIDE) {
                targetMode = ENEMIES_ONLY;
            } else {
                targetMode = ANYONE;
            }
            chosenTarget = FIRST_ENEMY;
        } else {
            if (chosenTargetFlags & ONE_SIDE) {
                targetMode = PARTY_ONLY;
            } else {
                targetMode = ANYONE;
            }
            chosenTarget = 0;
        }
    } else if (state == 2) {
        if (chosenTargetFlags & ONE_SIDE) {
            targetMode = PARTY_ONLY;
        } else {
            targetMode = ANYONE;
        }
        chosenTarget = commandMember;
    } else {
        if (chosenTargetFlags & ONE_SIDE) {
            targetMode = ENEMIES_ONLY;
        } else {
            targetMode = ANYONE;
        }
        chosenTarget = manipulatedEnemy;
    }
    if (!(selectableTargets & 1 << chosenTarget)) {
        MoveToNextTarget(targetMode);
        chosenTargetGroup = FindTargetGroup();
    }
    chosenGroupTarget = chosenTarget;
    pointedActor = chosenGroupTarget;
}

/*
 * @routine battle 800E6DCC FindTargetInDirection
 * WHAT IT DOES: Finds the unit to which the pointer goes when a direction is pressed.
 * HOW: Gathers the units on the allowed side that lie in that direction on the screen: for the four straight
 *      ones within 45 degrees of it, for the slanting ones in that quarter. The nearest by the sum of both
 *      distances wins.
 * Entry: the unit it leaves, the side it keeps to, the direction from 0 for up, clockwise to 7. Exit: the unit.
 */
s16 FindTargetInDirection(s16 from, s16 side, s16 direction)
{
    s16 units[TARGETS];
    s16 xs[TARGETS];
    s16 ys[TARGETS];
    s16 count;
    s16 i;
    s16 fromX;
    s16 fromY;
    s16 x;
    s16 y;
    s16 fits;
    s16 distance;
    s16 best;
    s16 nearest;

    count = 0;
    fromX = actorScreenPlaces[from].screenX;
    fromY = actorScreenPlaces[from].screenY;
    for (i = 0; i < TARGETS; i++) {
        if (i == from) {
            continue;
        }
        if (side == PARTY_ONLY && i >= PARTY) {
            continue;
        }
        if (side == ENEMIES_ONLY && i < PARTY) {
            continue;
        }
        if (!(selectableTargets & 1 << i)) {
            continue;
        }
        x = actorScreenPlaces[i].screenX;
        y = actorScreenPlaces[i].screenY;
        switch (direction) {
        case 0:
            fits = abs(fromX - x) <= abs(fromY - y) && fromY >= y;
            break;
        case 4:
            fits = abs(fromX - x) <= abs(fromY - y) && fromY <= y;
            break;
        case 2:
            fits = abs(fromX - x) >= abs(fromY - y) && fromX <= x;
            break;
        case 6:
            fits = abs(fromX - x) >= abs(fromY - y) && fromX >= x;
            break;
        case 1:
            fits = fromY >= y && fromX <= x;
            break;
        case 7:
            fits = fromY >= y && fromX >= x;
            break;
        case 3:
            fits = fromY <= y && fromX <= x;
            break;
        case 5:
            fits = fromY <= y && fromX >= x;
            break;
        }
        if (fits) {
            units[count] = i;
            xs[count] = x;
            ys[count] = y;
            count++;
        }
    }
    if (!count) {
        return from;
    }
    best = MOST_DISTANCE;
    for (i = 0; i < count; i++) {
        distance = (abs(fromX - xs[i]) + abs(fromY - ys[i])) >> 1;
        if (distance < best) {
            best = distance;
            nearest = units[i];
        }
    }
    return nearest;
}

/*
 * @routine battle 800E7170 UpdateTargetChoice
 * WHAT IT DOES: Moves the pointer for the buttons pressed while a target is chosen.
 * HOW: On a whole group, left and right go from group to group. How the groups stand on the screen follows
 *      from the formation: the enemies between two halves of the party, or the party between the enemies. A
 *      single pointer goes to the next unit in the direction pressed. A pointer on a group steps through its
 *      units, one in each picture. L1 and R1 change between one unit and its group where the command allows it.
 * Entry: menu_pad_repeated holds the buttons. Exit: the pointer's globals.
 */
void UpdateTargetChoice(void)
{
    s32 i;
    s32 pressed;
    s16 direction;
    u16 group;

    pressed = menu_pad_pressed[1] >> 12;
    switch (targetMode) {
    case PARTY_GROUP:
        if (menu_pad_repeated & (RIGHT | LEFT)) {
            SoundPlayBothSides(1);
            switch (battleSetup.battleFormation) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    if (menu_pad_repeated & RIGHT) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & battleSetup.targetGroups[2]) {
                                chosenTargetGroup = 2;
                            }
                        } else if (selectableTargets & battleSetup.targetGroups[1]) {
                            targetMode = ENEMY_GROUP;
                            chosenTargetGroup = 1;
                        }
                    } else if (menu_pad_repeated & LEFT) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & battleSetup.targetGroups[1]) {
                                chosenTargetGroup = 1;
                                targetMode = ENEMY_GROUP;
                            }
                        } else if (selectableTargets & battleSetup.targetGroups[0]) {
                            chosenTargetGroup = 0;
                        }
                    }
                } else if (chosenTargetFlags & CAN_MOVE) {
                    if (!chosenTargetGroup) {
                        if (selectableTargets & battleSetup.targetGroups[2]) {
                            chosenTargetGroup = 2;
                        }
                    } else if (selectableTargets & battleSetup.targetGroups[0]) {
                        chosenTargetGroup = 0;
                    }
                }
                break;
            case 4:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    if (menu_pad_repeated & LEFT) {
                        if (selectableTargets & battleSetup.targetGroups[0]) {
                            targetMode = ENEMY_GROUP;
                            chosenTargetGroup = 0;
                        }
                    } else if (menu_pad_repeated & RIGHT) {
                        if (selectableTargets & battleSetup.targetGroups[2]) {
                            targetMode = ENEMY_GROUP;
                            chosenTargetGroup = 2;
                        }
                    }
                }
                break;
            default:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    targetMode = ENEMY_GROUP;
                }
                break;
            }
        }
        break;
    case ENEMY_GROUP:
        if (menu_pad_repeated & (RIGHT | LEFT)) {
            SoundPlayBothSides(1);
            switch (battleSetup.battleFormation) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    if (menu_pad_repeated & RIGHT) {
                        if (selectableTargets & battleSetup.targetGroups[0]) {
                            targetMode = PARTY_GROUP;
                            chosenTargetGroup = 0;
                        }
                    } else if (menu_pad_repeated & LEFT) {
                        if (selectableTargets & battleSetup.targetGroups[2]) {
                            targetMode = PARTY_GROUP;
                            chosenTargetGroup = 2;
                        }
                    }
                }
                break;
            case 4:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    if (menu_pad_repeated & LEFT) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & battleSetup.targetGroups[2]) {
                                chosenTargetGroup = 2;
                            }
                        } else if (selectableTargets & battleSetup.targetGroups[1]) {
                            chosenTargetGroup = 1;
                            targetMode = PARTY_GROUP;
                        }
                    } else if (menu_pad_repeated & RIGHT) {
                        if (!chosenTargetGroup) {
                            if (selectableTargets & battleSetup.targetGroups[1]) {
                                chosenTargetGroup = 1;
                                targetMode = PARTY_GROUP;
                            }
                        } else if (selectableTargets & battleSetup.targetGroups[0]) {
                            chosenTargetGroup = 0;
                        }
                    }
                } else if (chosenTargetFlags & CAN_MOVE) {
                    if (!chosenTargetGroup) {
                        if (selectableTargets & battleSetup.targetGroups[2]) {
                            chosenTargetGroup = 2;
                        }
                    } else if (selectableTargets & battleSetup.targetGroups[0]) {
                        chosenTargetGroup = 0;
                    }
                }
                break;
            default:
                if (!(chosenTargetFlags & ONE_SIDE) && chosenTargetFlags & CAN_MOVE) {
                    targetMode = PARTY_GROUP;
                }
                break;
            }
        }
        break;
    }
    switch (targetMode) {
    case ANYONE:
    case PARTY_ONLY:
    case ENEMIES_ONLY:
        if (!(selectableTargets & 1 << chosenTarget)) {
            MoveToNextTarget(targetMode);
        } else if (pressed) {
            SoundPlayBothSides(1);
            switch (pressed) {
            case 1:
                direction = 0;
                break;
            case 4:
                direction = 4;
                break;
            case 2:
                direction = 2;
                break;
            case 8:
                direction = 6;
                break;
            case 3:
                direction = 1;
                break;
            case 9:
                direction = 7;
                break;
            case 6:
                direction = 3;
                break;
            case 12:
                direction = 5;
                break;
            }
            if (chosenTargetFlags & CAN_MOVE) {
                chosenTarget = FindTargetInDirection(chosenTarget, targetMode, direction);
            }
        }
        pointedActor = chosenTarget;
        break;
    case WHOLE_GROUP:
        if (selectableTargets) {
            for (i = 0; i < TRIES; i++) {
                chosenGroupTarget++;
                chosenGroupTarget = chosenGroupTarget % TARGETS;
                if (selectableTargets & 1 << chosenGroupTarget) {
                    break;
                }
            }
            pointedActor = chosenGroupTarget;
            FindTargetGroup();
        }
        break;
    case PARTY_GROUP:
        group = selectableTargets;
        switch (battleSetup.battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            group &= battleSetup.targetGroups[chosenTargetGroup];
            break;
        }
        if (group & PARTY_SIDE) {
            for (i = 0; i < TRIES; i++) {
                chosenGroupTarget++;
                chosenGroupTarget = chosenGroupTarget % FIRST_ENEMY;
                if (group & 1 << chosenGroupTarget) {
                    break;
                }
            }
            pointedActor = chosenGroupTarget;
            FindTargetGroup();
        }
        break;
    case ENEMY_GROUP:
        group = selectableTargets;
        switch (battleSetup.battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            group &= battleSetup.targetGroups[chosenTargetGroup];
            break;
        }
        if (group & ~PARTY_SIDE) {
            for (i = 0; i < TRIES; i++) {
                chosenGroupTarget++;
                if (chosenGroupTarget >= TARGETS) {
                    chosenGroupTarget = FIRST_ENEMY;
                }
                if (group & 1 << chosenGroupTarget) {
                    break;
                }
            }
            pointedActor = chosenGroupTarget;
            FindTargetGroup();
        }
        break;
    case 8:
        break;
    }
    if (menu_pad_repeated & L1_R1) {
        if (chosenTargetFlags & CAN_CHANGE_GROUP && chosenTargetFlags & CAN_MOVE && !(chosenTargetFlags & AIMS_AT_ALL)) {
            SoundPlayBothSides(1);
            if (targetMode & WHOLE_GROUP) {
                targetMode &= ~WHOLE_GROUP;
                if (!(chosenTargetFlags & ONE_SIDE)) {
                    targetMode = ANYONE;
                }
            } else {
                targetMode |= WHOLE_GROUP;
                if (targetMode == WHOLE_GROUP) {
                    if (pointedActor < FIRST_ENEMY) {
                        targetMode = PARTY_GROUP;
                    } else {
                        targetMode = ENEMY_GROUP;
                    }
                }
                chosenTargetGroup = FindTargetGroup();
            }
        }
    }
}
