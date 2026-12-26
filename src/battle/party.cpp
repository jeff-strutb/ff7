#include "game.h"

/* WHAT IT DOES: Gives the AP won in a battle to the materia a party member wears.
 * HOW: Goes through the eight places of the weapon and then the eight of the armour. The growth
 *      of the weapon or armour decides whether the AP count not at all, once, twice or three
 *      times. An empty place, materia 44 for enemy skills and materia that is mastered already
 *      are left out. Materia that reaches a new level is noted for the message after the
 *      battle. On the last level it becomes mastered, and a new one of its kind is born.
 * Entry: the place in the party, the AP.
 * Exit: nothing; the materia, the list of raised materia and the stock are changed. */
/* @implements 0x005CACE0 ff7 AddMateriaAp */
void AddMateriaAp(s16 member, u16 gainedAp)
{
    ArmorRecord *armorRecord;
    int levelBefore;
    int i;
    int theNewLevel;
    u8 materiaId;
    int *materiaWordUsed;
    int unused;
    int theAp[2];

    materiaInfoOnly = 0;
    raisedMateria[member] = 0;
    if (partyMembers[member] == 255) {
    } else {
        workStats = GetMemberBattleRecord(member);
        materiaWordUsed = (int *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].weaponMateria);
        for (i = 0; i < 8; i++) {
            levelBefore = SplitMateriaWord(*materiaWordUsed, theAp, &materiaId);
            if (materiaId != 255 && (materiaId != 44 && theAp[0] != 0xffffff)) {
                switch (workStats->weaponMateriaGrowth) {
                case 0:
                    break;
                default:
                    theAp[0] += gainedAp;
                    break;
                case 2:
                    theAp[0] += gainedAp * 2;
                    break;
                case 3:
                    theAp[0] += gainedAp * 3;
                }
                *materiaWordUsed = (theAp[0] & 0xffffff) * 256 | materiaId;
                theNewLevel = SplitMateriaWord(*materiaWordUsed, theAp, &materiaId);
                if (levelBefore < theNewLevel) {
                    raisedMateria[member] |= 1 << i;
                    if (theNewLevel == materiaLevelCount) {
                        AddNewMateria(materiaId);
                        *materiaWordUsed = materiaId | ~0xff;
                    }
                }
            }
            materiaWordUsed++;
        }
        armorRecord = GetArmorRecord(characterRecords[characterRecordNumbers[partyMembers[member]]].armor);
        materiaWordUsed = (int *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].armorMateria);
        for (i = 0; i < 8; i++) {
            levelBefore = SplitMateriaWord(*materiaWordUsed, theAp, &materiaId);
            if (materiaId != 255 && (materiaId != 44 && theAp[0] != 0xffffff)) {
                switch (armorRecord->materiaGrowth) {
                case 0:
                    break;
                default:
                    theAp[0] += gainedAp;
                    break;
                case 2:
                    theAp[0] += gainedAp * 2;
                    break;
                case 3:
                    theAp[0] += gainedAp * 3;
                }
                *materiaWordUsed = (theAp[0] & 0xffffff) * 256 | materiaId;
                theNewLevel = SplitMateriaWord(*materiaWordUsed, theAp, &materiaId);
                if (levelBefore < theNewLevel) {
                    raisedMateria[member] |= 1 << i + 8;
                    if (theNewLevel == materiaLevelCount) {
                        AddNewMateria(materiaId);
                        *materiaWordUsed = materiaId | ~0xff;
                    }
                }
            }
            materiaWordUsed++;
        }
    }
}

/* WHAT IT DOES: Splits the word of a materia into its number and its AP and gives its level.
 * HOW: The low byte is the number, the upper three bytes are the AP.
 * Entry: the word, where to put the AP, where to put the number.
 * Exit: the level, from 1. */
/* @implements 0x005CB063 ff7 SplitMateriaWord */
int SplitMateriaWord(int materiaWord, int *apOut, u8 *idOut)
{
    *idOut = materiaWord & 0xff;
    *apOut = (u32)(materiaWord & ~0xff) >> 8;
    return GetMateriaLevel(*idOut, *apOut);
}

/* WHAT IT DOES: Adds up the bonuses of the three party members that count for the whole party.
 * HOW: Money, encounters and the chance of a first strike start from 16, chocobos from 0. The
 *      rate that draws enemies is lowered by the rate that keeps them away, but not below 2.
 *      The first three rates end at 32, and the first strike at 85. Its bit 0x80 means that
 *      attacks from behind are kept off. Someone who can breathe under water sets a flag for
 *      the field.
 * Entry: nothing.
 * Exit: nothing; the rates of the party are set. */
/* @implements 0x005CB097 ff7 UpdatePartyWideBonuses */
void UpdatePartyWideBonuses(void)
{
    int theAwaySum;
    int member;
    int lureSum;

    lureSum = 0;
    theAwaySum = 0;
    gilRate = 16;
    encounterRate = 16;
    chocoboRate = 0;
    preemptiveRate = 16;
    partyFieldFlags = partyFieldFlags & ~0x80;
    for (member = 0; member < 3; member++) {
        if (partyMembers[member] == 255) {
            continue;
        }
        workStats = GetMemberBattleRecord(member);
        gilRate += workStats->gilBonus;
        lureSum += workStats->enemyLureRate;
        theAwaySum += workStats->enemyAwayRate;
        chocoboRate += workStats->chocoboBonus;
        preemptiveRate += workStats->preemptiveBonus;
        if (workStats->bonusFlags & 1) {
            partyFieldFlags = partyFieldFlags | 0x80;
        }
    }
    if (lureSum + 16 < theAwaySum) {
        encounterRate = 2;
    } else {
        encounterRate = lureSum + 16 - theAwaySum;
    }
    if (gilRate > 32) {
        gilRate = 32;
    }
    if (encounterRate > 32) {
        encounterRate = 32;
    }
    if (chocoboRate > 32) {
        chocoboRate = 32;
    }
    if (preemptiveRate > 85) {
        preemptiveRate = 85;
    }
    if (backAttackGuard) {
        preemptiveRate |= 0x80;
    }
}

/* WHAT IT DOES: Works out all battle values of a party member from its own values, its
 *      equipment and its materia.
 * HOW: Clears the working lists, applies each of the sixteen materia, and then the four pairs
 *      of slots of the weapon and of the armour. After that it writes the spells, the commands
 *      and the summons, applies the percentages, and adds strength, vitality, magic and spirit
 *      to the four values of the equipment, which stay between 0 and 255. The materia that
 *      makes everything hit all targets comes last. MP costs are raised by a tenth for each
 *      level of the materia for stronger magic, plus 1. A flag changes the most HP and MP
 *      round. Both are at least 10, and the present values are lowered when they are too high.
 * Entry: the place in the party.
 * Exit: nothing; the battle values and the record of the character are changed. */
/* @implements 0x005CB23C ff7 UpdateCharacterStats */
void UpdateCharacterStats(s8 member)
{
    int rightMateria;
    int firstMateria;
    int cost;
    int i;
    u8 secondSlotHeld;
    int *nextMateria;
    u8 leftSlot;
    u8 *slotKind;
    u8 *oneArmorSlots;

    if (partyMembers[member] == 255) {
    } else {
        oneArmorSlots = GetArmorSlots(member);
        workStats = GetMemberBattleRecord(member);
        ResetStatWork(member, workStats);
        materiaInfoOnly = 0;
        nextMateria = (int *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].weaponMateria);
        for (i = 0; i < 8; i++) {
            wornMateriaList[i] = *nextMateria;
            nextMateria++;
        }
        nextMateria = (int *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].armorMateria);
        for (i = 8; i < 16; i++) {
            wornMateriaList[i] = *nextMateria;
            nextMateria++;
        }
        for (i = 0; i < 16; i++) {
            ApplyMateria(wornMateriaList[i]);
        }
        slotKind = oneArmorSlots;
        nextMateria = &wornMateriaList[0];
        for (i = 0; i < 4; i++) {
            firstMateria = *nextMateria;
            nextMateria++;
            rightMateria = *nextMateria;
            nextMateria++;
            ApplySlotPair(*(u8 *)((char *)workStats + i * 2 + 0x424), *(u8 *)((char *)workStats + i * 2 + 0x425), firstMateria, rightMateria, 0, 0, 0);
        }
        nextMateria = (int *)wornArmorMateria;
        for (i = 0; i < 4; i++) {
            firstMateria = *nextMateria;
            nextMateria++;
            rightMateria = *nextMateria;
            nextMateria++;
            leftSlot = *slotKind;
            slotKind++;
            secondSlotHeld = *slotKind;
            slotKind++;
            ApplySlotPair(leftSlot, secondSlotHeld, firstMateria, rightMateria, 0, 0, 1);
        }
        WriteSpellList();
        WriteCommandMenu();
        WriteSummonUses();
        ApplyPercentBonuses();
        workAttack = workStats->strength + workAttack;
        workDefense = workStats->vitality + workDefense;
        workMagicAttack = workStats->magic + workMagicAttack;
        workMagicDefense = workStats->spirit + workMagicDefense;
        if (workAttack > 255) {
            workAttack = 255;
        }
        if (workDefense > 255) {
            workDefense = 255;
        }
        if (workMagicAttack > 255) {
            workMagicAttack = 255;
        }
        if (workMagicDefense > 255) {
            workMagicDefense = 255;
        }
        if (workAttack < 0) {
            workAttack = 0;
        }
        if (workDefense < 0) {
            workDefense = 0;
        }
        if (workMagicAttack < 0) {
            workMagicAttack = 0;
        }
        if (workMagicDefense < 0) {
            workMagicDefense = 0;
        }
        workStats->attack = workAttack;
        workStats->defense = workDefense;
        workStats->magicAttack = workMagicAttack;
        workStats->magicDefense = workMagicDefense;
        StorePartyRates();
        for (i = 0; i < 16; i++) {
            ApplyMegaAllMateria(wornMateriaList[i]);
        }
        ArrangeMagicMenu(member);
        for (i = 0; i < 72; i++) {
            if (*(u8 *)((char *)workStats + i * 8 + 271) & 0xe0) {
                cost = *(u8 *)((char *)workStats + i * 8 + 265) + *(u8 *)((char *)workStats + i * 8 + 265) * ((*(u8 *)((char *)workStats + i * 8 + 271) & 0xe0) >> 5) / 10 + 1;
                if (cost > 255) {
                    cost = 255;
                }
                *(u8 *)((char *)workStats + i * 8 + 265) = cost;
            }
        }
        if (workStats->bonusFlags & 8) {
            i = workStats->maxHp;
            workStats->maxHp = workStats->maxMp;
            workStats->maxMp = i;
        }
        if (workStats->maxHp < 10) {
            workStats->maxHp = 10;
        }
        if (workStats->maxMp < 10) {
            workStats->maxMp = 10;
        }
        if (workStats->maxHp < workStats->hp) {
            workStats->hp = workStats->maxHp;
            characterRecords[characterRecordNumbers[partyMembers[member]]].hp = workStats->hp;
        }
        if (workStats->maxMp < workStats->mp) {
            workStats->mp = workStats->maxMp;
            characterRecords[characterRecordNumbers[partyMembers[member]]].mp = workStats->mp;
        }
        characterRecords[characterRecordNumbers[partyMembers[member]]].maxHp = workStats->maxHp;
        characterRecords[characterRecordNumbers[partyMembers[member]]].maxMp = workStats->maxMp;
    }
}

