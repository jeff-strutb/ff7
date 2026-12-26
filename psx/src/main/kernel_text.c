/* The game's texts: where each stands, how it is unpacked, and how names and numbers are put in.
 * A text ends with 255. 249 stands in front of a byte that says: repeat what came before. 234 to
 * 241 stand in front of two bytes and call for a name, a number or another text. */
#include "ff7.h"
#include "save_records.h"

#define TEXT_END 255
#define TEXT_REPEAT 249
#define TEXT_INSERT 234
#define INSERT_KINDS 8
#define NONE 255
#define UNPACKED_SIZE 256
#define NAME_LENGTH 12
#define CHARACTERS 9

/* An attack or an item: only the byte that names its text or picture is used here. */
typedef struct {
    /* 0x00 */ u8 unk00[16];
    /* 0x10 */ u8 look;
    /* 0x11 */ u8 unk11[11];
} ActionData;                                       /* 0x1C bytes */

/* One of the ten in a battle, as the battle's pictures know it. */
typedef struct {
    /* 0x00 */ u8 unk00[15];
    /* 0x0F */ u8 letter;
    /* 0x10 */ u8 unk10[25];
    /* 0x29 */ u8 flags;
    /* 0x2A */ u8 unk2A[18];
    /* 0x3C */ s16 mp;
    /* 0x3E */ u8 unk3E[6];
} UnitLook;                                         /* 0x44 bytes */

/* One of the ten in a battle, as the battle's rules know it. */
typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 flags;
    /* 0x08 */ u8 unk08[40];
    /* 0x30 */ s32 maxMp;
    /* 0x34 */ u8 unk34[52];
} UnitRules;                                        /* 0x68 bytes */

/* One of the enemies' places in the battle: which kind of enemy stands there. */
typedef struct {
    s16 kind;
    u8 unk02[14];
} EnemyPlace;

/* One of the party's places in the battle. */
typedef struct {
    s8 character;
    u8 unk01[15];
} PartyPlace;

typedef struct {
    u8 name[32];
    u8 unk20[152];
} EnemyData;                                        /* 0xB8 bytes */

extern s32 attack_kind_starts[];
extern u16 bag_kind_starts[];
extern u8 bag_text_kinds[];
extern u8 attack_text_starts[];
extern u8 text_kind_sections[];
extern u8 no_text[];
extern s32 text_section_count;
extern s32 text_memory_used;
extern u8 unpacked_text[];
extern u8 enemy_name_text[];
extern u8 text_memory[];
extern u16 text_sections[];
extern ActionData attackRecords[];
extern ActionData itemRecords[];
extern UnitLook actorTimers[];
extern EnemyData sceneEnemies[];
extern u8 sceneAttackNames[][32];
extern s32 battleLetterACode;
extern UnitRules actorValues[];
extern s32 digitZeroChar;
extern EnemyPlace formationEnemies[];
extern PartyPlace shown_actors[];

extern void FillInTextValues(u8 *dest, u8 *source, s16 *values);
extern u8 *GetBattleMessage(s32 index);

u8 *AppendGameText(u8 *dest, u8 *source, s32 most);
u8 *FindKernelText(s32 section, s32 index, s32 group);
u8 *ExpandTextValues(u8 *dest, u8 *source);
u8 *UnpackKernelText(u8 *packed, u8 *window);
u8 *GetBattleText(s32 index);
u8 *GetUnpackedBattleText(s32 index);
u8 *GetKernelText(u32 kind, s32 index, s32 group);

/*
 * @routine main 80014C70 TextSectionsClear
 * WHAT IT DOES: Empties the memory for texts.
 * HOW: No section and no byte is in use.
 * Entry: nothing. Exit: text_section_count and text_memory_used are 0.
 */
void TextSectionsClear(void)
{
    text_section_count = 0;
    text_memory_used = 0;
}

/*
 * @routine main 80014C80 ReserveKernelText
 * WHAT IT DOES: Takes memory for the next section of texts.
 * HOW: Notes where the section begins and moves the end of what is in use.
 * Entry: the section's size. Exit: where it goes.
 */
u8 *ReserveKernelText(s32 size)
{
    u8 *section;

    text_sections[text_section_count++] = text_memory_used;
    section = text_memory + text_memory_used;
    text_memory_used += size;
    return section;
}

/*
 * @routine main 80014CBC GetActionTargetInfoKind
 * WHAT IT DOES: Finds the look that belongs to an attack or an item.
 * HOW: Magic, summons and enemy skills are parts of one table of attacks that begin at different
 *      places. Items have a table of their own. Weapons and what comes after them have no look.
 * Entry: the kind, 0 to 4, and the number within it. Exit: the look, or -1.
 */
