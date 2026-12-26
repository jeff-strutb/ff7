/* The steps the commands are made of: each fills a part of the work record, and the actions' tables name them. */
#include "ff7.h"
#include "battle_rules.h"

#define IS_REPEAT 0x400000
#define HARD_TO_AIM 0x4000000
#define FROG 0x800
#define ALL_SEVENS 7777
#define MOST_GIL 600000
#define LIMIT_ATTACKS 128
#define SPELL_FROG_SONG 54
#define ELEMENTS 16

extern const u8 skillAnimations[];
extern s32 GetElementReaction(s32 unit, s32 elements, s32 what);
extern void ShowBattleText(s32 text);
extern s32 IsFrontOrBackAttack(void);
extern u16 PickRandomMaskBit(u16 units);

/*
 * @routine battle 800A73C0 SetupMagicCommand
 * WHAT IT DOES: Step: the parameter is the number of a spell.
 * HOW: Copies it.
 * Entry: nothing. Exit: nothing.
 */
void SetupMagicCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction;
}

/*
 * @routine battle 800A73D8 SetupSummonCommand
 * WHAT IT DOES: Step: the parameter is the number of a summon.
 * HOW: The summons begin at spell 56.
 * Entry: nothing. Exit: nothing.
 */
void SetupSummonCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction + 56;
}

/*
 * @routine battle 800A73F8 SetupItemCommand
 * WHAT IT DOES: Step: the parameter is an item to use.
 * HOW: The item is no longer set aside. The animation depends on whether a party member is a target.
 * Entry: nothing. Exit: nothing.
 */
void SetupItemCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction;
    currentAttack->effect = currentAttack->requestedAction;
    RemoveReservedItem(currentAttack->attacker, currentAttack->attackId);
    if (currentAttack->targetMask & 0xF) {
        currentAttack->attackerScript = 32;
    } else {
        currentAttack->attackerScript = 33;
    }
}

/*
 * @routine battle 800A7458 SetupThrowCommand
 * WHAT IT DOES: Step: the parameter is a weapon to throw.
 * HOW: Without one a random weapon is taken from the bag; when there is none the action fails. The power is
 *      the weapon's and the thrower's strength together.
 * Entry: nothing. Exit: nothing.
 */
void SetupThrowCommand(void)
{
    s32 weapon;

    if (currentAttack->requestedAction == NOTHING) {
        currentAttack->requestedAction = PickRandomSpareWeapon();
    }
    if (currentAttack->requestedAction != NOTHING) {
        currentAttack->attackId = currentAttack->requestedAction;
        currentAttack->actionNameId = currentAttack->requestedAction;
        currentAttack->effect = currentAttack->requestedAction - 128;
        RemoveReservedItem(currentAttack->attacker, currentAttack->attackId);
        weapon = currentAttack->effect;
        currentAttack->power = 16;
        currentAttack->thrownWeaponPower = weaponTable[weapon].power + memberBattleRecords[currentAttack->attacker].strength;
        currentAttack->impactEffect = weaponTable[weapon].throwImpact;
    } else {
        currentAttack->attackerScript = -1;
    }
}

/*
 * @routine battle 800A7560 SetupCoinCommand
 * WHAT IT DOES: Step: the parameter is an amount of gil to throw, in tens.
 * HOW: Without an amount it is the largest HP among the enemies, at most 10000, for each of them. It is never
 *      more than the party has, or than 600000. A repeat costs nothing.
 * Entry: nothing. Exit: nothing; the gil is paid.
 */
