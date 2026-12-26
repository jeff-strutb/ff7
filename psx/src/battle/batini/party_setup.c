/* The party's battle records: filled from the saved characters, and brought up to date between battles. */
#include "ff7.h"
#include "../battle_records.h"

#define FULL_LIMIT 255
#define ENEMY_SKILL 7                   /* the kind of that materia */
#define ALREADY_LEFT 1
#define STRIKES_FAR 2
#define SHORT_RANGE 0x20                /* targetFlags */
#define EMPTY_GROWTH 38                 /* the error of a character without limits */
#define LIST_LINES 96
#define FIRST_SUMMON 56
#define FIRST_ENEMY_SKILL 72

extern SceneView sceneView;
extern u8 arenaHandicaps;
extern const s32 arenaStatuses[];
extern const s32 arenaHandicapEvents[];

extern void BattleErrorSet(s32 error);
extern s32 GetCharacterLimitAttack(s32 character, s32 place);
extern void SetupAttackCommand(s32 member);
extern void ReadyLimitCommand(s32 member);
extern void RunActorAiScript(s32 unit, s32 script, s32 event);
extern void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value);
extern void QueueStatusRefresh(s32 unit);
void SetupMemberMenuTargets(s32 member);
void SetupMemberLimitMenu(s32 character, s32 learned, Limits *limits);
s32 GetKnownEnemySkills(SavedCharacter *saved);
void ApplyAccessoryStatuses(s32 member, s32 accessory);
s32 ApplyArenaHandicaps(s32 member);
void CopyMemberStats(Member *member, PartyWork *work, BattleActor *actor);

/*
 * @routine batini 801B08C0 SetupPartyActors
 * WHAT IT DOES: Fills the battle records of the party from the saved characters.
 * HOW: For each filled place it looks for the character's record and copies level, HP, MP, weapon, armour and
 *      limits. The speed that all time steps are measured by is the party's average dexterity plus 50. In
 *      the arena the character is set aside as it is now, to be given back afterwards.
 * Entry: nothing. Exit: nothing.
 */
