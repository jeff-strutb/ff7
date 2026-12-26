#include "game.h"

/* WHAT IT DOES: Sets the attack number for a spell.
 * HOW: Takes the chosen number as it is, for the spells stand first in the attack table.
 * Entry: none; reads the current attack.
 * Exit: nothing; the attack number is set. */
/* @implements 0x005C8F20 ff7 SetupMagicCommand */
void SetupMagicCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction;
}

/* WHAT IT DOES: Sets the attack number for a summon.
 * HOW: Adds 56 to the chosen number, for the summons stand behind the spells in the attack
 *      table.
 * Entry: none; reads the current attack.
 * Exit: nothing; the attack number is set. */
/* @implements 0x005C8F36 ff7 SetupSummonCommand */
void SetupSummonCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction + 56;
}

/* WHAT IT DOES: Prepares the use of an item and takes it from the battle items.
 * HOW: The item number is also the number of the effect. The user plays script 32 when an actor
 *      of the party's side is aimed at and script 33 for the enemies.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack and the item list are changed. */
/* @implements 0x005C8F4F ff7 SetupItemCommand */
void SetupItemCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction;
    currentAttack->effectNumber = currentAttack->requestedAction;
    RemoveReservedItem(currentAttack->attacker, currentAttack->attackId);
    if (currentAttack->targetMask & 0xf) {
        currentAttack->attackerScript = 32;
    } else {
        currentAttack->attackerScript = 33;
    }
}

/* WHAT IT DOES: Prepares the throwing of a weapon.
 * HOW: The number 0xFFFF asks for any spare weapon, picked at random. The power is always 16,
 *      and the strength of the thrower is added to the attack value of the weapon. Without a
 *      weapon to throw nothing is shown.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack and the item list are changed. */
/* @implements 0x005C8FBD ff7 SetupThrowCommand */
void SetupThrowCommand(void)
{
    int weapon;

    if (currentAttack->requestedAction == 0xffff) {
        currentAttack->requestedAction = PickRandomSpareWeapon();
    }
    if (currentAttack->requestedAction != 0xffff) {
        currentAttack->attackId = currentAttack->requestedAction;
        currentAttack->actionNameId = currentAttack->requestedAction;
        currentAttack->effectNumber = currentAttack->requestedAction - 128;
        RemoveReservedItem(currentAttack->attacker, currentAttack->attackId);
        weapon = currentAttack->effectNumber;
        currentAttack->power = 16;
        currentAttack->thrownWeaponPower = weaponTable[weapon].attack + memberStats[currentAttack->attacker].strength;
        currentAttack->impactEffect = weaponTable[weapon].impactEffect;
    } else {
        currentAttack->attackerScript = -1;
    }
}

/* WHAT IT DOES: Works out how much gil is thrown and pays it.
 * HOW: The number chosen counts tens of gil. The number 0xFFFF lets the game choose: the most
 *      HP among the enemies, at most 10,000, times the number of enemies, times ten. The sum is
 *      held at 600,000 and at the gil the party has. A mimicked throw costs nothing. The power
 *      is a tenth of the sum.
 * Entry: none; reads the current attack.
 * Exit: nothing; the power is set and the party's gil goes down. */
/* @implements 0x005C90C0 ff7 SetupCoinCommand */
void SetupCoinCommand(void)
{
    int enemyMask;
    int enemy;
    int thisEnemyCount;
    int highestHp;
    int gil;

    gil = currentAttack->requestedAction * 10;
    if (currentAttack->requestedAction == 0xffff) {
        highestHp = 0;
        thisEnemyCount = 0;
        enemyMask = targetableActors & 0x3f0;
        for (enemy = 4; enemy < 10; enemy++) {
            if (enemyMask & 1 << enemy) {
                if (highestHp < (u32)battleActors[enemy].hp) {
                    highestHp = battleActors[enemy].hp;
                }
                thisEnemyCount++;
            }
        }
        if (highestHp > 0x2710) {
            highestHp = 0x2710;
        }
        gil = highestHp * thisEnemyCount * 10;
    }
    if (gil > 0x927c0) {
        gil = 0x927c0;
    }
    if (!(currentAttack->actionFlags & 0x400000)) {
        if (gil > partyGil) {
            gil = partyGil;
        }
        partyGil -= gil;
    }
    currentAttack->requestedAction = gil / 10;
    currentAttack->power = currentAttack->requestedAction;
    currentAttack->actionNameId = currentAttack->requestedAction;
}

