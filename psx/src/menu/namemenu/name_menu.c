/* The screen where the player names a character or the chocobo. */
#include "../menu.h"

#ifdef JAPAN
#define NAME_LETTERS 6
#define LATIN_ROWS 5                    /* the letters of the west need fewer rows */
#define LETTER_LINE 14                  /* from one row of letters to the next, for the hand */
#else
#define NAME_LETTERS 9
#define LATIN_ROWS 7
#define LETTER_LINE 16
#endif
#define CHOCOBO_LETTERS 6
#define ROWS 9
#define COLUMNS 10
#define CHOCOBO 9                       /* name_menu_character: the name is the chocobo's */
#define CHOCOBO_ASKED 100               /* from this number on as well */
#define YOUNG_CLOUD 6                   /* his record is the sixth while the past is told */
#define SEPHIROTH 7
#define TEXT_END 255
#define BUTTON_START 0x800
#define ALL_ITEMS (ITEM_KINDS)
#define NINETY_NINE (99 << 9)
#define ONLY_NUMBER 256                 /* taken from a materia's number: all AP bits are set */

/* name_menu_state */
#define STEP_FADE_IN 0
#define STEP_CHOOSE 1
#define STEP_FADE_OUT 2
#define STEP_DONE -1

/* name_menu_part: which part has the cursor. */
#define PART_LETTERS 0
#define PART_WORDS 1

/* name_menu_signs: which signs can be chosen. */
#define SIGNS_HIRAGANA 0
#define SIGNS_KATAKANA 1
#define SIGNS_LATIN 2

/* The words beside the letters. In the Japanese release the first three are the kinds of signs. */
#ifdef JAPAN
#define WORD_SPACE 3
#define WORD_DELETE 4
#define WORD_SELECT 5
#define WORD_DEFAULT 6
#define WORDS 7
#define SPACE_COLUMN 8                  /* an empty place in the table of the first signs */
#define SPACE_ROW 4
#else
#define WORD_SPACE 0
#define WORD_DELETE 1
#define WORD_SELECT 2
#define WORD_DEFAULT 3
#define WORDS 4
#endif

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

/* Puts a cursor at the top of a list. */
#define SET_CURSOR(c, columns, rows, turnColumns, turnRows) \
    (c).column = 0, (c).row = 0, (c).firstColumn = 0, (c).firstRow = 0, \
    (c).visibleColumns = (columns), (c).visibleRows = (rows), \
    (c).totalColumns = (columns), (c).totalRows = (rows), \
    (c).columnWrap = (turnColumns), (c).rowWrap = (turnRows), \
    (c).columnStep = 0, (c).rowStep = 0, (c).scrollState = 0

extern u16 heldButtons;                  /* buttons held */
extern u8 window_packet_buffers[2][WINDOW_PACKET_BYTES];        /* room for the packets of the two pictures */
extern u8 *name_portraits[];                /* the portraits */
extern u8 cheat_names[][16];             /* names that give things */
extern u8 default_names[][12];             /* the names the characters have at first */
extern u8 name_menu_words[][8];              /* the words */
#ifdef JAPAN
extern s32 name_menu_word_lines[];           /* the line each word stands on: there are gaps */
#endif
extern u8 hiragana_letters[];
extern u8 katakana_letters[];
extern u8 latin_letters[];
extern s32 name_menu_part;
extern s32 name_menu_signs;
extern s32 name_menu_character;                  /* who gets a name */
extern SavedCharacter starting_records[];     /* records of all characters as they begin */
extern s32 cheat_magic_materia[];                /* magic materia */
extern s32 cheat_summon_materia[];                /* summon materia */
extern s32 cheat_command_materia[];                /* command materia */
extern s32 cheat_bahamut_materia[];                /* the two Bahamuts */
extern u32 *name_menu_list;                 /* the drawing list of this picture */
extern u32 name_menu_lists[];
extern MenuCursor name_menu_cursors[];
extern u8 typed_name[];                 /* the name as it is now */
extern u8 typed_name_length;                   /* its letters */
extern DRAWENV name_menu_draw_envs[];
extern DISPENV name_menu_display_envs[];
extern u8 name_menu_kept_palettes[];                 /* the palettes that the portrait takes the place of */
extern s32 name_menu_picture;                  /* which of the two pictures is drawn */
extern s32 name_menu_state;

extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern void PadUpdateMenus(void);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
extern void DrawCharacterPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 character, s32 seeThrough);
extern void DrawLevelLine(s32 left, s32 right, s32 y, s32 colour);
extern void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PictureFileLoad(void *file, s32 x, s32 y, s32 paletteX, s32 paletteY);
extern void DrawListSet(u32 *list);
extern s32 DrawMenuLetterLow(s32 x, s32 y, s32 colour, s32 letter);
extern void PlayNameMenuSound(s32 sound);
extern s32 FadeTileStep(s32 change);
extern void LevelUpToParty(SavedCharacter *saved);

/*
 * @routine namemenu 801D01CC CheatFillStock
 * WHAT IT DOES: Fills the stock with everything and makes all characters available.
 * HOW: 99 of each item, and the materia one after the other. The numbers that no materia has become 29.
 *      The first piece is 53. It writes 256 materia, though the stock has room for 200: the rest falls on
 *      what the saved game keeps behind it.
 * Entry: nothing. Exit: nothing.
 */
void CheatFillStock(void)
{
    s32 i;
    s32 materia;

    for (i = 0; i < ALL_ITEMS; i++) {
        savedGame.itemStock[i] = i | NINETY_NINE;
    }
    for (i = 0; i < 256; i++) {
        materia = i - i / 91 * 91;
        if ((materia < 46 || materia > 47) && materia != 45 && materia != 38 && materia != 63
            && (materia < 66 || materia > 67) && materia != 17) {
            savedGame.materiaStock[i] = materia;
        } else {
            savedGame.materiaStock[i] = 29;
        }
    }
    savedGame.materiaStock[0] = 53;
    savedGame.availableCharacters = 0xFFFF;
}

/*
 * @routine namemenu 801D02C8 ResetSharedRecord
 * WHAT IT DOES: Gives a character the record he begins with.
 * HOW: Copies it.
 * Entry: the number of the record. Exit: nothing.
 */
void ResetSharedRecord(s32 character)
{
    savedGame.characterRecords[character] = starting_records[character];
}

/*
 * @routine namemenu 801D0328 SetDefaultName
 * WHAT IT DOES: Puts in the name a character has at first.
 * HOW: Copies up to the end sign and counts. The count stays below NAME_LETTERS.
 * Entry: name_menu_character the character. Exit: nothing.
 */
void SetDefaultName(void)
{
    s32 i;

    for (i = 0, typed_name_length = 0; i < 15; i++, typed_name_length++) {
        typed_name[i] = default_names[name_menu_character][i];
        if (default_names[name_menu_character][i] == TEXT_END) {
            typed_name[i + 1] = TEXT_END;
            if (i > NAME_LETTERS - 1) {
                typed_name_length = NAME_LETTERS - 1;
            }
            break;
        }
    }
}

/*
 * @routine namemenu 801D0400 OpenNameScreen
 * WHAT IT DOES: Makes the screen ready.
 * HOW: Sets the two cursors, loads the portrait and puts in the first name. Young Cloud and Sephiroth get
 *      their first records here. The Japanese release begins with Japanese signs.
 * Entry: name_menu_character the character. Exit: nothing.
 */
void OpenNameScreen(void)
{
    name_menu_part = PART_LETTERS;
#ifdef JAPAN
    name_menu_signs = SIGNS_HIRAGANA;
#else
    name_menu_signs = SIGNS_LATIN;
#endif
    SET_CURSOR(name_menu_cursors[PART_LETTERS], COLUMNS, ROWS, 0, 0);
    SET_CURSOR(name_menu_cursors[PART_WORDS], 1, WORDS, 0, 1);
    if (name_menu_character == YOUNG_CLOUD) {
        ResetSharedRecord(YOUNG_CLOUD);
    }
    if (name_menu_character == SEPHIROTH) {
        ResetSharedRecord(SEPHIROTH);
    }
    if (name_menu_character >= CHOCOBO_ASKED) {
        name_menu_character = CHOCOBO;
    }
    AllPalettesStore(name_menu_kept_palettes);
    PictureFileLoad(name_portraits[name_menu_character], 832, 256, 384, 0);
    SetDefaultName();
}