/* WHAT IT DOES: Applies two materia when their slots are linked.
 * HOW: The kinds 2 and 3 are the left and right half of a link, and so are 6 and 7.
 * Entry: the kinds of both slots, the materia in both, two values handed on that are always 0,
 *        0 for the weapon and 1 for the armour.
 * Exit: nothing; the battle values are changed. */
/* @implements 0x005CB846 ff7 ApplySlotPair */
void ApplySlotPair(u8 firstSlot, u8 secondSlot, int firstMateria, int secondMateria, u8 firstExtra, u8 secondExtra, u8 inArmor)
{
    if (firstSlot == 2 && secondSlot == 3) {
        ApplyLinkedMateria(firstMateria, secondMateria, firstExtra, secondExtra, inArmor);
    }
    if (firstSlot == 6 && secondSlot == 7) {
        ApplyLinkedMateria(firstMateria, secondMateria, firstExtra, secondExtra, inArmor);
    }
}

/* WHAT IT DOES: Finds out which of two linked materia supports the other and applies it.
 * HOW: Exactly one of them must be of kind 5, the support materia. Nothing happens when a slot
 *      is empty.
 * Entry: both materia, two values handed on that are always 0, 0 for the weapon and 1 for the
 *        armour.
 * Exit: nothing; the battle values are changed. */
/* @implements 0x005CB8BA ff7 ApplyLinkedMateria */
void ApplyLinkedMateria(int firstMateria, int secondMateria, u8 firstExtra, u8 secondExtra, u8 inArmor)
{
    u8 pairBytes[8];

    pairBytes[0] = firstMateria & 0xff;
    pairBytes[4] = materiaRecords[pairBytes[0]].materiaType & 0xf;
    pairBytes[1] = secondMateria & 0xff;
    pairBytes[5] = materiaRecords[pairBytes[1]].materiaType & 0xf;
    if (pairBytes[0] == 255) {
    } else if (pairBytes[1] == 255) {
    } else if (pairBytes[4] != 5 && pairBytes[5] != 5) {
    } else if (pairBytes[4] == 5 && pairBytes[5] == 5) {
    } else if (pairBytes[4] == 5) {
        ApplySupportMateria(firstMateria, secondMateria, secondExtra, inArmor);
    } else {
        ApplySupportMateria(secondMateria, firstMateria, firstExtra, inArmor);
    }
}

/* WHAT IT DOES: Applies what a support materia does to the materia it is linked with.
 * HOW: Copies the five attributes of the support materia, one for each level. Its first
 *      attribute names the effect: 81 all targets, 84 a command as a counter, 85 magic as a
 *      counter, 86 a first action at the start of the battle, 87 a last action at death, 88
 *      stronger magic for more MP, 89 winning MP, 90 winning HP, 92 stealing as well, 93 an
 *      added blow, 94 an element, 95 a status, 99 four uses in one turn.
 * Entry: the support materia, the materia linked with it, a value that is not read, 0 for the
 *        weapon and 1 for the armour.
 * Exit: nothing; the battle values are changed. */
/* @implements 0x005CB9AF ff7 ApplySupportMateria */
void ApplySupportMateria(int supportMateria, int linkedMateria, u8 extra, u8 inArmor)
{
    u8 id;
    int ap;
    int i;
    int unused[2];
    u8 level;

    id = supportMateria & 0xff;
    ap = (u32)(supportMateria & ~0xff) >> 8;
    *(int *)&level = GetMateriaLevel(supportMateria, ap);
    for (i = 0; i < 5; i++) {
        supportAttributes[i] = *(u8 *)((char *)materiaRecords + id * 20 + i + 17);
    }
    switch (materiaRecords[id].firstAttribute) {
    case 99:
        AddQuadraUses(id, level, linkedMateria);
        break;
    case 81:
        AddAllTargetUses(id, level, linkedMateria);
        break;
    case 89:
        linkedBonusFlag = 1;
        AddBonusFlagToLinked(linkedMateria);
        break;
    case 90:
        linkedBonusFlag = 2;
        AddBonusFlagToLinked(linkedMateria);
        break;
    case 88:
        RaiseTurboLevel(level, linkedMateria);
        break;
    case 93:
        linkedBonusFlag = 8;
        AddBonusFlagToLinked(linkedMateria);
        break;
    case 92:
        linkedBonusFlag = 16;
        AddBonusFlagToLinked(linkedMateria);
        break;
    case 87:
        linkedActionKind = 1;
        LinkFirstOrLastAction(id, level, linkedMateria);
        break;
    case 86:
        linkedActionKind = 4;
        LinkFirstOrLastAction(id, level, linkedMateria);
        break;
    case 85:
        linkedActionKind = 7;
        LinkMagicCounter(id, level, linkedMateria);
        break;
    case 84:
        linkedActionKind = 8;
        LinkCommandCounter(id, level, linkedMateria);
        break;
    case 94:
        AddMateriaElement(level, linkedMateria, inArmor);
        break;
    case 95:
        AddMateriaStatuses(level, linkedMateria, inArmor);
    }
}

/* WHAT IT DOES: Gives the element of a linked materia to the attack or to the defence.
 * HOW: In the weapon the element is added to the attack. In the armour level 1 halves the
 *      damage of the element, level 2 stops it and level 3 and above turn it into healing. An
 *      element number from 32 on means that the materia has none.
 * Entry: the level, the linked materia, 0 for the weapon and 1 for the armour.
 * Exit: nothing; the element masks are changed. */
/* @implements 0x005CBBEF ff7 AddMateriaElement */
void AddMateriaElement(u8 level, int linkedMateria, s8 inArmor)
{
    u8 myLinkedId;
    s16 elementBit;
    int unused;

    myLinkedId = linkedMateria & 0xff;
    if (materiaRecords[myLinkedId].element >= 32) {
    } else {
        elementBit = elementBits[materiaRecords[myLinkedId].element];
        if (!inArmor) {
            workStats->attackElements |= elementBit;
        } else {
            switch (level) {
            case 1:
                workStats->halvedElements |= elementBit;
                break;
            case 2:
                workStats->nullifiedElements |= elementBit;
                break;
            case 3:
                workStats->absorbedElements |= elementBit;
                break;
            default:
                workStats->absorbedElements |= elementBit;
            }
        }
    }
}

/* WHAT IT DOES: Gives the statuses of a linked materia to the attack or to the defence.
 * HOW: Puts the mask together from three bytes of the materia record. The level is not read.
 * Entry: the level, the linked materia, 0 for the weapon and 1 for the armour.
 * Exit: nothing; the status masks are changed. */
/* @implements 0x005CBCE5 ff7 AddMateriaStatuses */
void AddMateriaStatuses(u8 level, int linkedMateria, s8 inArmor)
{
    u8 linkedId;
    int statuses;

    linkedId = linkedMateria & 0xff;
    statuses = materiaRecords[linkedId].statusesLow + materiaRecords[linkedId].statusesMiddle * 256 + (materiaRecords[linkedId].statusesHigh << 16);
    if (!inArmor) {
        workStats->attackStatuses |= statuses;
    } else {
        workStats->resistedStatuses |= statuses;
    }
}

/* WHAT IT DOES: Notes the command of a linked materia as a counter.
 * HOW: Only works for command materia and for the one with all commands, which gets the action
 *      253.
 * Entry: the support materia, which is not read, its level, the linked materia.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CBD73 ff7 LinkCommandCounter */
void LinkCommandCounter(u8 supportId, u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    linkedCommandOffset = 0;
    switch (materiaKind) {
    case 6:
        AddLinkedCommand(supportLevel, myLinkedId, linkedAp);
        break;
    case 8:
        AddLinkedMasterAction(supportLevel, 253);
    }
}

/* WHAT IT DOES: Notes the spell or summon of a linked materia as a counter.
 * HOW: Only works for magic and summon materia. The ones with all spells and with all summons
 *      get the actions 254 and 255.
 * Entry: the support materia, which is not read, its level, the linked materia.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CBDF2 ff7 LinkMagicCounter */
void LinkMagicCounter(u8 supportId, u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    linkedCommandOffset = 0;
    switch (materiaKind) {
    case 9:
        AddLinkedMagic(supportLevel, myLinkedId, linkedAp);
        break;
    case 10:
        AddLinkedMasterAction(supportLevel, 254);
        break;
    case 11:
        AddLinkedSummon(supportLevel, myLinkedId, linkedAp);
        break;
    case 12:
        AddLinkedMasterAction(supportLevel, 255);
    }
}

/* WHAT IT DOES: Notes the action of a linked materia for the start of the battle or for the
 *      death of its owner.
 * HOW: Works for command, magic and summon materia. A command gets a kind one higher than a
 *      spell. The materia with all commands, spells or summons get the actions 253, 254 and
 *      255.
 * Entry: the support materia, which is not read, its level, the linked materia.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CBEBB ff7 LinkFirstOrLastAction */
void LinkFirstOrLastAction(u8 supportId, u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    linkedCommandOffset = 0;
    switch (materiaKind) {
    case 6:
        linkedCommandOffset = 1;
        AddLinkedCommand(supportLevel, myLinkedId, linkedAp);
        break;
    case 8:
        linkedCommandOffset = 1;
        AddLinkedMasterAction(supportLevel, 253);
        break;
    case 9:
        AddLinkedMagic(supportLevel, myLinkedId, linkedAp);
        break;
    case 10:
        AddLinkedMasterAction(supportLevel, 254);
        break;
    case 11:
        AddLinkedSummon(supportLevel, myLinkedId, linkedAp);
        break;
    case 12:
        AddLinkedMasterAction(supportLevel, 255);
    }
}