/* WHAT IT DOES: Sets the attack number for an enemy skill.
 * HOW: Adds 72 to the chosen number, for the enemy skills stand behind the summons in the
 *      attack table.
 * Entry: none; reads the current attack.
 * Exit: nothing; the attack number is set. */
/* @implements 0x005C91FE ff7 SetupEnemySkillCommand */
void SetupEnemySkillCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction + 72;
}

/* WHAT IT DOES: Moves the actor to the other row.
 * HOW: Only works in a normal, preemptive or back attack. Script 3 brings the actor from the
 *      back row to the front and script 4 the other way.
 * Entry: none; reads the current attack.
 * Exit: nothing; the row flag and the script are changed. */
/* @implements 0x005C9217 ff7 SetupRowChangeCommand */
void SetupRowChangeCommand(void)
{
    currentAttack->attackerScript = -1;
    if (IsFrontOrBackAttack()) {
        currentAttack->attackerScript = battleActors[currentAttack->attacker].flags & 0x40 ? 3 : 4;
        battleActors[currentAttack->attacker].flags ^= 0x40;
    }
}

/* WHAT IT DOES: Does nothing; it holds the place of the Defend command.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C927A ff7 SetupDefendCommand */
void SetupDefendCommand(void)
{
}

/* WHAT IT DOES: Prepares a limit break and empties the limit gauge.
 * HOW: Numbers below 96 are limit breaks and get 128 added; higher ones are single moves of a
 *      longer limit break and leave the gauge alone. The use is counted. Outside the final duel
 *      an event puts the normal command back in the menu.
 * Entry: none; reads the current attack.
 * Exit: nothing; the attack number, the gauge and the count of uses are set. */
/* @implements 0x005C927F ff7 SetupLimitCommand */
void SetupLimitCommand(void)
{
    int member;

    member = currentAttack->attacker;
    currentAttack->attackId = currentAttack->requestedAction;
    if (currentAttack->attackId < 96) {
        currentAttack->attackId += 128;
        partyActors[member].limitGauge = 0;
        partyActors[member].limitUses++;
        if (!(specialBattleFlags & 8)) {
            QueueBattleEvent(2, member, 17, 0);
        }
    }
}

/* WHAT IT DOES: Prepares an attack an enemy has chosen from the list of its scene.
 * HOW: Looks up the number of the attack. When it is one of the common attacks the effect is
 *      that of a spell, a summon, an enemy skill or a limit break, found by comparing the
 *      number with where each kind begins. The five limits lie in three locals that follow each
 *      other in memory.
 * Entry: none; reads the current attack.
 * Exit: nothing; the attack number, the kind of effect and the name are set. */
/* @implements 0x005C9311 ff7 SetupSceneAttackCommand */
void SetupSceneAttackCommand(void)
{
    u8 commands[4];
    u32 index;
    u16 starts[2];
    s16 laterStarts[2];
    s16 curLastLimit;

    currentAttack->attackId = sceneAttackIds[currentAttack->requestedAction];
    if (currentAttack->command == 32) {
        starts[0] = 0;
        starts[1] = 56;
        laterStarts[0] = 72;
        laterStarts[1] = 96;
        curLastLimit = 256;
        commands[0] = 2;
        commands[1] = 3;
        commands[2] = 13;
        commands[3] = 20;
        for (index = 0; index < 4; index++) {
            if (currentAttack->attackId < starts[index + 1]) {
                currentAttack->effectKind = commands[index];
                currentAttack->actionNameId = currentAttack->attackId - starts[index];
                break;
            }
        }
    }
}

/* WHAT IT DOES: Prepares the Manipulate command.
 * HOW: Gives the attack the status of a manipulated actor and the text to show at the end.
 * Entry: none.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005C93D7 ff7 SetupManipulateCommand */
void SetupManipulateCommand(void)
{
    currentAttack->statusInflicted = 0x400000;
    currentAttack->closingText = 89;
}

/* WHAT IT DOES: Shows the message a battle script has asked for.
 * HOW: The number of the message stands in the place of the attack.
 * Entry: none; reads the current attack.
 * Exit: nothing; a message is queued. */
/* @implements 0x005C93FB ff7 ShowScriptMessage */
void ShowScriptMessage(void)
{
    ShowBattleText(currentAttack->requestedAction);
}

/* WHAT IT DOES: Works out the targets of the current attack as a step of a command.
 * HOW: Calls the routine that does it.
 * Entry: none.
 * Exit: nothing; the target mask is changed. */