void SetupCoinCommand(void)
{
    s32 here;
    s32 i;
    s32 count;
    s32 most;
    s32 amount;

    amount = currentAttack->requestedAction * 10;
    if (currentAttack->requestedAction == NOTHING) {
        most = 0;
        count = 0;
        here = battleSetup.targetableActors & 0x3F0;
        for (i = FIRST_ENEMY; i < UNITS; i++) {
            if (here & 1 << i) {
                if (most < battleScriptVars.battleActors[i].hp) {
                    most = battleScriptVars.battleActors[i].hp;
                }
                count++;
            }
        }
        if (most > 10000) {
            most = 10000;
        }
        amount = most * count * 10;
    }
    if (amount > MOST_GIL) {
        amount = MOST_GIL;
    }
    if (!(currentAttack->actionFlags & IS_REPEAT)) {
        if (amount > savedGame.partyGil) {
            amount = savedGame.partyGil;
        }
        savedGame.partyGil -= amount;
    }
    currentAttack->requestedAction = amount / 10;
    currentAttack->power = currentAttack->requestedAction;
    currentAttack->actionNameId = currentAttack->requestedAction;
}

/*
 * @routine battle 800A76AC SetupEnemySkillCommand
 * WHAT IT DOES: Step: the parameter is the number of an enemy skill.
 * HOW: The enemy skills begin at spell 72.
 * Entry: nothing. Exit: nothing.
 */
void SetupEnemySkillCommand(void)
{
    currentAttack->attackId = currentAttack->requestedAction + 72;
}

/*
 * @routine battle 800A76CC SetupRowChangeCommand
 * WHAT IT DOES: Step: the unit changes its row.
 * HOW: Turns the bit of its row over, if it may; the animation goes forward or back.
 * Entry: nothing. Exit: nothing.
 */
void SetupRowChangeCommand(void)
{
    currentAttack->attackerScript = -1;
    if (IsFrontOrBackAttack()) {
        currentAttack->attackerScript = battleScriptVars.battleActors[currentAttack->attacker].flags & 0x40 ? 3 : 4;
        battleScriptVars.battleActors[currentAttack->attacker].flags ^= 0x40;
    }
}

/*
 * @routine battle 800A7784 SetupDefendCommand
 * WHAT IT DOES: Step: nothing.
 * HOW: An empty routine that fills a place in the table.
 * Entry: nothing. Exit: nothing.
 */
void SetupDefendCommand(void)
{
}

/*
 * @routine battle 800A778C SetupLimitCommand
 * WHAT IT DOES: Step: the parameter is the number of a limit.
 * HOW: The limits begin at 128. The bar is emptied and the use is counted. Only for a party member.
 * Entry: nothing. Exit: nothing.
 */
void SetupLimitCommand(void)
{
    s32 unit;

    unit = currentAttack->attacker;
    if (unit >= FIRST_ENEMY) {
        BattleErrorSet(37);
    } else {
        currentAttack->attackId = currentAttack->requestedAction;
        if (currentAttack->attackId < 96) {
            currentAttack->attackId += LIMIT_ATTACKS;
            battleWork.partyActors[unit].limitGauge = 0;
            battleWork.partyActors[unit].limitUses++;
            if (!(battleScriptVars.specialBattleFlags & 8)) {
                QueueBattleEvent(TO_RULES, unit, 17, 0);
            }
        }
    }
}

/*
 * @routine battle 800A784C SetupSceneAttackCommand
 * WHAT IT DOES: Step: the parameter is the place of an enemy's attack in the scene's list.
 * HOW: Looks up its number. For command 32 a number below 256 is a spell, and the action is then carried out
 *      as the command the spell belongs to.
 * Entry: nothing. Exit: nothing.
 */
void SetupSceneAttackCommand(void)
{
    currentAttack->attackId = battleWork.sceneAttackIds[currentAttack->requestedAction];
    if (currentAttack->command == 32) {
        u16 first[5] = { 0, 56, 72, 96, 256 };
        u8 commands[4] = { 2, 3, 13, 20 };
        u32 i;

        for (i = 0; i < 4; i++) {
            if (currentAttack->attackId < first[i + 1]) {
                currentAttack->effectKind = commands[i];
                currentAttack->actionNameId = currentAttack->attackId - first[i];
                break;
            }
        }
    }
}