/*
 * @routine namemenu 801D05BC GetPageLetter
 * WHAT IT DOES: Tells which letter stands at a place of the table.
 * HOW: Each of the three kinds of signs has a table of ten columns.
 * Entry: the kind of signs, the column, the row. Exit: the letter.
 */
s32 GetPageLetter(s32 signs, s32 column, s32 row)
{
    s32 letter;

    switch (signs) {
    case SIGNS_HIRAGANA:
        letter = hiragana_letters[row * COLUMNS + column];
        break;
    case SIGNS_KATAKANA:
        letter = katakana_letters[row * COLUMNS + column];
        break;
    case SIGNS_LATIN:
        letter = latin_letters[row * COLUMNS + column];
        break;
    }
    return letter;
}

/*
 * @routine namemenu 801D066C AddNameLetter
 * WHAT IT DOES: Adds a letter to the name.
 * HOW: When the name is as long as it can be, the last letter is written over. The chocobo's name is
 *      shorter, but not in the Japanese release: there all names have six letters.
 * Entry: the letter. Exit: nothing.
 */
void AddNameLetter(s32 letter)
{
#ifdef JAPAN
    if (typed_name_length != NAME_LETTERS - 1) {
        typed_name[typed_name_length++] = letter;
        typed_name[typed_name_length] = TEXT_END;
    } else {
        typed_name[typed_name_length] = letter;
        typed_name[typed_name_length + 1] = TEXT_END;
    }
#else
    if (name_menu_character != CHOCOBO) {
        if (typed_name_length != NAME_LETTERS - 1) {
            typed_name[typed_name_length++] = letter;
            typed_name[typed_name_length] = TEXT_END;
        } else {
            typed_name[typed_name_length] = letter;
            typed_name[typed_name_length + 1] = TEXT_END;
        }
    } else {
        if (typed_name_length != CHOCOBO_LETTERS - 1) {
            typed_name[typed_name_length++] = letter;
            typed_name[typed_name_length] = TEXT_END;
        } else {
            typed_name[typed_name_length] = letter;
            typed_name[typed_name_length + 1] = TEXT_END;
        }
    }
#endif
}

/*
 * @routine namemenu 801D0724 DeleteNameLetter
 * WHAT IT DOES: Takes the last letter of the name away.
 * HOW: At the last place the letter goes first and the cursor stays; the next time the cursor goes back.
 * Entry: nothing. Exit: nothing.
 */
void DeleteNameLetter(void)
{
    if (typed_name_length) {
#ifdef JAPAN
        if (typed_name_length != NAME_LETTERS - 1) {
            typed_name_length--;
            typed_name[typed_name_length] = TEXT_END;
        } else if (typed_name[typed_name_length] == TEXT_END) {
            typed_name_length--;
            typed_name[typed_name_length] = TEXT_END;
        } else {
            typed_name[typed_name_length] = TEXT_END;
        }
#else
        if (name_menu_character != CHOCOBO) {
            if (typed_name_length != NAME_LETTERS - 1) {
                typed_name_length--;
                typed_name[typed_name_length] = TEXT_END;
            } else if (typed_name[typed_name_length] == TEXT_END) {
                typed_name_length--;
                typed_name[typed_name_length] = TEXT_END;
            } else {
                typed_name[typed_name_length] = TEXT_END;
            }
        } else {
            if (typed_name_length != CHOCOBO_LETTERS - 1) {
                typed_name_length--;
                typed_name[typed_name_length] = TEXT_END;
            } else if (typed_name[typed_name_length] == TEXT_END) {
                typed_name_length--;
                typed_name[typed_name_length] = TEXT_END;
            } else {
                typed_name[typed_name_length] = TEXT_END;
            }
        }
#endif
    }
}

/*
 * @routine namemenu 801D07D8 CheatByName
 * WHAT IT DOES: Gives things to a player who typed one of five names. Nothing is known to reach it.
 * HOW: The names are written with the signs of the Japanese game. When all places are the same, the
 *      first name gives everything, the others a kind of materia, each piece with all its AP.
 * Entry: the number of the name. Exit: nothing, though a value is declared.
 */