/* @implements 0x005C9411 ff7 ResolveTargetsStep */
void ResolveTargetsStep(void)
{
    ResolveAttackTargets();
}

/* WHAT IT DOES: Aims the action at the actor that does it.
 * HOW: Clears the target rules and puts only the bit of the attacker in the mask.
 * Entry: none; reads the current attack.
 * Exit: nothing; the targets are set. */
/* @implements 0x005C941B ff7 TargetOnlySelf */
void TargetOnlySelf(void)
{
    currentAttack->targetFlags = 0;
    currentAttack->targetMask = 1 << currentAttack->attacker;
}

/* WHAT IT DOES: Fills the current attack with the data of a spell, summon, enemy skill, limit
 *      break or attack of the scene.
 * HOW: The record comes from the scene, from the common table, or for a limit break of the
 *      party from the member's battle values, where the place among the learnable limits also
 *      gives the script. For the party the magic menu gives the MP cost and the joined materia,
 *      and one use of Quadra Magic, of a summon or of All is taken off. A summon without uses
 *      left fails. For an enemy the scene gives the script and the camera of the attack. Attack
 *      54 is the end of a death sentence: it has script 52 and lifts the sentence. A mimicked
 *      action and one of priority 3 cost no MP. Darkness halves the chance to hit of a physical
 *      attack. The final duel has a second camera for limit breaks.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is filled in. */
