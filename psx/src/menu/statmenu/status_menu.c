/* The status menu: the values of a member, then the elements, then the statuses. The Japanese release
 * has the elements and the statuses on one page. */
#include "../menu.h"

#define FULL_GAUGE 255
#define STATUS_SADNESS 0x10
#define STATUS_FURY 0x20
#define BAR 61
#define RIGHT_EDGE 350                  /* where a line of words ends */
#define PACKETS_EACH 0x2000

#define ELEMENTS 9
#define ELEMENT_KINDS 4                 /* attack, halve, invalid, absorb */
#define STATUSES 27
#define STATUS_WITHOUT_NAME 19
#define STATUS_KINDS 2                  /* attack, defend */
#define LETTERS_IN_ROW 13

/* status_page: what is shown. Circle goes to the next. */
#define PAGE_VALUES 0
#define PAGE_ELEMENTS 1                 /* in the Japanese release the statuses stand below them */
#define PAGE_STATUSES 2

/* The Japanese release writes its short words with the small signs, the American one with the letters of
 * the other texts. The rows of the texts and the places differ with them. */
#ifdef JAPAN
#define DrawLabelLow DrawMenuSignsLow
#define TEXT_LENGTH 10
#define PAGE_AFTER_ELEMENTS PAGE_VALUES
#define PROPERTIES_Y 73
#define EQUIPMENT_Y 139
#define ACCESSORY_LABEL_X 0             /* the word is longer than the two above it */
#define EQUIPMENT_LABEL_DOWN 3          /* how far a word stands below the name beside it */
#define LABEL_UP 0                      /* how far a word stands above its row */
#else
#define DrawLabelLow DrawMenuTextLow
#define TEXT_LENGTH 15
#define PAGE_AFTER_ELEMENTS PAGE_STATUSES
#define PROPERTIES_Y 77
#define EQUIPMENT_Y 141
#define ACCESSORY_LABEL_X 16
#define EQUIPMENT_LABEL_DOWN 0
#define LABEL_UP 2
#endif

/* Texts status_menu_texts. */
#define TEXT_ELEMENT 0
#define TEXT_EFFECT 1
#define TEXT_ATTACK 2
#define TEXT_DEFEND 3
#define TEXT_HALVE 4
#define TEXT_INVALID 5
#define TEXT_ABSORB 6
#define TEXT_FIRST_STAT 10              /* six names */
#define TEXT_FIRST_FIGURE 16            /* seven */
#define TEXT_WEAPON 23
#define TEXT_ARMOR 24
#define TEXT_ACCESSORY 25
#define TEXT_LIMIT_LEVEL 26

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

/* A letter of a text that is written with two bytes each. */
typedef struct {
    u8 code;
    u8 letter;
} LongLetter;

/* The part of a member's values that this menu shows with elements and statuses. */
typedef struct {
    /* 0x000 */ u16 attackElements;     /* one bit each */
    /* 0x002 */ u16 halvedElements;
    /* 0x004 */ u16 nullifiedElements;
    /* 0x006 */ u16 absorbedElements;
    /* 0x008 */ s32 attackStatuses;
    /* 0x00C */ s32 resistedStatuses;
    /* 0x010 */ u8 unk010[0x430];       /* the rest of this member and the beginning of the next */
} MemberProperties;                     /* 0x440 bytes */

extern MemberProperties member_properties[];   /* 0x3C bytes into memberBattleRecords */

extern s32 status_page;
#ifndef JAPAN
extern u8 status_element_names[][10];             /* names of the elements */
extern u8 status_names[][20];             /* names of the statuses */
#endif
extern u8 status_menu_texts[][TEXT_LENGTH];
extern RECT status_menu_window[];
extern s16 status_command_widths[];                /* widths of the command window for one to four columns */
extern RECT status_command_window;                 /* only its height is used */
extern u8 status_menu_gauge_colours[][3];              /* colours of the limit gauge */
extern MenuCursor status_menu_cursors[];
extern s32 status_menu_member;                  /* the member who is shown */
#ifndef JAPAN
extern u8 status_menu_packets[][PACKETS_EACH];   /* more room for packets, one for each picture */
#endif