/*
 * @routine battle 800A7940 SetupManipulateCommand
 * WHAT IT DOES: Step: the action puts its target under control.
 * HOW: Sets the status it gives and the number of its text.
 * Entry: nothing. Exit: nothing.
 */
void SetupManipulateCommand(void)
{
    currentAttack->statusChange[0] = 0x400000;
    currentAttack->closingText = 89;
}

/*
 * @routine battle 800A795C ShowScriptMessage
 * WHAT IT DOES: Step: shows the parameter as a text.
 * HOW: Passes it on.
 * Entry: nothing. Exit: nothing.
 */
void ShowScriptMessage(void)
{
    ShowBattleText(currentAttack->requestedAction);
}

/*
 * @routine battle 800A79A8 TargetOnlySelf
 * WHAT IT DOES: Step: the unit is its own target.
 * HOW: Leaves no choice of targets.
 * Entry: nothing. Exit: nothing.
 */
void TargetOnlySelf(void)
{
    currentAttack->targetFlags = 0;
    currentAttack->targetMask = 1 << currentAttack->attacker;
}

/*
 * @routine battle 800A79CC LoadAttackRecord
 * WHAT IT DOES: Step: fills the work record from the attack's own record.
 * HOW: The record is one of the scene's, a spell, or one of the member's limits, whose animation follows
 *      from its place among the limits learned. A line of the spell list pays a use. An enemy has its own
 *      animation and camera for each attack. An action that answers another, or a repeat, costs no MP.
 *      Spell 54 cast as magic takes the actor's own frog song status off.
 * Entry: nothing. Exit: nothing; an attack that is not found gives an error.
 */