/* @implements 0x005C9443 ff7 LoadAttackRecord */
void LoadAttackRecord(void)
{
    int finalDuel;
    int thisSlotIndex;
    void *enemyData;
    MagicMenuEntry *magicEntry;
    int limitNumber;
    int limitPlace;
    int curLimitBreak;
    int thisCharacterId;
    u8 *memberLimits;
    int moveIndexValue;
    int theSceneAttack;
    AttackDataRecord *record;
    int limitIndex;
    int isSentenceEnd;
    int limitSlot;
    int cameraHeld;

    cameraHeld = 0xffff;
    isSentenceEnd = 0;
    record = 0;
    currentAttack->mpCost = -1;
    if (currentAttack->effectKind == 32) {
        theSceneAttack = FindSceneAttackIndex(currentAttack->attackId);
        record = (AttackDataRecord *)(theSceneAttack * 28 + (int)sceneAttacks);
        currentAttack->actionNameId = theSceneAttack;
    } else if (currentAttack->attackId < 128) {
        record = (AttackDataRecord *)(currentAttack->attackId * 28 + (int)attackRecords);
        if (currentAttack->attackId >= 96) {
            moveIndexValue = currentAttack->attackId - 96;
            if (extraMoveScripts[moveIndexValue] != 255) {
                currentAttack->attackerScript = extraMoveScripts[moveIndexValue];
            }
            currentAttack->magicMenuSlot = -1;
        }
    } else if (currentAttack->attacker < 3) {
        thisCharacterId = shownActors[currentAttack->attacker].character;
        memberLimits = (u8 *)(currentAttack->attacker * 0x440 + (int)&memberStats[0].limitBreaks);
        for (limitSlot = 0; limitSlot < 3; limitSlot++) {
            curLimitBreak = memberLimits[limitSlot];
            if (curLimitBreak + 128 == currentAttack->attackId) {
                limitPlace = 0;
                for (limitIndex = 0; limitIndex < 12; limitIndex++) {
                    limitNumber = GetCharacterLimitAttack(thisCharacterId, limitIndex);
                    if (limitNumber != 127) {
                        if (limitNumber == curLimitBreak) {
                            break;
                        }
                        limitPlace++;
                    }
                }
                currentAttack->attackerScript = limitPlace + 60;
                record = (AttackDataRecord *)((int)memberLimits + limitSlot * 28 + 8);
                break;
            }
        }
    }
    if (currentAttack->command == 2 && currentAttack->attackId == 54) {
        isSentenceEnd = 1;
    }
    if (currentAttack->magicMenuSlot != -1 && !(currentAttack->actionFlags & 0x400000)) {
        magicEntry = (MagicMenuEntry *)((int)memberMagicLists + currentAttack->attacker * 0x440 + currentAttack->magicMenuSlot * 8);
        currentAttack->mpCost = magicEntry->mpCost;
        if (magicEntry->repeatUsesLeft && magicEntry->repeatLevel) {
            magicEntry->repeatUsesLeft--;
            SetAttackSupportEffect(magicEntry->repeatLevel);
            QueueBattleEvent(2, currentAttack->attacker, 21, 6);
        } else if (currentAttack->effectKind == 3) {
            if (magicEntry->usesLeft) {
                if (magicEntry->usesLeft != 255) {
                    magicEntry->usesLeft--;
                    QueueBattleEvent(2, currentAttack->attacker, 21, 4);
                }
            } else {
                currentAttack->failText = 121;
            }
        } else if (currentAttack->actionFlags & 0x200) {
            if (magicEntry->usesLeft) {
                if (magicEntry->usesLeft != 255) {
                    magicEntry->usesLeft--;
                    QueueBattleEvent(2, currentAttack->attacker, 21, 2);
                }
            } else if (record->targetFlags & 8) {
                currentAttack->actionFlags |= 0x100000;
            }
        }
        if (currentAction >= 5 && !(currentAttack->actionFlags & 0x400000)) {
            currentAttack->pairedBonuses = magicEntry->pairedBonuses;
        }
    }
    if (!isSentenceEnd) {
        if (currentAttack->attacker >= 4) {
            enemyData = (void *)(currentAttack->attackerEnemyIndex * 184 + (int)sceneEnemies);
            for (thisSlotIndex = 0; thisSlotIndex < 16; thisSlotIndex++) {
                if (currentAttack->attackId == *(u16 *)((char *)enemyData + thisSlotIndex * 2 + 72)) {
                    currentAttack->attackerScript = *(u8 *)((char *)enemyData + thisSlotIndex + 56);
                    cameraHeld = *(u16 *)((char *)enemyData + thisSlotIndex * 2 + 104);
                    break;
                }
            }
        }
    } else {
        currentAttack->attackerScript = 52;
    }
    if (currentAttack->mpCost < 0) {
        currentAttack->mpCost = record->mpCost;
    }
    if (currentAction == 3 || currentAttack->actionFlags & 0x400000) {
        currentAttack->mpCost = 0;
    }
    currentAttack->hitRate = record->hitRate;
    currentAttack->damageFormula = record->damageFormula;
    currentAttack->elements = record->elements == 0xffff ? 0 : record->elements;
    currentAttack->power = record->power;
    currentAttack->hurtAnimationIndex = record->hurtAnimationIndex;
    SetTargetFlagsOnce(record->targetFlags);
    if (currentAttack->effectKind == 20) {
        finalDuel = specialBattleFlags & 8 ? 1 : 0;
        cameraHeld = *(u16 *)((char *)record + finalDuel * 2 + 8);
    }
    if (cameraHeld == 0xffff) {
        currentAttack->cameraSingleTarget = record->cameraSingleTarget;
        currentAttack->cameraManyTargets = record->cameraManyTargets;
    } else {
        currentAttack->cameraSingleTarget = cameraHeld;
        currentAttack->cameraManyTargets = cameraHeld;
    }
    if (record->impactEffect != 255) {
        currentAttack->impactEffect = record->impactEffect;
    }
    currentAttack->effectNumber = record->effectNumber;
    currentAttack->attackFlags = record->attackFlags;
    currentAttack->hitSound = record->sound;
    currentAttack->criticalSound = record->sound;
    currentAttack->missSound = record->sound;
    if (!(currentAttack->attackFlags & 4) && battleActors[currentAttack->attacker].statuses & 0x4000000) {
        currentAttack->hitRate >>= 1;
    }
    SetAttackStatuses(record->statusKindAndChance, record->statusMask);
    if (isSentenceEnd) {
        battleActors[currentAttack->attacker].statuses &= ~0x200000;
    }
    SetSpecialRule(record->specialRule, record->specialValue);
}

/* WHAT IT DOES: Fills the current attack with the data of the item that is used.
 * HOW: An item always hits. The elements stay as they are when the record names none. The
 *      camera for one target is used for several as well.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is filled in. */
/* @implements 0x005C9ADC ff7 LoadItemRecord */
void LoadItemRecord(void)
{
    ItemDataRecord *item;

    item = (ItemDataRecord *)(currentAttack->attackId * 28 + (int)itemDataRecords);
    currentAttack->hitRate = 255;
    currentAttack->damageFormula = item->damageFormula;
    currentAttack->power = item->power;
    if (item->elements != 0xffff) {
        currentAttack->elements = item->elements;
    }
    currentAttack->cameraSingleTarget = item->camera;
    currentAttack->cameraManyTargets = item->camera;
    currentAttack->effectNumber = item->effectNumber;
    currentAttack->attackFlags = item->attackFlags;
    SetTargetFlagsOnce(item->targetFlags);
    SetAttackStatuses(item->statusKindAndChance, item->statusMask);
    SetSpecialRule(item->specialRule, item->specialValue);
}