void SetupPartyActors(void)
{
    ActorTimers *timers;
    PartyWork *work;
    WeaponInUse *used;
    Member *member;
    BattleActor *actor;
    SavedCharacter *saved;
    Weapon *weapon;
    Armor *armor;
    s32 character;
    s32 i;
    s32 dexterity;
    s32 count;
    s32 rounded;
    s32 bit;
    s32 level;
    s32 sound;
    s32 j;
    s32 k;

    dexterity = 0;
    count = 0;
    battleScriptVars.partyActorMask = 0;
    for (i = 0; i < PARTY; i++) {
        timers = &battleWork.actorTimers[i];
        work = &battleWork.partyActors[i];
        used = &battleWork.partyWeapons[i];
        member = &memberBattleRecords[i];
        actor = &battleScriptVars.battleActors[i];
        character = savedGame.partyMembers[i];
        sceneView.view.shownActors[i].character = -1;
        if (character != NOBODY) {
            for (j = 0; j < CHARACTERS; j++) {
                saved = &savedGame.characterRecords[j];
                if (sceneView.view.battleModeFlags & IN_ARENA) {
                    arenaSavedCharacter = *saved;
                }
                if (saved->character == character) {
                    bit = 1;
                    timers->flags = ALREADY_LEFT;
                    timers->standIn = NOBODY;
                    timers->sameKindNumber = NOBODY;
                    sceneView.view.shownActors[i].character = character;
                    actor->kind = character;
                    actor->nameNumber = character + 16;
                    actor->level = saved->level;
                    actor->forcedIdleAnimation = 0;
                    actor->defaultReaction = 8;
                    actor->hurtAnimation = 5;
                    actor->flags = 8;
                    work->character = saved;
                    battleScriptVars.partyActorMask |= 1 << i;
                    if (!(saved->row & 1)) {
                        actor->flags |= 0x40;
                    }
                    actor->hp = member->hp;
                    actor->mp = member->mp;
                    work->lastHp = actor->hp;
                    work->lastMp = actor->mp;
                    CopyMemberStats(member, work, actor);
                    actor->backDamageRate = 16;
                    actor->statuses = saved->statusFlags & (SAD | FURIOUS);
                    actor->previousStatuses = 0;
                    timers->statusImmunity = member->resistedStatuses;
                    weapon = &member->weapon;
                    used->targetFlags = weapon->targetFlags;
                    used->effect = weapon->effect;
                    used->formula = weapon->formula;
                    used->accuracy = weapon->accuracy;
                    used->impact = weapon->impact;
                    used->criticalBonus = weapon->criticalBonus;
                    used->elements = weapon->elements | member->attackElements;
                    used->camera = weapon->camera;
                    used->special = weapon->special;
                    used->statuses = member->attackStatuses;
                    armor = &armorRecords[saved->armor];
                    actor->evade = armor->evade;
                    actor->magicEvade = armor->magicEvade;
                    ApplyAccessoryStatuses(i, saved->accessory);
                    actor->stolenGil = 0;
                    actor->stolenItem = NOTHING;
                    for (k = 0; k < 3; k++) {
                        sound = weapon->sounds[k];
                        if (weapon->highSounds & bit) {
                            sound |= 0x100;
                        }
                        used->sounds[k] = sound;
                        bit *= 2;
                    }
                    timers->flags &= 0xFD;
                    if (member->flags & 4) {
                        used->targetFlags &= 0xDF;
                    }
                    if (!(used->targetFlags & SHORT_RANGE)) {
                        timers->flags |= STRIKES_FAR;
                    }
                    timers->gauge = 0;
                    member->clearedPart = 0;
                    member->turnGauge = 0;
                    member->deathTime = 0;
                    member->stoneTime = 0;
                    member->limitGauge = 0;
                    member->limitLevel = 1;
                    work->limitLevel = NOBODY;
                    if (character < PLAYABLE) {
                        level = saved->limitLevel;
                        if (level >= 1 && level <= 4) {
                            level--;
                            work->limitGauge = saved->limitGauge;
                            work->shownLimitGauge = work->limitGauge;
                            work->limitLevel = level;
                            work->limitDivisor = characterGrowth[character].limitDivisors[level];
                            member->limitGauge = work->limitGauge << 8;
                            member->limitLevel = saved->limitLevel;
                            SetupMemberLimitMenu(character, saved->limitsLearned, &member->limits);
                            if (!work->limitDivisor) {
                                BattleErrorSet(EMPTY_GROWTH);
                            }
                        } else {
                            BattleErrorSet(EMPTY_GROWTH);
                        }
                    }
                    actor->flags |= 8;
                    if (!actor->hp) {
                        actor->statuses |= DEAD;
                    }
                    SetupMemberMenuTargets(i);
                    SetupAttackCommand(i);
                    if (work->limitGauge == FULL_LIMIT) {
                        ReadyLimitCommand(i);
                        battleWork.actorTimers[i].gaugeFlags &= 0xFFFE;
                    }
                    if (actor->statuses) {
                        QueueStatusRefresh(i);
                    }
                    work->knownEnemySkills = GetKnownEnemySkills(saved);
                    work->firstEnemySkills = work->knownEnemySkills;
                    dexterity += saved->dexterity;
                    count++;
                    break;
                }
            }
        }
    }
    if (count) {
        rounded = dexterity - 1;
        battleWork.partySpeedBase = (rounded + count) / count + 50;
    }
}

/*
 * @routine batini 801B0F08 RefreshPartyBetweenBattles
 * WHAT IT DOES: Brings the party's battle records up to date for the next battle of a row.
 * HOW: Takes level, HP, MP and the values that a handicap may have changed. A handicap that brings a status
 *      asks for the refresh itself, so it is only asked for here when there is none.
 * Entry: nothing. Exit: nothing.
 */