#ifdef JAPAN
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
#endif
extern s32 DrawMenuLetterLow(s32 x, s32 y, s32 colour, s32 letter);
extern void DrawShadedBarLow(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
extern void PlayStatusMenuSound(s32 sound);
extern void DrawStatusMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia);

/*
 * @routine statmenu 801D0040 StatusMenuOpen
 * WHAT IT DOES: Opens the status menu.
 * HOW: Sets up two cursors, which the menu does not use, and begins with the values.
 * Entry: menu_member the member. Exit: nothing.
 */
void StatusMenuOpen(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */

    MenuCursorInit(&status_menu_cursors[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&status_menu_cursors[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0);
    status_page = PAGE_VALUES;
    status_menu_member = menu_member;
}

/*
 * @routine statmenu 801D0114 DrawStatusMemberLow
 * WHAT IT DOES: Draws the member who is shown.
 * HOW: His values and his portrait at the top left.
 * Entry: status_menu_member the member. Exit: nothing.
 */
void DrawStatusMemberLow(void)
{
    RECT window;

    DrawMemberSummaryLow(62, 14, status_menu_member);
    DrawPartyPortraitLow(10, 9, 48, 48, 0, status_menu_member * 48 + 56, 48, 48, status_menu_member + 13, 0);
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
}

/*
 * @routine statmenu 801D01B4 TestMemberStatuses
 * WHAT IT DOES: Draws the statuses as single signs, white for those the member has. Nothing is known to
 *      reach it in the American release; the Japanese one draws its page with it.
 * HOW: One text holds a sign for each element and then for each status. They stand in two rows of
 *      thirteen; the last has its own place.
 * Entry: the place, 0 for those he attacks with or 1 for those he is safe from. Exit: nothing.
 */
void TestMemberStatuses(s32 x, s32 y, s32 kind)
{
    s32 i;
    s32 on;
    LongLetter *text;
    s32 left;
    s32 top;
    RECT unused[2];                     /* the frame has room for them, nothing uses them */

    for (i = 0; i < STATUSES; i++) {
        if (i == STATUS_WITHOUT_NAME) {
            continue;
        }
        text = (LongLetter *)GetKernelText(TEXTS_BATTLE, 11, TEXT_NAME);
        switch (kind) {
        case 0:
            on = member_properties[status_menu_member].attackStatuses & 1 << i;
            break;
        case 1:
            on = member_properties[status_menu_member].resistedStatuses & 1 << i;
            break;
        }
        if (i != STATUSES - 1) {
            left = x + (i % LETTERS_IN_ROW * 14 + 106);
            if (i > STATUS_WITHOUT_NAME) {
                left -= 14;
            }
            top = y + kind * 32;
            if (i / LETTERS_IN_ROW) {
                top += 16;
            }
            DrawMenuLetterLow(left, top, on ? COLOUR_WHITE : COLOUR_GREY,
                          text[i + ELEMENTS].letter << 8 | text[i + ELEMENTS].code);
        } else {
            DrawMenuLetterLow(x + 274, y + kind * 32 + 16, on ? COLOUR_WHITE : COLOUR_GREY,
                          text[STATUSES - 1 + ELEMENTS].letter << 8 | text[STATUSES - 1 + ELEMENTS].code);
        }
    }
}

/*
 * @routine statmenu 801D037C DrawElementLetters
 * WHAT IT DOES: Draws the elements as single signs, white for those that count. Nothing is known to reach
 *      it in the American release; the Japanese one draws its page with it.
 * HOW: The same text as for the statuses, which begins with the elements.
 * Entry: the place, the kind: 0 attack, 1 halve, 2 invalid, 3 absorb. Exit: nothing.
 */
void DrawElementLetters(s32 x, s32 y, s32 kind)
{
    s32 i;
    s32 on;
    LongLetter *text;
    RECT unused[2];                     /* as above */

    for (i = 0; i < ELEMENTS; i++) {
        text = (LongLetter *)GetKernelText(TEXTS_BATTLE, 11, TEXT_NAME);
        switch (kind) {
        case 0:
            on = member_properties[status_menu_member].attackElements & 1 << i;
            break;
        case 1:
            on = member_properties[status_menu_member].halvedElements & 1 << i;
            break;
        case 2:
            on = member_properties[status_menu_member].nullifiedElements & 1 << i;
            break;
        case 3:
            on = member_properties[status_menu_member].absorbedElements & 1 << i;
            break;
        }
        DrawMenuLetterLow(x + 106 + i * 14, y + kind * 16, on ? COLOUR_WHITE : COLOUR_GREY,
                      text[i].letter << 8 | text[i].code);
    }
}

/*
 * @routine statmenu 801D053C DrawStatusPropertiesLow
 * WHAT IT DOES: Draws the page of the elements or that of the statuses.
 * HOW: Writes all names, white for those that count, and goes to the next line at the right edge. The
 *      second half of the statuses puts its packets into room of its own. In the Japanese release both
 *      are one page, with a single sign for each element and each status.
 * Entry: the place. Exit: nothing.
 */
#ifdef JAPAN
void DrawStatusPropertiesLow(s32 x, s32 y)
{
    RECT unused;                        /* as above */
    RECT window;

    DrawElementLetters(x, y, 0);
    DrawElementLetters(x, y, 1);
    DrawElementLetters(x, y, 2);
    DrawElementLetters(x, y, 3);
    TestMemberStatuses(x, y + 68, 0);
    TestMemberStatuses(x, y + 68, 1);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 62, &window);
    DrawLabelLow(x, y + 4, status_menu_texts[TEXT_ELEMENT], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 4, status_menu_texts[TEXT_ATTACK], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 20, status_menu_texts[TEXT_HALVE], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 36, status_menu_texts[TEXT_INVALID], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 52, status_menu_texts[TEXT_ABSORB], COLOUR_BLUE);
    DrawLabelLow(x, y + 72, status_menu_texts[TEXT_EFFECT], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 72, status_menu_texts[TEXT_ATTACK], COLOUR_BLUE);
    DrawLabelLow(x + 48, y + 104, status_menu_texts[TEXT_DEFEND], COLOUR_BLUE);
    DrawModeAdd(0, 1, 63, &window);
}
#else
void DrawStatusPropertiesLow(s32 x, s32 y)
{
    s32 bit;
    s32 kind;
    s32 on;
    s32 width;
    s32 i;
    s32 line;
    s32 left;

    switch (status_page) {
    case PAGE_ELEMENTS:
        DrawMenuTextLow(x - 16, y - 16, status_menu_texts[TEXT_ELEMENT], COLOUR_BLUE);
        DrawMenuTextLow(x, y, status_menu_texts[TEXT_ATTACK], COLOUR_BLUE);
        DrawMenuTextLow(x, y + 34, status_menu_texts[TEXT_HALVE], COLOUR_BLUE);
        DrawMenuTextLow(x, y + 68, status_menu_texts[TEXT_INVALID], COLOUR_BLUE);
        DrawMenuTextLow(x, y + 102, status_menu_texts[TEXT_ABSORB], COLOUR_BLUE);
        for (kind = 0; kind < ELEMENT_KINDS; kind++) {
            left = x + 45;
            for (i = 0, line = 0; i < ELEMENTS; i++) {
                bit = 1 << i;
                switch (kind) {
                case 0:
                    on = member_properties[status_menu_member].attackElements & bit;
                    break;
                case 1:
                    on = member_properties[status_menu_member].halvedElements & bit;
                    break;
                case 2:
                    on = member_properties[status_menu_member].nullifiedElements & bit;
                    break;
                case 3:
                    on = member_properties[status_menu_member].absorbedElements & bit;
                    break;
                }
                width = GetTextWidthLow(status_element_names[i]);
                if (width + left > RIGHT_EDGE) {
                    line++;
                    left = x + 45;
                }
                DrawMenuTextLow(left, y + kind * 34 + line * 14, status_element_names[i], on ? COLOUR_WHITE : COLOUR_GREY);
                width = GetTextWidthLow(status_element_names[i]);
                left = left + (width + 10);
            }
        }
        break;
    case PAGE_STATUSES:
        x -= 16;
        y -= 2;
        DrawMenuTextLow(x - 14, y - 14, status_menu_texts[TEXT_EFFECT], COLOUR_BLUE);
        DrawMenuTextLow(x - 10, y, status_menu_texts[TEXT_ATTACK], COLOUR_BLUE);
        DrawMenuTextLow(x - 10, y + 72, status_menu_texts[TEXT_DEFEND], COLOUR_BLUE);
        for (kind = 0; kind < STATUS_KINDS; kind++) {
            left = x + 35;
            if (kind == 1) {
                PacketPlaceKeep();
                PacketPlaceSet(status_menu_packets[menu_picture]);
            }
            for (i = 0, line = 0; i < STATUSES; i++) {
                if (i == STATUS_WITHOUT_NAME) {
                    continue;
                }
                bit = 1 << i;
                switch (kind) {
                case 0:
                    on = member_properties[status_menu_member].attackStatuses & bit;
                    break;
                case 1:
                    on = member_properties[status_menu_member].resistedStatuses & bit;
                    break;
                }
                width = GetTextWidthLow(status_names[i]);
                if (width + left > RIGHT_EDGE) {
                    line++;
                    left = x + 35;
                }
                DrawMenuTextLow(left, y + kind * 72 + line * 14, status_names[i], on ? COLOUR_WHITE : COLOUR_GREY);
                width = GetTextWidthLow(status_names[i]);
                left = left + (width + 6);
            }
        }
        PacketPlaceRestore();
        break;
    }
}
#endif

/*
 * @routine statmenu 801D0B74 DrawStatusEquipmentLow
 * WHAT IT DOES: Draws what the member wears.
 * HOW: The names of the three things, and below weapon and armor their materia.
 * Entry: the place. Exit: nothing.
 */
void DrawStatusEquipmentLow(s32 x, s32 y)
{
    s32 character;
    SavedCharacter *records;

    character = characterRecordNumbers[savedGame.partyMembers[status_menu_member]];
    records = savedGame.characterRecords;
    DrawMenuTextLow(x + 56, y, GetItemName(records[character].weapon + FIRST_WEAPON), COLOUR_WHITE);
    DrawMenuTextLow(x + 56, y + 32, GetItemName(records[character].armor + FIRST_ARMOR), COLOUR_WHITE);
    if (records[character].accessory != NOTHING) {
        DrawMenuTextLow(x + 56, y + 64, GetItemName(records[character].accessory + FIRST_ACCESSORY), COLOUR_WHITE);
    }
    DrawLabelLow(x + 16, y + EQUIPMENT_LABEL_DOWN, status_menu_texts[TEXT_WEAPON], COLOUR_BLUE);
    DrawLabelLow(x + 16, y + 32 + EQUIPMENT_LABEL_DOWN, status_menu_texts[TEXT_ARMOR], COLOUR_BLUE);
    DrawLabelLow(x + ACCESSORY_LABEL_X, y + 64 + EQUIPMENT_LABEL_DOWN, status_menu_texts[TEXT_ACCESSORY], COLOUR_BLUE);
    DrawStatusMateriaSlotsLow(x + 48, y + 16, weaponTable[records[character].weapon].materiaSlots, records[character].weaponMateria);
    DrawStatusMateriaSlotsLow(x + 48, y + 48, armorRecords[records[character].armor].materiaSlots, records[character].armorMateria);
}

/*
 * @routine statmenu 801D0D28 DrawStatusValuesLow
 * WHAT IT DOES: Draws the member's six stats and the seven figures he fights with.
 * HOW: The names first, then the numbers. A quarter of the dexterity is added to the armor's Defense%.
 * Entry: the place. Exit: nothing.
 */
void DrawStatusValuesLow(s32 x, s32 y)
{
    RECT window;
    s32 character;
    s32 magicAttack;
    s32 magicEvade;
    s32 magicDefense;
    s32 i;
    s32 attack;
    s32 evade;
    s32 defense;
    s32 accuracy;

    character = savedGame.partyMembers[status_menu_member];
    for (i = 0; i < 6; i++) {
        DrawLabelLow(x, y + i * 12 - LABEL_UP, status_menu_texts[i + TEXT_FIRST_STAT], COLOUR_BLUE);
    }
    DrawNumberLow(x + 74, y, memberBattleRecords[status_menu_member].strength, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 12, memberBattleRecords[status_menu_member].dexterity, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 24, memberBattleRecords[status_menu_member].vitality, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 36, memberBattleRecords[status_menu_member].magic, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 48, memberBattleRecords[status_menu_member].spirit, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 60, memberBattleRecords[status_menu_member].luck, 5, COLOUR_WHITE);
#ifndef JAPAN
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 63, &window);
#endif
    y += 77;
    for (i = 0; i < 7; i++) {
        DrawLabelLow(x, y + i * 12 - LABEL_UP, status_menu_texts[i + TEXT_FIRST_FIGURE], COLOUR_BLUE);
    }
    attack = memberBattleRecords[status_menu_member].attack;
    accuracy = weaponTable[savedGame.characterRecords[characterRecordNumbers[character]].weapon].accuracy;
    defense = memberBattleRecords[status_menu_member].defense;
    evade = memberBattleRecords[status_menu_member].dexterity / 4
        + armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].evade;
    magicAttack = memberBattleRecords[status_menu_member].magicAttack;
    magicDefense = memberBattleRecords[status_menu_member].magicDefense;
    magicEvade = armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].magicEvade;
    DrawNumberLow(x + 74, y, attack, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 12, accuracy, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 24, defense, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 36, evade, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 48, magicAttack, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 60, magicDefense, 5, COLOUR_WHITE);
    DrawNumberLow(x + 74, y + 72, magicEvade, 5, COLOUR_WHITE);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 63, &window);
}

