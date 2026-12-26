/* What a character's equipment does: materia grow, and join in pairs, and the values the game fights
 * with are worked out from them. */
#include "ff7.h"
#include "save_records.h"

#define PARTY 3
#define NOBODY 255
#define NO_MATERIA 255
#define ENEMY_SKILL 44                  /* the materia whose AP are not AP but the skills learned */
#define FULL_AP 0xFFFFFF
#define SLOTS 8
#define SPELLS 72

#define KIND_SUPPORT 5                  /* the low half of MateriaData.kind */

/* A spell the character has. */
typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 cost;
    /* 0x02 */ u8 unk02[5];
    /* 0x07 */ u8 boost;
} SpellEntry;

/* The values a member of the party fights with. */
typedef struct {
    /* 0x000 */ u8 unk000[2];
    /* 0x002 */ u8 base[4];
    /* 0x006 */ u8 unk006[2];
    /* 0x008 */ s16 total[4];
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u8 unk018[11];
    /* 0x023 */ u8 flags;
    /* 0x024 */ u8 unk024[24];
    /* 0x03C */ u16 attackElements;
    /* 0x03E */ u16 halvedElements;
    /* 0x040 */ u16 nullElements;
    /* 0x042 */ u16 absorbedElements;
    /* 0x044 */ s32 attackStates;
    /* 0x048 */ s32 blockedStates;
    /* 0x04C */ u8 unk04C[188];
    /* 0x108 */ SpellEntry spell[SPELLS];
    /* 0x348 */ u8 unk348[198];
    /* 0x40E */ u8 weaponGrowth;
    /* 0x40F */ u8 unk40F[21];
    /* 0x424 */ u8 weaponSlots[SLOTS];
    /* 0x42C */ u8 unk42C[11];
    /* 0x437 */ u8 encounterLess;
    /* 0x438 */ u8 unk438[4];
    /* 0x43C */ u8 gilBonus;
    /* 0x43D */ u8 encounterMore;
    /* 0x43E */ u8 chocoboBonus;
    /* 0x43F */ u8 preemptiveBonus;
} UnitStats;                                        /* 0x440 bytes */

typedef struct {
    /* 0x00 */ u8 unk00[17];
    /* 0x11 */ u8 growth;
} ArmourData;

typedef struct {
    /* 0x00 */ u8 unk00[9];
    /* 0x09 */ u8 states[3];
    /* 0x0C */ u8 element;
    /* 0x0D */ u8 kind;
    /* 0x0E */ u8 effect;
    /* 0x0F */ u8 value[5];
} MateriaData;                                      /* 0x14 bytes */

extern u16 element_bits[];
extern s32 characterRecordNumbers[];
extern u8 support_level_values[];
extern u8 preemptive_at_top_level;
extern UnitStats *member_stats;
extern u8 support_link_bit;
extern s32 reaction_event;
extern s16 reaction_event_step;
extern s32 materia_level_count;
extern u8 materia_info_only;
extern s16 equipment_strengths[];
extern s32 worn_materia[];
extern MateriaData materia_records[];
extern u8 partyFieldFlags[];

extern s32 GetMateriaLevel(u8 materia, s32 ap);
extern void RaiseTurboLevel(u8 level, s32 materia);
extern void AddBonusFlagToLinked(s32 materia);
extern void AddQuadraUses(u8 id, u8 level, s32 materia);
extern void AddAllTargetUses(u8 id, u8 level, s32 materia);
extern void LinkFirstOrLastAction(u8 id, u8 level, s32 materia);
extern void AddLinkedMasterAction(u8 level, u8 command);
extern void AddLinkedCommand(u8 level, u8 id, s32 ap);
extern void AddLinkedMagic(u8 level, u8 id, s32 ap);
extern void AddLinkedSummon(u8 level, u8 id, s32 ap);
extern void ApplyMegaAllMateria(s32 materia);
extern void ApplyMateria(s32 materia);
extern void StorePartyRates(void);
extern void ApplyPercentBonuses(void);
extern void WriteSummonUses(void);
extern void WriteCommandMenu(void);
extern void WriteSpellList(void);
extern void ResetStatWork(u8 member, UnitStats *stats);
extern void ArrangeMagicMenu(u8 member);
extern void AddNewMateria(u8 materia);
extern u8 *GetArmorSlots(s32 member);
extern ArmourData *GetArmorRecord(u8 armour);
extern UnitStats *GetMemberBattleRecord(s32 member);

/* These belong to this file. The assembler does not know their size, so they are not reached
 * through $gp. */