s32 CheatByName(s32 which)
{
    s32 i;
    s32 j;

    for (i = 0; i < NAME_LETTERS; i++) {
        if (cheat_names[which][i] != savedGame.characterRecords[name_menu_character].name[i]) {
            break;
        }
        if (i == NAME_LETTERS - 1) {
            switch (which) {
            case 0:
                CheatFillStock();
                break;
            case 1:
                for (j = 0; j < 21; j++) {
                    AddMateria(cheat_magic_materia[j] - ONLY_NUMBER);
                }
                break;
            case 2:
                for (j = 0; j < 16; j++) {
                    AddMateria(cheat_summon_materia[j] - ONLY_NUMBER);
                }
                break;
            case 3:
                for (j = 0; j < 7; j++) {
                    AddMateria(cheat_command_materia[j] - ONLY_NUMBER);
                }
                break;
            case 4:
                for (j = 0; j < 2; j++) {
                    AddMateria(cheat_bahamut_materia[j] - ONLY_NUMBER);
                }
                break;
            }
        }
    }
}

/*
 * @routine namemenu 801D099C StepNameScreen
 * WHAT IT DOES: One picture of the screen: draws it and does what the buttons ask.
 * HOW: Fades in and out. The cursor moves over the letters or over the four words beside them. The word
 *      that ends it copies the name to the character's record, or to the place of the chocobo's name.
 *      Cloud's name goes to the young Cloud as well. In the Japanese release L1, R1 and three more words
 *      change the kind of signs, and the word for the kind that is shown is green.
 * Entry: the number of the picture. Exit: nothing; name_menu_state becomes -1 when the picture is dark.
 */
