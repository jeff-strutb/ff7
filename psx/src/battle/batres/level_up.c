/* Experience and levels. A character's values are taken apart, raised level by level and written back. */
#include "ff7.h"
#include "../battle_records.h"

#define MOST_EXP 999999999
#define TOP_LEVEL 99
#define STATS 6                         /* strength, vitality, magic, spirit, dexterity, luck */
#define HP 6                            /* the curves behind those */
#define MP 7
#define EXP 8
#define BAR 61
#define SHOWN_STEPS 11

/* The counting of experience on the screen of the results. */
typedef struct {
    s32 now[4];                         /* 0x00 */
    s32 goal[4];                        /* 0x10 */
    s32 step[4][12];                    /* 0x20  what this level and the next ones need */
    u8 rest[4];                         /* 0xE0 */
    u8 level[4];                        /* 0xE4 */
} ExpCount;

/* A straight piece of a curve: so much for each level, and where it starts. */
typedef struct {
    u8 rate;                            /* 0x0 */
    s8 base;                            /* 0x1 */
} CurvePiece;

/* A character while its level is raised. */
typedef struct {
    s32 piece;                          /* 0x00  the piece of the curves for the level looked at */
    u8 character;                       /* 0x04 */
    u8 level;                           /* 0x05 */
    u8 unk06[2];                        /* 0x06 */
    u16 before[8];                      /* 0x08  six stats, most HP, most MP */
    u16 after[8];                       /* 0x18 */
    CharacterGrowth *growth;            /* 0x28 */
    s32 expBefore;                      /* 0x2C */
    u32 expAfter;                       /* 0x30 */
    s32 won;                            /* 0x34 */
    s32 levelStart;                     /* 0x38  the experience at which the first level began */
    s32 steps[16];                      /* 0x3C */
    s32 lastStep;                       /* 0x7C */
    s32 nextStep;                       /* 0x80 */
    u8 unk84[4];                      /* 0x84 */
} LevelWork;

extern ExpCount experience_count;
extern CurvePiece growthCurves[][8];
extern u8 statGains[];
extern u8 hpGains[];
extern u8 mpGains[];

extern u8 BattleRandomByte(void);
void LoadLevelWork(LevelWork *work, SavedCharacter *saved);
void StoreLevelWork(LevelWork *work, SavedCharacter *saved);
void PrepareLevelWork(LevelWork *work);
void RaiseLevels(LevelWork *work);
s32 GetExpForLevel(LevelWork *work, s32 level);
s32 GetGrowthStep(s32 lead);
s32 GetStatCurveValue(LevelWork *work, s32 level, s32 stat);
s32 GetHpCurveValue(LevelWork *work, s32 level);
s32 GetMpCurveValue(LevelWork *work, s32 level);
void RaisePrimaryStat(LevelWork *work, s32 stat);
void RaiseMaxHp(LevelWork *work);
void RaiseMaxMp(LevelWork *work);

/*
 * @routine batres 801B0EF8 GiveCharacterExp
 * WHAT IT DOES: Gives a character experience and raises its level where that is enough.
 * HOW: For a member of the party it also fills in what the screen of the results counts up: from where, how
 *      far, and what each level on the way needs.
 * Entry: the character's record, the experience, the member or -1. Exit: nothing.
 */
void GiveCharacterExp(SavedCharacter *saved, s32 exp, s32 member)
{
    LevelWork work;
    s32 i;

    LoadLevelWork(&work, saved);
    if (member != -1) {
        experience_count.rest[member] = 0;
        experience_count.level[member] = work.level;
    }
    PrepareLevelWork(&work);
    work.won = exp;
    RaiseLevels(&work);
    if (member != -1) {
        experience_count.goal[member] = work.expAfter;
        experience_count.now[member] = work.expBefore;
        experience_count.step[member][0] = work.levelStart;
        for (i = 0; i < SHOWN_STEPS; i++) {
            experience_count.step[member][i + 1] = work.steps[i];
        }
    }
    StoreLevelWork(&work, saved);
}

/*
 * @routine batres 801B1008 LoadLevelWork
 * WHAT IT DOES: Takes the values that a level can raise from a character's record.
 * HOW: Copies them.
 * Entry: where they go, the record. Exit: nothing.
 */
void LoadLevelWork(LevelWork *work, SavedCharacter *saved)
{
    work->character = saved->character;
    work->level = saved->level;
    work->before[0] = saved->strength;
    work->before[1] = saved->vitality;
    work->before[2] = saved->magic;
    work->before[3] = saved->spirit;
    work->before[4] = saved->dexterity;
    work->before[5] = saved->luck;
    work->before[HP] = saved->baseHp;
    work->before[MP] = saved->baseMp;
    work->expBefore = saved->exp;
}

/*
 * @routine batres 801B108C StoreLevelWork
 * WHAT IT DOES: Writes the raised values into a character's record.
 * HOW: The bar shows how far the character is on the way to the next level, in 61 steps. At level 99 it is
 *      full and nothing is needed.
 * Entry: the values, the record. Exit: nothing.
 */