/* WHAT IT DOES: Adds an entry for a materia with all commands, spells or summons to the list of
 *      linked actions.
 * HOW: An entry holds the kind, the action and the attribute of the support materia for its
 *      level. The list ends at eight entries.
 * Entry: the level of the support materia, the action number 253 to 255.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CBFCF ff7 AddLinkedMasterAction */
void AddLinkedMasterAction(u8 supportLevel, u8 actionId)
{
    if (linkedActionCount != 8) {
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = linkedActionKind + linkedCommandOffset;
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = actionId;
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = supportLevelValues[supportLevel];
        linkedActionCount++;
    }
}

/* WHAT IT DOES: Adds the commands of a materia to the list of linked actions.
 * HOW: The first attribute of the materia counts when it is one of the commands 5, 6 and 8 to
 *      12, the second when it is 7 or 17. The command must be in the list of the member. The
 *      list ends at eight entries.
 * Entry: the level of the support materia, the command materia, its AP.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CC044 ff7 AddLinkedCommand */
void AddLinkedCommand(u8 supportLevel, u8 materiaId, int ap)
{
    int unused;
    int commandPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    switch (materiaRecords[materiaId].firstAttribute) {
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        commandPlace = FindCollectedCommand(materiaRecords[materiaId].firstAttribute);
        if (commandPlace != -1 && linkedActionCount != 8) {
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = linkedActionKind + linkedCommandOffset;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = materiaRecords[materiaId].firstAttribute;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = supportLevelValues[supportLevel];
            linkedActionCount++;
        }
    }
    switch (materiaRecords[materiaId].secondAttribute) {
    case 7:
    case 17:
        commandPlace = FindCollectedCommand(materiaRecords[materiaId].secondAttribute);
        if (commandPlace != -1 && linkedActionCount != 8) {
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = linkedActionKind + linkedCommandOffset;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = materiaRecords[materiaId].secondAttribute;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = supportLevelValues[supportLevel];
            linkedActionCount++;
        }
    }
}

/* WHAT IT DOES: Adds the best spell of a magic materia to the list of linked actions.
 * HOW: Goes down from the present level to the first one that has a spell. The list ends at
 *      eight entries.
 * Entry: the level of the support materia, the magic materia, its AP.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CC218 ff7 AddLinkedMagic */
void AddLinkedMagic(u8 supportLevel, u8 materiaId, int ap)
{
    int levelIndex;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (levelIndex = level; levelIndex > 0; levelIndex--) {
        if (*(u8 *)((char *)materiaRecords + materiaId * 20 + levelIndex + 15) != 255) {
            if (linkedActionCount != 8) {
                *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = linkedActionKind + linkedCommandOffset;
                *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = *(u8 *)((char *)materiaRecords + materiaId * 20 + levelIndex + 15);
                *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = supportLevelValues[supportLevel];
                linkedActionCount++;
            }
            break;
        }
    }
}

/* WHAT IT DOES: Adds the summon of a materia to the list of linked actions.
 * HOW: The list ends at eight entries.
 * Entry: the level of the support materia, the summon materia, its AP.
 * Exit: nothing; the list of linked actions is changed. */
/* @implements 0x005CC2FE ff7 AddLinkedSummon */
void AddLinkedSummon(u8 supportLevel, u8 materiaId, int ap)
{
    int unused;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (linkedActionCount != 8) {
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = linkedActionKind + linkedCommandOffset;
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = materiaRecords[materiaId].firstAttribute;
        *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = supportLevelValues[supportLevel];
        linkedActionCount++;
    }
}

/* WHAT IT DOES: Makes the spells or summons of a linked materia stronger and dearer.
 * HOW: Hands on by the kind of the linked materia: one magic materia, all spells, one summon or
 *      all summons.
 * Entry: the level of the support materia, the linked materia.
 * Exit: nothing; the levels in the lists are raised. */
/* @implements 0x005CC399 ff7 RaiseTurboLevel */
void RaiseTurboLevel(u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    switch (materiaKind) {
    case 9:
        RaiseMagicTurbo(supportLevel, myLinkedId, linkedAp);
        break;
    case 10:
        RaiseAllMagicTurbo(supportLevel);
        break;
    case 11:
        RaiseSummonTurbo(supportLevel, myLinkedId, linkedAp);
        break;
    case 12:
        RaiseAllSummonsTurbo(supportLevel);
    }
}

/* WHAT IT DOES: Raises the strengthening level of a summon materia.
 * HOW: The level is kept in the three high bits of the flags and ends at 5. It goes through the
 *      attributes of all levels reached and takes them as places in the magic list, without a
 *      check for levels that have none.
 * Entry: the level to add, the summon materia, its AP.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CC44F ff7 RaiseSummonTurbo */
void RaiseSummonTurbo(u8 supportLevel, u8 materiaId, int ap)
{
    int raised;
    int i;
    int magicPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        magicPlace = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15);
        raised = ((*(u8 *)((char *)workStats + magicPlace * 8 + 271) & 0xe0) >> 5) + supportLevel;
        if (raised > 5) {
            raised = 5;
        }
        *(u8 *)((char *)workStats + magicPlace * 8 + 271) = *(u8 *)((char *)workStats + magicPlace * 8 + 271) & 0x1f | (raised & 7) * 32;
    }
}

/* WHAT IT DOES: Raises the strengthening level of all sixteen summons.
 * HOW: The level is kept in the three high bits of the flags and ends at 5.
 * Entry: the level to add.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CC50B ff7 RaiseAllSummonsTurbo */
void RaiseAllSummonsTurbo(u8 supportLevel)
{
    int raised;
    int summon;

    for (summon = 0; summon < 16; summon++) {
        raised = ((*(u8 *)((char *)workStats + summon * 8 + 719) & 0xe0) >> 5) + supportLevel;
        if (raised > 5) {
            raised = 5;
        }
        *(u8 *)((char *)workStats + summon * 8 + 719) = *(u8 *)((char *)workStats + summon * 8 + 719) & 0x1f | (raised & 7) * 32;
    }
}

/* WHAT IT DOES: Raises the strengthening level of every spell the member has.
 * HOW: The level is kept in the three high bits of the flags and ends at 5.
 * Entry: the level to add.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CC593 ff7 RaiseAllMagicTurbo */
void RaiseAllMagicTurbo(u8 supportLevel)
{
    int turboLevel;
    int spell;
    int spellPlace;

    for (spell = 0; spell < 56; spell++) {
        spellPlace = FindCollectedSpell(spell);
        if (spellPlace != -1) {
            turboLevel = ((collectedSpells[spellPlace].bonusFlags & 0xe0) >> 5) + supportLevel;
            if (turboLevel > 5) {
                turboLevel = 5;
            }
            collectedSpells[spellPlace].bonusFlags = collectedSpells[spellPlace].bonusFlags & 0x1f | (turboLevel & 7) * 32;
        }
    }
}

/* WHAT IT DOES: Raises the strengthening level of the spells of one materia.
 * HOW: The level is kept in the three high bits of the flags and ends at 5.
 * Entry: the level to add, the magic materia, its AP.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CC625 ff7 RaiseMagicTurbo */
void RaiseMagicTurbo(u8 supportLevel, u8 materiaId, int ap)
{
    int raised;
    int i;
    int spellPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        spellPlace = FindCollectedSpell(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15));
        if (spellPlace != -1) {
            raised = ((collectedSpells[spellPlace].bonusFlags & 0xe0) >> 5) + supportLevel;
            if (raised > 5) {
                raised = 5;
            }
            collectedSpells[spellPlace].bonusFlags = collectedSpells[spellPlace].bonusFlags & 0x1f | (raised & 7) * 32;
        }
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to all actions of a linked materia.
 * HOW: Hands on by the kind of the linked materia: a command, all commands, a magic materia,
 *      all spells, a summon or all summons.
 * Entry: the linked materia.
 * Exit: nothing; the flags in the lists are set. */