void RefreshPartyBetweenBattles(void)
{
    ActorTimers *timers;
    PartyWork *work;
    WeaponInUse *used;
    Member *member;
    BattleActor *actor;
    SavedCharacter *saved;
    s32 character;
    s32 i;
    s32 j;

    for (i = 0; i < PARTY; i++) {
        timers = &battleWork.actorTimers[i];
        work = &battleWork.partyActors[i];
        used = &battleWork.partyWeapons[i];
        member = &memberBattleRecords[i];
        actor = &battleScriptVars.battleActors[i];
        character = savedGame.partyMembers[i];
        if (character != NOBODY) {
            for (j = 0; j < CHARACTERS; j++) {
                saved = &savedGame.characterRecords[j];
                if (saved->character == character) {
                    actor->level = saved->level;
                    actor->hp = saved->hp;
                    actor->mp = saved->mp;
                    timers->shownHp = actor->hp;
                    timers->shownMp = actor->mp;
                    CopyMemberStats(member, work, actor);
                    timers->statusImmunity = member->resistedStatuses;
                    used->elements = member->weapon.elements | member->attackElements;
                    used->statuses = member->attackStatuses;
                    used->accuracy = member->weapon.accuracy;
                    used->targetFlags = member->weapon.targetFlags;
                    timers->flags &= 0xFD;
                    if (member->flags & 4) {
                        used->targetFlags &= 0xDF;
                    }
                    if (!(used->targetFlags & SHORT_RANGE)) {
                        timers->flags |= STRIKES_FAR;
                    }
                    ApplyAccessoryStatuses(i, saved->accessory);
                    SetupMemberMenuTargets(i);
                    SetupAttackCommand(i);
                    if (!ApplyArenaHandicaps(i)) {
                        QueueStatusRefresh(i);
                    }
                    break;
                }
            }
        }
    }
}

/*
 * @routine batini 801B1120 RunPartyStartScripts
 * WHAT IT DOES: Runs the start scripts of the party.
 * HOW: Only of members that are there and alive.
 * Entry: nothing. Exit: nothing.
 */
void RunPartyStartScripts(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (sceneView.view.shownActors[i].character != -1 && !(battleScriptVars.battleActors[i].statuses & DEAD)) {
            RunActorAiScript(i, 0, 0);
        }
    }
}

/*
 * @routine batini 801B11BC SetupMemberMenuTargets
 * WHAT IT DOES: Says for each command of a member what it can be aimed at, and takes All from spells that
 *      cannot have it.
 * HOW: A command without targets of its own takes those of the weapon. Slash-All and the like open no
 *      choice of a target; nor does an attack that strikes far off. The menu gets a column for each four
 *      commands.
 * Entry: the member. Exit: nothing.
 */
void SetupMemberMenuTargets(s32 number)
{
    Member *member;
    s32 targets;
    s32 id;
    s32 i;

    member = &memberBattleRecords[number];
    member->commandColumns = 1;
    for (i = 0; i < 16; i++) {
        targets = NOBODY;
        if (member->commands[i].id != NOBODY) {
            targets = commandRecords[member->commands[i].id].targetFlags;
            if (targets == NOBODY) {
                targets = battleWork.partyWeapons[number].targetFlags;
            }
            switch (member->commands[i].id) {
            case 24:
            case 25:
            case 26:
            case 27:
                member->commands[i].allUses = NOBODY;
                break;
            }
            if (member->commands[i].menu == 7) {
                if (battleWork.actorTimers[number].flags & STRIKES_FAR) {
                    member->commands[i].menu = 0;
                }
                if (member->commands[i].allUses && member->commands[i].id != 25) {
                    targets |= 0xC;
                }
                switch (member->commands[i].id) {
                case 5:
                case 17:
                    targets |= 0x10;
                    if (member->commands[i].allUses) {
                        member->commands[i].menu = 0;
                    }
                    break;
                }
            }
            member->commandColumns = i / 4 + 1;
        }
        member->commands[i].targetFlags = targets;
    }
    for (i = 0; i < LIST_LINES; i++) {
        id = member->spells[i].id;
        if (id != NOBODY) {
            if (i >= FIRST_ENEMY_SKILL) {
                id += FIRST_ENEMY_SKILL;
            } else if (i >= FIRST_SUMMON) {
                id += FIRST_SUMMON;
            }
            if (i < FIRST_SUMMON) {
                if (!(attackRecords[id].targetFlags & 8)) {
                    member->spells[i].uses = 0;
                }
            }
        }
    }
}