/* WHAT IT DOES: Fills the current attack with the data of the weapon the member holds.
 * HOW: The power is always 16. The three sounds are copied in a loop. Darkness halves the
 *      chance to hit. A frog has sounds of its own and no hit mark. With exactly 7777 HP the
 *      attack has no elements and no statuses.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is filled in. */
/* @implements 0x005C9BD4 ff7 LoadWeaponRecord */
void LoadWeaponRecord(void)
{
    int soundIndex;
    BattleWeapon *weapon;

    currentAttack->power = 16;
    if (currentAttack->attacker < 3) {
        weapon = &partyWeapons[currentAttack->attacker];
        currentAttack->effectNumber = weapon->effectNumber;
        currentAttack->damageFormula = weapon->damageFormula;
        currentAttack->hitRate = weapon->accuracy;
        currentAttack->impactEffect = weapon->impactEffect;
        currentAttack->elements = *(u16 *)&weapon->elements;
        SetAttackStatuses(5, weapon->attackStatuses);
        if (currentAttack->cameraSingleTarget == 0xffff) {
            currentAttack->cameraSingleTarget = weapon->camera;
        }
        if (currentAttack->cameraManyTargets == 0xffff) {
            currentAttack->cameraManyTargets = weapon->camera;
        }
        currentAttack->attackFlags = *(u16 *)&weapon->attackFlags;
        SetTargetFlagsOnce(weapon->targetFlags);
        for (soundIndex = 0; soundIndex < 3; soundIndex++) {
            *(int *)((char *)currentAttack + soundIndex * 4 + 84) = *(s16 *)((char *)weapon + soundIndex * 2 + 8);
        }
        currentAttack->elements |= memberStats[currentAttack->attacker].attackElements;
    }
    if (battleActors[currentAttack->attacker].statuses & 0x4000000) {
        currentAttack->hitRate >>= 1;
    }
    if (battleActors[currentAttack->attacker].statuses & 0x800) {
        currentAttack->hitSound = 363;
        currentAttack->criticalSound = 364;
        currentAttack->missSound = 5;
        currentAttack->impactEffect = 0;
    }
    if (actorTimers[currentAttack->attacker].shownHp == 0x1e61) {
        currentAttack->elements = 0;
        currentAttack->statusInflicted = 0;
        currentAttack->statusCured = 0;
        currentAttack->statusToggled = 0;
    }
}

/* WHAT IT DOES: Queues the animation of an actor that acts on nobody but itself.
 * HOW: Makes an animation record and one target result with the attacker as its own target.
 *      Nothing is queued for a script below 0.
 * Entry: none; reads the current attack.
 * Exit: nothing; the animation is queued. */
/* @implements 0x005C9DFD ff7 QueueAttackerAnimation */
void QueueAttackerAnimation(void)
{
    TargetResult *targetResult;
    int notUsed;
    AnimRecord *record;

    if (currentAttack->attackerScript < 0) {
    } else {
        record = NewAnimRecord();
        record->actor = currentAttack->attacker;
        record->kind = currentAttack->eventKind;
        record->animation = currentAttack->attackerScript;
        record->command = currentAttack->effectKind;
        record->action = currentAttack->effectNumber;
        record->camera = currentAttack->cameraSingleTarget;
        record->clearedPart = 0;
        targetResult = NewTargetResult();
        targetResult->target = currentAttack->attacker;
        targetResult->attacker = currentAttack->attacker;
        targetResult->reaction = 0;
        targetResult->flags = 0;
        EndTargetResults();
    }
}

/* WHAT IT DOES: Makes the action run four times, for 4x-Cut.
 * HOW: Sets the number of runs.
 * Entry: none.
 * Exit: nothing; the number of runs is set. */
/* @implements 0x005C9EB6 ff7 SetupQuadCut */
void SetupQuadCut(void)
{
    currentAttack->runsLeft = 4;
}

/* WHAT IT DOES: Runs the battle script of every target for one event.
 * HOW: The number of the event stands in the place of the attack.
 * Entry: none; reads the current attack.
 * Exit: nothing; the scripts have run. */
