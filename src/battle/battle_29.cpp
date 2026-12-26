#include "game.h"

/* WHAT IT DOES: Sets the groups, rows and facing of both sides by the kind of attack the battle
 *      starts with, and shows its message.
 * HOW: Type 0 is the normal battle, 1 a first strike, 2 an attack from behind, 4 an attack from
 *      both sides with the party in the middle, and the others an attack on both sides of the
 *      enemies with the party split. An attack from behind swaps the rows; the last two put
 *      everybody in the front row. Battle 982 shows no message, and in an attack from both
 *      sides its party is not turned. When the party is split, the outer two members make one
 *      group and the middle one the other; formation 7 changes the two groups over. In an
 *      attack from both sides the enemies with flag 2 go to the third group by a write past the
 *      end of the first two. Flag 2 marks who stands in the last group, flag 0x80 who faces the
 *      other way.
 * Entry: none.
 * Exit: nothing; the three target groups, the flags and the rows are set. */
/* @implements 0x005D0C10 ff7 ApplyBattleFormationType */
void ApplyBattleFormationType(void)
{
    int inBackRowHeld;
    int ownGroup;
    int actor;
    u16 turnedActors;
    s16 frontGroups[2];
    u16 lastGroup;
    s16 enemies;
    int splitMask;
    int startText;
    int party;

    *(int *)&enemies = enemyActorMask;
    party = partyActorMask;
    splitMask = 5;
    if (battleFormation == 7) {
        splitMask ^= ~0x0;
    }
    startText = battleStartTexts[battleAttackType];
    if (startText != 255 && battleFormationNumber != 982) {
        ShowBattleText(startText);
    }
    turnedActors = 0;
    frontGroups[0] = 0;
    frontGroups[1] = 0;
    lastGroup = 0;
    switch (battleAttackType) {
    case 0:
        turnedActors = enemies;
    case 1:
        frontGroups[0] = party;
        frontGroups[1] = enemies;
        break;
    case 2:
        turnedActors = party;
        frontGroups[0] = enemies;
        frontGroups[1] = party;
        break;
    case 4:
        frontGroups[1] = party;
        for (actor = 0; actor < 6; actor++) {
            if (*(int *)&enemies & 1 << actor + 4) {
                ownGroup = battleActors[actor + 4].flags & 2 ? 2 : 0;
                frontGroups[ownGroup] |= 1 << actor + 4;
            }
        }
        turnedActors = party & 2 | lastGroup;
        if (battleFormationNumber == 982) {
            turnedActors &= ~party;
        }
        break;
    default:
        frontGroups[0] = party & splitMask;
        frontGroups[1] = enemies;
        lastGroup = party & ~splitMask;
        turnedActors = lastGroup;
        for (actor = 0; actor < 6; actor++) {
            if (*(int *)&enemies & 1 << actor + 4 && formationEnemies[actor].placeZ >= 0) {
                turnedActors |= 1 << actor + 4;
            }
        }
    }
    for (actor = 0; actor < 10; actor++) {
        battleActors[actor].flags &= ~0x82;
        if (lastGroup & 1 << actor) {
            battleActors[actor].flags |= 2;
        }
        if (turnedActors & 1 << actor) {
            battleActors[actor].flags |= 0x80;
        }
    }
    for (actor = 0; actor < 3; actor++) {
        inBackRowHeld = battleActors[actor].flags & 0x40 ? 1 : 0;
        switch (battleAttackType) {
        case 0:
        case 1:
            break;
        case 2:
            inBackRowHeld = !inBackRowHeld;
            battleActors[actor].flags ^= 0x40;
            break;
        default:
            inBackRowHeld = 0;
            battleActors[actor].flags &= ~0x40;
        }
        shownActors[actor].backRow = inBackRowHeld;
    }
    targetGroups[0] = frontGroups[0];
    targetGroupMiddle = frontGroups[1];
    targetGroupLast = lastGroup;
}