/*
 * @routine batini 801B137C LimitMenuToFirstCommand
 * WHAT IT DOES: Leaves a member nothing but the first command, for the last duel.
 * HOW: Empties the three below it.
 * Entry: the member. Exit: nothing.
 */
void LimitMenuToFirstCommand(s32 number)
{
    Member *member;
    s32 i;

    member = &memberBattleRecords[number];
    member->commandColumns = 1;
    for (i = 1; i < 4; i++) {
        member->commands[i].id = NOBODY;
        member->commands[i].menu = 0;
        member->commands[i].targetFlags = 0;
        member->commands[i].lock = 3;
        member->commands[i].allUses = 0;
        member->commands[i].link = 0;
    }
}

/*
 * @routine batini 801B13DC SetupMemberLimitMenu
 * WHAT IT DOES: Opens the limits of the present level that a character has learned.
 * HOW: Looks each one up among the twelve of the character; its place there is its bit.
 * Entry: the character, a bit for each limit it knows, the limits of its menu. Exit: nothing.
 */
void SetupMemberLimitMenu(s32 character, s32 learned, Limits *limits)
{
    s32 count;
    s32 i;
    s32 j;

    count = 0;
    for (i = 0; i < 3; i++) {
        if (limits->ids[i] != NOBODY) {
            for (j = 0; j < LIMITS; j++) {
                if (GetCharacterLimitAttack(character, j) == limits->ids[i]) {
                    break;
                }
            }
            if (j == LIMITS) {
                BattleErrorSet(EMPTY_GROWTH);
            } else if (learned & 1 << j) {
                count++;
                limits->targetFlags[i] = limits->attacks[i].targetFlags;
            }
        }
    }
    limits->clearedPart = 0;
    limits->count = count;
}

/*
 * @routine batini 801B14E8 GetMateriaEnemySkills
 * WHAT IT DOES: Gives the enemy skills that one materia holds.
 * HOW: They stand where other materia keep their AP. The top bit says that there is such a materia.
 * Entry: the materia with its AP. Exit: a bit for each skill; 0 for materia of another kind.
 */
s32 GetMateriaEnemySkills(s32 materia)
{
    s32 skills;
    s32 number;

    skills = 0;
    number = materia & 0xFF;
    if (number != NOBODY && (materia_records[number].kind & 0xF) == ENEMY_SKILL) {
        skills = (u32)materia >> 8 | 0x80000000;
    }
    return skills;
}

/*
 * @routine batini 801B1530 GetKnownEnemySkills
 * WHAT IT DOES: Gives all the enemy skills a character knows.
 * HOW: Joins those of the materia in its weapon and armour.
 * Entry: the character's record. Exit: a bit for each skill, the top bit when it has the materia.
 */
s32 GetKnownEnemySkills(SavedCharacter *saved)
{
    s32 skills;
    s32 i;

    skills = 0;
    for (i = 0; i < 8; i++) {
        skills |= GetMateriaEnemySkills(saved->weaponMateria[i]);
        skills |= GetMateriaEnemySkills(saved->armorMateria[i]);
    }
    return skills;
}

/*
 * @routine batini 801B1598 ApplyAccessoryStatuses
 * WHAT IT DOES: Gives a member the statuses that its accessory keeps up.
 * HOW: Takes away those of the accessory before. The statuses are also made immune, so that nothing can end
 *      or renew them; not so the two barriers.
 * Entry: the member, the accessory or NOBODY. Exit: nothing.
 */
