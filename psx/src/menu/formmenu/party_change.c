/* The PHS: changes who is in the party. It is a screen of the main menu, and the field opens it alone
 * when the player has to split his people into groups. */
#include "../menu.h"

#define CHARACTERS 9
#define RESERVE_ROWS 3                  /* who is not in the party stands in three rows of three */
#define RESERVE_COLUMNS 3
#define PORTRAITS_IN_COLUMN 5
#define BUTTON_START 0x800
#define SIGN_COLON 248

#define STEP_PARTY 0                    /* phs_step: the cursor is on the party */
#define STEP_RESERVE 1                  /* on the others */
#define STEP_LOOK 2                     /* one character's equipment is shown */

#define SCREEN_OPENS 0                  /* phs_state */
#define SCREEN_OPEN 1
#define SCREEN_CLOSES 2
#define SCREEN_CLOSED -1

/* Texts phs_texts. The one for a party of two or three stands at that number plus 1. */
#define TEXT_REFORM 0
#define TEXT_SPLIT_IN_TWO 1
#define TEXT_SPLIT_IN_THREE 2
#define TEXT_PARTY_OF 1
#define TEXT_PARTY_OF_THREE 4
#define TEXT_SELECT 5

/* Words of the battle's texts. */
#define WORD_EXP 9
#define WORD_NEXT_LEVEL 44

/* The characters that must stay where they are, one bit each. */
#define SAVED_LOCKED_CHARACTERS (*(u16 *)&savedGame.unk0E14[0x290])

/* The room of one text of the screen, and of one word for equipment. */
#ifdef JAPAN
#define PHS_TEXT_BYTES 20
#define EQUIPMENT_WORD_BYTES 15
#else
#define PHS_TEXT_BYTES 38
#define EQUIPMENT_WORD_BYTES 22
#endif

typedef union {
    u8 *bytes;
    TILE *tile;
} PacketPointer;

/* The portrait of any character, 48 by 48 in the menus' picture, five in a column. */
#define DRAW_PORTRAIT(x, y, w, h, who) \
    DrawCharacterPortraitLow(x, y, w, h, (who) < PORTRAITS_IN_COLUMN ? 0 : 48, (who) % PORTRAITS_IN_COLUMN * 48, 48, 48, who, 0)

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

extern PacketPointer next_packet;        /* where the next drawing packet is made */
extern s32 party_limits_stale;                  /* the limit breaks in memory are not those of the party */
extern u32 *menu_draw_list;                 /* the list the menus' packets are hung into */
extern u8 party_palettes[];                 /* the palettes of the party's portraits */
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern s32 fade_grey;
extern u8 phs_texts[][PHS_TEXT_BYTES];
extern u8 phs_equipment_words[][EQUIPMENT_WORD_BYTES];
extern s32 phs_step_before;
extern s32 phs_step;
extern RECT phs_title_window;
extern RECT phs_windows[];
extern s32 phs_party_size;
extern u32 *phs_drawing_list;
extern u32 phs_drawing_lists[];
extern MenuCursor phs_cursors[];
extern DRAWENV phs_draw_envs[];
extern DISPENV phs_display_envs[];
extern u8 phs_reserve[];
extern s32 phs_holding;
extern s32 phs_alone;
extern s32 phs_looked_at;
extern s32 phs_groups;
extern u8 phs_first;
extern u8 *phs_first_place;
extern u8 phs_second;
extern u8 *phs_second_place;
extern u8 phs_kept_palettes[];
extern u8 phs_kept_pictures[];
extern u8 phs_kept_party_palettes[];
extern s32 phs_first_step;
extern s32 phs_picture;
extern s32 phs_state;
extern s32 phs_first_column;
extern s32 phs_first_row;

extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern void SetSemiTrans(void *packet, s32 on);
extern void AddPrim(u32 *list, void *packet);
extern void PadUpdateMenus(void);
extern void DrawCharacterPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 character, s32 seeThrough);
extern void DrawCharacterSummaryLow(s32 x, s32 y, s32 character);
extern void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show);
extern void MenuPictureAreaStore(u8 *to);
extern void MenuPictureAreaLoad(u8 *from);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PartyPalettesLoad(u8 *from);
extern void PartyPalettesStore(u8 *to);
extern void PortraitsLoadAll(void);
extern void ComputePartyStats(void);
extern void DrawListSet(u32 *list);
extern void DrawShadedBarLow(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 colour);
extern void PlayPhsMenuSound(s32 sound);
extern void DrawPhsMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia);

