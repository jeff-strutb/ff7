#include "game.h"

/* WHAT IT DOES: Fills the battle records of the three party members from the saved characters.
 * HOW: For each place in use it finds the saved character with the same number and copies
 *      level, HP, MP, attack data and flags into the battle records. The three hit sounds of
 *      the weapon get a high bit from a mask. A long range materia clears the need to stand
 *      close. A character below 9 also gets its limit data. At the end it keeps the average
 *      dexterity of the party plus 50. When the arena is on, each saved character is copied
 *      aside as it is looked at. Each empty if (0) is a test the compiler left out: no code of
 *      it is left, only a gap in the order the registers are used.
 * Entry: none.
 * Exit: nothing; the mask of places in use, the actor records and the average are set. */
/* @implements 0x005CF5C0 ff7 SetupPartyActors */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetupPartyActors(void)
{
    int limitLevelHere;
    s16 sound;
    ArmourEvadeRecord *oneArmour;
    int theSoundBit;
    MemberWeaponData *weaponData;
    SavedCharacter *saved;
    int theCharacter;
    PartyBattleState *ownPartyState;
    BattleActor *battleActor;
    ActorTimers *theTimers;
    MemberBattleRecord *member;
    BattleWeapon *weapon;
    int count;
    int mySoundIndex;
    int savedIndexHeld;
    int slot;
    int curDexteritySum;

    curDexteritySum = 0;
    count = 0;
    partyActorMask = 0;
    for (slot = 0; slot < 3; slot++) {
        theTimers = &actorTimers[slot];
        ownPartyState = &partyActors[slot];
        weapon = &partyWeapons[slot];
        member = (MemberBattleRecord *)(slot * 0x440 + (int)memberBattleRecords);
        battleActor = &battleActors[slot];
        theCharacter = partyMembers[slot];
        shownActors[slot].character = 255;
        if (theCharacter != 255) {
            for (savedIndexHeld = 0; savedIndexHeld < 9; savedIndexHeld++) {
                saved = &characterRecords[savedIndexHeld];
                if (battleModeFlags & 0x40) {
                    memcpy(&arenaSavedCharacter, (const void *)(savedIndexHeld * 132 + (int)&characterRecords[0].character), 132);
                }
                if (saved->character == theCharacter) {
                    theSoundBit = 1;
                    theTimers->flags = 1;
                    theTimers->replacementActor = 255;
                    theTimers->sameKindNumber = 255;
                    shownActors[slot].character = theCharacter;
                    battleActor->kind = theCharacter;
                    battleActor->nameNumber = theCharacter + 16;
                    battleActor->level = saved->level;
                    battleActor->forcedIdleAnimation = 0;
                    battleActor->evadeAnimation = 8;
                    battleActor->hurtAnimation = 5;
                    battleActor->flags = 8;
                    ownPartyState->character = saved;
                    partyActorMask |= 1 << slot;
                    if (!(saved->row & 1)) {
                        battleActor->flags |= 0x40;
                    }
                    battleActor->hp = member->hp;
                    battleActor->mp = member->mp;
                    ownPartyState->startHp = battleActor->hp;
                    ownPartyState->lastMp = *(s16 *)&battleActor->mp;
                    CopyMemberStats(member, ownPartyState, battleActor);
                    battleActor->backDamageRate = 16;
                    battleActor->statuses = saved->statusFlags & 0x30;
                    battleActor->previousStatuses = 0;
                    theTimers->statusImmunity = member->statusImmunity;
                    weaponData = (MemberWeaponData *)((int)member + 0x408);
                    weapon->targetFlags = weaponData->targetFlags;
                    weapon->effectNumber = weaponData->effectNumber;
                    weapon->damageFormula = weaponData->damageFormula;
                    weapon->accuracy = weaponData->accuracy;
                    weapon->impactEffect = weaponData->impactEffect;
                    weapon->criticalBonus = weaponData->criticalBonus;
                    weapon->elements = weaponData->elements | member->attackElements;
                    weapon->camera = weaponData->camera;
                    weapon->attackFlags = weaponData->attackFlags;
                    weapon->attackStatuses = member->attackStatuses;
                    oneArmour = (ArmourEvadeRecord *)(saved->armor * 36 + (int)armorRecords);
                    battleActor->evade = oneArmour->evade;
                    battleActor->magicEvade = oneArmour->magicEvade;
                    ApplyAccessoryStatuses(slot, saved->accessory);
                    battleActor->stolenGil = 0;
                    battleActor->stolenItem = 0xffff;
                    for (mySoundIndex = 0; mySoundIndex < 3; mySoundIndex++) {
                        sound = *(u8 *)((char *)weaponData + mySoundIndex + 36);
                        if (weaponData->highSoundMask & theSoundBit) {
                            sound |= 0x100;
                        }
                        *(s16 *)((char *)weapon + mySoundIndex * 2 + 8) = sound;
                        theSoundBit *= 2;
                    }
                    theTimers->flags &= 0xfd;
                    if (member->materiaFlags & 4) {
                        weapon->targetFlags &= 0xdf;
                    }
                    if (!(weapon->targetFlags & 0x20)) {
                        theTimers->flags |= 2;
                    }
                    theTimers->gauge = 0;
                    member->clearedFlags = 0;
                    member->turnGauge = 0;
                    member->barrierGauge = 0;
                    member->magicBarrierGauge = 0;
                    member->limitGauge = 0;
                    member->limitLevel = 1;
                    ownPartyState->limitLevel = 255;
                    if (theCharacter < 9) {
                        limitLevelHere = saved->limitLevel;
                        if (limitLevelHere >= 1 && limitLevelHere <= 4) {
                            limitLevelHere--;
                            ownPartyState->limitGauge = saved->limitGauge;
                            ownPartyState->shownLimitGauge = *(u16 *)&ownPartyState->limitGauge;
                            ownPartyState->limitLevel = limitLevelHere;
                            ownPartyState->limitGaugeDivider = *(int *)((char *)characterGrowth + theCharacter * 56 + limitLevelHere * 4 + 30);
                            member->limitGauge = *(u16 *)&ownPartyState->limitGauge * 256;
                            member->limitLevel = saved->limitLevel;
                            SetupMemberLimitMenu(theCharacter, saved->limitsLearned, (MemberLimitList *)((int)member + 172));
                        }
                    }
                    if (0) {
                        /* left out by the compiler */
                    }
                    battleActor->flags |= 8;
                    if (!battleActor->hp) {
                        battleActor->statuses |= 1;
                    }
                    SetupMemberMenuTargets(slot);
                    SetupAttackCommand(slot);
                    if (*(u16 *)&ownPartyState->limitGauge == 255) {
                        ReadyLimitCommand(slot);
                        *(u16 *)((char *)actorTimers + slot * 68 + 8) &= 0xfffe;
                    }
                    if (battleActor->statuses) {
                        QueueStatusRefresh(slot);
                    }
                    ownPartyState->knownEnemySkills = GetKnownEnemySkills(saved);
                    ownPartyState->firstEnemySkills = ownPartyState->knownEnemySkills;
                    curDexteritySum += saved->dexterity;
                    count++;
                    break;
                }
            }
        }
    }
    if (count) {
        partySpeedBase = (curDexteritySum + count + (-1)) / count + 50;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Brings the battle records of the party up to date for the next battle of a row.
 * HOW: Takes level, HP and MP from the saved characters and the attack data from the member's
 *      battle values, then does the accessory, the command menu and the first command again. In
 *      the arena the penalties of the reels are given too.
 * Entry: none.
 * Exit: nothing; the records of the party are changed. */
/* @implements 0x005CFB65 ff7 RefreshPartyBetweenBattles */
void RefreshPartyBetweenBattles(void)
{
    MemberWeaponElements *weaponData;
    SavedCharacter *saved;
    int theCharacter;
    PartyBattleState *ownPartyState;
    BattleActor *battleActor;
    ActorTimers *theTimers;
    MemberBattleRecord *member;
    BattleWeapon *myWeapon;
    int savedSlot;
    int place;

    for (place = 0; place < 3; place++) {
        theTimers = &actorTimers[place];
        ownPartyState = &partyActors[place];
        myWeapon = &partyWeapons[place];
        member = (MemberBattleRecord *)(place * 0x440 + (int)memberBattleRecords);
        battleActor = &battleActors[place];
        theCharacter = partyMembers[place];
        if (theCharacter != 255) {
            for (savedSlot = 0; savedSlot < 9; savedSlot++) {
                saved = &characterRecords[savedSlot];
                if (saved->character == theCharacter) {
                    battleActor->level = saved->level;
                    battleActor->hp = saved->hp;
                    battleActor->mp = *(s16 *)&saved->mp;
                    theTimers->shownHp = battleActor->hp;
                    theTimers->shownMp = *(s16 *)&battleActor->mp;
                    CopyMemberStats(member, ownPartyState, battleActor);
                    theTimers->statusImmunity = member->statusImmunity;
                    weaponData = (MemberWeaponElements *)((int)member + 0x408);
                    myWeapon->elements = weaponData->elements | member->attackElements;
                    myWeapon->attackStatuses = member->attackStatuses;
                    myWeapon->accuracy = member->weaponAccuracy;
                    myWeapon->targetFlags = member->weaponTargetFlags;
                    theTimers->flags &= 0xfd;
                    if (member->materiaFlags & 4) {
                        myWeapon->targetFlags &= 0xdf;
                    }
                    if (!(myWeapon->targetFlags & 0x20)) {
                        theTimers->flags |= 2;
                    }
                    ApplyAccessoryStatuses(place, saved->accessory);
                    SetupMemberMenuTargets(place);
                    SetupAttackCommand(place);
                    if (!ApplyArenaHandicaps(place)) {
                        QueueStatusRefresh(place);
                    }
                    break;
                }
            }
        }
    }
}

/* WHAT IT DOES: Runs the start scripts of the party members.
 * HOW: Leaves out empty places and the dead.
 * Entry: none.
 * Exit: nothing; the scripts have run. */
/* @implements 0x005CFD80 ff7 RunPartyStartScripts */
void RunPartyStartScripts(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (shownActors[member].character != -1 && !(battleActors[member].statuses & 1)) {
            RunActorAiScript(member, 0, 0);
        }
    }
}

/* WHAT IT DOES: Sets for each command and spell of a member which targets it can have.
 * HOW: A command without target rules of its own takes those of the weapon. The four sword
 *      skills never run out. A command of kind 7 no longer needs its approach when the member
 *      hits from afar; joined with All it can go for all targets, and Steal and Mug then stay
 *      on one side. The number of columns of the menu follows the last command in use. A spell
 *      that cannot aim at several targets loses its uses of All.
 * Entry: the party member.
 * Exit: nothing; the member's menu is changed. */
/* @implements 0x005CFDD7 ff7 SetupMemberMenuTargets */
void SetupMemberMenuTargets(int member)
{
    int spellFlags;
    int attack;
    int thisTargetRules;
    int entry;
    int weaponAddress;
    MemberCommandMenu *menu;

    menu = (MemberCommandMenu *)(member * 0x440 + (int)memberBattleRecords);
    weaponAddress = member * 24 + (int)&partyWeapons[0].targetFlags;
    menu->commandColumns = 1;
    for (entry = 0; entry < 16; entry++) {
        thisTargetRules = 255;
        if (*(u8 *)((char *)menu + entry * 6 + 76) != 255) {
            thisTargetRules = commandRecords[*(u8 *)((char *)menu + entry * 6 + 76)].targetFlags;
            if (thisTargetRules == 255) {
                thisTargetRules = partyWeapons[member].targetFlags;
            }
            switch (*(u8 *)((char *)menu + entry * 6 + 76)) {
            case 24:
            case 25:
            case 26:
            case 27:
                *(u8 *)((char *)menu + entry * 6 + 80) = 255;
            }
            if (*(u8 *)((char *)menu + entry * 6 + 77) == 7) {
                if (actorTimers[member].flags & 2) {
                    *(u8 *)((char *)menu + entry * 6 + 77) = 0;
                }
                if (*(u8 *)((char *)menu + entry * 6 + 80) && *(u8 *)((char *)menu + entry * 6 + 76) != 25) {
                    thisTargetRules |= 0xc;
                }
                switch (*(u8 *)((char *)menu + entry * 6 + 76)) {
                case 5:
                case 17:
                    thisTargetRules |= 0x10;
                    if (*(u8 *)((char *)menu + entry * 6 + 80)) {
                        *(u8 *)((char *)menu + entry * 6 + 77) = 0;
                    }
                }
            }
            menu->commandColumns = entry / 4 + 1;
        }
        *(u8 *)((char *)menu + entry * 6 + 78) = thisTargetRules;
    }
    for (entry = 0; entry < 96; entry++) {
        attack = *(u8 *)((char *)menu + entry * 8 + 264);
        if (attack != 255) {
            if (entry >= 72) {
                attack += 72;
            } else if (entry >= 56) {
                attack += 56;
            }
            if (entry < 56) {
                spellFlags = attackRecordCosts[attack].targetFlags;
                if (!(spellFlags & 8)) {
                    *(u8 *)((char *)menu + entry * 8 + 266) = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Shuts all but the first command of the battle menu for the final duel.
 * HOW: Empties the other three commands of the first column and sets the menu to one column.
 * Entry: the party member.
 * Exit: nothing; the menu is changed. */
/* @implements 0x005D0007 ff7 LimitMenuToFirstCommand */
void LimitMenuToFirstCommand(int member)
{
    int entry;
    DuelCommandMenu *menu;

    menu = (DuelCommandMenu *)(member * 0x440 + (int)memberBattleRecords);
    menu->commandColumns = 1;
    for (entry = 1; entry < 4; entry++) {
        *(u8 *)((char *)menu + entry * 6 + 76) = 255;
        *(u8 *)((char *)menu + entry * 6 + 77) = 0;
        *(u8 *)((char *)menu + entry * 6 + 78) = 0;
        *(u8 *)((char *)menu + entry * 6 + 79) = 3;
        *(u8 *)((char *)menu + entry * 6 + 80) = 0;
        *(u8 *)((char *)menu + entry * 6 + 81) = 0;
    }
}

/* WHAT IT DOES: Fills in which of the three limit breaks of the chosen level a member can use.
 * HOW: Looks each one up among the twelve limits of the character. A learned one gets its
 *      target rules; they are counted.
 * Entry: the character, the mask of learned limits and the member's limit list.
 * Exit: nothing; the limit list is changed. */
/* @implements 0x005D0097 ff7 SetupMemberLimitMenu */
void SetupMemberLimitMenu(int character, int learnedMask, MemberLimitList *limitList)
{
    int place;
    int count;
    int slot;

    count = 0;
    for (slot = 0; slot < 3; slot++) {
        if (*(u8 *)((char *)limitList + slot) != 255) {
            for (place = 0; place < 12; place++) {
                if (GetCharacterLimitAttack(character, place) == *(u8 *)((char *)limitList + slot)) {
                    break;
                }
            }
            if (learnedMask & 1 << place) {
                *(u8 *)((char *)limitList + slot + 3) = limitList[slot].targetFlags;
                count++;
            }
        }
    }
    limitList->clearedValue = 0;
    limitList->learnedCount = count;
}

/* WHAT IT DOES: Gives the enemy skills a saved character has learned.
 * HOW: Joins the masks of all Enemy Skill materia in the eight places of the weapon and the
 *      eight of the armour.
 * Entry: the saved character.
 * Exit: the mask of the skills; the highest bit is set when there is such a materia. */
/* @implements 0x005D0157 ff7 GetKnownEnemySkills */
int GetKnownEnemySkills(SavedCharacter *savedMember)
{
    int place;
    int knownSkills;

    knownSkills = 0;
    for (place = 0; place < 8; place++) {
        knownSkills |= GetMateriaEnemySkills(*(int *)((char *)savedMember + place * 4 + 64));
        knownSkills |= GetMateriaEnemySkills(*(int *)((char *)savedMember + place * 4 + 96));
    }
    return knownSkills;
}

/* WHAT IT DOES: Gives the enemy skills that one materia holds.
 * HOW: An Enemy Skill materia keeps its mask where others keep their AP. The highest bit is set
 *      to show that there is one.
 * Entry: the materia: its number in the low byte, its AP above.
 * Exit: the mask, or 0 for any other materia. */
/* @implements 0x005D01BB ff7 GetMateriaEnemySkills */
int GetMateriaEnemySkills(int materia)
{
    int materiaNumber;
    int skills;

    skills = 0;
    materiaNumber = materia & 0xff;
    if (materiaNumber != 255 && (materiaRecords[materiaNumber].materiaType & 0xf) == 7) {
        skills = (u32)materia >> 8 | ~0x7fffffff;
    }
    return skills;
}

/* WHAT IT DOES: Gives a party member the statuses of its accessory.
 * HOW: First takes away what the last accessory gave. Effect 0 is haste, 1 berserk, 2 a death
 *      sentence, 3 reflect and 6 both barriers. All but the barriers are also made proof
 *      against change.
 * Entry: the party member and the accessory, 255 for none.
 * Exit: nothing; statuses, immunity and the special effect are set. */
/* @implements 0x005D0207 ff7 ApplyAccessoryStatuses */
void ApplyAccessoryStatuses(int member, int accessory)
{
    PartyBattleState *partyState;
    int *curStatuses;
    ActorTimers *timers;
    AccessoryEffectRecord *record;

    timers = &actorTimers[member];
    partyState = &partyActors[member];
    curStatuses = (int *)(member * 104 + (int)&battleActors[0].statuses);
    *curStatuses &= ~partyState->accessoryStatuses;
    timers->statusImmunity &= ~partyState->accessoryStatuses;
    partyState->accessoryStatuses = 0;
    timers->accessoryEffect = 255;
    if (accessory != 255) {
        record = (AccessoryEffectRecord *)(accessory * 16 + (int)accessoryRecords);
        timers->accessoryEffect = record->specialEffect;
        switch (timers->accessoryEffect) {
        case 0:
            *curStatuses |= 0x100;
            timers->statusImmunity |= 0x100;
            partyState->accessoryStatuses |= 0x100;
            break;
        case 1:
            *curStatuses |= 0x800000;
            timers->statusImmunity |= 0x800000;
            partyState->accessoryStatuses |= 0x800000;
            break;
        case 2:
            *curStatuses |= 0x200000;
            timers->statusImmunity |= 0x200000;
            partyState->accessoryStatuses |= 0x200000;
            timers->deathTimer = 255;
            break;
        case 3:
            *curStatuses |= 0x40000;
            timers->statusImmunity |= 0x40000;
            partyState->accessoryStatuses |= 0x40000;
            break;
        case 6:
            *curStatuses |= 0x30000;
            partyState->accessoryStatuses |= 0x30000;
        }
    }
}

/* WHAT IT DOES: Gives a party member what the reels of the arena have brought.
 * HOW: Lifts a death sentence. One bit gives back half of the most HP. Four others each give a
 *      status, unless the member is safe from it, and an event for the picture.
 * Entry: the party member.
 * Exit: 1 when a status bit was set on the reels, else 0. */
/* @implements 0x005D03D3 ff7 ApplyArenaHandicaps */
int ApplyArenaHandicaps(int member)
{
    int safeStatuses;
    int index;
    int changed;

    safeStatuses = actorTimers[member].statusImmunity;
    changed = 0;
    battleActors[member].statuses &= ~0x200000;
    if (actorTimers[member].flags & 8) {
        safeStatuses |= 0x800;
    }
    if (arenaHandicaps & 0x10) {
        battleActors[member].hp += (u32)battleActors[member].maxHp >> 1;
        if ((u32)battleActors[member].hp > (u32)battleActors[member].maxHp) {
            battleActors[member].hp = battleActors[member].maxHp;
        }
        QueueBattleEvent(2, member, 23, 0);
    }
    for (index = 0; index < 4; index++) {
        if (arenaHandicaps & 1 << index) {
            battleActors[member].statuses |= arenaHandicapStatuses[index] & ~safeStatuses;
            QueueBattleEvent(2, member, 23, arenaHandicapEvents[index]);
            changed = 1;
        }
    }
    return changed;
}

/* WHAT IT DOES: Copies the battle values of a party member into its actor record and sets its
 *      limits.
 * HOW: The attack value is at least 1. The materia that lets HP and MP change places also swaps
 *      the limits: 999 HP and 9999 MP in place of 9999 and 999.
 * Entry: the member's battle values, the party record and the actor record.
 * Exit: nothing; the last two are changed. */
/* @implements 0x005D052D ff7 CopyMemberStats */
void CopyMemberStats(MemberBattleRecord *memberRecord, PartyBattleState *partyState, BattleActor *actor)
{
    actor->speed = memberRecord->dexterity;
    actor->luck = memberRecord->luck;
    actor->maxHp = memberRecord->maxHp;
    actor->maxMp = memberRecord->maxMp;
    actor->attack = memberRecord->attack;
    actor->magicAttack = memberRecord->magicAttack;
    actor->defense = memberRecord->defense;
    actor->magicDefense = memberRecord->magicDefense;
    if (!actor->attack) {
        actor->attack = 1;
    }
    partyState->baseMaxHp = actor->maxHp;
    partyState->baseMaxMp = *(s16 *)&actor->maxMp;
    if (memberRecord->materiaFlags & 8) {
        partyState->hpLimit = 999;
        partyState->mpLimit = 0x270f;
    } else {
        partyState->hpLimit = 0x270f;
        partyState->mpLimit = 999;
    }
}