void LoadAttackRecord(void)
{
    s32 special;
    s32 camera;
    s32 character;
    s32 id;
    s32 learned;
    s32 other;
    s32 index;
    s32 row;
    s32 i;
    s32 j;
    Attack *attack;
    Limits *limits;
    SpellLine *line;
    SceneEnemy *enemy;

    camera = NOTHING;
    special = 0;
    attack = NULL;
    currentAttack->mpCost = -1;
    if (currentAttack->effectKind == 32) {
        index = FindSceneAttackIndex(currentAttack->attackId);
        attack = &battleWork.sceneAttacks[index];
        currentAttack->actionNameId = index;
    } else if (currentAttack->attackId < LIMIT_ATTACKS) {
        attack = &attackRecords[currentAttack->attackId];
        if (currentAttack->attackId >= 96) {
            if (skillAnimations[currentAttack->attackId - 96] != 255) {
                currentAttack->attackerScript = skillAnimations[currentAttack->attackId - 96];
            }
            currentAttack->magicMenuSlot = -1;
        }
    } else if (currentAttack->attacker < PARTY) {
        character = shown_actors[currentAttack->attacker].character;
        limits = &memberBattleRecords[currentAttack->attacker].limits;
        for (i = 0; i < 3; i++) {
            id = limits->ids[i];
            if (id + LIMIT_ATTACKS == currentAttack->attackId) {
                learned = 0;
                for (j = 0; j < 12; j++) {
                    other = GetCharacterLimitAttack(character, j);
                    if (other != 127) {
                        if (other == id) {
                            break;
                        }
                        learned++;
                    }
                }
                currentAttack->attackerScript = learned + 60;
                attack = &limits->attacks[i];
                break;
            }
        }
    }
    if (!attack) {
        BattleErrorSet(32);
        return;
    }
    if (currentAttack->command == 2 && currentAttack->attackId == SPELL_FROG_SONG) {
        special = 1;
    }
    if (currentAttack->magicMenuSlot != -1 && !(currentAttack->actionFlags & IS_REPEAT)) {
        line = &memberBattleRecords[currentAttack->attacker].spells[currentAttack->magicMenuSlot];
        currentAttack->mpCost = line->mpCost;
        if (line->quadraUses && line->quadraTimes) {
            line->quadraUses--;
            SetAttackSupportEffect(line->quadraTimes);
            QueueBattleEvent(TO_RULES, currentAttack->attacker, 21, 6);
        } else if (currentAttack->effectKind == 3) {
            if (line->uses) {
                if (line->uses != NOBODY) {
                    line->uses--;
                    QueueBattleEvent(TO_RULES, currentAttack->attacker, 21, 4);
                }
            } else {
                currentAttack->failText = 121;
            }
        } else if (currentAttack->actionFlags & 0x200) {
            if (line->uses) {
                if (line->uses != NOBODY) {
                    line->uses--;
                    QueueBattleEvent(TO_RULES, currentAttack->attacker, 21, 2);
                }
            } else if (attack->targetFlags & 8) {
                currentAttack->actionFlags |= 0x100000;
            }
        }
        if (battleWork.currentAction.priority >= 5 && !(currentAttack->actionFlags & IS_REPEAT)) {
            currentAttack->pairedBonuses = line->link;
        }
    }
    if (!special) {
        if (currentAttack->attacker >= FIRST_ENEMY) {
            enemy = &battleWork.sceneEnemies[currentAttack->attackerEnemyIndex];
            for (i = 0; i < 16; i++) {
                if (currentAttack->attackId == enemy->attacks[i]) {
                    currentAttack->attackerScript = enemy->attackAnimations[i];
                    camera = enemy->attackCameras[i];
                    break;
                }
            }
            if (i == 16) {
                BattleErrorSet(32);
                return;
            }
        }
    } else {
        currentAttack->attackerScript = 52;
    }
    if (currentAttack->mpCost < 0) {
        currentAttack->mpCost = attack->mpCost;
    }
    if (battleWork.currentAction.priority == 3 || currentAttack->actionFlags & IS_REPEAT) {
        currentAttack->mpCost = 0;
    }
    currentAttack->hitRate = attack->accuracy;
    currentAttack->damageFormula = attack->formula;
    currentAttack->elements = attack->elements == NOTHING ? 0 : attack->elements;
    currentAttack->power = attack->power;
    currentAttack->hurtAnimation = attack->hurtAnimation;
    SetTargetFlagsOnce(attack->targetFlags);
    if (currentAttack->effectKind == 20) {
        row = battleScriptVars.specialBattleFlags & 8 ? 1 : 0;
        camera = attack->cameras[row];
    }
    if (camera == NOTHING) {
        currentAttack->cameraSingleTarget = attack->cameras[0];
        currentAttack->cameraManyTargets = attack->cameras[1];
    } else {
        currentAttack->cameraSingleTarget = camera;
        currentAttack->cameraManyTargets = camera;
    }
    if (attack->impact != 255) {
        currentAttack->impactEffect = attack->impact;
    }
    currentAttack->effect = attack->effect;
    currentAttack->attackFlags = attack->special;
    currentAttack->sounds[0] = attack->sound;
    currentAttack->sounds[1] = attack->sound;
    currentAttack->sounds[2] = attack->sound;
    if (!(currentAttack->attackFlags & 4) && battleScriptVars.battleActors[currentAttack->attacker].statuses & HARD_TO_AIM) {
        currentAttack->hitRate >>= 1;
    }
    SetAttackStatuses(attack->statusChange, attack->statuses);
    if (special) {
        battleScriptVars.battleActors[currentAttack->attacker].statuses &= ~0x200000;
    }
    SetSpecialRule(attack->extra, attack->extraParam);
}

/*
 * @routine battle 800A80DC LoadItemRecord
 * WHAT IT DOES: Step: fills the work record from the item's record.
 * HOW: An item always hits. Its element is set only when it has one.
 * Entry: nothing. Exit: nothing.
 */
