/* What a materia does to the member of the party who wears it: the records that its routines share. */
#ifndef MATERIA_H
#define MATERIA_H

#include "ff7.h"

#define NOTHING 255                     /* an empty line, and a materia's value that is not used */
#define NOT_FOUND -1
#define SPELL_LINES 56                  /* the magic; the summons come after it */
#define SUMMON_LINES 16
#define FIRST_ENEMY_SKILL 72
#define COMMAND_LINES 16
#define REACTIONS 8

/* A line of a menu's command list. */
typedef struct {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 menu;
    /* 0x2 */ u8 targetFlags;
    /* 0x3 */ u8 lock;
    /* 0x4 */ u8 allUses;
    /* 0x5 */ u8 link;
} CommandLine;

/* A line of a menu's list of spells. */
typedef struct {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 mpCost;
    /* 0x2 */ u8 uses;
    /* 0x3 */ u8 quadraTimes;
    /* 0x4 */ u8 quadraUses;
    /* 0x5 */ u8 targetFlags;
    /* 0x6 */ u8 lock;
    /* 0x7 */ u8 link;                  /* bits of the joined materia; the upper three raise the cost */
} SpellLine;

/* What the member does by himself when something happens. */
typedef struct {
    /* 0x0 */ u8 event;
    /* 0x1 */ u8 param;
    /* 0x2 */ u8 chance;
} Reaction;

/* The values and menus of a member of the party. */
typedef struct {
    /* 0x000 */ u8 expBonus;
    /* 0x001 */ u8 coverChance;
    /* 0x002 */ u8 strength;
    /* 0x003 */ u8 vitality;
    /* 0x004 */ u8 magic;
    /* 0x005 */ u8 spirit;
    /* 0x006 */ u8 dexterity;
    /* 0x007 */ u8 luck;
    /* 0x008 */ s16 attack;
    /* 0x00A */ s16 defence;
    /* 0x00C */ s16 magicAttack;
    /* 0x00E */ s16 magicDefence;
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u8 unk018[9];
    /* 0x021 */ u8 commandColumns;
    /* 0x022 */ u8 unk022;
    /* 0x023 */ u8 flags;
    /* 0x024 */ Reaction reactions[REACTIONS];
    /* 0x03C */ u8 unk03C[16];
    /* 0x04C */ CommandLine commands[COMMAND_LINES];
    /* 0x0AC */ u8 unk0AC[92];
    /* 0x108 */ SpellLine spells[96];
    /* 0x408 */ u8 unk408[47];
    /* 0x437 */ u8 encounterLess;
    /* 0x438 */ u8 unk438[4];
    /* 0x43C */ u8 gilBonus;
    /* 0x43D */ u8 encounterMore;
    /* 0x43E */ u8 chocoboBonus;
    /* 0x43F */ u8 preemptiveBonus;
} PartyMemberStats;                                 /* 0x440 bytes */

typedef struct {
    /* 0x00 */ u16 ap[4];               /* hundreds of AP for the levels 2 to 5, 0xFFFF where there is none */
    /* 0x08 */ u8 changes;              /* a row of the changes to the values */
    /* 0x09 */ u8 states[3];
    /* 0x0C */ u8 element;
    /* 0x0D */ u8 kind;                 /* the low half says which routine applies it */
    /* 0x0E */ u8 value[6];
} MateriaData;                                      /* 0x14 bytes */

typedef struct { u8 id, amount; } MateriaEffect;

/* What the menus tell of a materia. */
typedef struct {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 levelCount;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ s32 apToNext;
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ s16 changes[8];
    /* 0x1A */ MateriaEffect effects[5];
} MateriaInfo;

/* A command the materia give, before it goes to the menu. */
typedef struct {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 allUses;
    /* 0x2 */ u8 link;
} NewCommand;

/* A spell the materia give, before it goes to the menu. */
typedef struct {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 uses;
    /* 0x2 */ u8 quadraTimes;
    /* 0x3 */ u8 quadraUses;
    /* 0x4 */ u8 link;
} NewSpell;