/*
 * @routine statmenu 801D116C DrawStatusGaugesLow
 * WHAT IT DOES: Draws the experience, the bar to the next level and the limit gauge.
 * HOW: A full gauge changes its colour with the pictures. Otherwise its colour tells of sadness or fury.
 * Entry: the number of the picture. Exit: nothing.
 */
void DrawStatusGaugesLow(s32 frame)
{
    RECT window;
    s32 character;
    s32 same;
    s32 red;
    s32 green;
    s32 blue;

    character = characterRecordNumbers[savedGame.partyMembers[status_menu_member]];
    same = character;
    if (savedGame.characterRecords[same].limitGauge == FULL_GAUGE) {
        red = status_menu_gauge_colours[frame >> 1 & 7][0];
        green = status_menu_gauge_colours[frame >> 1 & 7][1];
        blue = status_menu_gauge_colours[frame >> 1 & 7][2];
    } else if (savedGame.characterRecords[same].statusFlags & STATUS_SADNESS) {
        red = status_menu_gauge_colours[0][0];
        green = status_menu_gauge_colours[0][1];
        blue = status_menu_gauge_colours[0][2];
    } else if (savedGame.characterRecords[same].statusFlags & STATUS_FURY) {
        red = status_menu_gauge_colours[2][0];
        green = status_menu_gauge_colours[2][1];
        blue = status_menu_gauge_colours[2][2];
    } else {
        red = 128;
        green = 32;
        blue = 80;
    }
    DrawShadedBarLow(253, 51, savedGame.characterRecords[same].limitGauge * BAR / 256, 6, red, green, blue);
    DrawMenuTextLow(148, 11, GetKernelText(TEXTS_BATTLE, 9, TEXT_NAME), COLOUR_WHITE);
#ifndef JAPAN
    DrawLabelLow(148, 36, GetKernelText(TEXTS_BATTLE, 44, TEXT_NAME), COLOUR_WHITE);
    DrawLabelLow(148, 48, status_menu_texts[TEXT_LIMIT_LEVEL], COLOUR_WHITE);
#endif
    DrawShadedBarLow(206, 27, savedGame.characterRecords[character].levelProgress, 6, 128, 32, 32);
    DrawMenuSpriteLow(205, 26, 136, 8, 64, 8, COLOUR_WHITE, 0);
    DrawMenuSpriteLow(266, 13, 248, 8, 8, 8, COLOUR_WHITE, 0);
    DrawMenuSpriteLow(306, 38, 248, 8, 8, 8, COLOUR_WHITE, 0);
    DrawNumberLow(196, 13, savedGame.characterRecords[character].exp, 10, COLOUR_WHITE);
    DrawNumberLow(236, 38, savedGame.characterRecords[character].expToNext, 10, COLOUR_WHITE);
#ifdef JAPAN
    DrawLabelLow(148, 38, GetKernelText(TEXTS_BATTLE, 44, TEXT_NAME), COLOUR_WHITE);
    DrawLabelLow(148, 50, status_menu_texts[TEXT_LIMIT_LEVEL], COLOUR_WHITE);
#endif
    DrawNumberLow(212, 50, savedGame.characterRecords[character].limitLevel, 1, COLOUR_WHITE);
    DrawMenuSpriteLow(252, 50, 136, 8, 64, 8, COLOUR_WHITE, 0);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 63, &window);
}

