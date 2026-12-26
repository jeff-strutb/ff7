#include "game.h"

/* WHAT IT DOES: Works out which actors are active, dead, turned to stone, covered or can be
 *      aimed at.
 * HOW: Reads flags and statuses of all ten actors. The highest status bit counts as dead in two
 *      of its modes. An enemy is covered when a target in a row further in front has a cover
 *      flag in common with it. Every enemy that is not in the foremost row that is left counts
 *      as standing in the back row. An actor is active when it is a living party member, or an
 *      enemy that can be aimed at or acts by its script. In an attack from both sides it also
 *      notes the first side that has no enemy left.
 * Entry: nothing.
 * Exit: nothing; the masks of the battle and the row and cover flags of the enemies are set. */
/* @implements 0x00432BD0 ff7 UpdateTargetMasks */
void UpdateTargetMasks(void)
{
    int activeEnemies;
    u16 theEnemyRow;
    u16 thisCoverBefore;
    u16 enemy_bit_held;
    s16 bit;
    int actorFlags;
    int curStatuses;
    u16 theCoveredEnemies;
    s16 curPetrified;
    int foremostRow;
    int j;
    int activeSide;
    int i;
    u16 scripted;
    u16 targets;
    u16 theDead;
    int livingMembers;

    targets = 0;
    theCoveredEnemies = 0;
    scripted = 0;
    curPetrified = 0;
    theDead = 0;
    for (i = 0; i < 10; i++) {
        bit = 1 << i;
        actorFlags = battleActors[i].flags;
        curStatuses = battleActors[i].statuses;
        if (actorFlags & 8) {
            targets |= bit;
        }
        if (actorFlags & 0x10) {
            scripted |= bit;
        }
        if (curStatuses & 0x4000) {
            curPetrified |= bit;
        }
        if (curStatuses & 1) {
            theDead |= bit;
        }
        if (curStatuses & ~0x7fffffff) {
            switch (specialStatusMode) {
            case 0:
            case 3:
                theDead |= bit;
            }
        }
    }
    petrifiedActors = curPetrified;
    targetableActors = targets;
    scriptedActors = scripted;
    deadActors = theDead;
    foremostRow = 0xffff;
    for (i = 0; i < 6; i++) {
        enemy_bit_held = 1 << i + 4;
        if (targets & enemy_bit_held) {
            thisCoverBefore = 0;
            theEnemyRow = battleActors[i + 4].row;
            battleActors[i + 4].flags &= ~0x840;
            for (j = 0; j < 6; j++) {
                if (targets & 1 << j + 4 && battleActors[j + 4].row < theEnemyRow) {
                    thisCoverBefore |= formationEnemies[j].coverFlags;
                }
            }
            if (thisCoverBefore & formationEnemies[i].coverFlags) {
                theCoveredEnemies |= enemy_bit_held;
                battleActors[i + 4].flags |= 0x800;
            }
            if (foremostRow > theEnemyRow) {
                foremostRow = theEnemyRow;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (targets & 1 << i + 4 && battleActors[i + 4].row != foremostRow) {
            battleActors[i + 4].flags |= 0x40;
        }
    }
    uncoveredTargets = targets ^ theCoveredEnemies;
    livingEnemies = targets;
    livingMembers = ~theDead & 0xf;
    activeSide = (scripted | targets) & 0x3f0;
    activeActors = presentActors & (livingMembers | activeSide);
    if (battleAttackType == 4) {
        activeEnemies = activeActors & 0x3f0;
        for (i = 0; i < 2; i++) {
            if (!(activeEnemies & targetGroups[i * 2])) {
                break;
            }
        }
        emptiedSide = i;
    }
}