/* @implements 0x005CC6E3 ff7 AddBonusFlagToLinked */
void AddBonusFlagToLinked(int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    switch (materiaKind) {
    case 6:
        AddCommandBonusFlag(myLinkedId, linkedAp);
        break;
    case 8:
        AddAllCommandsBonusFlag();
        break;
    case 9:
        AddMagicBonusFlag(myLinkedId, linkedAp);
        break;
    case 10:
        AddAllMagicBonusFlag();
        break;
    case 11:
        AddSummonBonusFlag(myLinkedId, linkedAp);
        break;
    case 12:
        AddAllSummonsBonusFlag();
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to a summon.
 * HOW: Goes through the attributes of all levels reached and takes them as places in the magic
 *      list, without a check for levels that have none.
 * Entry: the materia, its AP.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CC7A8 ff7 AddSummonBonusFlag */
void AddSummonBonusFlag(u8 materiaId, int ap)
{
    int i;
    int magicPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        magicPlace = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15);
        *(u8 *)((char *)workStats + magicPlace * 8 + 271) |= linkedBonusFlag;
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to all sixteen summons.
 * HOW: Sets the flag in each entry.
 * Entry: nothing.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CC81F ff7 AddAllSummonsBonusFlag */
void AddAllSummonsBonusFlag(void)
{
    int summon;

    for (summon = 0; summon < 16; summon++) {
        *(u8 *)((char *)workStats + summon * 8 + 719) |= linkedBonusFlag;
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to the commands of a materia.
 * HOW: Takes the first command of the materia and the second when it is 7 or 17. The AP are not
 *      read.
 * Entry: the materia, its AP.
 * Exit: nothing; the command list is changed. */
/* @implements 0x005CC867 ff7 AddCommandBonusFlag */
void AddCommandBonusFlag(u8 materiaId, int ap)
{
    int commandId;
    int unused;
    int commandPlace;

    commandId = materiaRecords[materiaId].firstAttribute;
    commandPlace = FindCollectedCommand(materiaRecords[materiaId].firstAttribute);
    if (commandPlace != -1) {
        collectedCommands[commandPlace].bonusFlags |= linkedBonusFlag;
    }
    switch (materiaRecords[materiaId].secondAttribute) {
    case 7:
    case 17:
        commandPlace = FindCollectedCommand(materiaRecords[materiaId].secondAttribute);
        if (commandPlace != -1) {
            collectedCommands[commandPlace].bonusFlags |= linkedBonusFlag;
        }
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to all commands of the member.
 * HOW: Looks up each entry of the list by its command, so a command always finds its own place.
 *      The empty entries all find the first empty one.
 * Entry: nothing.
 * Exit: nothing; the command list is changed. */
/* @implements 0x005CC92D ff7 AddAllCommandsBonusFlag */
void AddAllCommandsBonusFlag(void)
{
    int commandId;
    int i;
    int commandPlace;

    for (i = 0; i < 16; i++) {
        commandId = collectedCommands[i].command;
        commandPlace = FindCollectedCommand(collectedCommands[i].command);
        if (commandPlace != -1) {
            collectedCommands[commandPlace].bonusFlags |= linkedBonusFlag;
        }
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to every spell the member has.
 * HOW: Looks up each of the 56 spells.
 * Entry: nothing.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CC99E ff7 AddAllMagicBonusFlag */
void AddAllMagicBonusFlag(void)
{
    int spell;
    int spellPlace;

    for (spell = 0; spell < 56; spell++) {
        spellPlace = FindCollectedSpell(spell);
        if (spellPlace != -1) {
            collectedSpells[spellPlace].bonusFlags |= linkedBonusFlag;
        }
    }
}

/* WHAT IT DOES: Gives the bonus flag in hand to the spells of a materia.
 * HOW: Takes the spells of all levels reached.
 * Entry: the materia, its AP.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CC9F5 ff7 AddMagicBonusFlag */
void AddMagicBonusFlag(u8 materiaId, int ap)
{
    int i;
    int spellPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        spellPlace = FindCollectedSpell(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15));
        if (spellPlace != -1) {
            collectedSpells[spellPlace].bonusFlags |= linkedBonusFlag;
        }
    }
}

/* WHAT IT DOES: Lets the spells or summons of a linked materia be cast four times in one turn.
 * HOW: Hands on by the kind of the linked materia: one magic materia, all spells, one summon or
 *      all summons.
 * Entry: the support materia, which is not read, its level, the linked materia.
 * Exit: nothing; the lists are changed. */
/* @implements 0x005CCA71 ff7 AddQuadraUses */
void AddQuadraUses(u8 supportId, u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    switch (materiaKind) {
    case 9:
        AddMagicQuadra(supportLevel, myLinkedId, linkedAp);
        break;
    case 10:
        AddAllMagicQuadra(supportLevel);
        break;
    case 11:
        AddSummonQuadra(supportLevel, myLinkedId, linkedAp);
        break;
    case 12:
        AddAllSummonsQuadra(supportLevel);
    }
}

/* WHAT IT DOES: Gives the spells of a materia one more fourfold use.
 * HOW: Adds one to the number of battle uses and the level of the support materia to the level
 *      of the effect.
 * Entry: the level of the support materia, the magic materia, its AP.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CCB27 ff7 AddMagicQuadra */
void AddMagicQuadra(u8 supportLevel, u8 materiaId, int ap)
{
    int i;
    int spellPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        spellPlace = FindCollectedSpell(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15));
        if (spellPlace != -1) {
            collectedSpells[spellPlace].quadraCount++;
            collectedSpells[spellPlace].quadraLevel += supportLevel;
        }
    }
}

/* WHAT IT DOES: Gives all places of the spell list one more fourfold use.
 * HOW: Adds one to the number of battle uses and the level of the support materia to the level
 *      of the effect. Empty places are changed too.
 * Entry: the level of the support materia.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CCBBB ff7 AddAllMagicQuadra */
void AddAllMagicQuadra(u8 supportLevel)
{
    int i;
    int unused[2];

    for (i = 0; i < 56; i++) {
        collectedSpells[i].quadraCount++;
        collectedSpells[i].quadraLevel += supportLevel;
    }
}

/* WHAT IT DOES: Gives a summon one more fourfold use.
 * HOW: Adds one to the number of battle uses and the level of the support materia to the level
 *      of the effect. The AP are not read.
 * Entry: the level of the support materia, the summon materia, its AP.
 * Exit: nothing; the lists of the summons are changed. */
/* @implements 0x005CCC15 ff7 AddSummonQuadra */
void AddSummonQuadra(u8 supportLevel, u8 materiaId, int ap)
{
    int summon;

    summon = materiaRecords[materiaId].firstAttribute - 56;
    summonQuadraCounts[summon]++;
    summonQuadraLevels[summon] += supportLevel;
}

/* WHAT IT DOES: Gives all sixteen summons one more fourfold use.
 * HOW: Adds one to the number of battle uses and the level of the support materia to the level
 *      of the effect.
 * Entry: the level of the support materia.
 * Exit: nothing; the lists of the summons are changed. */
/* @implements 0x005CCC5F ff7 AddAllSummonsQuadra */
void AddAllSummonsQuadra(u8 supportLevel)
{
    int summon;
    int unused[2];

    for (summon = 0; summon < 16; summon++) {
        summonQuadraCounts[summon]++;
        summonQuadraLevels[summon] += supportLevel;
    }
}

/* WHAT IT DOES: Lets the spells of a linked materia hit all targets a number of times.
 * HOW: Works for a magic materia and for the one with all spells.
 * Entry: the support materia, which is not read, its level, the linked materia.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CCCAD ff7 AddAllTargetUses */
void AddAllTargetUses(u8 supportId, u8 supportLevel, int linkedMateria)
{
    u8 myLinkedId;
    u8 materiaKind;
    int linkedAp;

    myLinkedId = linkedMateria & 0xff;
    linkedAp = (u32)(linkedMateria & ~0xff) >> 8;
    materiaKind = materiaRecords[myLinkedId].materiaType & 0xf;
    switch (materiaKind) {
    case 9:
        AddMagicTargetUses(supportLevel, myLinkedId, linkedAp);
        break;
    case 10:
        AddAllMagicTargetUses(supportLevel);
    }
}

/* WHAT IT DOES: Gives every spell the member has more uses on all targets.
 * HOW: Adds the level of the support materia.
 * Entry: the level of the support materia.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CCD1E ff7 AddAllMagicTargetUses */
void AddAllMagicTargetUses(u8 supportLevel)
{
    int spell;
    int spellPlace;

    for (spell = 0; spell < 56; spell++) {
        spellPlace = FindCollectedSpell(spell);
        if (spellPlace != -1) {
            collectedSpells[spellPlace].allTargetUses += supportLevel;
        }
    }
}

/* WHAT IT DOES: Gives the spells of a materia more uses on all targets.
 * HOW: Adds the level of the support materia to the spells of all levels reached.
 * Entry: the level of the support materia, the magic materia, its AP.
 * Exit: nothing; the spell list is changed. */
/* @implements 0x005CCD72 ff7 AddMagicTargetUses */
void AddMagicTargetUses(u8 supportLevel, u8 materiaId, int ap)
{
    int i;
    int spellPlace;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        spellPlace = FindCollectedSpell(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 15));
        if (spellPlace != -1) {
            collectedSpells[spellPlace].allTargetUses += supportLevel;
        }
    }
}

/* WHAT IT DOES: Finds a command in the list of commands being put together.
 * HOW: Looks at the sixteen places in order.
 * Entry: the command.
 * Exit: its place, or -1. */
/* @implements 0x005CCDEB ff7 FindCollectedCommand */
int FindCollectedCommand(u8 command)
{
    int place;

    for (place = 0; place < 16; place++) {
        if (collectedCommands[place].command == command) {
            return place;
        }
    }
    return -1;
}

/* WHAT IT DOES: Finds a spell in the list of spells being put together.
 * HOW: Looks at the 56 places in order.
 * Entry: the spell.
 * Exit: its place, or -1. */
/* @implements 0x005CCE2F ff7 FindCollectedSpell */
int FindCollectedSpell(u8 spell)
{
    int place;

    for (place = 0; place < 56; place++) {
        if (collectedSpells[place].spell == spell) {
            return place;
        }
    }
    return -1;
}

/* WHAT IT DOES: Lets everything a party member does hit all targets, when the materia is of
 *      that kind.
 * HOW: Only works for kind 4. Its level is added to the uses on all targets of every spell and
 *      of the commands 5, 6, 9, 10, 11 and 17. The first command becomes 24, the attack on all
 *      enemies, unless it is 26 already.
 * Entry: the materia.
 * Exit: nothing; the spells and commands of the member are changed. */
/* @implements 0x005CCE73 ff7 ApplyMegaAllMateria */
void ApplyMegaAllMateria(int materiaWord)
{
    int i;
    u8 materiaId;
    int thisMateriaKind;
    int materiaAp;
    u8 level;

    materiaId = materiaWord & 0xff;
    materiaAp = (u32)(materiaWord & ~0xff) >> 8;
    thisMateriaKind = materiaRecords[materiaId].materiaType & 0xf;
    if (thisMateriaKind == 4) {
        *(int *)&level = GetMateriaLevel(materiaWord, materiaAp);
        for (i = 0; i < 56; i++) {
            if (*(u8 *)((char *)workStats + i * 8 + 264) != 255) {
                *(u8 *)((char *)workStats + i * 8 + 266) += level;
            }
        }
        for (i = 0; i < 16; i++) {
            if (*(u8 *)((char *)workStats + i * 6 + 76) != 255) {
                switch (*(u8 *)((char *)workStats + i * 6 + 76)) {
                case 5:
                case 6:
                case 9:
                case 10:
                case 11:
                case 17:
                    *(u8 *)((char *)workStats + i * 6 + 80) += level;
                }
            }
        }
        if (workStats->firstCommand != 26) {
            WriteMenuCommand(24, 0);
        }
    }
}

/* WHAT IT DOES: Applies one materia to the values being worked out, or tells the menu what it
 *      does.
 * HOW: Adds its changes of the main values first. Then the low four bits of its type choose the
 *      routine, and the high four bits a variant of it. For the menu the eight changes are
 *      cleared first. An empty place does nothing.
 * Entry: the materia.
 * Exit: nothing; the working values or the menu's record are changed. */
/* @implements 0x005CCFE8 ff7 ApplyMateria */
void ApplyMateria(int materiaWord)
{
    MateriaInfo *info;
    u8 myVariant;
    u8 materiaId;
    u8 thisMateriaKind;
    int materiaAp;

    if (materiaInfoOnly) {
        info = materiaInfo;
        for (thisMateriaKind = 0; thisMateriaKind < 8; thisMateriaKind++) {
            *(s16 *)((char *)info + thisMateriaKind * 2 + 10) = 0;
        }
    }
    materiaId = materiaWord & 0xff;
    materiaAp = (u32)(materiaWord & ~0xff) >> 8;
    if (materiaId == 255) {
    } else {
        ApplyMateriaStatChanges(materiaId);
        myVariant = (materiaRecords[materiaId].materiaType & 0xf0) >> 4;
        thisMateriaKind = materiaRecords[materiaId].materiaType & 0xf;
        switch (thisMateriaKind) {
        case 0:
            ApplyIndependentMateria(myVariant, materiaId, materiaAp);
            break;
        case 1:
            ApplyPartyMateria(myVariant, materiaId, materiaAp);
            break;
        case 2:
            ApplyAttackMateria(myVariant, materiaId, materiaAp);
            break;
        case 3:
            ApplyDoubleCommandMateria(myVariant, materiaId, materiaAp);
            break;
        case 4:
            DescribeMegaAllMateria(materiaId, materiaAp);
            break;
        case 5:
            DescribeSupportMateria(myVariant, materiaId, materiaAp);
            break;
        case 6:
            ApplyCommandMateria(materiaId, materiaAp);
            break;
        case 7:
            ApplyEnemySkillMateria(myVariant, materiaId, materiaAp);
            break;
        case 8:
            ApplyMasterCommandMateria();
            break;
        case 9:
            ApplyMagicMateria(materiaId, materiaAp);
            break;
        case 10:
            ApplyMasterMagicMateria();
            break;
        case 11:
            ApplySummonMateria(materiaId, materiaAp);
            break;
        case 12:
            ApplyMasterSummonMateria();
        }
    }
}

/* WHAT IT DOES: Adds the changes of the main values that come with wearing a materia.
 * HOW: The materia names a row of a table with strength, vitality, magic, spirit, dexterity,
 *      luck and the percentages of HP and MP; 255 has none. For the menu the row is only
 *      copied.
 * Entry: the materia.
 * Exit: nothing; the sums or the menu's record are changed. */
/* @implements 0x005CD1E8 ff7 ApplyMateriaStatChanges */
void ApplyMateriaStatChanges(u8 materiaId)
{
    MateriaInfo *info;

    if (!materiaInfoOnly) {
        if (materiaRecords[materiaId].statChangeRow != 255) {
            strengthChange[0] += materiaStatChanges[materiaRecords[materiaId].statChangeRow].strength;
            vitalityChange += materiaStatChanges[materiaRecords[materiaId].statChangeRow].vitality;
            magicChange += materiaStatChanges[materiaRecords[materiaId].statChangeRow].magic;
            spiritChange += materiaStatChanges[materiaRecords[materiaId].statChangeRow].spirit;
            dexterityChange += materiaStatChanges[materiaRecords[materiaId].statChangeRow].dexterity;
            luckChange += materiaStatChanges[materiaRecords[materiaId].statChangeRow].luck;
            maxHpPercent += materiaStatChanges[materiaRecords[materiaId].statChangeRow].maxHpPercent;
            maxMpPercent += materiaStatChanges[materiaRecords[materiaId].statChangeRow].maxMpPercent;
        }
    } else if (materiaRecords[materiaId].statChangeRow != 255) {
        info = materiaInfo;
        info->strengthChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].strength;
        info->strengthChange = info->strengthChange;
        info->vitalityChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].vitality;
        info->magicChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].magic;
        info->spiritChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].spirit;
        info->dexterityChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].dexterity;
        info->luckChange = materiaStatChanges[materiaRecords[materiaId].statChangeRow].luck;
        info->maxHpPercent = materiaStatChanges[materiaRecords[materiaId].statChangeRow].maxHpPercent;
        info->maxMpPercent = materiaStatChanges[materiaRecords[materiaId].statChangeRow].maxMpPercent;
    }
}