void StepNameScreen(s32 frame)
{
    RECT area;
    RECT window;
    s32 row;
    s32 i;
#ifdef JAPAN
    s32 word;
    s32 colour;
#endif

    if (name_menu_state == STEP_FADE_IN) {
        if (!FadeTileStep(-10)) {
            name_menu_state = STEP_CHOOSE;
        }
    } else {
        if (name_menu_state == STEP_FADE_OUT && FadeTileStep(10) == 255) {
            name_menu_state = STEP_DONE;
        }
    }
    if (name_menu_state == STEP_CHOOSE) {
        i = name_menu_cursors[name_menu_part].column;
        MenuCursorMove(&name_menu_cursors[name_menu_part]);
        if (menu_pad_repeated & BUTTON_L1) {
            PlayNameMenuSound(SOUND_CURSOR);
#ifdef JAPAN
            if (--name_menu_signs < 0) {
                name_menu_signs = SIGNS_LATIN;
            }
#endif
        } else if (menu_pad_repeated & BUTTON_R1) {
            PlayNameMenuSound(SOUND_CURSOR);
#ifdef JAPAN
            name_menu_signs = (name_menu_signs + 1) % 3;
#endif
        }
        if (name_menu_signs == SIGNS_LATIN && name_menu_cursors[PART_LETTERS].row >= LATIN_ROWS) {
            name_menu_cursors[PART_LETTERS].row = LATIN_ROWS - 1;
        }
        switch (name_menu_part) {
        case PART_LETTERS:
            DrawWindowHand(name_menu_cursors[PART_LETTERS].column * 20 + 20, name_menu_cursors[PART_LETTERS].row * LETTER_LINE + 100);
            if (menu_pad_repeated & BUTTON_RIGHT && i == name_menu_cursors[name_menu_part].column
                && !(heldButtons & (BUTTON_UP | BUTTON_DOWN))) {
                PlayNameMenuSound(SOUND_CURSOR);
                name_menu_part = PART_WORDS;
            } else if (menu_pad_repeated & BUTTON_CIRCLE) {
                PlayNameMenuSound(SOUND_CURSOR);
                AddNameLetter(GetPageLetter(name_menu_signs, name_menu_cursors[PART_LETTERS].column,
                                            name_menu_cursors[PART_LETTERS].row));
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayNameMenuSound(SOUND_BACK);
                DeleteNameLetter();
            }
            break;
        case PART_WORDS:
#ifdef JAPAN
            DrawWindowHand(276, name_menu_word_lines[name_menu_cursors[PART_WORDS].row] * 14 + 99);
#else
            DrawWindowHand(276, name_menu_cursors[PART_WORDS].row * 16 + 155);
#endif
            if (menu_pad_repeated & BUTTON_LEFT && i == name_menu_cursors[name_menu_part].column) {
                PlayNameMenuSound(SOUND_CURSOR);
                name_menu_part = PART_LETTERS;
            }
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                PlayNameMenuSound(SOUND_CURSOR);
                switch (name_menu_cursors[name_menu_part].row) {
#ifdef JAPAN
                case SIGNS_HIRAGANA:
                    name_menu_signs = SIGNS_HIRAGANA;
                    break;
                case SIGNS_KATAKANA:
                    name_menu_signs = SIGNS_KATAKANA;
                    break;
                case SIGNS_LATIN:
                    name_menu_signs = SIGNS_LATIN;
                    break;
                case WORD_SPACE:
                    AddNameLetter(GetPageLetter(SIGNS_HIRAGANA, SPACE_COLUMN, SPACE_ROW));
#else
                case WORD_SPACE:
                    AddNameLetter(0);
#endif
                    break;
                case WORD_DELETE:
                    DeleteNameLetter();
                    break;
                case WORD_SELECT:
                    if (typed_name_length) {
                        if (name_menu_character != CHOCOBO) {
                            for (i = 0; i < NAME_LETTERS; i++) {
                                savedGame.characterRecords[name_menu_character].name[i] = typed_name[i];
                                if (!name_menu_character) {
                                    savedGame.characterRecords[YOUNG_CLOUD].name[i] = typed_name[i];
                                }
                            }
                            savedGame.characterRecords[name_menu_character].name[i] = TEXT_END;
                        } else {
                            for (i = 0; i < CHOCOBO_LETTERS; i++) {
                                savedGame.countdownAndVars[0x220 + i] = typed_name[i];
                            }
                            savedGame.countdownAndVars[0x220 + i] = TEXT_END;
                        }
                        name_menu_state = STEP_FADE_OUT;
                    }
                    break;
                case WORD_DEFAULT:
                    SetDefaultName();
                    break;
                }
            }
            break;
        }
        if (menu_pad_repeated & BUTTON_START) {
            name_menu_part = PART_WORDS;
            name_menu_cursors[PART_WORDS].row = WORD_SELECT;
            PlayNameMenuSound(SOUND_CURSOR);
        }
    }
    for (row = 0; row < ROWS; row++) {
        for (i = 0; i < COLUMNS; i++) {
            switch (name_menu_signs) {
            case SIGNS_HIRAGANA:
                DrawMenuSignLow(i * 20 + 48, row * 14 + 98, hiragana_letters[row * COLUMNS + i], COLOUR_WHITE);
                break;
            case SIGNS_KATAKANA:
                DrawMenuSignLow(i * 20 + 48, row * 14 + 98, katakana_letters[row * COLUMNS + i], COLOUR_WHITE);
                break;
            case SIGNS_LATIN:
                if (row < LATIN_ROWS) {
#ifdef JAPAN
                    DrawMenuSignLow(i * 20 + 48, row * 14 + 98, latin_letters[row * COLUMNS + i], COLOUR_WHITE);
#else
                    DrawMenuLetterLow(i * 20 + 48, row * 16 + 98, COLOUR_WHITE, latin_letters[row * COLUMNS + i]);
                    SET_RECT(window, 0, 0, 256, 256);
                    DrawModeAdd(0, 1, 126, &window);
#endif
                }
                break;
            }
        }
    }
#ifdef JAPAN
    /* the words stand in three groups, with an empty line between them */
    for (row = 0, word = 0; row < ROWS; row++) {
        if (row != 3 && row != 6) {
            if (row < SIGNS_HIRAGANA || row > SIGNS_LATIN || name_menu_signs != row) {
                colour = COLOUR_WHITE;
            } else {
                colour = COLOUR_GREEN;
            }
            DrawMenuSignsLow(304, row * 14 + 98, name_menu_words[word], colour);
            word++;
        }
    }
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
    for (i = 0; i < NAME_LETTERS; i++) {
        if (i == typed_name_length) {
            DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, frame & 4 ? 0xFFFF00 : 0x808000);
        } else {
            DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, 0xFFFFFF);
        }
    }