u8 gil_bonus;                          /* what the party's materia add to the gil; 16 is as always */
u8 encounter_rate;                          /* to the number of battles */
u8 chocobo_bonus;                          /* to the chocobos met */
u8 preemptive_bonus;                          /* to the first strikes */
u16 raised_materia[PARTY];

s32 SplitMateriaWord(s32 materia, s32 *ap, u8 *id);
void ApplySlotPair(u8 left, u8 right, s32 first, s32 second, u8 firstExtra, u8 secondExtra, u8 onArmour);
void ApplyLinkedMateria(s32 first, s32 second, u8 firstExtra, u8 secondExtra, u8 onArmour);
void ApplySupportMateria(s32 support, s32 partner, u8 extra, u8 onArmour);
void AddMateriaElement(u8 level, s32 partner, u8 onArmour);
void AddMateriaStatuses(u8 level, s32 partner, u8 onArmour);
void LinkCommandCounter(u8 id, u8 level, s32 partner);
void LinkMagicCounter(u8 id, u8 level, s32 partner);

/*
 * @routine main 80017238 SplitMateriaWord
 * WHAT IT DOES: Takes a materia's word apart and tells its level.
 * HOW: The low byte is the number, the rest is the AP.
 * Entry: the word, where AP and number go. Exit: the level.
 */
s32 SplitMateriaWord(s32 materia, s32 *ap, u8 *id)
{
    *id = materia & 0xFF;
    *ap = (u32)(materia & ~0xFF) >> 8;
    return GetMateriaLevel(*id, *ap);
}

/*
 * @routine main 8001726C AddMateriaAp
 * WHAT IT DOES: Gives a member of the party's materia the AP won in a battle.
 * HOW: Goes over the slots of the weapon, then of the armour. Each has a growth: none, once, twice or
 *      three times. Enemy Skill and materia at their top are left alone. A bit is set for each materia
 *      that gained a level. One that reached its last level is born anew and its AP are set to the
 *      top.
 * Entry: the member, the AP. Exit: the bits in raised_materia.
 */
void AddMateriaAp(s16 member, u16 won)
{
    s32 ap;
    u8 id;
    s32 before;
    s32 after;
    s32 i;
    s32 *slot;
    ArmourData *armour;

    materia_info_only = 0;
    raised_materia[member] = 0;
    if (party_members[member] == NOBODY) {
        return;
    }
    member_stats = GetMemberBattleRecord(member);
    slot = character_records[characterRecordNumbers[party_members[member]]].weaponMateria;
    for (i = 0; i < SLOTS; i++) {
        before = SplitMateriaWord(*slot, &ap, &id);
        if (id != NO_MATERIA && id != ENEMY_SKILL && ap != FULL_AP) {
            switch (member_stats->weaponGrowth) {
            case 0:
                break;
            case 1:
            default:
                ap += won;
                break;
            case 2:
                ap += won * 2;
                break;
            case 3:
                ap += won * 3;
                break;
            }
            *slot = ((ap & FULL_AP) << 8) | id;
            after = SplitMateriaWord(*slot, &ap, &id);
            if (before < after) {
                raised_materia[member] |= 1 << i;
                if (after == materia_level_count) {
                    AddNewMateria(id);
                    *slot = id | ~0xFF;
                }
            }
        }
        slot++;
    }
    armour = GetArmorRecord(character_records[characterRecordNumbers[party_members[member]]].armour);
    slot = character_records[characterRecordNumbers[party_members[member]]].armourMateria;
    for (i = 0; i < SLOTS; i++) {
        before = SplitMateriaWord(*slot, &ap, &id);
        if (id != NO_MATERIA && id != ENEMY_SKILL && ap != FULL_AP) {
            switch (armour->growth) {
            case 0:
                break;
            case 1:
            default:
                ap += won;
                break;
            case 2:
                ap += won * 2;
                break;
            case 3:
                ap += won * 3;
                break;
            }
            *slot = ((ap & FULL_AP) << 8) | id;
            after = SplitMateriaWord(*slot, &ap, &id);
            if (before < after) {
                raised_materia[member] |= 1 << (i + 8);
                if (after == materia_level_count) {
                    AddNewMateria(id);
                    *slot = id | ~0xFF;
                }
            }
        }
        slot++;
    }
}

/*
 * @routine main 80017678 UpdatePartyWideBonuses
 * WHAT IT DOES: Adds up what the party's materia do outside a battle: more gil, more or fewer
 *      battles, chocobos met, first strikes.
 * HOW: 16 means as always. The amounts of all three are added and kept below 32, the last below 85.
 *      Whoever has the bit for a longer way under water, or another of its sort, sets it for all.
 * Entry: the party. Exit: the four bytes from 80062F18 on, bit 7 of partyFieldFlags.
 */