s32 GetActionTargetInfoKind(s32 kind, s32 index)
{
    u8 look = NONE;
    s32 result = -1;

    switch (kind) {
    case 0:
    case 1:
    case 2:
        look = attackRecords[attack_kind_starts[kind] + index].look;
        break;
    case 4:
        if (index < 128) {
            look = itemRecords[index].look;
        }
        break;
    }
    if (look != NONE) {
        result = look;
    }
    return result;
}

/*
 * @routine main 80014D58 AppendGameText
 * WHAT IT DOES: Copies a text without its end.
 * HOW: Copies up to the end mark, or until the limit is used up.
 * Entry: where to, where from, the most letters; -1 for no limit. Exit: the place after the
 *        last letter.
 */
u8 *AppendGameText(u8 *dest, u8 *source, s32 most)
{
    while (*source != TEXT_END) {
        *dest++ = *source++;
        if (--most == -1) {
            break;
        }
    }
    return dest;
}

/*
 * @routine main 80014D9C FindKernelText
 * WHAT IT DOES: Finds a packed text.
 * HOW: A section begins with a table of offsets, one for each text.
 * Entry: the section, the text's number, what to add to the section. Exit: the text.
 */
u8 *FindKernelText(s32 section, s32 index, s32 group)
{
    u16 *offsets = (u16 *)(text_sections[section + group] + text_memory);

    return (u8 *)offsets + offsets[index];
}

/*
 * @routine main 80014DD0 AppendKernelText
 * WHAT IT DOES: Puts a text of a section into another text.
 * HOW: Finds it and copies it as a whole.
 * Entry: the section, the text's number, where to. Exit: the place after it.
 */
u8 *AppendKernelText(s32 section, s32 index, u8 *dest)
{
    return AppendGameText(dest, FindKernelText(section, index, 0), -1);
}

/*
 * @routine main 80014E0C AppendCharacterName
 * WHAT IT DOES: Puts a character's name into a text.
 * HOW: Looks for the character in the saved game. One who is not there has no name.
 * Entry: the character, where to. Exit: the place after the name.
 */
u8 *AppendCharacterName(s32 character, u8 *dest)
{
    s32 i;

    for (i = 0; i < CHARACTERS; i++) {
        if (character_records[i].id == character) {
            dest = AppendGameText(dest, character_records[i].name, NAME_LENGTH);
            break;
        }
    }
    return dest;
}

/*
 * @routine main 80014E74 ExpandTextValues
 * WHAT IT DOES: Copies a text and puts in the names, numbers and other texts it calls for.
 * HOW: A byte from 234 to 241 says what is wanted and the two after it say which: a character, the
 *      name of an item, a number, one who fights, a text of section 9, an enemy's letter, a text of
 *      section 16, or a text of any section. Repeats are copied as they stand.
 * Entry: where to, the text. Exit: where to.
 */
u8 *ExpandTextValues(u8 *dest, u8 *source)
{
    s32 digits[16];
    s32 count;
    u16 value;
    s32 place = 0;
    u8 letter = 0;
    u8 *out = dest;

    while (letter != TEXT_END) {
        letter = source[place++];
        if (letter >= TEXT_INSERT && letter < TEXT_INSERT + INSERT_KINDS) {
            value = source[place++] << 8;
            value |= source[place++];
            switch (letter - TEXT_INSERT) {
            case 0:
                out = AppendCharacterName(value, out);
                break;
            case 1:
                out = AppendGameText(out, GetKernelText(4, value, 8), -1);
                break;
            case 2:
                count = 0;
                while ((u32)count < 16) {
                    digits[count++] = value % 10;
                    value = value / 10;
                    if (value == 0) {
                        break;
                    }
                }
                for (; count > 0; count--) {
                    *out++ = digits[count - 1] + digitZeroChar;
                }
                break;
            case 3:
                if (value < 3) {
                    out = AppendCharacterName(shown_actors[value].character, out);
                } else if (value >= 4) {
                    out = AppendGameText(out, sceneEnemies[formationEnemies[value - 4].kind].name, 32);
                }
                break;
            case 4:
                out = AppendKernelText(9, value, out);
                break;
            case 5:
                if (value < 26) {
                    *out++ = value + battleLetterACode;
                }
                break;
            case 6:
                out = AppendKernelText(16, value, out);
                break;
            case 7:
                out = AppendKernelText(value >> 8, value & 0xFF, out);
                break;
            }
        } else {
            *out++ = letter;
            if (letter == TEXT_REPEAT) {
                *out++ = source[place++];
            }
        }
    }
    return dest;
}

/*
 * @routine main 800150E4 UnpackKernelText
 * WHAT IT DOES: Unpacks a text.
 * HOW: After 249 comes a byte that says how far back, up to 66 bytes, and how many letters, 4 to 10,
 *      to take again from the text as it was packed. Everything else is copied. At most 256 letters
 *      are written.
 * Entry: the packed text, the text the distances count in. Exit: the text at unpacked_text.
 */
