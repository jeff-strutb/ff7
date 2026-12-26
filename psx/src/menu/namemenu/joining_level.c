/* @build new late */
/* The level of a character who joins the party. */
#include "../menu.h"

#define CHARACTERS 9
#define VALUES 8                        /* six stats, most HP, most MP */

/* How a character grows. */
typedef struct {
    /* 0x00 */ u8 curves[9];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 joiningLevel;         /* added to the average, twice as large; bit 0: a fixed level */
    /* 0x0B */ u8 unk0B[0x2D];
} CharacterGrowth;                      /* 0x38 bytes */

/* The values while levels are added. */
typedef struct {
    /* 0x00 */ s32 piece;
    /* 0x04 */ u8 character;
    /* 0x05 */ u8 level;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u16 before[VALUES];
    /* 0x18 */ u16 after[VALUES];
    /* 0x28 */ CharacterGrowth *growth;
    /* 0x2C */ s32 expBefore;
    /* 0x30 */ s32 expAfter;
    /* 0x34 */ s32 won;
    /* 0x38 */ u8 unk38[0x50];
} LevelWork;                            /* 0x88 bytes */

extern CharacterGrowth characterGrowth[];
extern void LoadLevelWork(LevelWork *work, SavedCharacter *saved);
extern void StoreLevelWork(LevelWork *work, SavedCharacter *saved);
extern void PrepareLevelWork(LevelWork *work);
extern void RaiseLevels(LevelWork *work);
extern s32 GetExpForLevel(LevelWork *work, s32 level);

/*
 * @routine namemenu 801D14E8 LevelUpToParty
 * WHAT IT DOES: Brings a character who joins to the average level of the others.
 * HOW: Takes the average of those who are with the party, and adds what belongs to the character. For
 *      a character with a fixed level all values begin at 0. Then the levels are won as after a battle.
 * Entry: the character's record. Exit: nothing.
 */
void LevelUpToParty(SavedCharacter *saved)
{
    LevelWork work;
    s32 level;
    s32 count;
    s8 extra;
    s32 i;
    s32 j;

    level = 0;
    count = 0;
    extra = 0;
    if (saved->character < CHARACTERS) {
        extra = characterGrowth[saved->character].joiningLevel;
    }
    for (i = 0; i < CHARACTERS; i++) {
        if (savedGame.availableCharacters & 1 << i) {
            for (j = 0; j < CHARACTERS; j++) {
                if (savedGame.characterRecords[j].character == i) {
                    if (i == saved->character) {
                        break;
                    }
                    level += savedGame.characterRecords[j].level;
                    count++;
                    break;
                }
            }
        }
    }
    if (!count) {
        count = 1;
        level = saved->level;
    }
    level /= count;
    if (extra & 1) {
        level = savedGame.countdownAndVars[0x22];
    } else {
        level += extra / 2;
    }
    if (level < 1) {
        level = 1;
    }
    LoadLevelWork(&work, saved);
    if (extra & 1) {
        work.expBefore = 0;
        work.level = 1;
        for (i = 0; i < VALUES; i++) {
            work.before[i] = 0;
        }
    }
    PrepareLevelWork(&work);
    work.won = GetExpForLevel(&work, level - 1);
    RaiseLevels(&work);
    StoreLevelWork(&work, saved);
}