void UpdatePartyWideBonuses(void)
{
    s32 i;
    s32 more = 0;
    s32 less = 0;

    gil_bonus = 16;
    encounter_rate = 16;
    chocobo_bonus = 0;
    preemptive_bonus = 16;
    partyFieldFlags[0] &= 0x7F;
    for (i = 0; i < PARTY; i++) {
        if (party_members[i] == NOBODY) {
            continue;
        }
        member_stats = GetMemberBattleRecord(i);
        gil_bonus += member_stats->gilBonus;
        more += member_stats->encounterMore;
        less += member_stats->encounterLess;
        chocobo_bonus += member_stats->chocoboBonus;
        preemptive_bonus += member_stats->preemptiveBonus;
        if (member_stats->flags & 1) {
            partyFieldFlags[0] |= 0x80;
        }
    }
    if (more + 16 < less) {
        encounter_rate = 2;
    } else {
        encounter_rate = more + 16 - less;
    }
    if (gil_bonus > 32) {
        gil_bonus = 32;
    }
    if (encounter_rate > 32) {
        encounter_rate = 32;
    }
    if (chocobo_bonus > 32) {
        chocobo_bonus = 32;
    }
    if (preemptive_bonus > 85) {
        preemptive_bonus = 85;
    }
    if (preemptive_at_top_level != 0) {
        preemptive_bonus |= 0x80;
    }
}

/*
 * @routine main 8001786C UpdateCharacterStats
 * WHAT IT DOES: Works out the values a member of the party fights with, from level, equipment and
 *      materia.
 * HOW: The materia of weapon and armour are copied side by side. Each adds its own, then the joined
 *      pairs do. The sums are kept between 0 and 255. Spells that a pair boosted cost more. HP and MP
 *      change places when a materia says so, are at least 10, and the saved game gets them.
 * Entry: the member. Exit: the member's UnitStats and the saved character.
 */
void UpdateCharacterStats(u8 member)
{
    s32 first;
    s32 second;
    s32 i;
    s32 cost;
    s32 extra;
    u8 left;
    u8 right;
    s32 *slot;
    u8 *slots;
    u8 *armourSlots;

    if (party_members[member] == NOBODY) {
        return;
    }
    slots = GetArmorSlots(member);
    member_stats = GetMemberBattleRecord(member);
    ResetStatWork(member, member_stats);
    materia_info_only = 0;
    slot = character_records[characterRecordNumbers[party_members[member]]].weaponMateria;
    for (i = 0; i < SLOTS; i++) {
        worn_materia[i] = *slot;
        slot++;
    }
    slot = character_records[characterRecordNumbers[party_members[member]]].armourMateria;
    for (i = SLOTS; i < SLOTS * 2; i++) {
        worn_materia[i] = *slot;
        slot++;
    }
    for (i = 0; i < SLOTS * 2; i++) {
        ApplyMateria(worn_materia[i]);
    }
    armourSlots = slots;
    slot = worn_materia;
    for (i = 0; i < SLOTS / 2; i++) {
        first = *slot++;
        second = *slot++;
        ApplySlotPair(member_stats->weaponSlots[i * 2], member_stats->weaponSlots[i * 2 + 1], first, second, 0, 0, 0);
    }
    slot = &worn_materia[SLOTS];
    for (i = 0; i < SLOTS / 2; i++) {
        left = *armourSlots++;
        right = *armourSlots++;
        first = *slot++;
        second = *slot++;
        ApplySlotPair(left, right, first, second, 0, 0, 1);
    }
    WriteSpellList();
    WriteCommandMenu();
    WriteSummonUses();
    ApplyPercentBonuses();
    equipment_strengths[0] = member_stats->base[0] + equipment_strengths[0];
    equipment_strengths[1] = member_stats->base[1] + equipment_strengths[1];
    equipment_strengths[2] = member_stats->base[2] + equipment_strengths[2];
    equipment_strengths[3] = member_stats->base[3] + equipment_strengths[3];
    if (equipment_strengths[0] > 255) {
        equipment_strengths[0] = 255;
    }
    if (equipment_strengths[1] > 255) {
        equipment_strengths[1] = 255;
    }
    if (equipment_strengths[2] > 255) {
        equipment_strengths[2] = 255;
    }
    if (equipment_strengths[3] > 255) {
        equipment_strengths[3] = 255;
    }
    if (equipment_strengths[0] < 0) {
        equipment_strengths[0] = 0;
    }
    if (equipment_strengths[1] < 0) {
        equipment_strengths[1] = 0;
    }
    if (equipment_strengths[2] < 0) {
        equipment_strengths[2] = 0;
    }
    if (equipment_strengths[3] < 0) {
        equipment_strengths[3] = 0;
    }
    member_stats->total[0] = equipment_strengths[0];
    member_stats->total[1] = equipment_strengths[1];
    member_stats->total[2] = equipment_strengths[2];
    member_stats->total[3] = equipment_strengths[3];
    StorePartyRates();
    for (i = 0; i < SLOTS * 2; i++) {
        ApplyMegaAllMateria(worn_materia[i]);
    }
    ArrangeMagicMenu(member);
    for (i = 0; i < SPELLS; i++) {
        if (member_stats->spell[i].boost & 0xE0) {
            cost = member_stats->spell[i].cost;
            extra = cost * ((member_stats->spell[i].boost & 0xE0) >> 5) / 10;
            cost++;
            cost += extra;
            if (cost > 255) {
                cost = 255;
            }
            member_stats->spell[i].cost = cost;
        }
    }
    if (member_stats->flags & 8) {
        i = member_stats->maxHp;
        member_stats->maxHp = member_stats->maxMp;
        member_stats->maxMp = i;
    }
    if (member_stats->maxHp < 10) {
        member_stats->maxHp = 10;
    }
    if (member_stats->maxMp < 10) {
        member_stats->maxMp = 10;
    }
    if (member_stats->maxHp < member_stats->hp) {
        member_stats->hp = member_stats->maxHp;
        character_records[characterRecordNumbers[party_members[member]]].hp = member_stats->hp;
    }
    if (member_stats->maxMp < member_stats->mp) {
        member_stats->mp = member_stats->maxMp;
        character_records[characterRecordNumbers[party_members[member]]].mp = member_stats->mp;
    }
    character_records[characterRecordNumbers[party_members[member]]].maxHp = member_stats->maxHp;
    character_records[characterRecordNumbers[party_members[member]]].maxMp = member_stats->maxMp;
}

