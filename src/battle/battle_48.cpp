#include "game.h"

/* WHAT IT DOES: Works out which actors the current attack really hits, from those chosen and
 *      from the target rules.
 * HOW: Actors that are gone are left out, and the one that took a place is aimed at in its
 *      stead. Without rules the actor aims at itself; with one rule at everybody alive.
 *      Confusion and manipulation turn the sides round, and confusion picks at random, except
 *      for summons and limit breaks. Rules can also hold the attack to one side or to those not
 *      covered. Several targets are filled up to the whole side, less the groups nobody was
 *      chosen from. When nobody is left a new target is picked. A side that stands on both ends
 *      of the field is only hit on one end, picked at random. The targets are kept as the ones
 *      chosen at first when there were none.
 * Entry: none; reads the current attack.
 * Exit: nothing; the target mask is changed. */
/* @implements 0x005DC300 ff7 ResolveAttackTargets */
void ResolveAttackTargets(void)
{
    int randomGroup;
    int sideMask;
    int curAtPartySide;
    int confusedUsed;
    int wantsAll;
    int myActor;
    int deadTargets;
    int possible;
    int rules;
    int goneTargets;

    possible = activeActors;
    rules = currentAttack->targetFlags;
    if (!(currentAttack->actionFlags & 0x1000000)) {
        possible &= targetableActors;
        if (!(currentAttack->attackFlags & 0x100) || !(currentAttack->attackFlags & 0x800)) {
            deadTargets = deadActors;
            deadTargets &= ~removedActors;
            possible |= deadTargets;
        }
    } else {
        possible |= deadActors;
    }
    goneTargets = (currentAttack->targetMask ^ possible) & currentAttack->targetMask;
    if (goneTargets) {
        for (myActor = 0; myActor < 10; myActor++) {
            if (goneTargets & 1 << myActor && actorTimers[myActor].replacementActor != 255) {
                currentAttack->targetMask |= 1 << actorTimers[myActor].replacementActor;
            }
        }
    }
    if (!rules) {
        currentAttack->targetMask = 1 << currentAttack->attacker;
    } else if (rules & 0x40) {
        currentAttack->targetMask = targetableActors & ~deadActors;
    } else {
        wantsAll = 0;
        curAtPartySide = 0;
        confusedUsed = 0;
        if (rules & 2) {
            curAtPartySide ^= 1;
        }
        if (currentAttack->attacker < 4) {
            curAtPartySide ^= 1;
        }
        switch (currentAttack->effectKind) {
        case 3:
        case 20:
            break;
        default:
            if (battleActors[currentAttack->attacker].statuses & 0x400040) {
                curAtPartySide ^= 1;
            }
            if (battleActors[currentAttack->attacker].statuses & 0x40) {
                confusedUsed = 1;
            }
        }
        if ((rules & 0xc) == 4) {
            wantsAll = 1;
        }
        if (currentAttack->repeatHitsLeft) {
            wantsAll = 1;
            rules |= 4;
        }
        sideMask = curAtPartySide ? 15 : 0x3f0;
        if (confusedUsed) {
            currentAttack->targetMask = sideMask;
            if (!(currentAttack->actionFlags & 0x200)) {
                currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
            }
        }
        if (rules & 0x10) {
            possible &= sideMask;
        } else if (rules & 0x20) {
            possible &= uncoveredTargets;
        }
        currentAttack->targetMask &= possible;
        sideMask &= possible;
        if (!(currentAttack->actionFlags & 0x200000)) {
            if ((currentAttack->targetMask && CountBits(currentAttack->chosenTargets) > 1) || wantsAll) {
                possible &= currentAttack->targetMask & 0xf ? 15 : 0x3f0;
                if (!(currentAttack->targetMask & targetGroups[0])) {
                    possible &= ~targetGroups[0];
                }
                if (!(currentAttack->targetMask & targetGroupLast)) {
                    possible &= ~targetGroupLast;
                }
                currentAttack->targetMask = possible;
            }
            if (!currentAttack->targetMask) {
                if (rules & 4 && (rules & 8 && !(currentAttack->actionFlags & 0x200))) {
                    sideMask = PickRandomBit(sideMask);
                }
                currentAttack->targetMask = sideMask;
            }
            if (!(rules & 4) || (currentAttack->actionFlags & 0x100200) == 0x100200) {
                currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
            }
        }
        if (currentAttack->targetMask & targetGroups[0] && currentAttack->targetMask & targetGroupLast) {
            randomGroup = BattleRandomByte() & 2;
            currentAttack->targetMask &= targetGroups[randomGroup];
            currentAttack->runTargets &= targetGroups[randomGroup];
        }
    }
    if (!currentAttack->chosenTargets) {
        currentAttack->chosenTargets = currentAttack->targetMask;
    }
}