/* WHAT IT DOES: Applies a materia that replaces the attack command.
 * HOW: Only variant 1 does something.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the command list or the menu's record is changed. */
/* @implements 0x005CD4D7 ff7 ApplyAttackMateria */
void ApplyAttackMateria(u8 variant, u8 materiaId, int ap)
{
    int level;

    level = GetMateriaLevel(materiaId, ap);
    switch (variant) {
    case 1:
        ReplaceAttackCommand(level, materiaId);
    }
}

/* WHAT IT DOES: Puts the command of a materia in the place of the attack.
 * HOW: Takes the command of the present level, or the next lower one that has a command. When
 *      only the menu wants to know what the materia does, the commands of all levels are listed
 *      and the present one is marked. On the last level the mark goes to the level before it.
 * Entry: the level, the materia.
 * Exit: nothing; the command list or the menu's record is changed. */
/* @implements 0x005CD512 ff7 ReplaceAttackCommand */
void ReplaceAttackCommand(u8 level, u8 materiaId)
{
    MateriaInfo *info;
    int i;

    if (!materiaInfoOnly) {
        for (i = level - 1; i > 0; i--) {
            if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
                break;
            }
        }
        collectedCommands[0].command = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
    } else {
        info = materiaInfo;
        for (i = 0; i < 5; i++) {
            *(u8 *)((char *)info + i * 2 + 26) = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
            *(u8 *)((char *)info + i * 2 + 27) = 0;
        }
        if (info->levelCount == level) {
            *(u8 *)((char *)info + level * 2 + 23) = 1;
        } else {
            *(u8 *)((char *)info + level * 2 + 25) = 1;
        }
        materiaEffectKind = 19;
    }
}

/* WHAT IT DOES: Applies a materia that lets magic, summons or items be used twice in a turn.
 * HOW: Attribute 21 is for magic and 22 for summons. Both add their command when it is missing
 *      and note that it is doubled. 23 replaces the item command. The level is kept with the
 *      command. When only the menu wants to know what the materia does, only the attribute and
 *      the level are given.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the command list or the menu's record is changed. */
/* @implements 0x005CD619 ff7 ApplyDoubleCommandMateria */
void ApplyDoubleCommandMateria(u8 variant, u8 materiaId, int ap)
{
    MateriaInfo *info;
    int commandPlace;
    u8 level;

    *(int *)&level = GetMateriaLevel(materiaId, ap);
    if (!materiaInfoOnly) {
        switch (materiaRecords[materiaId].firstAttribute) {
        case 21:
            magicCommandState = 2;
            commandPlace = FindCollectedCommand(2);
            if (commandPlace == -1) {
                collectedCommands[CollectCommand(2)].level = level;
            } else {
                collectedCommands[commandPlace].command = 2;
                collectedCommands[commandPlace].level = level;
            }
            break;
        case 22:
            summonCommandState = 2;
            commandPlace = FindCollectedCommand(3);
            if (commandPlace == -1) {
                collectedCommands[CollectCommand(3)].level = level;
            } else {
                collectedCommands[commandPlace].command = 3;
                collectedCommands[commandPlace].level = level;
            }
            break;
        case 23:
            commandPlace = FindCollectedCommand(4);
            collectedCommands[commandPlace].command = materiaRecords[materiaId].firstAttribute;
            collectedCommands[commandPlace].level = level;
        }
    } else {
        materiaEffectKind = 14;
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = level;
    }
}

/* WHAT IT DOES: Tells the menu what a support materia does.
 * HOW: Chooses by variant 2 or 3. In battle values it changes nothing, since that is done for
 *      linked pairs.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the menu's record may be changed. */
/* @implements 0x005CD785 ff7 DescribeSupportMateria */
void DescribeSupportMateria(u8 variant, u8 materiaId, int ap)
{
    switch (variant) {
    case 2:
        DescribePercentSupport(materiaId, ap);
        break;
    case 3:
        DescribeUsesSupport(materiaId, ap);
    }
}

/* WHAT IT DOES: Tells the menu about a support materia whose level is a number of uses.
 * HOW: Gives the attribute and the level, for the attributes 81, 87 and 99.
 * Entry: the materia, its AP.
 * Exit: nothing; the menu's record may be changed. */
/* @implements 0x005CD7C3 ff7 DescribeUsesSupport */
void DescribeUsesSupport(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (materiaInfoOnly) {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = level;
        switch (materiaRecords[materiaId].firstAttribute) {
        case 81:
            materiaEffectKind = 15;
            break;
        case 99:
            materiaEffectKind = 15;
            break;
        case 87:
            materiaEffectKind = 16;
        }
    }
}

/* WHAT IT DOES: Tells the menu about a support materia whose level is a chance or a strength.
 * HOW: Gives the attribute and ten times the level, for the attributes 84 to 86, 88 to 90, 92
 *      to 95 and 100.
 * Entry: the materia, its AP.
 * Exit: nothing; the menu's record may be changed. */
/* @implements 0x005CD856 ff7 DescribePercentSupport */
void DescribePercentSupport(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (!materiaInfoOnly) {
    } else {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = level * 10;
        switch (materiaRecords[materiaId].firstAttribute) {
        case 100:
            materiaEffectKind = 16;
            break;
        case 88:
            materiaEffectKind = 16;
            break;
        case 89:
            materiaEffectKind = 16;
            break;
        case 90:
            materiaEffectKind = 16;
            break;
        case 86:
            materiaEffectKind = 16;
            break;
        case 92:
            materiaEffectKind = 16;
            break;
        case 93:
            materiaEffectKind = 16;
            break;
        case 94:
            materiaEffectKind = 16;
            break;
        case 95:
            materiaEffectKind = 16;
            break;
        case 84:
            materiaEffectKind = 15;
            break;
        case 85:
            materiaEffectKind = 15;
        }
    }
}

/* WHAT IT DOES: Tells the menu about the materia that makes everything hit all targets.
 * HOW: The battle values are changed later, when all commands and spells are known.
 * Entry: the materia, its AP.
 * Exit: nothing; the menu's record may be changed. */
/* @implements 0x005CD984 ff7 DescribeMegaAllMateria */
void DescribeMegaAllMateria(u8 materiaId, int ap)
{
    GetMateriaLevel(materiaId, ap);
    if (materiaInfoOnly) {
        materiaEffectKind = 11;
    }
}

/* WHAT IT DOES: Gives a party member the enemy skills that its materia has learnt.
 * HOW: The AP of this materia are 24 bits, one for each skill. The skills lie behind the spells
 *      and summons in the magic list. The command 13 is added.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the lists or the menu's record are changed. */