/*
 * @routine formmenu 801D01D8 FadeTileStep
 * WHAT IT DOES: Fades the whole picture by one step.
 * HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
 * Entry: how much the grey changes. Exit: the grey now.
 */
s32 FadeTileStep(s32 change)
{
    RECT window;

    setTile(next_packet.tile);
    SetSemiTrans(next_packet.tile, 1);
    next_packet.tile->x0 = 0;
    next_packet.tile->y0 = 0;
    next_packet.tile->w = 384;
    next_packet.tile->h = 232;
    next_packet.tile->r0 = fade_grey;
    next_packet.tile->g0 = fade_grey;
    next_packet.tile->b0 = fade_grey;
    AddPrim(menu_draw_list, next_packet.tile++);
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 95, &window);
    fade_grey += change;
    if (fade_grey < 0) {
        fade_grey = 0;
    }
    if (fade_grey >= 256) {
        fade_grey = 255;
    }
    return fade_grey;
}

/*
 * @routine formmenu 801D0560 DrawPhsEquipmentLow
 * WHAT IT DOES: Draws the names of the weapon, the armor and the accessory of the character that is
 *               looked at, and the materia in them.
 * HOW: Without an accessory its line stays empty.
 * Entry: the place. Exit: nothing.
 */
void DrawPhsEquipmentLow(s32 x, s32 y)
{
    s32 who;
    SavedCharacter *characters;

    who = phs_looked_at;
    characters = savedGame.characterRecords;
    DrawMenuTextLow(x + 56, y, GetItemName(characters[who].weapon + FIRST_WEAPON), COLOUR_WHITE);
    DrawMenuTextLow(x + 56, y + 32, GetItemName(characters[who].armor + FIRST_ARMOR), COLOUR_WHITE);
    if (characters[who].accessory != NOTHING) {
        DrawMenuTextLow(x + 56, y + 64, GetItemName(characters[who].accessory + FIRST_ACCESSORY), COLOUR_WHITE);
    }
#ifdef JAPAN
    DrawMenuSignsLow(x + 16, y + 3, phs_equipment_words[0], COLOUR_BLUE);
    DrawMenuSignsLow(x + 16, y + 35, phs_equipment_words[1], COLOUR_BLUE);
    DrawMenuSignsLow(x, y + 67, phs_equipment_words[2], COLOUR_BLUE);
#else
    DrawMenuTextLow(x + 16, y, phs_equipment_words[0], COLOUR_BLUE);
    DrawMenuTextLow(x + 16, y + 32, phs_equipment_words[1], COLOUR_BLUE);
    DrawMenuTextLow(x + 16, y + 64, phs_equipment_words[2], COLOUR_BLUE);
#endif
    DrawPhsMateriaSlotsLow(x + 48, y + 16, weaponTable[characters[who].weapon].materiaSlots, characters[who].weaponMateria);
    DrawPhsMateriaSlotsLow(x + 48, y + 48, armorRecords[characters[who].armor].materiaSlots, characters[who].armorMateria);
}

/*
 * @routine formmenu 801D06F0 DrawPhsExperienceLow
 * WHAT IT DOES: Draws the experience of the character that is looked at, what is missing to the next
 *               level, and the gauge between the two.
 * HOW: The words are set so that they end at one place. In the Japanese release they have fixed places.
 * Entry: the number of the picture, not used. Exit: nothing.
 */