void ApplyAccessoryStatuses(s32 member, s32 accessory)
{
    ActorTimers *timers;
    PartyWork *work;
    BattleActor *actor;

    timers = &battleWork.actorTimers[member];
    work = &battleWork.partyActors[member];
    actor = &battleScriptVars.battleActors[member];
    actor->statuses &= ~work->accessoryStatuses;
    timers->statusImmunity &= ~work->accessoryStatuses;
    work->accessoryStatuses = 0;
    timers->accessoryEffect = NOBODY;
    if (accessory != NOBODY) {
        timers->accessoryEffect = accessoryRecords[accessory].effect;
        switch (timers->accessoryEffect) {
        case 0:
            actor->statuses |= HASTED;
            timers->statusImmunity |= HASTED;
            work->accessoryStatuses |= HASTED;
            break;
        case 1:
            actor->statuses |= BERSERK;
            timers->statusImmunity |= BERSERK;
            work->accessoryStatuses |= BERSERK;
            break;
        case 2:
            actor->statuses |= DEATH_SENTENCE;
            timers->statusImmunity |= DEATH_SENTENCE;
            work->accessoryStatuses |= DEATH_SENTENCE;
            timers->statusTimers[2] = 255;
            break;
        case 3:
            actor->statuses |= REFLECT;
            timers->statusImmunity |= REFLECT;
            work->accessoryStatuses |= REFLECT;
            break;
        case 6:
            actor->statuses |= BARRIER | MAGIC_BARRIER;
            work->accessoryStatuses |= BARRIER | MAGIC_BARRIER;
            break;
        }
    }
}

/*
 * @routine batini 801B1734 ApplyArenaHandicaps
 * WHAT IT DOES: Does to a member what the arena's reels have brought for the next battle.
 * HOW: Half of the HP come back, or a status begins, unless the member is immune to it. A member that changed
 *      its form cannot become a frog.
 * Entry: the member; arenaHandicaps holds what the reels brought. Exit: 1 when a status was asked for.
 */
s32 ApplyArenaHandicaps(s32 member)
{
    s32 immunity;
    s32 begins;
    s32 i;

    immunity = battleWork.actorTimers[member].statusImmunity;
    begins = 0;
    battleScriptVars.battleActors[member].statuses &= ~DEATH_SENTENCE;
    if (battleWork.actorTimers[member].flags & 8) {
        immunity |= FROG;
    }
    if (arenaHandicaps & 0x10) {
        battleScriptVars.battleActors[member].hp += battleScriptVars.battleActors[member].maxHp >> 1;
        if (battleScriptVars.battleActors[member].hp > battleScriptVars.battleActors[member].maxHp) {
            battleScriptVars.battleActors[member].hp = battleScriptVars.battleActors[member].maxHp;
        }
        QueueBattleEvent(TO_RULES, member, 23, 0);
    }
    for (i = 0; i < 4; i++) {
        if (arenaHandicaps & 1 << i) {
            battleScriptVars.battleActors[member].statuses |= arenaStatuses[i] & ~immunity;
            QueueBattleEvent(TO_RULES, member, 23, arenaHandicapEvents[i]);
            begins = 1;
        }
    }
    return begins;
}

/*
 * @routine batini 801B18F8 CopyMemberStats
 * WHAT IT DOES: Copies a member's worked-out values into its battle records.
 * HOW: An attack of 0 counts as 1. The limits of HP and MP are 9999 and 999, changed over for one who wears
 *      the materia that changes them.
 * Entry: the values, the two records. Exit: nothing.
 */
void CopyMemberStats(Member *member, PartyWork *work, BattleActor *actor)
{
    actor->speed = member->dexterity;
    actor->luck = member->luck;
    actor->maxHp = member->maxHp;
    actor->maxMp = member->maxMp;
    actor->attack = member->attack;
    actor->magicAttack = member->magicAttack;
    actor->defense = member->defense;
    actor->magicDefense = member->magicDefense;
    if (!actor->attack) {
        actor->attack = 1;
    }
    work->baseMaxHp = actor->maxHp;
    work->baseMaxMp = actor->maxMp;
    if (member->flags & 8) {
        work->hpLimit = 999;
        work->mpLimit = 9999;
    } else {
        work->hpLimit = 9999;
        work->mpLimit = 999;
    }
}