void LoadItemRecord(void)
{
    Item *item;

    item = &itemRecords[currentAttack->attackId];
    currentAttack->hitRate = 255;
    currentAttack->damageFormula = item->formula;
    currentAttack->power = item->power;
    if (item->elements != NOTHING) {
        currentAttack->elements = item->elements;
    }
    currentAttack->cameraSingleTarget = item->camera;
    currentAttack->cameraManyTargets = item->camera;
    currentAttack->effect = item->effect;
    currentAttack->attackFlags = item->special;
    SetTargetFlagsOnce(item->targetFlags);
    SetAttackStatuses(item->statusChange, item->statuses);
    SetSpecialRule(item->extra, item->extraParam);
}

/*
 * @routine battle 800A81B8 LoadWeaponRecord
 * WHAT IT DOES: Step: fills the work record from the weapon in the actor's hand.
 * HOW: The elements of its materia are added. In the dark it hits half as often. A frog has its own sounds
 *      and no impact, and at 7777 HP the blow has no element and changes no status.
 * Entry: nothing. Exit: nothing.
 */
void LoadWeaponRecord(void)
{
    s32 i;
    WeaponInUse *weapon;

    currentAttack->power = 16;
    if (currentAttack->attacker < PARTY) {
        weapon = &battleWork.partyWeapons[currentAttack->attacker];
        currentAttack->effect = weapon->effect;
        currentAttack->damageFormula = weapon->formula;
        currentAttack->hitRate = weapon->accuracy;
        currentAttack->impactEffect = weapon->impact;
        currentAttack->elements = weapon->elements;
        SetAttackStatuses(5, weapon->statuses);
        if (currentAttack->cameraSingleTarget == NOTHING) {
            currentAttack->cameraSingleTarget = weapon->camera;
        }
        if (currentAttack->cameraManyTargets == NOTHING) {
            currentAttack->cameraManyTargets = weapon->camera;
        }
        currentAttack->attackFlags = weapon->special;
        SetTargetFlagsOnce(weapon->targetFlags);
        for (i = 0; i < 3; i++) {
            currentAttack->sounds[i] = weapon->sounds[i];
        }
        currentAttack->elements |= memberBattleRecords[currentAttack->attacker].attackElements;
    }
    if (battleScriptVars.battleActors[currentAttack->attacker].statuses & HARD_TO_AIM) {
        currentAttack->hitRate >>= 1;
    }
    if (battleScriptVars.battleActors[currentAttack->attacker].statuses & FROG) {
        currentAttack->sounds[0] = 363;
        currentAttack->sounds[1] = 364;
        currentAttack->sounds[2] = 5;
        currentAttack->impactEffect = 0;
    }
    if (battleWork.actorTimers[currentAttack->attacker].shownHp == ALL_SEVENS) {
        currentAttack->elements = 0;
        currentAttack->statusChange[0] = 0;
        currentAttack->statusChange[1] = 0;
        currentAttack->statusChange[2] = 0;
    }
}

/*
 * @routine battle 800A8424 QueueAttackerAnimation
 * WHAT IT DOES: Step: the actor plays its animation without a hit on anyone.
 * HOW: Adds a step with one hit on the actor itself, which changes nothing.
 * Entry: nothing. Exit: nothing.
 */
void QueueAttackerAnimation(void)
{
    TargetResult *hit;
    AnimRecord *step;

    if (currentAttack->attackerScript >= 0) {
        step = NewAnimRecord();
        step->actor = currentAttack->attacker;
        step->kind = currentAttack->eventKind;
        step->animation = currentAttack->attackerScript;
        step->command = currentAttack->effectKind;
        step->action = currentAttack->effect;
        step->camera = currentAttack->cameraSingleTarget;
        step->clearedPart = 0;
        hit = NewTargetResult();
        hit->target = currentAttack->attacker;
        hit->attacker = currentAttack->attacker;
        hit->reaction = 0;
        hit->flags = 0;
        EndTargetResults();
    }
}

/*
 * @routine battle 800A8528 SetupQuadCut
 * WHAT IT DOES: Step: the action strikes four times.
 * HOW: Sets the number of blows.
 * Entry: nothing. Exit: nothing.
 */
void SetupQuadCut(void)
{
    currentAttack->runsLeft = 4;
}