void DrawPhsExperienceLow(s32 frame)
{
    RECT window;
    s32 left;
#ifndef JAPAN
    s32 expWidth;
    s32 expLeft;
    s32 nextWidth;
    s32 nextLeft;
#endif
    s32 who;

    left = 32;
    who = phs_looked_at;
#ifdef JAPAN
    DrawMenuTextLow(221, 92, GetKernelText(TEXTS_BATTLE, WORD_EXP, TEXT_NAME), COLOUR_WHITE);
#endif
    DrawShadedBarLow(273, 108, savedGame.characterRecords[who].levelProgress, 6, 128, 32, 32);
    DrawMenuSpriteLow(272, 107, 136, 8, 64, 8, COLOUR_WHITE, 0);
    DrawMenuSpriteLow(346, 94, SIGN_COLON, 8, 8, 8, COLOUR_WHITE, 0);
    DrawMenuSpriteLow(346, 119, SIGN_COLON, 8, 8, 8, COLOUR_WHITE, 0);
    DrawNumberLow(left + 244, 94, savedGame.characterRecords[who].exp, 10, COLOUR_WHITE);
    DrawNumberLow(left + 244, 119, savedGame.characterRecords[who].expToNext, 10, COLOUR_WHITE);
#ifdef JAPAN
    DrawMenuSignsLow(180, 119, GetKernelText(TEXTS_BATTLE, WORD_NEXT_LEVEL, TEXT_NAME), COLOUR_WHITE);
#endif
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 63, &window);
#ifndef JAPAN
    expWidth = GetTextWidthLow(GetKernelText(TEXTS_BATTLE, WORD_EXP, TEXT_NAME)) - 214;
    expLeft = left - expWidth;
    DrawMenuTextLow(expLeft, 92, GetKernelText(TEXTS_BATTLE, WORD_EXP, TEXT_NAME), COLOUR_WHITE);
    nextWidth = GetTextWidthLow(GetKernelText(TEXTS_BATTLE, WORD_NEXT_LEVEL, TEXT_NAME)) - 214;
    nextLeft = left - nextWidth;
    DrawMenuTextLow(nextLeft, 117, GetKernelText(TEXTS_BATTLE, WORD_NEXT_LEVEL, TEXT_NAME), COLOUR_WHITE);
#endif
}

/*
 * @routine formmenu 801D08E0 PickPhsFirst
 * WHAT IT DOES: Picks up the character under the cursor.
 * HOW: Who must stay where he is cannot be picked up; then only the sound for a mistake is played.
 * Entry: nothing. Exit: phs_first_place the place that was picked, phs_holding is set.
 */
void PickPhsFirst(void)
{
    phs_first_step = phs_step;
    switch (phs_step) {
    case STEP_PARTY:
        if (SAVED_LOCKED_CHARACTERS >> savedGame.partyMembers[phs_cursors[0].row] & 1) {
            PlayPhsMenuSound(SOUND_WRONG);
            return;
        }
        phs_first = savedGame.partyMembers[phs_cursors[0].row];
        phs_first_place = phs_cursors[0].row + savedGame.partyMembers;
        phs_first_row = phs_cursors[0].row;
        break;
    case STEP_RESERVE:
        if (SAVED_LOCKED_CHARACTERS >> phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column] & 1) {
            PlayPhsMenuSound(SOUND_WRONG);
            return;
        }
        phs_first = phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
        phs_first_place = &phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
        phs_first_column = phs_cursors[1].column;
        phs_first_row = phs_cursors[1].row;
        break;
    }
    phs_holding = 1;
}

/*
 * @routine formmenu 801D0A00 PickPhsSecond
 * WHAT IT DOES: Changes the character that was picked up with the one under the cursor.
 * HOW: If it is the same one, his equipment is shown instead. Then the values of the party are worked
 *      out again.
 * Entry: phs_first_place the first place. Exit: phs_second_place the second one, phs_holding is cleared.
 */
void PickPhsSecond(void)
{
    s32 i;
    u8 kept;

    switch (phs_step) {
    case STEP_PARTY:
        if (SAVED_LOCKED_CHARACTERS >> savedGame.partyMembers[phs_cursors[0].row] & 1) {
            PlayPhsMenuSound(SOUND_WRONG);
            return;
        }
        phs_second = savedGame.partyMembers[phs_cursors[0].row];
        phs_second_place = phs_cursors[0].row + savedGame.partyMembers;
        break;
    case STEP_RESERVE:
        if (SAVED_LOCKED_CHARACTERS >> phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column] & 1) {
            PlayPhsMenuSound(SOUND_WRONG);
            return;
        }
        phs_second = phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
        phs_second_place = &phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
        break;
    }
    phs_holding = 0;
    if (*phs_first_place == *phs_second_place && *phs_second_place != NOBODY) {
        phs_step_before = phs_step;
        phs_step = STEP_LOOK;
        phs_looked_at = *phs_second_place;
    }
    kept = *phs_first_place;
    *phs_first_place = *phs_second_place;
    *phs_second_place = kept;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            ComputeMemberStats(i);
            UpdateCharacterStats(i);
        }
    }
}

/*
 * @routine formmenu 801D0BCC PickPhsCharacter
 * WHAT IT DOES: Does what circle asks for: the first time it picks up, the second time it changes over.
 * HOW: phs_holding says whether somebody is picked up.
 * Entry: nothing. Exit: nothing.
 */