u8 *UnpackKernelText(u8 *packed, u8 *window)
{
    s32 from;
    s32 count;
    s32 i;
    u8 letter;
    u32 written = 0;
    s32 read = 0;

    while (written < UNPACKED_SIZE) {
        letter = packed[read++];
        if (letter == TEXT_REPEAT) {
            letter = packed[read++];
            from = read - 3;
            from -= letter & 0x3F;
            count = (letter >> 6) * 2 + 4;
            for (i = 0; i < count; i++) {
                letter = window[from];
                from++;
                unpacked_text[written++] = letter;
            }
        } else if (letter >= TEXT_INSERT && letter < TEXT_INSERT + INSERT_KINDS) {
            unpacked_text[written++] = letter;
            unpacked_text[written++] = packed[read++];
            unpacked_text[written++] = packed[read++];
        } else {
            unpacked_text[written++] = letter;
        }
        if (letter == TEXT_END) {
            break;
        }
    }
    return unpacked_text;
}

/*
 * @routine main 800151F4 GetBattleText
 * WHAT IT DOES: Finds a text of the battle, still packed.
 * HOW: These are section 16.
 * Entry: the text's number. Exit: the packed text.
 */
u8 *GetBattleText(s32 index)
{
    return FindKernelText(16, index, 0);
}

/*
 * @routine main 8001521C GetUnpackedBattleText
 * WHAT IT DOES: Gives a text of the battle.
 * HOW: Finds it and unpacks it.
 * Entry: the text's number. Exit: the text at unpacked_text.
 */
u8 *GetUnpackedBattleText(s32 index)
{
    u8 *packed = GetBattleText(index);

    return UnpackKernelText(packed, packed);
}

/*
 * @routine main 80015248 GetKernelText
 * WHAT IT DOES: Gives the name or the description of nearly anything: a command, an attack, an item,
 *      an enemy, a message of the battle.
 * HOW: Kind 4 is all that can be in the bag. Its number says whether it is an item, a weapon, armour,
 *      an accessory or something after these, and becomes a kind and a number of its own. Kinds 0 to
 *      3 are parts of one section. Kind 6 is a command. Kind 7 is an enemy: the letter is added when
 *      there are several of its kind, a note when a certain state is set, and HP and MP when it was
 *      sensed. Kind 8 is a message with names and numbers put in. Kind 9 is a name of the scene.
 * Entry: the kind, the number, 0 for a name or 8 for a description. Exit: the text; an empty one when
 *        there is none.
 */
u8 *GetKernelText(u32 kind, s32 index, s32 group)
{
    u8 buffer[256];
    s16 values[2];
    u8 *out;
    u8 *source;
    u8 *result = no_text;
    s32 unit;
    u32 i;

    if (kind == 4) {
        for (i = 0; i < 5; i++) {
            if (index < bag_kind_starts[i + 1]) {
                kind = bag_text_kinds[i];
                index -= bag_kind_starts[i];
                break;
            }
        }
    }
    if (kind == 3 && index == 127) {
        index = NONE;
    }
    if (index != NONE) {
        if (kind < 4 && index + attack_text_starts[kind] < 224) {
            index += attack_text_starts[kind];
        }
        if (text_kind_sections[kind] != NONE) {
            result = FindKernelText(text_kind_sections[kind] + group, index, 0);
            if (group == 0) {
                result = UnpackKernelText(result, result);
            }
        } else {
            switch ((s32)kind) {
            case 6:
                if (index < 16) {
                    result = FindKernelText(17, index, 0);
                } else {
                    result = FindKernelText(9, index, 0);
                }
                break;
            case 7:
                if (index < 6) {
                    out = enemy_name_text;
                    unit = index + 4;
                    out = AppendGameText(out, sceneEnemies[formationEnemies[index].kind].name, 32);
                    if (actorTimers[unit].letter != NONE) {
                        *out++ = actorTimers[unit].letter + battleLetterACode;
                    }
                    if (actorValues[unit].flags & 0x40) {
                        out = AppendGameText(out, GetUnpackedBattleText(113), -1);
                    }
                    if (actorTimers[unit].flags & 0x40) {
                        values[0] = actorTimers[unit].mp;
                        values[1] = actorValues[unit].maxMp;
                        out = AppendGameText(out, GetUnpackedBattleText(127), -1);
                        FillInTextValues(out, GetUnpackedBattleText(114), values);
                        ExpandTextValues(buffer, out);
                        out = AppendGameText(out, buffer, -1);
                    }
                    *out = TEXT_END;
                    result = enemy_name_text;
                }
                break;
            case 8:
                if (index >= 256) {
                    source = GetBattleMessage(index - 256);
                } else {
                    source = GetBattleText(index);
                }
                result = ExpandTextValues(buffer, source);
                result = UnpackKernelText(result, source);
                break;
            case 9:
                result = sceneAttackNames[index];
                break;
            }
        }
    }
    return result;
}