/*
 * @routine battle 800A853C RunScriptsOfTargets
 * WHAT IT DOES: Step: runs the targets' own scripts for the event the parameter names.
 * HOW: One after the other, for each bit.
 * Entry: nothing. Exit: nothing.
 */
void RunScriptsOfTargets(void)
{
    s32 i;

    for (i = 0; i < UNITS; i++) {
        if (currentAttack->targetMask & 1 << i) {
            RunActorAiScript(i, currentAttack->requestedAction, 0);
        }
    }
}

/*
 * @routine battle 800A85A0 SetupDoubleCut
 * WHAT IT DOES: Step: the action strikes twice.
 * HOW: Sets the number of blows.
 * Entry: nothing. Exit: nothing.
 */
void SetupDoubleCut(void)
{
    currentAttack->runsLeft = 2;
}

/*
 * @routine battle 800A85B4 SetupPoisonTick
 * WHAT IT DOES: Step: prepares the bite of poison.
 * HOW: It has the poison element and power 1, and no choice of targets. It fails for a unit that cannot act.
 * Entry: nothing. Exit: nothing.
 */
void SetupPoisonTick(void)
{
    currentAttack->elements = 16;
    currentAttack->power = 1;
    currentAttack->targetFlags = 0;
    if (!(battleSetup.activeActors & 1 << currentAttack->attacker)) {
        currentAttack->attackerScript = -1;
    }
}

/*
 * @routine battle 800A85FC SetupRandomTargetAct
 * WHAT IT DOES: Step: another unit makes the attack in place of the actor.
 * HOW: A party member cannot do it. Else one unit is chosen from the targets, becomes the actor and attacks.
 * Entry: nothing. Exit: nothing.
 */
void SetupRandomTargetAct(void)
{
    if (currentAttack->attacker < PARTY) {
        currentAttack->attackerScript = -1;
    } else {
        currentAttack->command = 1;
        currentAttack->targetFlags = 0;
        currentAttack->targetMask = PickRandomMaskBit(currentAttack->targetMask);
        currentAttack->attacker = GetHighestBit(currentAttack->targetMask);
        currentAttack->attackerScript = 47;
    }
}

/*
 * @routine battle 800A866C ShowSenseResults
 * WHAT IT DOES: Step: shows what is known of each target: name and level, HP and MP, its weak elements.
 * HOW: Units with 30000 HP or more are left out; when none remains one text says so. Units of a kind that
 *      is already in the list get no elements. The more texts there are the shorter each one stays, but never
 *      below 4 frames. The time's second value 727 marks the first text of a unit.
 * Entry: nothing. Exit: nothing.
 */