/* @implements 0x005C9ECA ff7 RunScriptsOfTargets */
void RunScriptsOfTargets(void)
{
    int actor;

    for (actor = 0; actor < 10; actor++) {
        if (currentAttack->targetMask & 1 << actor) {
            RunActorAiScript(actor, currentAttack->requestedAction, 0);
        }
    }
}

/* WHAT IT DOES: Makes the action run twice, for 2x-Cut.
 * HOW: Sets the number of runs.
 * Entry: none.
 * Exit: nothing; the number of runs is set. */
/* @implements 0x005C9F1C ff7 SetupDoubleCut */
void SetupDoubleCut(void)
{
    currentAttack->runsLeft = 2;
}

/* WHAT IT DOES: Prepares the damage that poison does from time to time.
 * HOW: The element is poison and the power 1. An actor that no longer counts shows nothing.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is set up. */
/* @implements 0x005C9F30 ff7 SetupPoisonTick */
void SetupPoisonTick(void)
{
    currentAttack->elements = 16;
    currentAttack->power = 1;
    currentAttack->targetFlags = 0;
    if (!(activeActors & 1 << currentAttack->attacker)) {
        currentAttack->attackerScript = -1;
    }
}

/* WHAT IT DOES: Lets one of the targets, picked at random, play script 47 on itself.
 * HOW: Only for actors that are not in the party; the target takes the place of the attacker.
 *      What the script shows is not known.
 * Entry: none; reads the current attack.
 * Exit: nothing; attacker, target and script are changed. */
/* @implements 0x005C9F84 ff7 SetupRandomTargetAct */
void SetupRandomTargetAct(void)
{
    if (currentAttack->attacker < 3) {
        currentAttack->attackerScript = -1;
    } else {
        currentAttack->command = 1;
        currentAttack->targetFlags = 0;
        currentAttack->targetMask = PickRandomMaskBit(currentAttack->targetMask);
        currentAttack->attacker = GetHighestBit(currentAttack->targetMask);
        currentAttack->attackerScript = 47;
    }
}

/* WHAT IT DOES: Shows what is known of each actor in the target mask: name and level, HP and
 *      MP, and its weak elements.
 * HOW: Takes actors with a maximum HP of 30000 or more out of the mask, and shows one message
 *      if none is left. Actors of a kind already listed get no list of elements. The time each
 *      message stays up is shorter the more messages there are, and never below 4. The call
 *      that carries the number 727 passes it whole, though its parameter is a byte.
 * Entry: none; reads the current attack.
 * Exit: nothing; messages are queued. */
/* @implements 0x005CA003 ff7 ShowSenseResults */
void ShowSenseResults(void)
{
    int shownActor;
    int thisHpText;
    int kind;
    int theTargets;
    int weakCountValue;
    int indexNow;
    int actor;
    int theActorCount;
    int messageCount;
    int messageTime;
    s16 values[2];
    s16 moreValues[2];
    int weakMasks[10];
    int firstDelay;
    int thisKnownKinds[3];

    firstDelay = 32;
    weakCountValue = 0;
    theActorCount = 0;
    theTargets = currentAttack->targetMask;
    for (actor = 0; actor < 3; actor++) {
        thisKnownKinds[actor] = -1;
    }
    for (actor = 0; actor < 10; actor++) {
        if (theTargets & 1 << actor && (u32)battleActors[actor].maxHp >= 0x7530) {
            theTargets &= ~(1 << actor);
        }
    }
    if (!theTargets) {
        ShowBattleTextWithValues(currentAttack->attacker, 118, firstDelay, (u16 *)values);
    } else {
        for (actor = 0; actor < 10; actor++) {
            weakMasks[actor] = 0;
            if (theTargets & 1 << actor) {
                kind = battleActors[actor].enemyId;
                for (indexNow = 0; indexNow < 3; indexNow++) {
                    if (kind == thisKnownKinds[indexNow]) {
                        break;
                    }
                }
                if (indexNow == 3) {
                    for (indexNow = 0; indexNow < 3; indexNow++) {
                        if (thisKnownKinds[indexNow] == -1) {
                            thisKnownKinds[indexNow] = kind;
                            break;
                        }
                    }
                    for (indexNow = 0; indexNow < 16; indexNow++) {
                        if (GetElementReaction(actor, 1 << indexNow, 0) < 3) {
                            weakMasks[actor] |= 1 << indexNow;
                            weakCountValue++;
                        }
                    }
                }
                theActorCount++;
            }
        }
        messageTime = theActorCount > 1 ? 90 : 60;
        messageCount = theActorCount * 2 + weakCountValue;
        if (messageCount) {
            messageTime /= messageCount;
        }
        if (messageTime < 4) {
            messageTime = 4;
        }
        for (actor = 0; actor < 10; actor++) {
            if (theTargets & 1 << actor) {
                shownActor = actor;
                QueueBattleEvent(2, actor, 22, 0);
                values[0] = shownActor;
                values[1] = 0xffff;
                if (actorTimers[shownActor].sameKindNumber != 255) {
                    values[1] = actorTimers[shownActor].sameKindNumber;
                }
                moreValues[0] = battleActors[shownActor].level;
                ShowBattleTextWithValues(currentAttack->attacker, 116, firstDelay, (u16 *)values);
                ((void (*)(int, int))SetLastAnimRecordAction)(messageTime, 727);
                values[0] = battleActors[shownActor].hp;
                values[1] = battleActors[shownActor].maxHp;
                moreValues[0] = battleActors[shownActor].mp;
                moreValues[1] = battleActors[shownActor].maxMp;
                thisHpText = battleActors[shownActor].maxMp ? 117 : 114;
                ShowBattleTextWithValues(currentAttack->attacker, thisHpText, 1, (u16 *)values);
                SetLastAnimRecordAction(messageTime, 0);
                for (indexNow = 0; indexNow < 16; indexNow++) {
                    if (weakMasks[actor] & 1 << indexNow) {
                        values[0] = indexNow + 93;
                        ShowBattleTextWithValues(currentAttack->attacker, 109, 1, (u16 *)values);
                        SetLastAnimRecordAction(messageTime, 0);
                    }
                }
                firstDelay = 1;
            }
        }
    }
}