/*
 * @routine statmenu 801D14E0 DrawStatusCommandsLow
 * WHAT IT DOES: Draws the window with the member's commands.
 * HOW: Four below each other, in as many columns as he has. The columns after the first stand 8 further
 *      right.
 * Entry: the place. Exit: nothing.
 */
void DrawStatusCommandsLow(s32 x, s32 y)
{
    RECT window;
    RECT area;
    Member *member;
    s32 columns;
    s32 column;
    s32 row;
    s32 gap;

    member = &memberBattleRecords[status_menu_member];
    columns = member->commandColumns;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < 4; row++) {
            if (member->commands[row + column * 4].id != NOTHING) {
                gap = columns > 1 && column > 0 ? 8 : 0;
                DrawLabelLow(x + 6 + column * 44 + gap, y + row * 12 + 7 - LABEL_UP,
                              GetKernelText(TEXTS_COMMANDS, member->commands[row + column * 4].id, TEXT_NAME),
                              COLOUR_WHITE);
            }
        }
    }
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 127, &window);
    SetMenuRect(&area, x, y, status_command_widths[columns - 1], status_command_window.h);
    DrawMenuWindowLow(&area);
}

/*
 * @routine statmenu 801D167C UpdateStatusScreen
 * WHAT IT DOES: One picture of the status menu: draws the page and does what the buttons ask.
 * HOW: Circle goes from page to page, L1 and R1 to the other members, Cross back to the main menu. There
 *      are three pages, two in the Japanese release.
 * Entry: the number of the picture. Exit: nothing.
 */