/*
 * @routine main 80017E68 ApplySlotPair
 * WHAT IT DOES: Lets two materia work together when their slots are joined.
 * HOW: A joined pair of slots has the numbers 2 and 3, or 6 and 7 where materia can grow.
 * Entry: the two slots, the two materia, a value for each, whether they are on the armour. Exit:
 *        nothing.
 */
void ApplySlotPair(u8 left, u8 right, s32 first, s32 second, u8 firstExtra, u8 secondExtra, u8 onArmour)
{
    if (left == 2 && right == 3) {
        ApplyLinkedMateria(first, second, firstExtra, secondExtra, onArmour);
    }
    if (left == 6 && right == 7) {
        ApplyLinkedMateria(first, second, firstExtra, secondExtra, onArmour);
    }
}

/*
 * @routine main 80017F38 ApplyLinkedMateria
 * WHAT IT DOES: Finds out which of two joined materia supports the other.
 * HOW: Exactly one of the two must be a support materia, kind 5. Otherwise nothing happens.
 * Entry: the two materia, a value for each, whether they are on the armour. Exit: nothing.
 */
void ApplyLinkedMateria(s32 first, s32 second, u8 firstExtra, u8 secondExtra, u8 onArmour)
{
    u8 kind[2];
    u8 id[2];

    id[0] = first;
    kind[0] = materia_records[id[0]].kind & 0xF;
    id[1] = second;
    kind[1] = materia_records[id[1]].kind & 0xF;
    if (id[0] == NO_MATERIA) {
        return;
    }
    if (id[1] == NO_MATERIA) {
        return;
    }
    if (kind[0] != KIND_SUPPORT && kind[1] != KIND_SUPPORT) {
        return;
    }
    if (kind[0] == KIND_SUPPORT && kind[1] == KIND_SUPPORT) {
        return;
    }
    if (kind[0] == KIND_SUPPORT) {
        ApplySupportMateria(first, second, secondExtra, onArmour);
    } else {
        ApplySupportMateria(second, first, firstExtra, onArmour);
    }
}

/*
 * @routine main 80018028 ApplySupportMateria
 * WHAT IT DOES: Applies a support materia to the materia it is joined with.
 * HOW: The materia's values for its five levels are copied to where the others find them. Its effect
 *      then says which routine does the work.
 * Entry: the support materia, its partner, a value nothing uses, whether they are on the armour.
 *        Exit: nothing.
 */