void StoreLevelWork(LevelWork *work, SavedCharacter *saved)
{
    saved->level = work->level;
    saved->strength = work->after[0];
    saved->vitality = work->after[1];
    saved->magic = work->after[2];
    saved->spirit = work->after[3];
    saved->dexterity = work->after[4];
    saved->luck = work->after[5];
    saved->baseHp = work->after[HP];
    saved->baseMp = work->after[MP];
    saved->exp = work->expAfter;
    saved->expToNext = work->nextStep - work->expAfter;
    saved->levelProgress = 0;
    if (work->nextStep != work->lastStep) {
        saved->levelProgress = (work->expAfter - work->lastStep) * BAR / (work->nextStep - work->lastStep);
    }
    if (work->level >= TOP_LEVEL) {
        saved->expToNext = 0;
        saved->levelProgress = BAR;
    }
}

/*
 * @routine batres 801B118C PrepareLevelWork
 * WHAT IT DOES: Gets the values ready to be raised.
 * HOW: A value of 0 becomes 1, since the gains divide by it.
 * Entry: the values. Exit: nothing.
 */
void PrepareLevelWork(LevelWork *work)
{
    s32 i;

    work->growth = &characterGrowth[work->character];
    for (i = 0; i < 8; i++) {
        if (!work->before[i]) {
            work->before[i] = 1;
        }
        work->after[i] = work->before[i];
    }
    for (i = 0; i < 16; i++) {
        work->steps[i] = 0;
    }
}

/*
 * @routine batres 801B1204 RaiseLevels
 * WHAT IT DOES: Adds the experience and raises every level it is enough for.
 * HOW: Keeps the first 16 steps for the screen of the results. The experience stops at 999999999.
 * Entry: the values. Exit: nothing.
 */
void RaiseLevels(LevelWork *work)
{
    s32 kept;
    u32 next;
    s32 level;
    s32 i;

    kept = 0;
    work->expAfter = work->expBefore + work->won;
    if (work->expAfter > MOST_EXP) {
        work->expAfter = MOST_EXP;
    }
    work->levelStart = GetExpForLevel(work, work->level - 1);
    work->lastStep = work->levelStart;
    while ((level = work->level) < TOP_LEVEL) {
        next = GetExpForLevel(work, level);
        work->nextStep = next;
        if (kept < 16) {
            work->steps[kept] = next;
            kept++;
        }
        if (next > work->expAfter) {
            break;
        }
        for (i = 0; i < STATS; i++) {
            RaisePrimaryStat(work, i);
        }
        RaiseMaxHp(work);
        RaiseMaxMp(work);
        work->level++;
        work->lastStep = next;
    }
}

/*
 * @routine batres 801B1320 GetExpForLevel
 * WHAT IT DOES: Gives the experience that takes a character past a level.
 * HOW: The sum over all levels up to it of rate * level * level / 10. Also finds the piece of the curves that
 *      the level lies on: ten levels each up to 60, twenty after that.
 * Entry: the values, the level. Exit: the experience; the piece in the values.
 */
s32 GetExpForLevel(LevelWork *work, s32 level)
{
    s32 sum;
    s32 i;

    sum = 0;
    work->piece = 0;
    if (level) {
        work->piece = level <= 60 ? (level - 1) / 10 : (level - 61) / 20 + 6;
    }
    for (i = 1; i <= level; i++) {
        sum += growthCurves[work->growth->curves[EXP]][work->piece].rate * i * i / 10;
    }
    return sum;
}

/*
 * @routine batres 801B13F4 GetGrowthStep
 * WHAT IT DOES: Rolls which of twelve gains a value makes.
 * HOW: From 1 to 8 more than how far the curve is ahead of the value.
 * Entry: how far. Exit: 0 to 11.
 */
s32 GetGrowthStep(s32 lead)
{
    s32 gain;

    gain = lead + (BattleRandomByte() & 7) + 1;
    if (gain < 0) {
        gain = 0;
    } else if ((u32)gain >= 12) {
        gain = 11;
    }
    return gain;
}

/*
 * @routine batres 801B1448 GetStatCurveValue
 * WHAT IT DOES: Gives what the curve of a stat says for a level.
 * HOW: Hundredths of the rate for each level, plus the base.
 * Entry: the values, the level, the stat. Exit: the stat.
 */
s32 GetStatCurveValue(LevelWork *work, s32 level, s32 stat)
{
    return growthCurves[work->growth->curves[stat]][work->piece].rate * level / 100 +
           growthCurves[work->growth->curves[stat]][work->piece].base;
}

/*
 * @routine batres 801B14AC GetHpCurveValue
 * WHAT IT DOES: Gives what the curve of the HP says for a level.
 * HOW: The rate for each level, plus forty times the base.
 * Entry: the values, the level. Exit: the HP.
 */