void ShowSenseResults(void)
{
    s32 weak[UNITS];
    s32 kinds[3];
    u16 args[4];
    s32 color;
    s32 found;
    s32 listed;
    s32 targets;
    s32 texts;
    s32 time;
    s32 text;
    s32 kind;
    s32 i;
    s32 j;

    color = 32;
    found = 0;
    listed = 0;
    targets = currentAttack->targetMask;
    for (i = 0; i < 3; i++) {
        kinds[i] = -1;
    }
    for (i = 0; i < UNITS; i++) {
        if (targets & 1 << i && battleScriptVars.battleActors[i].maxHp >= 30000) {
            targets &= ~(1 << i);
        }
    }
    if (!targets) {
        ShowBattleTextWithValues(currentAttack->attacker, 118, color, args);
        return;
    }
    for (i = 0; i < UNITS; i++) {
        weak[i] = 0;
        if (targets & 1 << i) {
            kind = battleScriptVars.battleActors[i].speciesNumber;
            for (j = 0; j < 3; j++) {
                if (kind == kinds[j]) {
                    break;
                }
            }
            if (j == 3) {
                for (j = 0; j < 3; j++) {
                    if (kinds[j] == -1) {
                        kinds[j] = kind;
                        break;
                    }
                }
                for (j = 0; j < ELEMENTS; j++) {
                    if (GetElementReaction(i, 1 << j, 0) < 3) {
                        weak[i] |= 1 << j;
                        found++;
                    }
                }
            }
            listed++;
        }
    }
    time = listed > 1 ? 90 : 60;
    texts = listed * 2 + found;
    if (texts) {
        time /= texts;
    }
    if (time < 4) {
        time = 4;
    }
    for (i = 0; i < UNITS; i++) {
        if (targets & 1 << i) {
            QueueBattleEvent(TO_RULES, i, 22, 0);
            args[0] = i;
            args[1] = NOTHING;
            if (battleWork.actorTimers[i].sameKindNumber != 255) {
                args[1] = battleWork.actorTimers[i].sameKindNumber;
            }
            args[2] = battleScriptVars.battleActors[i].level;
            ShowBattleTextWithValues(currentAttack->attacker, 116, color, args);
            SetLastAnimRecordAction(time, 727);
            args[0] = battleScriptVars.battleActors[i].hp;
            args[1] = battleScriptVars.battleActors[i].maxHp;
            args[2] = battleScriptVars.battleActors[i].mp;
            args[3] = battleScriptVars.battleActors[i].maxMp;
            text = battleScriptVars.battleActors[i].maxMp ? 117 : 114;
            ShowBattleTextWithValues(currentAttack->attacker, text, 1, args);
            SetLastAnimRecordAction(time, 0);
            for (j = 0; j < ELEMENTS; j++) {
                if (weak[i] & 1 << j) {
                    args[0] = j + 93;
                    ShowBattleTextWithValues(currentAttack->attacker, 109, 1, args);
                    SetLastAnimRecordAction(time, 0);
                }
            }
            color = 1;
        }
    }
}

/*
 * @routine battle 800A8A6C QueueMimickedCommands
 * WHAT IT DOES: Step: does again what the party did last.
 * HOW: Each of the last two commands is queued for the actor with the mark of a repeat, and its link is kept
 *      for it. A mime is not repeated, and a limit only when the character has learned it. When nothing is
 *      left a text says why.
 * Entry: nothing. Exit: nothing.
 */
void QueueMimickedCommands(void)
{
    s16 args[2];
    s32 character;
    s32 text;
    s32 what;
    s32 unit;
    s32 queued;
    s32 command;
    s32 param;
    s32 targets;
    s32 priority;
    s32 i;
    s32 j;

    unit = currentAttack->attacker;
    args[0] = unit;
    queued = 0;
    text = -1;
    what = 3;
    character = shown_actors[unit].character;
    for (i = 0; i < 2; i++) {
        battleWork.partyActors[unit].repeatLinks[i] = NOTHING;
        if (battleWork.lastCommands[i].actor != -1) {
            command = battleWork.lastCommands[i].command & 0x3F;
            param = battleWork.lastCommands[i].argument;
            targets = battleWork.lastCommands[i].targets;
            switch (command) {
            case 12:
                break;
            case 20:
                for (j = 0; j < 12; j++) {
                    if (GetCharacterLimitAttack(character, j) == param) {
                        break;
                    }
                }
                if (j == 12) {
                    currentAttack->actionNameId = param;
                    args[1] = param + LIMIT_ATTACKS;
                    text = 87;
                    what = 53;
                    break;
                }
            default:
                priority = battleWork.currentActionPriority;
                if (priority != 1) {
                    priority = 4;
                }
                mimicActionsLeft++;
                QueueBattleCommand(unit, priority, command | 0x40, param, targets);
                battleWork.partyActors[unit].repeatLinks[i] = battleWork.lastCommandSupport[i];
                queued++;
            }
        }
    }
    if (!queued) {
        if (text == -1) {
            text = 88;
        }
        QueueAttackerScript(what);
        ShowBattleTextWithValues(unit, text, 1, args);
        if (what == 3) {
            QueueAttackerScript(59);
            QueueAttackerScript(4);
        }
    }
}