void ApplySupportMateria(s32 support, s32 partner, u8 extra, u8 onArmour)
{
    s32 i;
    s32 level;
    u8 id;

    id = support;
    level = GetMateriaLevel(id, (u32)support >> 8);
    for (i = 0; i < 5; i++) {
        u8 *value = &materia_records[0].value[id * sizeof(MateriaData) + i];

        support_level_values[i] = *value;
    }
    switch (materia_records[id].effect) {
    case 99:
        AddQuadraUses(id, level, partner);
        break;
    case 81:
        AddAllTargetUses(id, level, partner);
        break;
    case 89:
        support_link_bit = 1;
        AddBonusFlagToLinked(partner);
        break;
    case 90:
        support_link_bit = 2;
        AddBonusFlagToLinked(partner);
        break;
    case 88:
        RaiseTurboLevel(level, partner);
        break;
    case 93:
        support_link_bit = 8;
        AddBonusFlagToLinked(partner);
        break;
    case 92:
        support_link_bit = 16;
        AddBonusFlagToLinked(partner);
        break;
    case 87:
        reaction_event = 1;
        LinkFirstOrLastAction(id, level, partner);
        break;
    case 86:
        reaction_event = 4;
        LinkFirstOrLastAction(id, level, partner);
        break;
    case 85:
        reaction_event = 7;
        LinkMagicCounter(id, level, partner);
        break;
    case 84:
        reaction_event = 8;
        LinkCommandCounter(id, level, partner);
        break;
    case 94:
        AddMateriaElement(level, partner, onArmour);
        break;
    case 95:
        AddMateriaStatuses(level, partner, onArmour);
        break;
    }
}

/*
 * @routine main 80018220 AddMateriaElement
 * WHAT IT DOES: Puts the element of a materia into the weapon or the armour.
 * HOW: In the weapon the attack has it. In the armour the level says whether the element is halved,
 *      has no effect, or heals.
 * Entry: the support materia's level, the partner, whether it is the armour. Exit: the stats.
 */
void AddMateriaElement(u8 level, s32 partner, u8 onArmour)
{
    u8 id = partner;
    s16 element;

    if (materia_records[id].element >= 32) {
        return;
    }
    element = element_bits[materia_records[id].element];
    if (onArmour == 0) {
        member_stats->attackElements |= element;
    } else {
        switch (level) {
        case 1:
            member_stats->halvedElements |= element;
            break;
        case 2:
            member_stats->nullElements |= element;
            break;
        case 3:
            member_stats->absorbedElements |= element;
            break;
        default:
            member_stats->absorbedElements |= element;
            break;
        }
    }
}

/*
 * @routine main 800182FC AddMateriaStatuses
 * WHAT IT DOES: Puts the states a materia causes into the weapon or the armour.
 * HOW: Three bytes make the bits of the states. The weapon causes them, the armour keeps them off.
 * Entry: the support materia's level, which nothing uses, the partner, whether it is the armour.
 *        Exit: the stats.
 */
void AddMateriaStatuses(u8 level, s32 partner, u8 onArmour)
{
    u8 id = partner;
    s32 states;

    states = materia_records[id].states[0] + (materia_records[id].states[1] << 8) + (materia_records[id].states[2] << 16);
    if (onArmour == 0) {
        member_stats->attackStates |= states;
    } else {
        member_stats->blockedStates |= states;
    }
}

/*
 * @routine main 80018390 LinkCommandCounter
 * WHAT IT DOES: Applies a support materia that works on commands, the one with effect 84.
 * HOW: The partner's kind says which commands: 6 its own, 8 all of the kind that master materia give.
 * Entry: the support materia and its level, the partner. Exit: nothing.
 */
void LinkCommandCounter(u8 support, u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    reaction_event_step = 0;
    switch (kind) {
    case 6:
        AddLinkedCommand(level, id, ap);
        break;
    case 8:
        AddLinkedMasterAction(level, 253);
        break;
    }
}

/*
 * @routine main 8001840C LinkMagicCounter
 * WHAT IT DOES: Applies a support materia that works on magic and summons, the one with effect 85.
 * HOW: The partner's kind says which: 9 its own spells, 10 all spells, 11 its own summons, 12 all
 *      summons.
 * Entry: the support materia and its level, the partner. Exit: nothing.
 */
void LinkMagicCounter(u8 support, u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    reaction_event_step = 0;
    switch (kind) {
    case 9:
        AddLinkedMagic(level, id, ap);
        break;
    case 10:
        AddLinkedMasterAction(level, 254);
        break;
    case 11:
        AddLinkedSummon(level, id, ap);
        break;
    case 12:
        AddLinkedMasterAction(level, 255);
        break;
    }
}