void PickPhsCharacter(void)
{
    switch (phs_holding) {
    case 0:
        PickPhsFirst();
        break;
    case 1:
        PickPhsSecond();
        break;
    }
}

/*
 * @routine formmenu 801D0C1C OpenPhsScreen
 * WHAT IT DOES: Opens the screen.
 * HOW: Each of the nine characters stands in the party's first place once, so that his values are
 *      worked out. The pictures in video memory that the portraits will cover are kept aside. Who is
 *      there but not in the party goes into the list of the others.
 * Entry: 1 when the field opened the screen alone. Exit: nothing.
 */
void OpenPhsScreen(s32 alone)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    s32 i;
    s32 count;
    u8 first;

    first = savedGame.partyMembers[0];
    for (i = 0; i < CHARACTERS; i++) {
        savedGame.partyMembers[0] = i;
        ComputeMemberStats(0);
        UpdateCharacterStats(0);
    }
    savedGame.partyMembers[0] = first;
    ComputeMemberStats(0);
    UpdateCharacterStats(0);
    phs_alone = alone;
    phs_holding = 0;
    if (alone) {
        PartyPalettesStore(phs_kept_party_palettes);
    }
    DrawSync(0);
    MenuPictureAreaStore(phs_kept_pictures);
    DrawSync(0);
    AllPalettesStore(phs_kept_palettes);
    DrawSync(0);
    PortraitsLoadAll();
    MenuCursorInit(&phs_cursors[0], 0, 0, 1, PARTY_SIZE, 0, 0, 1, PARTY_SIZE, 0, 0, 0, 1, 0);
    MenuCursorInit(&phs_cursors[1], 0, 0, RESERVE_COLUMNS, RESERVE_ROWS, 0, 0, RESERVE_COLUMNS, RESERVE_ROWS, 0, 0, 0, 0, 0);
    phs_step = STEP_PARTY;
    for (i = 0; i < CHARACTERS; i++) {
        phs_reserve[i] = NOBODY;
    }
    for (i = 0, count = 0; i < CHARACTERS; i++) {
        if (savedGame.partyMembers[0] != i && savedGame.partyMembers[1] != i && savedGame.partyMembers[2] != i
            && savedGame.availableCharacters >> i & 1) {
            phs_reserve[count++] = i;
        }
    }
}

/*
 * @routine formmenu 801D0E24 IsPhsPartyComplete
 * WHAT IT DOES: Tells whether the party has as many members as it must have.
 * HOW: Three, or what the field asked for when the screen stands alone.
 * Entry: nothing. Exit: 1 if so, else 0.
 */
s32 IsPhsPartyComplete(void)
{
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            count++;
        }
    }
    if (phs_alone) {
        if (count != phs_party_size) {
            return 0;
        }
    } else if (count != PARTY_SIZE) {
        return 0;
    }
    return 1;
}

/*
 * @routine formmenu 801D0E94 StepPhsScreen
 * WHAT IT DOES: One picture of the screen: does what the buttons ask and draws all of it.
 * HOW: Alone it fades in and out by itself, and start or cross leaves it. As a part of the main menu only
 *      cross leaves it. The party must be complete then. What is drawn first lies on top.
 * Entry: the number of the picture; what waits blinks with it. Exit: nothing.
 */