/* WHAT IT DOES: Carries out Mimic: it queues the last one or two commands of the party again.
 * HOW: A command that was itself Mimic is left out. A limit break must be one of the
 *      character's own, or a message says that it cannot be done. Each command goes to the
 *      queue with a mark that it is mimicked, and the joined materia of the original is kept
 *      with the actor. When nothing can be repeated a message is shown.
 * Entry: none; reads the current attack and the two commands used last.
 * Exit: nothing; commands or a message are queued. */
/* @implements 0x005CA3D5 ff7 QueueMimickedCommands */
void QueueMimickedCommands(void)
{
    int curCharacter;
    int commandTargets;
    int textNumber;
    int mimicHeld;
    int queuedCount;
    s16 values[2];
    int thisPriority;
    int limitPlace;
    int theIndex;
    int attackNumber;
    int failScript;
    int ownCommand;

    mimicHeld = currentAttack->attacker;
    values[0] = mimicHeld;
    queuedCount = 0;
    textNumber = -1;
    failScript = 3;
    curCharacter = shownActors[mimicHeld].character;
    for (theIndex = 0; theIndex < 2; theIndex++) {
        *(s16 *)((char *)partyActors + mimicHeld * 52 + theIndex * 2 + 24) = 0xffff;
        if (lastCommands[theIndex].actor != -1) {
            ownCommand = lastCommands[theIndex].command & 0x3f;
            attackNumber = lastCommands[theIndex].argument;
            commandTargets = lastCommands[theIndex].targets;
            switch (ownCommand) {
            case 12:
                break;
            case 20:
                for (limitPlace = 0; limitPlace < 12; limitPlace++) {
                    if (GetCharacterLimitAttack(curCharacter, limitPlace) == attackNumber) {
                        break;
                    }
                }
                if (limitPlace == 12) {
                    currentAttack->actionNameId = attackNumber;
                    values[1] = attackNumber + 128;
                    textNumber = 87;
                    failScript = 53;
                    break;
                }
            default:
                thisPriority = currentActionPriority;
                if (thisPriority != 1) {
                    thisPriority = 4;
                }
                mimicActionsLeft++;
                QueueBattleCommand(mimicHeld, thisPriority, ownCommand | 0x40, attackNumber, commandTargets);
                *(s16 *)((char *)partyActors + mimicHeld * 52 + theIndex * 2 + 24) = lastCommandSupport[theIndex];
                queuedCount++;
            }
        }
    }
    if (!queuedCount) {
        if (textNumber == -1) {
            textNumber = 88;
        }
        QueueAttackerScript(failScript);
        ShowBattleTextWithValues(mimicHeld, textNumber, 1, (u16 *)values);
        if (failScript == 3) {
            QueueAttackerScript(59);
            QueueAttackerScript(4);
        }
    }
}