/* @implements 0x005CD9AC ff7 ApplyEnemySkillMateria */
void ApplyEnemySkillMateria(u8 variant, u8 materiaId, int ap)
{
    int skillBits;
    int skillNow;

    if (!materiaInfoOnly) {
        skillBits = ap & 0xffffff;
        for (skillNow = 0; skillNow < 24; skillNow++) {
            if (skillBits & 1) {
                WriteMagicEntry(skillNow, skillNow + 72, skillNow + 72);
            }
            skillBits >>= 1;
        }
        CollectCommand(13);
    } else {
        materiaEffectKind = 8;
    }
}

/* WHAT IT DOES: Gives a party member all commands that materia can give.
 * HOW: Adds the commands 5, 6, 7, 9, 10, 11 and 12. The upgraded commands 8 and 17 are not
 *      among them.
 * Entry: nothing.
 * Exit: nothing; the command list or the menu's record is changed. */
/* @implements 0x005CDA26 ff7 ApplyMasterCommandMateria */
void ApplyMasterCommandMateria(void)
{
    int unused;

    if (!materiaInfoOnly) {
        CollectCommand(5);
        CollectCommand(6);
        CollectCommand(7);
        CollectCommand(9);
        CollectCommand(10);
        CollectCommand(11);
        CollectCommand(12);
    } else {
        materiaEffectKind = 5;
    }
}

/* WHAT IT DOES: Gives a party member all 56 spells.
 * HOW: Adds each spell and the magic command.
 * Entry: nothing.
 * Exit: nothing; the lists or the menu's record are changed. */
/* @implements 0x005CDA88 ff7 ApplyMasterMagicMateria */
void ApplyMasterMagicMateria(void)
{
    int spell;

    if (!materiaInfoOnly) {
        for (spell = 0; spell < 56; spell++) {
            CollectSpell(spell);
        }
        CollectCommand(2);
        if (!magicCommandState) {
            magicCommandState = 1;
        }
    } else {
        materiaEffectKind = 6;
    }
}

/* WHAT IT DOES: Gives a party member all sixteen summons.
 * HOW: Sets the number of uses to 255, which is no limit, writes the summons into the magic
 *      list and adds the summon command.
 * Entry: nothing.
 * Exit: nothing; the lists or the menu's record are changed. */
/* @implements 0x005CDAE6 ff7 ApplyMasterSummonMateria */
void ApplyMasterSummonMateria(void)
{
    int i;

    if (!materiaInfoOnly) {
        for (i = 0; i < 16; i++) {
            summonUses[i] = 255;
        }
        for (i = 56; i < 72; i++) {
            WriteMagicEntry(i - 56, i, i);
        }
        CollectCommand(3);
        if (!summonCommandState) {
            summonCommandState = 1;
        }
    } else {
        materiaEffectKind = 7;
    }
}

/* WHAT IT DOES: Applies a materia that works by itself for its owner.
 * HOW: Variant 0 sets a flag, 2 raises a value by a percentage, 3 lets attacks reach far and 4
 *      raises the chance to cover others.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the working values or the menu's record are changed. */
/* @implements 0x005CDB74 ff7 ApplyIndependentMateria */
void ApplyIndependentMateria(u8 variant, u8 materiaId, int ap)
{
    int level;

    level = GetMateriaLevel(materiaId, ap);
    switch (variant) {
    case 0:
        ApplyFlagMateria(materiaId, ap);
        break;
    case 2:
        ApplyPercentMateria(materiaId, ap);
        break;
    case 4:
        ApplyCoverMateria(materiaId, ap);
        break;
    case 3:
        ApplyVariantThreeMateria(level, materiaId);
    }
}

/* WHAT IT DOES: Applies an independent materia of variant 3.
 * HOW: Only materia 11 is known here, the one for a long reach.
 * Entry: the level, the materia.
 * Exit: nothing; a flag or the menu's record is changed. */
/* @implements 0x005CDC07 ff7 ApplyVariantThreeMateria */
void ApplyVariantThreeMateria(u8 level, u8 materiaId)
{
    switch (materiaId) {
    case 11:
        ApplyLongRangeMateria(level);
    }
}

/* WHAT IT DOES: Lets the attacks of a party member reach the back row at full strength.
 * HOW: Sets bit 4 of the bonus flags. The level is not read.
 * Entry: the level.
 * Exit: nothing; the flag or the menu's record is changed. */
/* @implements 0x005CDC29 ff7 ApplyLongRangeMateria */
void ApplyLongRangeMateria(u8 level)
{
    if (!materiaInfoOnly) {
        workStats->bonusFlags |= 4;
    } else {
        materiaEffectKind = 18;
    }
}

/* WHAT IT DOES: Applies a materia that only sets a flag.
 * HOW: Attribute 98 changes the most HP and MP round, 12 lets the party breathe under water.
 * Entry: the materia, its AP.
 * Exit: nothing; the flag or the menu's record is changed. */
/* @implements 0x005CDC56 ff7 ApplyFlagMateria */
void ApplyFlagMateria(u8 materiaId, int ap)
{
    GetMateriaLevel(materiaId, ap);
    if (!materiaInfoOnly) {
        if (materiaRecords[materiaId].firstAttribute == 98) {
            workStats->bonusFlags |= 8;
        }
        if (materiaRecords[materiaId].firstAttribute == 12) {
            workStats->bonusFlags = workStats->bonusFlags | 1;
        }
    } else {
        if (materiaRecords[materiaId].firstAttribute == 98) {
            materiaEffectKind = 17;
        }
        if (materiaRecords[materiaId].firstAttribute == 12) {
            materiaEffectKind = 17;
        }
    }
}

/* WHAT IT DOES: Applies a materia that raises a value by a percentage.
 * HOW: The first attribute is the number of the value, and the attribute of the level is the
 *      percentage. Materia 13 is the counter attack and is handled by itself.
 * Entry: the materia, its AP.
 * Exit: nothing; the percentages or the menu's record are changed. */
/* @implements 0x005CDD13 ff7 ApplyPercentMateria */
void ApplyPercentMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (materiaId == 13) {
        ApplyCounterAttackMateria(level, materiaId);
    } else if (!materiaInfoOnly) {
        strengthPercent[materiaRecords[materiaId].firstAttribute] += *(u8 *)((char *)materiaRecords + materiaId * 20 + level + 16);
    } else {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = *(u8 *)((char *)materiaRecords + materiaId * 20 + level + 16);
        materiaEffectKind = 4;
    }
}

/* WHAT IT DOES: Adds a counter attack to the list of linked actions.
 * HOW: The entry has kind 9 and the chance of the present level. The list ends at eight
 *      entries.
 * Entry: the level, the materia.
 * Exit: nothing; the list or the menu's record is changed. */
/* @implements 0x005CDDF6 ff7 ApplyCounterAttackMateria */
void ApplyCounterAttackMateria(u8 level, u8 materiaId)
{
    if (!materiaInfoOnly) {
        if (linkedActionCount != 8) {
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 36) = 9;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 37) = 9;
            *(u8 *)((char *)workStats + linkedActionCount * 3 + 38) = *(u8 *)((char *)materiaRecords + materiaId * 20 + level + 16);
            linkedActionCount++;
        }
    } else {
        materiaEffectKind = 18;
    }
}

/* WHAT IT DOES: Raises the chance that a party member takes a blow for another one.
 * HOW: Takes the value of the highest level reached that has one.
 * Entry: the materia, its AP.
 * Exit: nothing; the chance or the menu's record is changed. */
/* @implements 0x005CDE7C ff7 ApplyCoverMateria */
void ApplyCoverMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int levelIndex;
    int chance;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (levelIndex = level; levelIndex > 0; levelIndex--) {
        if (*(u8 *)((char *)materiaRecords + materiaId * 20 + levelIndex + 16) != 255) {
            chance = *(u8 *)((char *)materiaRecords + materiaId * 20 + levelIndex + 16);
            break;
        }
    }
    if (!materiaInfoOnly) {
        strengthPercent[materiaRecords[materiaId].firstAttribute] += chance;
    } else {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = chance;
        materiaEffectKind = 13;
    }
}

/* WHAT IT DOES: Applies a materia that works for the whole party.
 * HOW: Variant 2 is for money, chocobos and the first strike, 4 for the number of encounters.
 * Entry: the variant, the materia, its AP.
 * Exit: nothing; the rates or the menu's record are changed. */
/* @implements 0x005CDF69 ff7 ApplyPartyMateria */
void ApplyPartyMateria(u8 variant, u8 materiaId, int ap)
{
    switch (variant) {
    case 4:
        ApplyEncounterMateria(materiaId, ap);
        break;
    case 2:
        ApplyPartyRateMateria(materiaId, ap);
    }
}

/* WHAT IT DOES: Raises the rate for money, chocobos or the first strike.
 * HOW: The first attribute chooses the rate, and the highest level reached that has a value
 *      gives the amount. Materia 10, for the first strike, ends at 85 and on level 5 also keeps
 *      off attacks from behind.
 * Entry: the materia, its AP.
 * Exit: nothing; the rates or the menu's record are changed. */
/* @implements 0x005CDFA7 ff7 ApplyPartyRateMateria */
void ApplyPartyRateMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int i;
    int amount;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    for (i = level; i > 0; i--) {
        if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
            amount = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
            break;
        }
    }
    if (!materiaInfoOnly) {
        gilRateSum[materiaRecords[materiaId].firstAttribute] += amount;
        if (materiaId == 10) {
            if (preemptiveRateSum > 85) {
                preemptiveRateSum = 85;
            }
            if (level == 5) {
                backAttackGuard = 1;
            }
        }
    } else {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = level;
        materiaEffectKind = 10;
    }
}

/* WHAT IT DOES: Applies a materia that draws enemies or keeps them away.
 * HOW: Materia 7 keeps them away and has a sum of its own; all others add to the rate their
 *      first attribute names. When only the menu wants to know what the materia does, the
 *      amount is given, but for materia 7 it comes from a local that was never set.
 * Entry: the materia, its AP.
 * Exit: nothing; the rates or the menu's record are changed. */
/* @implements 0x005CE0C3 ff7 ApplyEncounterMateria */
void ApplyEncounterMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int i;
    int awayAmount;
    int amount;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (materiaId == 7) {
        for (i = level; i > 0; i--) {
            if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
                awayAmount = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
                break;
            }
        }
    } else {
        for (i = level; i > 0; i--) {
            if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
                amount = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
                break;
            }
        }
    }
    if (!materiaInfoOnly) {
        if (materiaId == 7) {
            enemyAwaySum += awayAmount;
        } else {
            gilRateSum[materiaRecords[materiaId].firstAttribute] += amount;
        }
    } else {
        info = materiaInfo;
        info->effectId = materiaRecords[materiaId].firstAttribute;
        info->effectAmount = amount;
        materiaEffectKind = 9;
    }
}