void StepPhsScreen(s32 frame)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    RECT window;
    s32 done;
    s32 column;
    s32 who;
    s32 row;
    s32 i;
    s32 j;

    done = 0;
    if (phs_alone) {
        if (phs_state == SCREEN_OPENS) {
            if (FadeTileStep(-15) == 0) {
                phs_state = SCREEN_OPEN;
            }
        } else if (phs_state == SCREEN_CLOSES && FadeTileStep(15) == 255) {
            phs_state = SCREEN_CLOSED;
        }
    }
    if ((phs_alone && phs_state == SCREEN_OPEN) || (!GetMenuTransition() && !phs_alone)) {
        column = phs_cursors[phs_step].column;
        MenuCursorMove(&phs_cursors[phs_step]);
        switch (phs_step) {
        case STEP_PARTY:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayPhsMenuSound(SOUND_CURSOR);
                PickPhsCharacter();
            } else if (menu_pad_pressed & BUTTON_RIGHT) {
                phs_step = STEP_RESERVE;
            } else if (menu_pad_pressed & BUTTON_CROSS && phs_holding) {
                PlayPhsMenuSound(SOUND_BACK);
                phs_holding = 0;
                done = 1;
            }
            break;
        case STEP_RESERVE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayPhsMenuSound(SOUND_CURSOR);
                PickPhsCharacter();
            } else if (column == 0 && menu_pad_pressed & BUTTON_LEFT) {
                phs_step = STEP_PARTY;
            }
            if (menu_pad_pressed & BUTTON_CROSS && phs_holding) {
                phs_holding = 0;
                done = 1;
            }
            break;
        case STEP_LOOK:
            if (menu_pad_pressed & (BUTTON_CIRCLE | BUTTON_CROSS)) {
                PlayPhsMenuSound(SOUND_BACK);
                phs_step = phs_step_before;
                done = 1;
            }
            break;
        }
        if (phs_alone) {
            if ((menu_pad_pressed & BUTTON_START || (menu_pad_pressed & BUTTON_CROSS && !phs_holding)) && !done) {
                if (!IsPhsPartyComplete()) {
                    PlayPhsMenuSound(SOUND_WRONG);
                } else {
                    PlayPhsMenuSound(SOUND_CURSOR);
                    phs_state = SCREEN_CLOSES;
                }
            }
        } else {
            if (menu_pad_pressed & BUTTON_CROSS && !phs_holding && !done) {
                if (!IsPhsPartyComplete()) {
                    PlayPhsMenuSound(SOUND_WRONG);
                } else {
                    DrawSync(0);
                    ComputePartyStats();
                    party_limits_stale = 1;
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                    MenuPictureAreaLoad(phs_kept_pictures);
                    DrawSync(0);
                    AllPalettesLoad(phs_kept_palettes);
                    DrawSync(0);
                    PartyPalettesLoad(party_palettes);
                    DrawSync(0);
                    PlayPhsMenuSound(SOUND_BACK);
                }
            }
        }
    }
    if (phs_alone) {
        MarkMenuPart(128);
        DrawMenuTextLow(294, 11, phs_texts[TEXT_REFORM], COLOUR_WHITE);
        DrawMenuWindowLow(&phs_title_window);
        if (frame & 0x80) {
            DrawMenuTextLow(16, 11, phs_texts[phs_party_size + TEXT_PARTY_OF], COLOUR_WHITE);
        } else if (phs_groups) {
            if (phs_groups < 6) {
                DrawMenuTextLow(16, 11, phs_texts[TEXT_SPLIT_IN_TWO], COLOUR_WHITE);
            } else {
                DrawMenuTextLow(16, 11, phs_texts[TEXT_SPLIT_IN_THREE], COLOUR_WHITE);
            }
        } else {
            DrawMenuTextLow(16, 11, phs_texts[TEXT_SELECT], COLOUR_WHITE);
        }
    } else {
        DrawMenuTitleLow(menu_picture);
        DrawMenuTextLow(16, 11, phs_texts[TEXT_PARTY_OF_THREE], COLOUR_WHITE);
    }
    if (phs_holding) {
        switch (phs_first_step) {
        case STEP_PARTY:
            if (frame & 2) {
                DrawWindowHand(-3, phs_windows[1].y + phs_first_row * 64 + 29);
            }
            break;
        case STEP_RESERVE:
            if (frame & 2) {
                DrawWindowHand(phs_first_column * 48 + phs_windows[3].x + 9, phs_first_row * 46 + phs_windows[3].y + 25);
            }
            break;
        }
    }
    switch (phs_step) {
    case STEP_PARTY:
        DrawWindowHand(0, phs_windows[1].y + phs_cursors[0].row * 64 + 32);
        break;
    case STEP_RESERVE:
        DrawWindowHand(phs_cursors[1].column * 48 + phs_windows[3].x + 12, phs_cursors[1].row * 46 + phs_windows[3].y + 28);
        who = phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
        if (who != NOBODY) {
            DrawCharacterSummaryLow(phs_windows[2].x + 82, phs_windows[2].y + 8, who);
            if (GetMenuTransition() != 5) {
                DRAW_PORTRAIT(phs_windows[2].x + 24, phs_windows[2].y + 4, 48, 48, who);
                SET_RECT(window, 0, 0, 255, 255);
                DrawModeAdd(0, 1, 127, &window);
            }
        }
        break;
    case STEP_LOOK:
        if (phs_step_before == STEP_RESERVE) {
            who = phs_reserve[phs_cursors[1].row * 3 + phs_cursors[1].column];
            DrawCharacterSummaryLow(phs_windows[2].x + 82, phs_windows[2].y + 8, who);
            if (GetMenuTransition() != 5) {
                DRAW_PORTRAIT(phs_windows[2].x + 24, phs_windows[2].y + 4, 48, 48, who);
                SET_RECT(window, 0, 0, 255, 255);
                DrawModeAdd(0, 1, 127, &window);
            }
        } else if (frame & 2) {
            DrawWindowHand(0, phs_windows[1].y + phs_cursors[0].row * 64 + 32);
        }
        DrawPhsEquipmentLow(180, 139);
        DrawPhsExperienceLow(frame);
        break;
    }
    if (phs_step != STEP_LOOK) {
        for (row = 0; row < RESERVE_ROWS; row++) {
            for (j = 0; j < RESERVE_COLUMNS; j++) {
                who = phs_reserve[row * 3 + j];
                if (who != NOBODY && GetMenuTransition() != 5) {
                    DRAW_PORTRAIT(phs_windows[3].x + 28 + j * 48, phs_windows[3].y + 6 + row * 46, 40, 40, who);
                    SET_RECT(window, 0, 0, 255, 255);
                    DrawModeAdd(0, 1, 127, &window);
                }
            }
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            who = characterRecordNumbers[savedGame.partyMembers[i]];
            DrawMemberSummaryLow(84, phs_windows[1].y + 12 + i * 64, i);
            if (GetMenuTransition() != 5) {
                DRAW_PORTRAIT(20, phs_windows[1].y + 8 + i * 64, 48, 48, who);
                SET_RECT(window, 0, 0, 255, 255);
                DrawModeAdd(0, 1, 127, &window);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        DrawMenuWindowLow(&phs_windows[i]);
    }
}

/*
 * @routine formmenu 801D1A14 PhsRestoreVideo
 * WHAT IT DOES: Puts back the parts of video memory that were kept aside when the screen was opened.
 * HOW: The palettes of the new party's portraits are kept for the menus first.
 * Entry: nothing. Exit: nothing.
 */
void PhsRestoreVideo(void)
{
    PartyPalettesStore(party_palettes);
    PartyPalettesLoad(phs_kept_party_palettes);
    MenuPictureAreaLoad(phs_kept_pictures);
    AllPalettesLoad(phs_kept_palettes);
}

/*
 * @routine formmenu 801D1A6C RunPhsMenu
 * WHAT IT DOES: Runs the screen by itself until the player has made his party.
 * HOW: It has two pictures of its own to draw and to show, and puts every packet into a list of one
 *      entry. In the end both pictures are shown once more.
 * Entry: how many the party needs, 0 for three. From 4 on it is the case of a split into groups: 4 to 7
 *        want three, 8 wants two. Exit: nothing.
 */
void RunPhsMenu(s32 needed)
{
    u8 palettes[0x600];
    s32 frame;
    s32 i;

    phs_party_size = needed;
    phs_groups = 0;
    if (needed == 0) {
        phs_party_size = PARTY_SIZE;
    } else if (needed < 4) {
        phs_party_size = needed;
    } else {
        phs_groups = needed;
        switch (needed - 4) {
        case 0:
        case 1:
        case 2:
        case 3:
            phs_party_size = 3;
            break;
        case 4:
            phs_party_size = 2;
            break;
        }
    }
    PartyPalettesStore(palettes);
    PartyPalettesLoad(party_palettes);
    frame = 0;
    MenuPicturesSetUp(phs_draw_envs, phs_display_envs);
    phs_state = SCREEN_OPENS;
    OpenPhsScreen(1);
    phs_picture = 0;
    while (1) {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[phs_picture]);
        phs_drawing_list = &phs_drawing_lists[phs_picture];
        ClearOTag(phs_drawing_list, 1);
        DrawListSet(phs_drawing_list);
        StepPhsScreen(frame);
        if (phs_state == SCREEN_CLOSED) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&phs_display_envs[phs_picture]);
        PutDrawEnv(&phs_draw_envs[phs_picture]);
        DrawOTag(phs_drawing_list);
        phs_picture ^= 1;
        frame++;
    }
    PhsRestoreVideo();
    PartyPalettesLoad(palettes);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            ComputeMemberStats(i);
            UpdateCharacterStats(i);
        }
    }
    VSync(0);
    PutDispEnv(&phs_display_envs[0]);
    PutDrawEnv(&phs_draw_envs[0]);
    VSync(0);
    PutDispEnv(&phs_display_envs[1]);
    PutDrawEnv(&phs_draw_envs[1]);
}