/* WHAT IT DOES: Prepares the Flash command, which kills with one stroke.
 * HOW: Adds death to the statuses, takes the way of hitting that works with a level and halves
 *      the chance to hit.
 * Entry: none.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005CA5C1 ff7 SetupFlash */
void SetupFlash(void)
{
    currentAttack->statusInflicted |= 1;
    currentAttack->statusChance = 255;
    currentAttack->damageFormula = 176;
    currentAttack->hitRate >>= 1;
}

/* WHAT IT DOES: Prepares the Deathblow command.
 * HOW: The chance to hit is a third, and clearing one flag makes every hit critical.
 * Entry: none.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005CA610 ff7 SetupDeathblow */
void SetupDeathblow(void)
{
    currentAttack->hitRate /= 3;
    currentAttack->attackFlags &= ~0x2000;
}

/* WHAT IT DOES: Prepares the Morph command.
 * HOW: Lowers the power of the attack to 2.
 * Entry: none.
 * Exit: nothing; the power is set. */
/* @implements 0x005CA642 ff7 SetupMorph */
void SetupMorph(void)
{
    currentAttack->power = 2;
}

/* WHAT IT DOES: Gives the Steal command the target rules of the member's weapon.
 * HOW: Rules that are there already stay.
 * Entry: none; reads the current attack.
 * Exit: nothing; the target rules are set. */
/* @implements 0x005CA653 ff7 SetupStealTargets */
void SetupStealTargets(void)
{
    SetTargetFlagsOnce(partyWeapons[currentAttack->attacker].targetFlags);
}

/* WHAT IT DOES: Sets the target rules of the current attack if it has none yet.
 * HOW: The value 255 stands for none.
 * Entry: the target rules.
 * Exit: nothing; the target rules may be set. */
/* @implements 0x005CA673 ff7 SetTargetFlagsOnce */
void SetTargetFlagsOnce(int targetRules)
{
    if (currentAttack->targetFlags == 255) {
        currentAttack->targetFlags = targetRules;
    }
}

/* WHAT IT DOES: Gives the current attack a special rule and runs the first part of it.
 * HOW: The rule 255 stands for none.
 * Entry: the number of the rule and its value.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005CA692 ff7 SetSpecialRule */
void SetSpecialRule(int rule, int ruleValue)
{
    currentAttack->specialRoutine = -1;
    if (rule != 255) {
        currentAttack->specialRoutine = rule;
        currentAttack->specialParameter = ruleValue;
        RunSpecialRule(2);
    }
}

/* WHAT IT DOES: Sets which statuses the current attack gives, cures or turns over.
 * HOW: The two high bits of the first value choose one of the three, 3 being none, and the
 *      other six bits times four are the chance. When the highest status bit is set, only that
 *      one is given and the low bits say how it acts.
 * Entry: the kind with the chance, and the mask of the statuses.
 * Exit: nothing; the statuses of the current attack are set. */
/* @implements 0x005CA6D6 ff7 SetAttackStatuses */
void SetAttackStatuses(u32 kindAndChance, int statusMask)
{
    int percent;
    int change;

    change = kindAndChance >> 6;
    currentAttack->statusInflicted = 0;
    currentAttack->statusCured = 0;
    currentAttack->statusToggled = 0;
    if (change < 3) {
        percent = (kindAndChance & 0x3f) * 4;
        if (statusMask & ~0x7fffffff) {
            currentAttack->statusInflicted = -0x80000000;
            specialStatusMode = statusMask & 3;
        } else {
            currentAttack->statusChance = percent;
            *(int *)((char *)currentAttack + change * 4 + 128) = statusMask;
        }
    }
}

/* WHAT IT DOES: Fills the current attack with the data of the chosen command and attack.
 * HOW: Calls the routine that reads the attack record.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is filled in. */
/* @implements 0x005CA777 ff7 LoadAttackData */
void LoadAttackData(void)
{
    LoadAttackRecord();
}

/* WHAT IT DOES: Makes the current attack repeat on random targets, as Quadra Magic does.
 * HOW: The number of hits is the level of the materia and three more, at most 8.
 * Entry: the level.
 * Exit: nothing; the level and the number of hits are set. */
/* @implements 0x005CA781 ff7 SetAttackSupportEffect */
void SetAttackSupportEffect(int level)
{
    currentAttack->repeatLevel = level;
    currentAttack->repeatHitsLeft = currentAttack->repeatLevel + 3;
    if (currentAttack->repeatHitsLeft > 8) {
        currentAttack->repeatHitsLeft = 8;
    }
}