s32 GetHpCurveValue(LevelWork *work, s32 level)
{
    return growthCurves[work->growth->curves[HP]][work->piece].rate * level +
           growthCurves[work->growth->curves[HP]][work->piece].base * 40;
}

/*
 * @routine batres 801B1500 GetMpCurveValue
 * WHAT IT DOES: Gives what the curve of the MP says for a level.
 * HOW: Tenths of the rate for each level, plus twice the base.
 * Entry: the values, the level. Exit: the MP.
 */
s32 GetMpCurveValue(LevelWork *work, s32 level)
{
    return growthCurves[work->growth->curves[MP]][work->piece].rate * level / 10 +
           growthCurves[work->growth->curves[MP]][work->piece].base * 2;
}

/*
 * @routine batres 801B1564 RaisePrimaryStat
 * WHAT IT DOES: Raises one of the six stats for a new level.
 * HOW: The gain depends on how far the stat is behind its curve, and on luck. It stops at 100.
 * Entry: the values, the stat. Exit: nothing.
 */
void RaisePrimaryStat(LevelWork *work, s32 stat)
{
    s32 gain;
    s32 value;

    gain = GetGrowthStep(GetStatCurveValue(work, work->level + 1, stat) - work->after[stat]);
    value = work->after[stat];
    value += statGains[gain];
    if (value > 100) {
        value = 100;
    }
    work->after[stat] = value;
}

/*
 * @routine batres 801B15E4 RaiseMaxHp
 * WHAT IT DOES: Raises the most HP for a new level.
 * HOW: The curve's rise, in hundredths that depend on how far the HP are behind it, and on luck. They stop at
 *      9999.
 * Entry: the values. Exit: nothing.
 */
void RaiseMaxHp(LevelWork *work)
{
    s32 next;
    s32 now;
    s32 gain;
    s32 value;

    now = GetHpCurveValue(work, work->level);
    next = GetHpCurveValue(work, work->level + 1);
    gain = GetGrowthStep(now * 100 / work->after[HP] - 100);
    value = work->after[HP];
    value += (next - now) * hpGains[gain] / 100;
    if (value > 9999) {
        value = 9999;
    }
    work->after[HP] = value;
}

/*
 * @routine batres 801B16D8 RaiseMaxMp
 * WHAT IT DOES: Raises the most MP for a new level.
 * HOW: As the HP, with gains of their own. They stop at 999.
 * Entry: the values. Exit: nothing.
 */
void RaiseMaxMp(LevelWork *work)
{
    s32 next;
    s32 now;
    s32 gain;
    s32 value;

    now = GetMpCurveValue(work, work->level);
    next = GetMpCurveValue(work, work->level + 1);
    gain = GetGrowthStep(now * 100 / work->after[MP] - 100);
    value = work->after[MP];
    value += (next - now) * mpGains[gain] / 100;
    if (value > 999) {
        value = 999;
    }
    work->after[MP] = value;
}

/*
 * @routine batres 801B17CC UpdateLearnedLimits
 * WHAT IT DOES: Gives a character the limits that its kills and its uses of limits have earned.
 * HOW: Each level of limits has three bits. Enough kills set the first bit of the second and the third level, enough uses the second bit, and the
 *      third after it, of the level now set. Both counts stop at 65535. The fourth level has no counts.
 * Entry: the character, its new kills and its new uses. Exit: the bits of the limits that are new.
 */
u16 UpdateLearnedLimits(SavedCharacter *saved, s32 newKills, s32 newUses)
{
    s32 character;
    s32 level;
    s32 learned;
    u16 before;
    s32 kills;
    s32 uses;
    u16 *table;
    s32 needed;
    s32 killBit;
    s32 useBit;
    s32 i;
    s32 step;

    character = saved->character;
    level = (saved->limitLevel - 1) & 3;
    kills = saved->kills;
    learned = saved->limitsLearned;
    before = learned;
    kills += newKills;
    if (kills > 0xFFFF) {
        kills = 0xFFFF;
    }
    if (character < 9) {
        killBit = 8;
        for (i = 0; i < 2; i++) {
            if (!(learned & killBit)) {
                needed = characterGrowth[character].killsNeeded[i];
                if (needed != 0xFFFF && needed <= kills) {
                    learned |= killBit;
                }
            }
            killBit *= 8;
        }
    }
    if (level < 3) {
        uses = saved->limitUses[level];
        uses += newUses;
        if (uses > 0xFFFF) {
            uses = 0xFFFF;
        }
        if (character < 9) {
            table = characterGrowth[character].usesNeeded[level];
            useBit = 2;
            for (step = 0; step < level; step++) {
                useBit *= 8;
            }
            for (step = 0; step < 2; step++) {
                if (!(learned & useBit)) {
                    needed = table[step];
                    if (needed != 0xFFFF && needed <= uses) {
                        learned |= useBit;
                    }
                }
                useBit *= 2;
            }
        }
        saved->limitUses[level] = uses;
    }
    saved->kills = kills;
    saved->limitsLearned = learned;
    return before ^ learned;
}