/* WHAT IT DOES: Gives the level of a materia by its AP.
 * HOW: The record holds four limits in hundreds of AP; 65535 means that there is no such level.
 *      The number of levels is noted as well. When only the menu wants to know what the materia
 *      does, the AP to the next level are worked out too, 0 on the last one.
 * Entry: the materia, its AP.
 * Exit: the level, from 1; the number of levels and the menu's record are changed. */
/* @implements 0x005CE235 ff7 GetMateriaLevel */
int GetMateriaLevel(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int i;
    int reached;

    reached = 1;
    for (i = 3; i >= 0; i--) {
        if (*(u16 *)((char *)materiaRecords + materiaId * 20 + i * 2 + 2) == 0xffff) {
            continue;
        }
        if (ap >= *(u16 *)((char *)materiaRecords + materiaId * 20 + i * 2 + 2) * 100) {
            reached = i + 2;
            break;
        }
    }
    materiaLevelCount = 1;
    for (i = 0; i < 4; i++) {
        if (*(u16 *)((char *)materiaRecords + materiaId * 20 + i * 2 + 2) != 0xffff) {
            materiaLevelCount++;
        }
    }
    if (materiaInfoOnly) {
        if (*(u16 *)((char *)materiaRecords + materiaId * 20 + reached * 2) == 0xffff || reached == materiaLevelCount) {
            materiaApToNext = 0;
        } else {
            materiaApToNext = *(u16 *)((char *)materiaRecords + materiaId * 20 + reached * 2) * 100 - ap;
        }
        info = materiaInfo;
        info->level = reached;
        info->levelCount = materiaLevelCount;
        info->apToNext = materiaApToNext;
    }
    return reached;
}

/* WHAT IT DOES: Adds the rates of the party materia to the battle values of the member.
 * HOW: Money and chocobos end at 32, the rates for drawing enemies and keeping them away at
 *      255.
 * Entry: nothing.
 * Exit: nothing; the battle values are changed. */
/* @implements 0x005CE395 ff7 StorePartyRates */
void StorePartyRates(void)
{
    int unused;

    if (gilRateSum[0] > 32) {
        gilRateSum[0] = 32;
    }
    if (chocoboRateSum > 32) {
        chocoboRateSum = 32;
    }
    if (enemyLureSum > 255) {
        enemyLureSum = 255;
    }
    if (enemyAwaySum > 255) {
        enemyAwaySum = 255;
    }
    workStats->gilBonus += gilRateSum[0];
    workStats->enemyLureRate += enemyLureSum;
    workStats->enemyAwayRate += enemyAwaySum;
    workStats->chocoboBonus += chocoboRateSum;
    workStats->preemptiveBonus += preemptiveRateSum;
}

/* WHAT IT DOES: Applies the percentages and the changes from materia to the values of a party
 *      member.
 * HOW: No percentage counts for more than 100, and the one for EXP not for more than 32. The
 *      six main values also get their fixed changes. They end at 255, HP at 9999 and MP at 999,
 *      and none falls below 0. The chance to cover has no limit here. Magic attack and magic
 *      defence are stored as they are and written again by the caller.
 * Entry: nothing.
 * Exit: nothing; the battle values are set. */
/* @implements 0x005CE487 ff7 ApplyPercentBonuses */
void ApplyPercentBonuses(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        if (strengthPercent[i] > 100) {
            strengthPercent[i] = 100;
        }
    }
    if (expRateBonus > 32) {
        expRateBonus = 32;
    }
    for (i = 0; i < 6; i++) {
        if (!(strengthChange[i] & 0x8000)) {
            strengthChange[i] &= 0xff;
        }
    }
    workStrength = workStrength + workStrength * strengthPercent[0] / 100 + strengthChange[0];
    workVitality = workVitality + workVitality * vitalityPercent / 100 + vitalityChange;
    workMagic = workMagic + workMagic * magicPercent / 100 + magicChange;
    workSpirit = workSpirit + workSpirit * spiritPercent / 100 + spiritChange;
    workDexterity = workDexterity + workDexterity * dexterityPercent / 100 + dexterityChange;
    workLuck = workLuck + workLuck * luckPercent / 100 + luckChange;
    workMaxHp = workMaxHp + workMaxHp * maxHpPercent / 100;
    workAttack = workAttack + workAttack * attackPercent / 100;
    workDefense = workDefense + workDefense * defensePercent / 100;
    workMaxMp = workMaxMp + workMaxMp * maxMpPercent / 100;
    if (workStrength > 255) {
        workStrength = 255;
    }
    if (workVitality > 255) {
        workVitality = 255;
    }
    if (workMagic > 255) {
        workMagic = 255;
    }
    if (workSpirit > 255) {
        workSpirit = 255;
    }
    if (workDexterity > 255) {
        workDexterity = 255;
    }
    if (workLuck > 255) {
        workLuck = 255;
    }
    if (workMaxHp > 0x270f) {
        workMaxHp = 0x270f;
    }
    if (workMaxMp > 999) {
        workMaxMp = 999;
    }
    if (workStrength < 0) {
        workStrength = 0;
    }
    if (workVitality < 0) {
        workVitality = 0;
    }
    if (workMagic < 0) {
        workMagic = 0;
    }
    if (workSpirit < 0) {
        workSpirit = 0;
    }
    if (workDexterity < 0) {
        workDexterity = 0;
    }
    if (workLuck < 0) {
        workLuck = 0;
    }
    if (workMaxHp < 0) {
        workMaxHp = 0;
    }
    if (workMaxMp < 0) {
        workMaxMp = 0;
    }
    workStats->magicAttack = workMagicAttack;
    workStats->magicDefense = workMagicDefense;
    workStats->strength = workStrength;
    workStats->vitality = workVitality;
    workStats->magic = workMagic;
    workStats->spirit = workSpirit;
    workStats->dexterity = workDexterity;
    workStats->luck = workLuck;
    workStats->maxHp = workMaxHp;
    workStats->maxMp = workMaxMp;
    workStats->expRate = expRateBonus;
    workStats->coverChance = coverChanceBonus;
}

/* WHAT IT DOES: Gives a party member the summon of a materia.
 * HOW: The level is added to the number of uses, unless that has no limit. The summon goes into
 *      the magic list behind the spells, and the summon command is added.
 * Entry: the materia, its AP.
 * Exit: nothing; the lists or the menu's record are changed. */
/* @implements 0x005CE906 ff7 ApplySummonMateria */
void ApplySummonMateria(u8 materiaId, int ap)
{
    int summonSpell;
    MateriaInfo *info;
    int unused;
    u8 level;

    *(int *)&level = GetMateriaLevel(materiaId, ap);
    summonSpell = materiaRecords[materiaId].firstAttribute;
    if (!materiaInfoOnly) {
        if (summonUsesBySpell[summonSpell] != 255) {
            summonUsesBySpell[summonSpell] += level;
        }
        WriteMagicEntry(summonSpell - 56, summonSpell, summonSpell);
        CollectCommand(3);
        if (!summonCommandState) {
            summonCommandState = 1;
        }
    } else {
        info = materiaInfo;
        info->effectId = summonSpell - 56;
        info->effectAmount = level;
        materiaEffectKind = 2;
    }
}

/* WHAT IT DOES: Writes the number of uses and the fourfold uses of all summons into the magic
 *      list.
 * HOW: Copies the three working lists.
 * Entry: nothing.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CE9C8 ff7 WriteSummonUses */
void WriteSummonUses(void)
{
    int summon;

    for (summon = 0; summon < 16; summon++) {
        *(u8 *)((char *)workStats + summon * 8 + 714) = summonUses[summon];
        *(u8 *)((char *)workStats + summon * 8 + 715) = summonQuadraCounts[summon];
        *(u8 *)((char *)workStats + summon * 8 + 716) = summonQuadraLevels[summon];
    }
}

/* WHAT IT DOES: Gives a party member the spells of a materia.
 * HOW: Adds the spells of all levels reached and the magic command. When only the menu wants to
 *      know what the materia does, the spells of all five levels are listed and those reached
 *      are marked.
 * Entry: the materia, its AP.
 * Exit: nothing; the lists or the menu's record are changed. */
/* @implements 0x005CEA35 ff7 ApplyMagicMateria */
void ApplyMagicMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int i;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (!materiaInfoOnly) {
        for (i = level - 1; i >= 0; i--) {
            if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
                CollectSpell(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16));
            }
        }
        CollectCommand(2);
        if (!magicCommandState) {
            magicCommandState = 1;
        }
    } else {
        info = materiaInfo;
        for (i = 0; i < 5; i++) {
            *(u8 *)((char *)info + i * 2 + 26) = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
            *(u8 *)((char *)info + i * 2 + 27) = 0;
        }
        for (i = 0; i < level; i++) {
            *(u8 *)((char *)info + i * 2 + 27) = 1;
        }
        materiaEffectKind = 1;
    }
}

/* WHAT IT DOES: Gives a party member the command of a materia.
 * HOW: Takes the command of the present level, or the next lower one that has a command. When
 *      only the menu wants to know what the materia does, the commands of all levels are listed
 *      and the present one is marked. On the last level the mark goes to the level before it.
 * Entry: the materia, its AP.
 * Exit: nothing; the command list or the menu's record is changed. */
/* @implements 0x005CEB55 ff7 ApplyCommandMateria */
void ApplyCommandMateria(u8 materiaId, int ap)
{
    MateriaInfo *info;
    int i;
    int level;

    level = GetMateriaLevel(materiaId, ap);
    if (!materiaInfoOnly) {
        for (i = level - 1; i >= 0; i--) {
            if (*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16) != 255) {
                break;
            }
        }
        CollectCommand(*(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16));
    } else {
        info = materiaInfo;
        for (i = 0; i < 5; i++) {
            *(u8 *)((char *)info + i * 2 + 26) = *(u8 *)((char *)materiaRecords + materiaId * 20 + i + 16);
            *(u8 *)((char *)info + i * 2 + 27) = 0;
        }
        if (info->levelCount == level) {
            *(u8 *)((char *)info + level * 2 + 23) = 1;
        } else {
            *(u8 *)((char *)info + level * 2 + 25) = 1;
        }
        materiaEffectKind = 3;
    }
}

/* WHAT IT DOES: Puts a command in the list of commands being put together, unless it is there.
 * HOW: Nothing checks that the sixteen places are enough.
 * Entry: the command.
 * Exit: its place in the list. */