#else
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
    for (row = 0; row < WORDS; row++) {
        DrawMenuTextLow(304, row * 16 + 154, name_menu_words[row], COLOUR_WHITE);
    }
    if (name_menu_character != CHOCOBO) {
        for (i = 0; i < NAME_LETTERS; i++) {
            if (i == typed_name_length) {
                DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, frame & 4 ? 0xFFFF00 : 0x808000);
            } else {
                DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, 0xFFFFFF);
            }
        }
    } else {
        for (i = 0; i < CHOCOBO_LETTERS; i++) {
            if (i == typed_name_length) {
                DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, frame & 4 ? 0xFFFF00 : 0x808000);
            } else {
                DrawLevelLine(i * 13 + 100, i * 13 + 111, 66, 0xFFFFFF);
            }
        }
    }
#endif
    for (i = 0; i < NAME_LETTERS; i++) {
        if (typed_name[i] == TEXT_END) {
            break;
        }
        DrawMenuLetterLow(i * 13 + 100, 52, COLOUR_WHITE, typed_name[i]);
    }
    DrawMenuTextLow(32, 14, GetKernelText(TEXTS_BATTLE, 10, TEXT_NAME), COLOUR_WHITE);
    DrawCharacterPortraitLow(22, 36, 48, 48, 0, 0, 48, 48, 0, 0);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 127, &window);
    SetMenuRect(&area, 0, 5, 364, 27);
    DrawMenuWindowLow(&area);
    SetMenuRect(&area, 0, 32, 364, 56);
    DrawMenuWindowLow(&area);
    SetMenuRect(&area, 0, 88, 284, 136);
    DrawMenuWindowLow(&area);
    SetMenuRect(&area, 280, 88, 84, 136);
    DrawMenuWindowLow(&area);
}

/*
 * @routine namemenu 801D1254 FinishNaming
 * WHAT IT DOES: Ends the screen: the character joins.
 * HOW: Anybody but Cloud and the chocobo comes to the level of the others, with all HP and MP. Then the
 *      palettes go back to video memory.
 * Entry: name_menu_character the character. Exit: nothing.
 */
void FinishNaming(void)
{
    if (name_menu_character != CHOCOBO && name_menu_character) {
        LevelUpToParty(&savedGame.characterRecords[characterRecordNumbers[name_menu_character]]);
        savedGame.characterRecords[name_menu_character].hp = savedGame.characterRecords[name_menu_character].baseHp;
        savedGame.characterRecords[name_menu_character].mp = savedGame.characterRecords[name_menu_character].baseMp;
    }
    AllPalettesLoad(name_menu_kept_palettes);
}

/*
 * @routine namemenu 801D131C RunNameMenu
 * WHAT IT DOES: Runs the screen where a name is chosen.
 * HOW: Has two pictures of its own and shows one while it draws the other, until the screen is done.
 * Entry: the character, or 100 and more for the chocobo. Exit: nothing.
 */
void RunNameMenu(s32 character)
{
    s32 frame;

    MenuPicturesSetUp(name_menu_draw_envs, name_menu_display_envs);
    name_menu_character = character;
    name_menu_state = STEP_FADE_IN;
    frame = 0;
    OpenNameScreen();
    name_menu_picture = 0;
    while (1) {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[name_menu_picture]);
        name_menu_list = &name_menu_lists[name_menu_picture];
        ClearOTag(name_menu_list, 1);
        DrawListSet(name_menu_list);
        StepNameScreen(frame);
        if (name_menu_state == STEP_DONE) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&name_menu_display_envs[name_menu_picture]);
        PutDrawEnv(&name_menu_draw_envs[name_menu_picture]);
        DrawOTag(name_menu_list);
        frame++;
        name_menu_picture ^= 1;
    }
    VSync(0);
    FinishNaming();
    PutDispEnv(&name_menu_display_envs[0]);
    PutDrawEnv(&name_menu_draw_envs[0]);
    VSync(0);
    PutDispEnv(&name_menu_display_envs[1]);
    PutDrawEnv(&name_menu_draw_envs[1]);
}
