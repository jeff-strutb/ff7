/* Whom an action really hits. */
#include "ff7.h"
#include "attack.h"

extern u8 BattleRandomByte(void);

/*
 * @routine battle 800AF9C8 AttackTargetsResolve
 * WHAT IT DOES: Turns the targets that were chosen into those that are hit.
 * HOW: Units that are gone are replaced by those that stand in for them. The target flags say who may be hit:
 *      the attacker alone, everybody, one side, all of a group. Confusion and control turn the side round,
 *      and a confused attacker aims by chance. When nobody chosen is left, others of that side take their
 *      place. A party that stands on two sides of the enemy is only hit on one of them.
 * Entry: nothing. Exit: nothing; the targets are in the work record.
 */
void AttackTargetsResolve(void)
{
    s32 place;
    s32 side;
    s32 onParty;
    s32 random;
    s32 all;
    s32 i;
    s32 fallen;
    s32 able;
    s32 flags;
    s32 missing;

    able = battleSetup.activeActors;
    flags = currentAttack->targetFlags;
    if (!(currentAttack->actionFlags & 0x1000000)) {
        able &= battleSetup.targetableActors;
        if (!(currentAttack->attackFlags & HITS_THE_DEAD) || !(currentAttack->attackFlags & 0x800)) {
            fallen = battleSetup.deadActors;
            fallen &= ~battleWork.removedActors;
            able |= fallen;
        }
    } else {
        able |= battleSetup.deadActors;
    }
    missing = (currentAttack->targetMask ^ able) & currentAttack->targetMask;
    if (missing) {
        for (i = 0; i < UNITS; i++) {
            if (missing & 1 << i && battleWork.actorTimers[i].standIn != NOBODY) {
                currentAttack->targetMask |= 1 << battleWork.actorTimers[i].standIn;
            }
        }
    }
    if (!flags) {
        currentAttack->targetMask = 1 << currentAttack->attacker;
    } else if (flags & 0x40) {
        currentAttack->targetMask = battleSetup.targetableActors & ~battleSetup.deadActors;
    } else {
        all = 0;
        onParty = 0;
        random = 0;
        if (flags & 2) {
            onParty ^= 1;
        }
        if (currentAttack->attacker < FIRST_ENEMY) {
            onParty ^= 1;
        }
        switch (currentAttack->effectKind) {
        case 3:
        case 20:
            break;
        default:
            if (battleScriptVars.battleActors[currentAttack->attacker].statuses & (MANIPULATED | CONFUSED)) {
                onParty ^= 1;
            }
            if (battleScriptVars.battleActors[currentAttack->attacker].statuses & CONFUSED) {
                random = 1;
            }
            break;
        }
        if ((flags & 0xC) == 4) {
            all = 1;
        }
        if (currentAttack->repeatHitsLeft) {
            all = 1;
            flags |= 4;
        }
        side = onParty ? PARTY_BITS : ENEMY_BITS;
        if (random) {
            currentAttack->targetMask = side;
            if (!(currentAttack->actionFlags & 0x200)) {
                currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
            }
        }
        if (flags & 0x10) {
            able &= side;
        } else if (flags & 0x20) {
            able &= battleSetup.uncoveredTargets;
        }
        currentAttack->targetMask &= able;
        side &= able;
        if (!(currentAttack->actionFlags & 0x200000)) {
            if ((currentAttack->targetMask && CountBits(currentAttack->chosenTargets) > 1) || all) {
                if (currentAttack->targetMask & PARTY_BITS) {
                    able &= PARTY_BITS;
                } else {
                    able &= ENEMY_BITS;
                }
                if (!(currentAttack->targetMask & battleSetup.targetGroups[0])) {
                    able &= ~battleSetup.targetGroups[0];
                }
                if (!(currentAttack->targetMask & battleSetup.targetGroups[2])) {
                    able &= ~battleSetup.targetGroups[2];
                }
                currentAttack->targetMask = able;
            }
            if (!currentAttack->targetMask) {
                if (flags & 4) {
                    if (flags & 8 && !(currentAttack->actionFlags & 0x200)) {
                        side = PickRandomBit(side);
                    }
                }
                currentAttack->targetMask = side;
            }
            if (!(flags & 4) || (currentAttack->actionFlags & 0x100200) == 0x100200) {
                currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
            }
        }
        if (currentAttack->targetMask & battleSetup.targetGroups[0] && currentAttack->targetMask & battleSetup.targetGroups[2]) {
            place = BattleRandomByte() & 2;
            currentAttack->targetMask &= battleSetup.targetGroups[place];
            currentAttack->runTargets &= battleSetup.targetGroups[place];
        }
    }
    if (!currentAttack->chosenTargets) {
        currentAttack->chosenTargets = currentAttack->targetMask;
    }
}
