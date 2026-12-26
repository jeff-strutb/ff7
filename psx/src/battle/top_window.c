/* The window at the top of the battle: a message, the name of an action, or the help text of what is chosen. */
#include "menu_drawing.h"

#define PARTY_SIZE 3
#define FIRST_ENEMY 4
#define UNITS 12
#define NOTHING 0xFF
#define NO_ITEM 0xFFFF
#define HELP_WANTED 0x4000              /* menu_settings */
#define NAMES_ENEMIES 0x40              /* partyFieldFlags */
#define TARGET_IS_GROUP 4               /* targetMode */
#define TEXT_ALL_ALLIES 5
#define TEXT_ALL_ENEMIES 6

/* The line of the list under a cursor. The Japanese release has two columns of items and of summons. */
#ifdef JAPAN
#define ITEM_AT(cursor) ((cursor).firstRow * 2 + ((cursor).row * 2 + (cursor).column))
#define SUMMON_AT(cursor) ((cursor).firstRow * 2 + ((cursor).row * 2 + (cursor).column))
#else
#define ITEM_AT(cursor) ((cursor).row + (cursor).firstRow)
#define SUMMON_AT(cursor) ((cursor).column + (cursor).row + (cursor).firstRow)
#endif

typedef struct {
    u8 id;                              /* 0x0 */
    u8 unk1[5];                         /* 0x1 */
} CommandLine;

typedef struct {
    u8 id;                              /* 0x0 */
    u8 unk1[7];                         /* 0x1 */
} SpellLine;

/* What a member of the party fights with. */
typedef struct {
    u8 unk000[0x4C];                    /* 0x000 */
    CommandLine commands[16];           /* 0x04C  four to a column */
    u8 limits[4];                       /* 0x0AC */
    u8 unk0B0[0x58];                    /* 0x0B0 */
    SpellLine magic[56];                /* 0x108  three to a row */
    SpellLine summons[16];              /* 0x2C8 */
    SpellLine enemySkills[24];          /* 0x348  two to a row */
    u8 unk408[0x38];                    /* 0x408 */
} Member;                               /* 0x440 bytes */

typedef struct {
    u16 item;                           /* 0x0 */
    u8 unk2[4];                         /* 0x2 */
} BattleItem;

typedef struct {
    u8 unk00[0x10];                     /* 0x00 */
    u8 name[12];                        /* 0x10 */
    u8 unk1C[0x68];                     /* 0x1C */
} SavedCharacter;                       /* 0x84 bytes */

typedef struct {
    u8 unk000[0x14A];                   /* 0x000 */
    u16 livingEnemies;                  /* 0x14A  one bit each */
} BattleView;

extern s32 characterRecordNumbers[];
extern SavedCharacter character_records[];
extern u8 party_members[];
extern u8 partyFieldFlags;
extern u16 menu_settings;
extern Member memberBattleRecords[];
extern u8 battle_message_shown;
extern u16 battle_message_number;
extern s16 targetNotAllowed;
extern s32 action_name_wanted;
extern s32 action_name_command;
extern s32 action_name_number;
extern u8 no_help_text[];
extern u8 targetMode;
extern u8 pointedActor;
extern u8 *window_text;
extern u8 cinematicEffectActive;
extern BattleView battleSetup;
extern BattleItem battleItems[];

extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern void DrawActorTurnMarker(s32 actor);
extern void DrawBattleTextWindow(u32 *places, s32 window, u8 command, u16 number, s32 unused);

/*
 * @routine battle 800DCFD4 DrawBattleTopWindow
 * WHAT IT DOES: Draws the window at the top of the battle.
 * HOW: A message comes before the name of an action, which is asked for again at each picture. When the player wants help
 *      texts, a second window tells of the thing under the cursor of the window that has the input: its command,
 *      item, spell or limit, or the name of the target. It is empty while that window is not open. With a flag of the
 *      saved game set, each living enemy is given to another routine first.
 * Entry: the drawing list. Exit: the packets.
 */
