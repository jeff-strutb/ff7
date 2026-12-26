/* The same code as battle/batres/level_up.c, with the addresses of namemenu (tools/clone.py). */
#include "ff7.h"
typedef struct {
    u8 character;                       /* 0x00 */
    u8 level;                           /* 0x01 */
    u8 strength;                        /* 0x02 */
    u8 vitality;                        /* 0x03 */
    u8 magic;                           /* 0x04 */
    u8 spirit;                          /* 0x05 */
    u8 dexterity;                       /* 0x06 */
    u8 luck;                            /* 0x07 */
    u8 bonuses[6];                      /* 0x08  won with Sources */
    u8 limitLevel;                      /* 0x0E  1 to 4 */
    u8 limitGauge;                      /* 0x0F */
    u8 name[12];                        /* 0x10 */
    u8 weapon;                          /* 0x1C */
    u8 armor;                           /* 0x1D */
    u8 accessory;                       /* 0x1E  NOBODY: none */
    u8 statusFlags;                     /* 0x1F  SAD, FURIOUS */
    u8 row;                             /* 0x20  1: front row */
    u8 levelProgress;                   /* 0x21  0 to 61 */
    u16 limitsLearned;                  /* 0x22  one bit for each limit */
    u16 kills;                          /* 0x24 */
    u16 limitUses[3];                   /* 0x26  how often it used the first limit of each level */
    u16 hp;                             /* 0x2C */
    u16 baseHp;                         /* 0x2E  most HP without materia */
    u16 mp;                             /* 0x30 */
    u16 baseMp;                         /* 0x32 */
    u8 unk34[4];                        /* 0x34 */
    u16 maxHp;                          /* 0x38 */
    u16 maxMp;                          /* 0x3A */
    u32 exp;                            /* 0x3C */
    s32 weaponMateria[8];               /* 0x40  the number in the low byte, the AP above; -1: none */
    s32 armorMateria[8];                /* 0x60 */
    s32 expToNext;                      /* 0x80 */
} SavedCharacter;
typedef struct {
    u8 curves[9];                       /* 0x00  the curve of each value: six stats, HP, MP, experience */
    u8 unk09[3];                        /* 0x09 */
    u8 limits[12];                      /* 0x0C */
    u16 killsNeeded[2];                 /* 0x18  for the first limit of the second and the third level; 0xFFFF: never */
    u16 usesNeeded[3][2];               /* 0x1C  of a level's first limit, for its second one; 0xFFFF: never */
    s32 limitDivisors[4];               /* 0x28  one for each level of limits */
} CharacterGrowth;
#define HP 6                            /* the curves behind those */
#define MP 7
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
void LoadLevelWork(LevelWork *work, SavedCharacter *saved);
#define TOP_LEVEL 99
#define BAR 61
void StoreLevelWork(LevelWork *work, SavedCharacter *saved);
extern CharacterGrowth characterGrowth[];
void PrepareLevelWork(LevelWork *work);
#define MOST_EXP 999999999
#define STATS 6                         /* strength, vitality, magic, spirit, dexterity, luck */
void RaiseLevels(LevelWork *work);
s32 GetExpForLevel(LevelWork *work, s32 level);
void RaisePrimaryStat(LevelWork *work, s32 stat);
void RaiseMaxHp(LevelWork *work);
void RaiseMaxMp(LevelWork *work);
#define EXP 8
typedef struct {
    u8 rate;                            /* 0x0 */
    s8 base;                            /* 0x1 */
} CurvePiece;
extern CurvePiece growthCurves[][8];
extern u8 BattleRandomByte(void);
s32 GetGrowthStep(s32 lead);
s32 GetStatCurveValue(LevelWork *work, s32 level, s32 stat);
s32 GetHpCurveValue(LevelWork *work, s32 level);
s32 GetMpCurveValue(LevelWork *work, s32 level);
extern u8 statGains[];
extern u8 hpGains[];
extern u8 mpGains[];

/*
 * @routine namemenu 801D16B4 LoadLevelWork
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
 * @routine namemenu 801D1738 StoreLevelWork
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
 * @routine namemenu 801D1838 PrepareLevelWork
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
 * @routine namemenu 801D18B0 RaiseLevels
 * WHAT IT DOES: Adds the experience and raises every level it is enough for.
 * HOW: Keeps the first 16 steps in the values, though nothing here reads them. The experience stops at 999999999.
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
 * @routine namemenu 801D19CC GetExpForLevel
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
 * @routine namemenu 801D1AA0 GetGrowthStep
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
 * @routine namemenu 801D1AF4 GetStatCurveValue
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
 * @routine namemenu 801D1B58 GetHpCurveValue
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
 * @routine namemenu 801D1BAC GetMpCurveValue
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
 * @routine namemenu 801D1C10 RaisePrimaryStat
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
 * @routine namemenu 801D1C90 RaiseMaxHp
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
 * @routine namemenu 801D1D84 RaiseMaxMp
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