void UpdateStatusScreen(s32 frame)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    RECT window;
    s32 i;

    DrawMenuTitleLow(menu_picture);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 127, &window);
    DrawStatusMemberLow();
    switch (status_page) {
    case PAGE_VALUES:
        DrawStatusCommandsLow(178, 69);
        DrawStatusEquipmentLow(170, EQUIPMENT_Y);
        DrawStatusValuesLow(36, 61);
        DrawStatusGaugesLow(frame);
        break;
    case PAGE_ELEMENTS:
#ifndef JAPAN
    case PAGE_STATUSES:
#endif
        DrawStatusPropertiesLow(38, PROPERTIES_Y);
        DrawStatusGaugesLow(frame);
        break;
    }
    for (i = 0; i < 1; i++) {
        DrawMenuWindowLow(&status_menu_window[i]);
    }
    if (!GetMenuTransition()) {
        switch (status_page) {
        case PAGE_VALUES:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayStatusMenuSound(SOUND_CURSOR);
                status_page = PAGE_ELEMENTS;
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayStatusMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            }
            break;
        case PAGE_ELEMENTS:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayStatusMenuSound(SOUND_CURSOR);
                status_page = PAGE_AFTER_ELEMENTS;
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayStatusMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            }
            break;
#ifndef JAPAN
        case PAGE_STATUSES:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayStatusMenuSound(SOUND_CURSOR);
                status_page = PAGE_VALUES;
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayStatusMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            }
            break;
#endif
        }
        if (menu_pad_repeated & BUTTON_L1) {
            PlayStatusMenuSound(SOUND_CURSOR);
            do {
                status_menu_member--;
                if (status_menu_member < 0) {
                    status_menu_member = PARTY_SIZE - 1;
                }
            } while (savedGame.partyMembers[status_menu_member] == NOBODY);
        } else if (menu_pad_repeated & BUTTON_R1) {
            PlayStatusMenuSound(SOUND_CURSOR);
            do {
                status_menu_member++;
                if (status_menu_member >= PARTY_SIZE) {
                    status_menu_member = 0;
                }
            } while (savedGame.partyMembers[status_menu_member] == NOBODY);
        }
    }
}

/*
 * @routine statmenu 801D1960 StatusMenuClose
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void StatusMenuClose(void)
{
}