void DrawBattleTopWindow(u32 *places)
{
    u8 letters[256];
    RECT area;
    s32 i;
    Member *member;
    SpellLine *lines;
    s32 number;
    u8 *limits;

    if (partyFieldFlags & NAMES_ENEMIES) {
        for (i = FIRST_ENEMY; i < UNITS; i++) {
            if (battleSetup.livingEnemies >> i & 1) {
                DrawActorTurnMarker((u8)i);
            }
        }
    }
    if (battle_message_shown) {
        window_text = GetKernelText(TEXT_BATTLE, battle_message_number, TEXT_NAME);
        DrawBattleTextWindow(places, WINDOW_MESSAGE, 0, 0, 0);
    } else if (action_name_wanted) {
        DrawBattleTextWindow(places, WINDOW_ACTION_NAME, action_name_command, action_name_number, 0);
        action_name_wanted = 0;
    }
    if (menu_settings & HELP_WANTED) {
        window_text = no_help_text;
        switch (battleInputWindow) {
        case WINDOW_COMMANDS:
            if (battleWindowStates[WINDOW_COMMANDS] == WINDOW_RUNNING) {
                member = memberBattleRecords;
                window_text = GetKernelText(
                    TEXT_COMMAND, member[commandMember].commands[battleMenuCursors[commandMember][CURSOR_COMMANDS].column * 4
                                                                  + battleMenuCursors[commandMember][CURSOR_COMMANDS].row].id,
                    TEXT_HELP);
            }
            break;
        case WINDOW_CHANGE:
            if (battleWindowStates[WINDOW_CHANGE] == WINDOW_RUNNING) {
                window_text = GetKernelText(TEXT_COMMAND, 18, TEXT_HELP);
            }
            break;
        case WINDOW_DEFEND:
            if (battleWindowStates[WINDOW_DEFEND] == WINDOW_RUNNING) {
                window_text = GetKernelText(TEXT_COMMAND, 19, TEXT_HELP);
            }
            break;
        case WINDOW_ITEMS:
            if (battleWindowStates[WINDOW_ITEMS] == WINDOW_RUNNING) {
                number = battleItems[ITEM_AT(battleMenuCursors[commandMember][CURSOR_ITEMS])].item;
                if (number != NO_ITEM) {
                    window_text = GetKernelText(TEXT_ITEM, number, TEXT_HELP);
                }
            }
            break;
        case WINDOW_MAGIC:
            if (battleWindowStates[WINDOW_MAGIC] == WINDOW_RUNNING) {
                lines = memberBattleRecords[commandMember].magic;
                number = lines[battleMenuCursors[commandMember][CURSOR_MAGIC].firstRow * 3
                               + (battleMenuCursors[commandMember][CURSOR_MAGIC].row * 3
                                  + battleMenuCursors[commandMember][CURSOR_MAGIC].column)].id;
                if (number != NOTHING) {
                    window_text = GetKernelText(TEXT_MAGIC, number, TEXT_HELP);
                }
            }
            break;
        case WINDOW_SUMMONS:
            if (battleWindowStates[WINDOW_SUMMONS] == WINDOW_RUNNING) {
                lines = memberBattleRecords[commandMember].summons;
                number = lines[SUMMON_AT(battleMenuCursors[commandMember][CURSOR_SUMMONS])].id;
                if (number != NOTHING) {
                    window_text = GetKernelText(TEXT_SUMMON, number, TEXT_HELP);
                }
            }
            break;
        case WINDOW_ENEMY_SKILLS:
            if (battleWindowStates[WINDOW_ENEMY_SKILLS] == WINDOW_RUNNING) {
                lines = memberBattleRecords[commandMember].enemySkills;
                number = lines[battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].firstRow * 2
                               + (battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].row * 2
                                  + battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].column)].id;
                if (number != NOTHING) {
                    window_text = GetKernelText(TEXT_ENEMY_SKILL, number, TEXT_HELP);
                }
            }
            break;
        case WINDOW_LIMITS:
            if (battleWindowStates[WINDOW_LIMITS] == WINDOW_RUNNING) {
                limits = memberBattleRecords[limitMember].limits;
                window_text = GetKernelText(TEXT_LIMIT, limits[battleMenuCursors[limitMember][CURSOR_LIMITS].row], TEXT_HELP);
            }
            break;
        case WINDOW_COIN:
            if (battleWindowStates[WINDOW_COIN] == WINDOW_RUNNING) {
                member = memberBattleRecords;
                window_text = GetKernelText(
                    TEXT_COMMAND, member[commandMember].commands[battleMenuCursors[commandMember][CURSOR_COMMANDS].column * 4
                                                                  + battleMenuCursors[commandMember][CURSOR_COMMANDS].row].id,
                    TEXT_HELP);
            }
            break;
        case 0:
            if (!targetNotAllowed && !cinematicEffectActive) {
                if (targetMode & TARGET_IS_GROUP) {
                    if (pointedActor >= PARTY_SIZE) {
                        window_text = GetKernelText(TEXT_BATTLE, TEXT_ALL_ENEMIES, TEXT_NAME);
                    } else {
                        window_text = GetKernelText(TEXT_BATTLE, TEXT_ALL_ALLIES, TEXT_NAME);
                    }
                } else {
                    if (pointedActor >= PARTY_SIZE) {
                        window_text = GetKernelText(TEXT_ACTOR, pointedActor - FIRST_ENEMY, TEXT_NAME);
                    } else {
                        window_text = character_records[characterRecordNumbers[party_members[pointedActor]]].name;
                    }
                }
            }
            break;
        }
        DrawBattleTextWindow(places, WINDOW_HELP, 0, 0, 0);
    }
}