/* @implements 0x005CEC59 ff7 CollectCommand */
int CollectCommand(u8 command)
{
    int place;

    for (place = 0; place < 16; place++) {
        if (collectedCommands[place].command == command) {
            return place;
        }
    }
    collectedCommands[collectedCommandCount].command = command;
    collectedCommandCount++;
    return collectedCommandCount - 1;
}

/* WHAT IT DOES: Lays out the command menu of a party member.
 * HOW: Magic and summons change to their doubled commands when a materia asks for it. Then each
 *      command gets its place, and four commands make one column. The number of linked actions
 *      goes back to 0, ready for the next member.
 * Entry: nothing.
 * Exit: nothing; the command menu of the member is set. */
/* @implements 0x005CECC3 ff7 WriteCommandMenu */
void WriteCommandMenu(void)
{
    int i;
    int menuPlace;

    placedCommandCount = 0;
    linkedActionCount = 0;
    DropCommandReplacedByMug();
    for (i = 0; i < 16; i++) {
        if (collectedCommands[i].command != 255) {
            if (collectedCommands[i].command == 2 && magicCommandState == 2) {
                collectedCommands[i].command = 21;
            }
            if (collectedCommands[i].command == 3 && summonCommandState == 2) {
                collectedCommands[i].command = 22;
            }
            menuPlace = GetCommandMenuPlace(collectedCommands[i].command);
            WriteMenuCommand(collectedCommands[i].command, menuPlace);
            placedCommandCount++;
        }
    }
    workStats->commandColumns = (placedCommandCount - 1) / 4 + 1;
}

/* WHAT IT DOES: Takes the command for stealing out of the list when the one that also hits is
 *      there.
 * HOW: Command 17 replaces command 5.
 * Entry: nothing.
 * Exit: nothing; the command list may be changed. */
/* @implements 0x005CEDD9 ff7 DropCommandReplacedByMug */
void DropCommandReplacedByMug(void)
{
    int index;
    int hasMug;

    hasMug = 0;
    for (index = 0; index < 16; index++) {
        if (collectedCommands[index].command == 17) {
            hasMug = 1;
            break;
        }
    }
    for (index = 0; index < 16; index++) {
        if (hasMug == 1 && collectedCommands[index].command == 5) {
            collectedCommands[index].command = 255;
        }
    }
}

/* WHAT IT DOES: Gives the place of a command in the battle menu.
 * HOW: Attack and the commands that replace it stand at 0, magic at 1, summons at 2 and items
 *      at 3. The first other commands fill the places of magic and summons when the member has
 *      neither. The rest goes to the first empty place from 4 on.
 * Entry: the command.
 * Exit: the place, 16 when nothing is free; a filled place for magic or summons is noted. */
/* @implements 0x005CEE60 ff7 GetCommandMenuPlace */
int GetCommandMenuPlace(int command)
{
    int place;

    if (command == 24) {
        return 0;
    }
    if (command == 25) {
        return 0;
    }
    if (command == 26) {
        return 0;
    }
    if (command == 27) {
        return 0;
    }
    if (command == 1) {
        return 0;
    }
    if (command == 4) {
        return 3;
    }
    if (command == 23) {
        return 3;
    }
    if (command == 2) {
        return 1;
    }
    if (command == 21) {
        return 1;
    }
    if (command == 3) {
        return 2;
    }
    if (command == 22) {
        return 2;
    }
    if (!magicCommandState) {
        magicCommandState = 1;
        return 1;
    }
    if (!summonCommandState) {
        summonCommandState = 1;
        return 2;
    }
    for (place = 4; place < 16; place++) {
        if (*(u8 *)((char *)workStats + place * 6 + 76) == 255) {
            return place;
        }
    }
    return place;
}

/* WHAT IT DOES: Writes a command into a place of the battle menu.
 * HOW: Takes the way its cursor works and its targets from the command records, and the level
 *      and the bonus flags from the list of commands.
 * Entry: the command, the place.
 * Exit: nothing; the command menu of the member is changed. */
/* @implements 0x005CEF72 ff7 WriteMenuCommand */
void WriteMenuCommand(u8 command, u8 menuPlace)
{
    int i;

    *(u8 *)((char *)workStats + menuPlace * 6 + 76) = command;
    *(u8 *)((char *)workStats + menuPlace * 6 + 79) = 0;
    *(u8 *)((char *)workStats + menuPlace * 6 + 77) = commandRecords[command].cursorAction;
    *(u8 *)((char *)workStats + menuPlace * 6 + 78) = commandRecords[command].targetFlags;
    for (i = 0; i < 16; i++) {
        if (command == collectedCommands[i].command) {
            *(u8 *)((char *)workStats + menuPlace * 6 + 80) = collectedCommands[i].level;
            *(u8 *)((char *)workStats + menuPlace * 6 + 81) = collectedCommands[i].bonusFlags;
            break;
        }
    }
}

/* WHAT IT DOES: Writes the list of spells into the magic list of the member.
 * HOW: Copies all 56 places, the empty ones too, whose costs are then read behind the end of
 *      the spells.
 * Entry: nothing.
 * Exit: nothing; the magic list of the member is set. */
/* @implements 0x005CF06C ff7 WriteSpellList */
void WriteSpellList(void)
{
    int place;

    for (place = 0; place < 56; place++) {
        WriteMagicEntry(collectedSpells[place].spell, place, collectedSpells[place].spell);
        *(u8 *)((char *)workStats + place * 8 + 266) = collectedSpells[place].allTargetUses;
        *(u8 *)((char *)workStats + place * 8 + 267) = collectedSpells[place].quadraCount;
        *(u8 *)((char *)workStats + place * 8 + 268) = collectedSpells[place].quadraLevel;
        *(u8 *)((char *)workStats + place * 8 + 271) = collectedSpells[place].bonusFlags;
    }
}

/* WHAT IT DOES: Puts a spell in the list of spells being put together, unless it is there.
 * HOW: Adds it at the end.
 * Entry: the spell.
 * Exit: nothing; the spell list may be changed. */
/* @implements 0x005CF12A ff7 CollectSpell */
void CollectSpell(u8 spell)
{
    int place;

    for (place = 0; place < 56; place++) {
        if (collectedSpells[place].spell == spell) {
            return;
        }
    }
    collectedSpells[collectedSpellCount].spell = spell;
    collectedSpellCount++;
}

/* WHAT IT DOES: Writes a spell, a summon or an enemy skill into the magic list of the member.
 * HOW: Takes the MP cost and the targets from the attack records.
 * Entry: the number shown in the list, the place, the number of the attack record.
 * Exit: nothing; the magic list of the member is changed. */
/* @implements 0x005CF187 ff7 WriteMagicEntry */
void WriteMagicEntry(u8 spell, u8 magicPlace, u8 attackId)
{
    *(u8 *)((char *)workStats + magicPlace * 8 + 264) = spell;
    *(u8 *)((char *)workStats + magicPlace * 8 + 265) = attackRecordCosts[attackId].mpCost;
    *(u8 *)((char *)workStats + magicPlace * 8 + 269) = attackRecordCosts[attackId].targetFlags;
}

/* WHAT IT DOES: Clears the working lists and loads the base values of a party member.
 * HOW: Empties the spells, summons, commands and linked actions, and sets all sums to 0. The
 *      base values are copied from the battle record, and the attack and defence values come
 *      from the equipment. The commands for attack and items are always there.
 * Entry: the place in the party, its battle record.
 * Exit: nothing; the working values and the record are set. */
/* @implements 0x005CF1F2 ff7 ResetStatWork */
void ResetStatWork(s8 member, PartyMemberStats *stats)
{
    int i;

    collectedCommandCount = 0;
    collectedSpellCount = 0;
    summonCommandState = 0;
    magicCommandState = summonCommandState;
    for (i = 0; i < 56; i++) {
        collectedSpells[i].spell = 255;
        collectedSpells[i].quadraLevel = 0;
        collectedSpells[i].quadraCount = 0;
        collectedSpells[i].allTargetUses = 0;
        collectedSpells[i].bonusFlags = 0;
    }
    for (i = 0; i < 96; i++) {
        *(u8 *)((char *)stats + i * 8 + 264) = 255;
        *(u8 *)((char *)stats + i * 8 + 268) = 0;
        *(u8 *)((char *)stats + i * 8 + 267) = 0;
        *(u8 *)((char *)stats + i * 8 + 266) = 0;
        *(u8 *)((char *)stats + i * 8 + 271) = 0;
    }
    for (i = 0; i < 16; i++) {
        summonQuadraLevels[i] = 0;
        summonQuadraCounts[i] = 0;
        summonUses[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        strengthPercent[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        strengthChange[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        collectedCommands[i].command = 255;
        collectedCommands[i].level = 0;
        collectedCommands[i].bonusFlags = 0;
    }
    for (i = 0; i < 16; i++) {
        *(u8 *)((char *)stats + i * 6 + 76) = 255;
        *(u8 *)((char *)stats + i * 6 + 79) = 1;
        *(u8 *)((char *)stats + i * 6 + 81) = 0;
    }
    for (i = 0; i < 8; i++) {
        *(u8 *)((char *)workStats + i * 3 + 38) = 0;
        *(u8 *)((char *)workStats + i * 3 + 37) = 0;
        *(u8 *)((char *)workStats + i * 3 + 36) = 0;
    }
    workStrength = workStats->strength;
    workVitality = workStats->vitality;
    workMagic = workStats->magic;
    workSpirit = workStats->spirit;
    workDexterity = workStats->dexterity;
    workLuck = workStats->luck;
    workMaxHp = workStats->maxHp;
    workMaxMp = workStats->maxMp;
    oldExpRate = workStats->expRate;
    oldCoverChance = workStats->coverChance;
    workStats->bonusFlags = 0;
    workAttack = GetEquipmentStrength(member, 0);
    workDefense = GetEquipmentStrength(member, 1);
    workMagicAttack = GetEquipmentStrength(member, 2);
    workMagicDefense = GetEquipmentStrength(member, 3);
    CollectCommand(1);
    CollectCommand(4);
    for (i = 0; i < 4; i++) {
        gilRateSum[i] = 0;
    }
    enemyAwaySum = 0;
    workStats->gilBonus = 0;
    workStats->enemyLureRate = 0;
    workStats->enemyAwayRate = 0;
    workStats->chocoboBonus = 0;
    workStats->preemptiveBonus = 0;
    backAttackGuard = 0;
}