extern u8 support_level_values[];
extern u8 preemptive_at_top_level;
extern PartyMemberStats *member_stats;
extern u8 new_command_count;
extern u8 new_spell_count;
extern s16 materia_party_bonuses[4];
extern s16 materia_encounter_less;
extern u8 support_link_bit;
extern s32 menu_command_count;
extern s32 reaction_count;
extern s32 reaction_event;
extern s16 reaction_event_step;
extern u8 magic_command_state;
extern u8 summon_command_state;
extern s32 materia_ap_missing;
extern MateriaInfo *materia_info;
extern s32 materia_level_count;
extern u8 materia_effect_kind;
extern u8 materia_info_only;
extern u8 summon_uses[];
extern u8 summon_quadra_times[];
extern u8 summon_quadra_uses[];
extern s16 stat_percents[];
extern s16 stat_changes[];
extern NewCommand new_commands[];
extern s16 bonuses_before_materia[];
extern s16 stats_before_materia[];
extern NewSpell new_spells[];
extern MateriaData materia_records[];

/* Which materia supports what. */
void LinkFirstOrLastAction(u8 support, u8 level, s32 partner);
void AddLinkedMasterAction(u8 level, u8 command);
void AddLinkedCommand(u8 level, u8 id, s32 ap);
void AddLinkedMagic(u8 level, u8 id, s32 ap);
void AddLinkedSummon(u8 level, u8 id, s32 ap);
void RaiseSummonTurbo(u8 level, u8 id, s32 ap);
void RaiseAllSummonsTurbo(u8 level);
void RaiseAllMagicTurbo(u8 level);
void RaiseMagicTurbo(u8 level, u8 id, s32 ap);
void RaiseTurboLevel(u8 level, s32 partner);
void AddBonusFlagToLinked(s32 partner);
void AddSummonBonusFlag(u8 id, s32 ap);
void AddAllSummonsBonusFlag(void);
void AddCommandBonusFlag(u8 id, s32 ap);
void AddAllCommandsBonusFlag(void);
void AddAllMagicBonusFlag(void);
void AddMagicBonusFlag(u8 id, s32 ap);
void AddQuadraUses(u8 support, u8 level, s32 partner);
void AddMagicQuadra(u8 level, u8 id, s32 ap);
void AddAllMagicQuadra(u8 level);
void AddSummonQuadra(u8 level, u8 id, s32 ap);
void AddAllSummonsQuadra(u8 level);
void AddAllTargetUses(u8 support, u8 level, s32 partner);
void AddAllMagicTargetUses(u8 level);
void AddMagicTargetUses(u8 level, u8 id, s32 ap);
s32 FindCollectedCommand(u8 command);
s32 FindCollectedSpell(u8 spell);

/* What one materia does. */
void ApplyMegaAllMateria(s32 materia);
void ApplyMateria(s32 materia);
void ApplyMateriaStatChanges(u8 id);
void ApplyAttackMateria(u8 way, u8 id, s32 ap);
void ApplyVariantThreeMateria(u8 level, u8 id);
void ApplyCounterAttackMateria(u8 level, u8 id);
void ApplyLongRangeMateria(u8 level);
void ReplaceAttackCommand(u8 level, u8 id);
void ApplyDoubleCommandMateria(u8 way, u8 id, s32 ap);
void DescribeSupportMateria(u8 way, u8 id, s32 ap);
void DescribeUsesSupport(u8 id, s32 ap);
void DescribePercentSupport(u8 id, s32 ap);
void DescribeMegaAllMateria(u8 id, s32 ap);
void ApplyEnemySkillMateria(u8 way, u8 id, s32 ap);
void ApplyMasterCommandMateria(void);
void ApplyMasterMagicMateria(void);
void ApplyMasterSummonMateria(void);
void ApplyIndependentMateria(u8 way, u8 id, s32 ap);
void ApplyFlagMateria(u8 id, s32 ap);
void ApplyPercentMateria(u8 id, s32 ap);
void ApplyCoverMateria(u8 id, s32 ap);
void ApplyPartyMateria(u8 way, u8 id, s32 ap);
void ApplyPartyRateMateria(u8 id, s32 ap);
void ApplyEncounterMateria(u8 id, s32 ap);
s32 GetMateriaLevel(u8 id, s32 ap);

/* What all of them come to. */
void StorePartyRates(void);
void ApplyPercentBonuses(void);
void ApplySummonMateria(u8 id, s32 ap);
void WriteSummonUses(void);
void ApplyMagicMateria(u8 id, s32 ap);
void ApplyCommandMateria(u8 id, s32 ap);
s32 CollectCommand(u8 command);
void DropCommandReplacedByMug(void);
void WriteCommandMenu(void);
s32 GetCommandMenuPlace(s32 command);
void WriteMenuCommand(u8 command, u8 slot);
void WriteSpellList(void);
void CollectSpell(u8 spell);
void WriteMagicEntry(u8 spell, u8 slot, u8 attack);
void ResetStatWork(u8 member, PartyMemberStats *stats);

#endif
